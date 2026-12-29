#pragma once

#include "../mesh/MeshDrawMath.hpp"
#include "../../../lighting/DirectionalShadowMath.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
namespace novacore::render::detail {

// An orthographic shadow caster has the same footprint whatever the
// player's FOV or distance. In particular a distant, off-screen tree can
// cast a near shadow. Keep animated/explicit-height and untrusted bounds
// on their original path. Never change which objects may cast shadows.
[[nodiscard]] inline mesh_draw::SceneLod shadowCasterLod(
    const DirectionalShadowCamera& light, const RenderMesh3D& mesh, const RenderCamera3D& camera,
    const GpuMeshAsset& asset, const Mat4& model, std::size_t slot, VkExtent2D extent, float& focal) {
    const auto& bounds = asset.cameraBounds[slot];
    if (!light.stableFiltering || !mesh.geometryLodFromBounds || mesh.geometryLodHeightMeters > 0 ||
        asset.usage != MeshResourceUsage::Static || asset.hasGpuPose(slot) || !bounds.valid ||
        mesh.skyPanorama || mesh.color[3] < 1.0F) {
        return mesh_draw::sceneLodForMesh(mesh, camera, asset, model, slot, extent,
                                          nullptr, focal, {}, nullptr, light.texelWorldSize);
    }

    mesh_draw::SceneLod result;
    const auto& e = bounds.extent;
    const math::Vec3 radius{e.x * mesh.scale.x, e.y * mesh.scale.y, e.z * mesh.scale.z};
    if (asset.hasRibbonLods)
        result.ribbonPixels = 2.0F * std::abs(radius.y) / light.texelWorldSize;
    if (asset.hasIndexLods) {
        // Compare the scaled diameter against the existing world-detail
        // cutoffs, now measured in shadow texels instead of display pixels.
        result.tier = geometryLodForProjectedSize(4.0F * radius.lengthSquared(),
            light.texelWorldSize * light.texelWorldSize, 105.0F, 52.0F);
    }
    return result;
}

} // namespace novacore::render::detail
#endif
