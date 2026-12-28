#include "DirectionalShadowPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../device/VulkanDeviceContext.hpp"
#include "../mesh/MeshDrawMath.hpp"
#include "../mesh/MeshInstanceStream.hpp"
#include "../mesh/MeshInstanceBatch.hpp"
#include "../../../lighting/MeshLighting.hpp"
#include "../../../visibility/ShadowReceiverVolume.hpp"
namespace novacore::render::detail {
using mesh_draw::modelMatrixForMesh;
using mesh_draw::sceneLodForMesh;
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
    if (!directionalShadowsPrepared) {
        return;
    }
    const auto& lightFromWorld = directionalShadowMap.lightCamera().viewProjection;
    const ShadowReceiverVolume receivers(frame.camera3D, extent.width, extent.height,
                                         directionalShadowMap.lightCamera());
    deviceContext.beginDebugRegion(command, "Directional Shadow Depth", {0.40F, 0.36F, 0.18F, 1.0F});
    directionalShadowMap.begin(command, currentFrame);
    for (const auto& box : frame.worldBoxes) {
        if (!box.castsShadow || !detail::shadowCasterBoxVisible(lightFromWorld, box.center, box.halfExtents) ||
            (frame.worldBoxFrustumCulling && !receivers.intersects(worldBoxCameraBounds(box.center, box.halfExtents)))) {
            continue;
        }
        directionalShadowMap.drawBox(command, box);
        ++stats.casters;
    }
    const bool batchMeshes = indirect && instances && directionalShadowMap.supportsMeshInstances();
    MeshInstanceBatch<std::pair<VkBuffer, VkBuffer>> pending;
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
        const auto model = modelMatrixForMesh(mesh);
        const auto lightFromLocal = detail::multiply(lightFromWorld, model);
        const auto& asset = uploaded->second;
        // Never use a bind-pose bound for an animated caster.
        const auto& bounds = asset.cameraBounds[currentFrame];
        if (bounds.valid && !asset.hasGpuPose(currentFrame)) {
            if (indirect && !detail::shadowCasterBoxVisible(lightFromLocal, bounds.center, bounds.extent)) continue;
            if (frame.worldMeshFrustumCulling && !receivers.intersects(worldCameraBounds(bounds, model))) continue;
        }
        const bool useRanges = frame.worldMeshRangeCulling && asset.hasSpatialIndexRanges;
        const auto lightFrustum = useRanges ? detail::cameraFrustum(lightFromLocal) : detail::CameraFrustum{};
        const auto lod = sceneLodForMesh(mesh, frame.camera3D, asset, model, currentFrame, extent,
                                            nullptr, lodPixelsAtOneMeter, {}, nullptr, directionalShadowMap.lightCamera().texelWorldSize);
        for (std::size_t index = 0; index < asset.primitives.size(); ++index) {
            const auto& primitive = asset.primitives[index];
            const auto& vertices = asset.drawVertices(index, currentFrame);
            const auto indices = primitive.sceneIndices(lod.tier, lod.ribbonPixels);
            if (vertices.buffer == VK_NULL_HANDLE || indices.buffer == VK_NULL_HANDLE || indices.count == 0) continue;
            const bool skinned = asset.hasGpuPrimitive(index, currentFrame);
            const auto localBounds = detail::cameraBounds(primitive.bounds[currentFrame]);
            // Upload creates these bounds only for static, opaque full-detail index streams.
            // Evaluate the caster in light clip space, independently of the viewing direction.
            const bool ranged = useRanges && !skinned && indices.count == primitive.indexCount &&
                !primitive.spatialIndexRanges.empty() &&
                lightFrustum.classify(localBounds) == detail::FrustumRelation::Intersecting;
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
                    visible = detail::selectVisibleIndexRanges(primitive.spatialIndexRanges, lightFrustum);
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
            if (primitive.dynamicVertices) {
                stats.dynamicCasters += drawCount;
            }
        }
    }
    pending.flush(command, indirect);
    directionalShadowMap.end(command);
    deviceContext.endDebugRegion(command);
    stats.ready = true;
}

} // namespace novacore::render::detail
#endif
