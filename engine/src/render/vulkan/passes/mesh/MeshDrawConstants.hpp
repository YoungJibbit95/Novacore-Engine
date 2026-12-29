#pragma once

#include "MeshYawCache.hpp"
#include "../../../camera/RenderMath.hpp"
#include "../../../lighting/MeshLighting.hpp"
#include "../../VulkanShaderInterfaces.hpp"
#include "novacore/assets/GltfDocument.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>

namespace novacore::render::detail::mesh_draw {

// Called only after meshInverseScale admitted this same immutable instance.
// Keep the original quaternion arithmetic on misses, including signed zeros.
// The reciprocal scale always belongs to this instance, even on a cache hit.
[[nodiscard]] inline MeshNormalTransform drawNormalTransform(
    const RenderMesh3D& mesh, const std::array<float, 3>& inverseScale, MeshYawCache<4>& rotations) {
    const auto tilt = std::bit_cast<std::uint32_t>(mesh.pitchDegrees) |
                      std::bit_cast<std::uint32_t>(mesh.rollDegrees);
    if (tilt != 0) return *meshNormalTransform(mesh);
    if (std::bit_cast<std::uint32_t>(mesh.yawDegrees) == 0) {
        return {{0.0F, 0.0F, 0.0F, 1.0F}, inverseScale};
    }
    return {rotations.resolve(mesh.yawDegrees, [&] { return meshNormalTransform(mesh)->rotation; }), inverseScale};
}

[[nodiscard]] inline std::uint32_t packMetallicRoughness(const assets::GltfMaterialData* material) {
    if (!material) return packUnitPair(0.08F, 0.72F);
    const float metallic = material->metallicFactor;
    const float roughness = material->roughnessFactor;
    // Exact UNORM16 endpoints are common for both ORM maps and plain surfaces.
    // Keep every other input on the general path, including non-finite factors.
    if (roughness == 1.0F) {
        if (metallic == 1.0F) return 0xffffffffU;
        if (metallic == 0.0F) return 0xffff0000U;
    }
    return packUnitPair(std::clamp(metallic, 0.0F, 1.0F), std::clamp(roughness, 0.04F, 1.0F));
}

[[nodiscard]] inline std::uint32_t packDrawSurface(
    const RenderMesh3D& mesh, const RenderWorldLighting& lighting, bool textured) {
    // The textured shader uses these lanes for either ripples or surface weather.
    if (textured) return packMeshSurfaceResponse(mesh, true, 0.0F, 0.0F);
    const auto safe = sanitizeRenderMaterialFallback(mesh.material);
    return packMeshSurfaceResponse(mesh, false,
        std::clamp(lighting.rimIntensity * safe.rimScale, 0.0F, 1.0F),
        std::clamp(lighting.specularIntensity * safe.specularScale, 0.0F, 1.0F));
}

// Both the instance stream and direct draws consume this same 128-byte payload.
[[nodiscard]] inline WorldMeshPushConstants pushConstantsForMesh(
    const Mat4& worldViewProjection, const RenderMesh3D& mesh, const MeshNormalTransform& normalTransform,
    const RenderWorldLighting& lighting, const PackedMeshLayerLighting& layerLighting,
    std::array<float, 4> color, const assets::GltfMaterialData* gltfMaterial, bool textured) {
    return WorldMeshPushConstants{
        worldViewProjection.value,
        color,
        normalTransform.rotation,
        normalTransform.inverseScale,
        layerLighting.sunDirection,
        {
            layerLighting.fillDirection,
            layerLighting.ambientFill,
            packDrawSurface(mesh, lighting, textured),
            packMetallicRoughness(gltfMaterial),
        },
    };
}

} // namespace novacore::render::detail::mesh_draw
