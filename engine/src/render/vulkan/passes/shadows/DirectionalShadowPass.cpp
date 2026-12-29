#include "DirectionalShadowPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../device/VulkanDeviceContext.hpp"
#include "ShadowCasterLod.hpp"
#include "../mesh/MeshInstanceStream.hpp"
#include "../mesh/MeshInstanceBatch.hpp"
#include "../../../lighting/MeshLighting.hpp"
#include "../../../visibility/ShadowReceiverFootprint.hpp"
#include "../../../visibility/ShadowReceiverVolume.hpp"
#include <optional>
namespace novacore::render::detail {
using mesh_draw::modelMatrixForMesh;
namespace {
void recordCascade(VulkanDeviceContext& deviceContext, VkCommandBuffer command,
    VulkanDirectionalShadowMap& directionalShadowMap, GpuMeshResourceMap& gpuMeshes,
    const RenderFrameInfo& frame, VkExtent2D extent, std::uint32_t currentFrame,
    std::uint64_t frameSerial, std::uint32_t cascade, ShadowPassDiagnostics stats, GpuMeshDraws* indirect,
    MeshInstanceStream* instances) {
    const auto& light = directionalShadowMap.lightCamera(cascade);
    const auto& lightFromWorld = light.viewProjection;
    const ShadowReceiverVolume receivers(frame.camera3D, extent.width, extent.height, light);
    const ShadowReceiverFootprint footprint(frame.camera3D, extent.width, extent.height, light);
    using Decision = ShadowReceiverFootprint::Decision;
    deviceContext.beginDebugRegion(command, cascade == 0 ? "Directional Shadow Depth" : "Directional Shadow Near",
                                   {0.40F, 0.36F, 0.18F, 1.0F});
    directionalShadowMap.begin(command, currentFrame, cascade);
    for (const auto& box : frame.worldBoxes) {
        if (!box.castsShadow || !detail::shadowCasterBoxVisible(lightFromWorld, box.center, box.halfExtents)) continue;
        if (frame.worldBoxFrustumCulling) {
            const auto bounds = worldBoxCameraBounds(box.center, box.halfExtents);
            if (!receivers.intersects(bounds) || !footprint.intersects(lightFromWorld, bounds)) continue;
        }
        directionalShadowMap.drawBox(command, box, lightFromWorld);
        ++stats.casters;
    }
    const bool batchMeshes = indirect && instances && directionalShadowMap.supportsMeshInstances();
    MeshInstanceBatch<std::pair<VkBuffer, VkBuffer>> pending;
    mesh_draw::MeshYawCache<2> headings;
    float lodPixelsAtOneMeter = 0.0F;
    for (const auto& mesh : frame.worldMeshes) {
        if (!mesh.castsShadow || mesh.layer != RenderMeshLayer::World || !mesh.mesh.isValid() ||
            !detail::finiteVec3(mesh.position) || !detail::meshInverseScale(mesh)) {
            continue;
        }
        const auto uploaded = gpuMeshes.find(resourceKey(mesh.mesh));
        if (uploaded == gpuMeshes.end() || uploaded->second.state != GpuMeshState::Resident) {
            continue;
        }
        const auto& asset = uploaded->second;
        // Never use a bind-pose bound for an animated caster.
        const auto& bounds = asset.cameraBounds[currentFrame];
        const bool bounded = bounds.valid && !asset.hasGpuPose(currentFrame);
        const auto decision = bounded && frame.worldMeshFrustumCulling && asset.usage == MeshResourceUsage::Static
            ? footprint.classifyPivot(bounds, mesh.position, mesh.scale) : Decision::Keep;
        if (decision == Decision::Reject) continue;

        const auto model = modelMatrixForMesh(mesh, &headings);
        const auto lightFromLocal = detail::multiply(lightFromWorld, model);
        if (bounded) {
            if (indirect && !detail::shadowCasterBoxVisible(lightFromLocal, bounds.center, bounds.extent)) continue;
            if (frame.worldMeshFrustumCulling && !receivers.intersects(worldCameraBounds(bounds, model))) continue;
            if (decision == Decision::Refine && !footprint.intersects(lightFromLocal, bounds)) continue;
        }
        const bool useRanges = frame.worldMeshRangeCulling && asset.hasSpatialIndexRanges;
        std::optional<detail::CameraFrustum> lightFrustum;
        const auto lod = shadowCasterLod(light, mesh, frame.camera3D, asset, model, currentFrame, extent,
                                         lodPixelsAtOneMeter);
        for (std::size_t index = 0; index < asset.primitives.size(); ++index) {
            const auto& primitive = asset.primitives[index];
            const auto& vertices = asset.drawVertices(index, currentFrame);
            const auto indices = primitive.sceneIndices(lod.tier, lod.ribbonPixels);
            if (vertices.buffer == VK_NULL_HANDLE || indices.buffer == VK_NULL_HANDLE || indices.count == 0) continue;
            const bool skinned = asset.hasGpuPrimitive(index, currentFrame);
            const auto localBounds = detail::cameraBounds(primitive.bounds[currentFrame]);
            if (decision == Decision::Refine && !skinned && asset.primitives.size() > 1 &&
                !footprint.intersects(lightFromLocal, localBounds)) continue;
            // Upload creates these bounds only for static, opaque full-detail index streams.
            // Evaluate the caster in light clip space, independently of the viewing direction.
            const bool canRange = useRanges && !skinned && indices.count == primitive.indexCount &&
                !primitive.spatialIndexRanges.empty();
            if (canRange && !lightFrustum) lightFrustum = detail::cameraFrustum(lightFromLocal);
            const bool ranged = canRange &&
                lightFrustum->classify(localBounds) == detail::FrustumRelation::Intersecting;
            const bool instanceAvailable = batchMeshes && instances->hasSpace();
            MeshIndirectSpan batch;
            if (indirect) {
                batch = indirect->append(lightFromLocal, skinned ? detail::CameraBounds{} : localBounds,
                    indices.count, ranged ? std::span{primitive.spatialIndexRanges}
                                          : std::span<const BoundedMeshIndexRange>{},
                    instanceAvailable ? instances->nextIndex() : 0U, false, indices.firstIndex);
            }
            auto visible = detail::VisibleMeshIndexRanges::full(indices.count);
            if (!batch) {
                if (!skinned && !detail::shadowCasterBoundsVisible(lightFromLocal, primitive.bounds[currentFrame])) continue;
                if (ranged) {
                    visible = detail::selectVisibleIndexRanges(primitive.spatialIndexRanges, *lightFrustum);
                    if (visible.drawCount == 0) continue;
                }
            }
            if (batch && instanceAvailable) {
                instances->writeShadow(lightFromLocal);
                const std::pair state{vertices.buffer, indices.buffer};
                if (!pending.extend(state, batch)) {
                    pending.flush(command, indirect);
                    directionalShadowMap.bindMeshInstances(command, vertices.buffer, indices.buffer, indices.type,
                                                           instances->buffer());
                    pending = {state, batch};
                }
            } else {
                pending.flush(command, indirect);
                directionalShadowMap.bindMesh(command, lightFromLocal, vertices.buffer, indices.buffer, indices.type);
                if (batch) {
                    indirect->draw(command, batch);
                } else {
                    for (std::size_t draw = 0; draw < visible.drawCount; ++draw) {
                        const auto& range = visible.ranges[draw];
                        vkCmdDrawIndexed(command, range.indexCount, 1, indices.firstIndex + range.firstIndex, 0, 0);
                    }
                }
            }
            const auto drawCount = batch ? batch.count : visible.drawCount;
            stats.indices += visible.submittedIndices;
            stats.lodReducedIndices += primitive.indexCount - indices.count;
            uploaded->second.lastTouchedFrame = frameSerial;
            stats.casters += drawCount;
            if (primitive.dynamicVertices || skinned) {
                stats.dynamicCasters += drawCount;
            }
        }
    }
    pending.flush(command, indirect);
    directionalShadowMap.end(command);
    deviceContext.endDebugRegion(command);
}
} // namespace

void recordDirectionalShadows(VulkanDeviceContext& deviceContext, VkCommandBuffer command,
    VulkanDirectionalShadowMap& directionalShadowMap, GpuMeshResourceMap& gpuMeshes,
    const RenderFrameInfo& frame, VkExtent2D extent, std::uint32_t currentFrame,
    std::uint64_t frameSerial, bool directionalShadowsPrepared, ShadowPassDiagnostics stats, GpuMeshDraws* indirect,
    MeshInstanceStream* instances) {
    stats.ready = false;
    stats.casters = 0;
    stats.dynamicCasters = 0;
    stats.indices = 0;
    stats.lodReducedIndices = 0;
    if (!directionalShadowsPrepared) return;

    // Both maps append to the same frame streams. Flush inside each render
    // pass and keep the far map complete across the entire blend interval.
    for (std::uint32_t cascade = 0; cascade < directionalShadowMap.cascadeCount(); ++cascade) {
        recordCascade(deviceContext, command, directionalShadowMap, gpuMeshes, frame, extent, currentFrame,
                      frameSerial, cascade, stats, indirect, instances);
    }
    stats.ready = true;
}

} // namespace novacore::render::detail
#endif
