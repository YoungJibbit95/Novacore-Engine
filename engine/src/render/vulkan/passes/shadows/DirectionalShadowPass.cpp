#include "DirectionalShadowPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../device/VulkanDeviceContext.hpp"
#include "../mesh/MeshDrawMath.hpp"
#include "../../../MeshLighting.hpp"
namespace novacore::render::detail {
using mesh_draw::modelMatrixForMesh;
using mesh_draw::geometryLodForMesh;
void recordDirectionalShadows(VulkanDeviceContext& deviceContext, VkCommandBuffer command,
    VulkanDirectionalShadowMap& directionalShadowMap, GpuMeshResourceMap& gpuMeshes,
    const RenderFrameInfo& frame, VkExtent2D extent, std::uint32_t currentFrame,
    std::uint64_t frameSerial, bool directionalShadowsPrepared, ShadowPassDiagnostics stats) {
    stats.ready = false;
    stats.casters = 0;
    stats.dynamicCasters = 0;
    stats.indices = 0;
    stats.lodReducedIndices = 0;
    if (!directionalShadowsPrepared) {
        return;
    }
    const auto& lightFromWorld = directionalShadowMap.lightCamera().viewProjection;
    deviceContext.beginDebugRegion(command, "Directional Shadow Depth", {0.40F, 0.36F, 0.18F, 1.0F});
    directionalShadowMap.begin(command, currentFrame);
    for (const auto& box : frame.worldBoxes) {
        if (!box.castsShadow || !detail::shadowCasterBoxVisible(lightFromWorld, box.center, box.halfExtents)) {
            continue;
        }
        directionalShadowMap.drawBox(command, box);
        ++stats.casters;
    }
    float lodPixelsAtOneMeter = 0.0F;
    for (const auto& mesh : frame.worldMeshes) {
        if (!mesh.castsShadow || mesh.layer != RenderMeshLayer::World || !mesh.mesh.isValid() ||
            !detail::finiteVec3(mesh.position) || !detail::meshNormalTransform(mesh)) {
            continue;
        }
        const auto uploaded = gpuMeshes.find(resourceKey(mesh.mesh));
        if (uploaded == gpuMeshes.end() || uploaded->second.state != GpuMeshState::Resident) {
            continue;
        }
        const auto model = modelMatrixForMesh(mesh);
        const auto lightFromLocal = detail::multiply(lightFromWorld, model);
        const auto& asset = uploaded->second;
        const bool useRanges = frame.worldMeshRangeCulling && asset.hasSpatialIndexRanges;
        const auto lightFrustum = useRanges ? detail::cameraFrustum(lightFromLocal) : detail::CameraFrustum{};
        const auto lod = geometryLodForMesh(mesh, frame.camera3D, asset, model, currentFrame, extent,
                                            nullptr, lodPixelsAtOneMeter);
        for (std::size_t index = 0; index < asset.primitives.size(); ++index) {
            const auto& primitive = asset.primitives[index];
            const auto& vertices = asset.drawVertices(index, currentFrame);
            const auto indices = primitive.drawIndices(lod);
            if (vertices.buffer == VK_NULL_HANDLE || indices.buffer == VK_NULL_HANDLE || indices.count == 0 ||
                (!asset.hasGpuPrimitive(index, currentFrame) &&
                 !detail::shadowCasterBoundsVisible(lightFromLocal, primitive.bounds[currentFrame]))) {
                continue;
            }
            auto visible = detail::VisibleMeshIndexRanges::full(indices.count);
            // Upload creates these bounds only for static, opaque full-detail index streams.
            // Evaluate the caster in light clip space, independently of the viewing direction.
            if (useRanges && indices.count == primitive.indexCount && !primitive.spatialIndexRanges.empty() &&
                lightFrustum.classify(detail::cameraBounds(primitive.bounds[currentFrame])) == detail::FrustumRelation::Intersecting) {
                visible = detail::selectVisibleIndexRanges(primitive.spatialIndexRanges, lightFrustum);
                if (visible.drawCount == 0) continue;
            }
            directionalShadowMap.drawMesh(command, lightFromLocal, vertices.buffer, indices.buffer, visible);
            stats.indices += visible.submittedIndices;
            stats.lodReducedIndices += primitive.indexCount - indices.count;
            uploaded->second.lastTouchedFrame = frameSerial;
            stats.casters += visible.drawCount;
            if (primitive.dynamicVertices) {
                stats.dynamicCasters += visible.drawCount;
            }
        }
    }
    directionalShadowMap.end(command);
    deviceContext.endDebugRegion(command);
    stats.ready = true;
}

} // namespace novacore::render::detail
#endif
