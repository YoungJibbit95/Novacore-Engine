#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../passes/mesh/MeshDrawMath.hpp"
#include "../../lighting/MeshLighting.hpp"
#include "../VulkanShaderInterfaces.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

namespace novacore::render::detail::contact_scene {

// A receiver up to 32 m away can see a caster outside the view. Include the
// complete 1.4 m ray and room for origin bias, independent of raster visibility.
inline constexpr float receiverReach = 34.0F;
inline constexpr std::size_t maxInstances = 8192;
inline constexpr std::uint64_t boxKey = 0; // Every valid mesh has a nonzero generation.
inline constexpr std::uint32_t mask = 1;
inline constexpr std::array<math::Vec3, 8> boxVertices{{
    {-1,-1,-1}, {1,-1,-1}, {1,1,-1}, {-1,1,-1},
    {-1,-1, 1}, {1,-1, 1}, {1,1, 1}, {-1,1, 1}}};
inline constexpr std::array<std::uint32_t, 36> boxIndices{
    0,2,1, 0,3,2, 4,5,6, 4,6,7, 0,1,5, 0,5,4,
    3,7,6, 3,6,2, 0,4,7, 0,7,3, 1,2,6, 1,6,5};

struct Candidate final {
    const GpuMeshAsset* asset{};
    VkTransformMatrixKHR transform{};
    float distance2{};
    std::size_t ordinal{};
    [[nodiscard]] std::uint64_t key() const { return asset ? resourceKey(asset->handle) : boxKey; }
};

inline bool closer(const Candidate& a, const Candidate& b) {
    return a.distance2 == b.distance2 ? a.ordinal < b.ordinal : a.distance2 < b.distance2;
}

inline float distanceSquared(const CameraBounds& bounds, math::Vec3 eye) {
    const auto delta = bounds.center - eye;
    const auto x = std::max(0.F, std::abs(delta.x) - bounds.extent.x);
    const auto y = std::max(0.F, std::abs(delta.y) - bounds.extent.y);
    const auto z = std::max(0.F, std::abs(delta.z) - bounds.extent.z);
    return x*x + y*y + z*z;
}

// Only opaque primitive streams can produce committed hits without fetching
// material alpha. Keep opaque trunks in a mixed tree, omit bending ribbons,
// cutouts and transparent glass. The contact shader retains raster misses.
inline bool opaqueCaster(const GpuMeshAsset& asset, std::size_t index) {
    const auto& primitive = asset.primitives[index];
    if (primitive.grassMotion || primitive.ribbonLods) return false;
    const auto material = primitive.materialIndex;
    return material < 0 || (static_cast<std::size_t>(material) < asset.materials.size() &&
                             asset.materials[material].alphaMode == "OPAQUE");
}

// Keep bounded storage even when stress testing 100k transforms. Do not rank
// by pivot alone: long façades and the terrain can touch a nearby receiver.
inline void selectCasters(const RenderFrameInfo& frame, const GpuMeshResourceMap& meshes,
                          std::uint32_t slot, std::vector<Candidate>& out) {
    out.clear();
    const auto eye = frame.camera3D.position;
    if (!frame.camera3D.enabled || !finiteVec3(eye) || slot >= kDynamicMeshFrameCount) return;
    std::size_t ordinal = 0;
    const auto trim = [&] {
        if (out.size() <= maxInstances) return;
        std::nth_element(out.begin(), out.begin() + maxInstances, out.end(), closer);
        out.resize(maxInstances);
    };
    const auto add = [&](const CameraBounds& bounds, const Mat4& model, const GpuMeshAsset* asset) {
        if (!bounds.valid || !finiteVec3(bounds.center) || !finiteVec3(bounds.extent)) return;
        const float distance2 = distanceSquared(bounds, eye);
        if (!(distance2 <= receiverReach * receiverReach)) return;
        Candidate candidate{asset, {}, distance2, ordinal++};
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 4; ++col) {
                const auto value = model.at(row, col);
                if (!std::isfinite(value)) return;
                candidate.transform.matrix[row][col] = value;
            }
        }
        out.push_back(candidate);
        if (out.size() == 2 * maxInstances) trim();
    };
    for (const auto& box : frame.worldBoxes) {
        if (!box.castsShadow || !finiteVec3(box.center) || !finiteVec3(box.halfExtents)) continue;
        const auto bounds = worldBoxCameraBounds(box.center, box.halfExtents);
        auto model = mesh_draw::scale(bounds.extent);
        model.at(0, 3) = box.center.x;
        model.at(1, 3) = box.center.y;
        model.at(2, 3) = box.center.z;
        add(bounds, model, nullptr);
    }
    mesh_draw::MeshYawCache<2> headings;
    for (const auto& draw : frame.worldMeshes) {
        if (!draw.castsShadow || draw.skyPanorama || draw.layer != RenderMeshLayer::World ||
            !draw.mesh.isValid() || !finiteVec3(draw.position) || !meshInverseScale(draw) ||
            (std::isfinite(draw.surfaceRippleSeconds) && draw.surfaceRippleSeconds >= 0.F)) continue;
        const auto found = meshes.find(resourceKey(draw.mesh));
        if (found == meshes.end()) continue;
        const auto& asset = found->second;
        if (asset.state != GpuMeshState::Resident || asset.handle != draw.mesh || !asset.textureSource) continue;
        std::size_t p = 0;
        while (p < asset.primitives.size() && !opaqueCaster(asset, p)) ++p;
        if (p == asset.primitives.size()) continue;
        const auto model = mesh_draw::modelMatrixForMesh(draw, &headings);
        // GPU skinning has no CPU readback. A conservative envelope around
        // the character replaces the stale bind-pose AABB for selection only.
        auto bounds = worldCameraBounds(asset.cameraBounds[slot], model);
        if (asset.hasGpuPose(slot)) {
            const CameraBounds actor{draw.position, {3.F,3.F,3.F}, true};
            if (!bounds.valid || distanceSquared(actor, eye) < distanceSquared(bounds, eye)) bounds = actor;
        }
        add(bounds, model, &asset);
    }
    trim();
    std::sort(out.begin(), out.end(), closer);
}

} // namespace novacore::render::detail::contact_scene
#endif
