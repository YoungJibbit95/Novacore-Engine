#pragma once

#include "novacore/render/Renderer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace novacore::render::detail {

// RenderMesh3D is T * Ry * Rx * Rz * S. Its inverse-transpose normal
// transform is therefore R * inverse(S); imported/skinned node transforms
// are already represented by the input vertex and are not applied again.
struct MeshNormalTransform final {
    std::array<float, 4> rotation{};
    std::array<float, 3> inverseScale{};
};

// Shadow casters share the color pass's transform admission rules but do
// not consume the normal quaternion. Keep the reciprocal overflow check here.
[[nodiscard]] inline std::optional<std::array<float, 3>> meshInverseScale(const RenderMesh3D& mesh) {
    const std::array<float, 3> scale{mesh.scale.x, mesh.scale.y, mesh.scale.z};
    if (!std::isfinite(mesh.yawDegrees) || !std::isfinite(mesh.pitchDegrees) || !std::isfinite(mesh.rollDegrees)) {
        return std::nullopt;
    }
    std::array<float, 3> inverseScale{};
    for (std::size_t i = 0; i < scale.size(); ++i) {
        if (!std::isfinite(scale[i]) || scale[i] == 0.0F) {
            return std::nullopt;
        }
        inverseScale[i] = 1.0F / scale[i];
        if (!std::isfinite(inverseScale[i])) {
            return std::nullopt;
        }
    }
    return inverseScale;
}

[[nodiscard]] inline std::optional<MeshNormalTransform> meshNormalTransform(const RenderMesh3D& mesh) {
    const auto inverseScale = meshInverseScale(mesh);
    if (!inverseScale) return std::nullopt;
    MeshNormalTransform result{};
    result.inverseScale = *inverseScale;
    constexpr float halfRadians = 3.14159265358979323846F / 360.0F;
    const float sy = std::sin(mesh.yawDegrees * halfRadians);
    const float cy = std::cos(mesh.yawDegrees * halfRadians);
    const float sx = std::sin(mesh.pitchDegrees * halfRadians);
    const float cx = std::cos(mesh.pitchDegrees * halfRadians);
    const float sz = std::sin(mesh.rollDegrees * halfRadians);
    const float cz = std::cos(mesh.rollDegrees * halfRadians);
    result.rotation = {
        cy * sx * cz + sy * cx * sz,
        sy * cx * cz - cy * sx * sz,
        cy * cx * sz - sy * sx * cz,
        cy * cx * cz + sy * sx * sz,
    };
    return result;
}

// Six existing [0,1] material/light factors use unorm16 (absolute error
// <= 0.5 / 65535), leaving full precision for WVP, RGBA and normal transforms
// while keeping the complete draw push block within Vulkan's 128-byte minimum.
[[nodiscard]] inline std::uint32_t packUnitPair(float low, float high) {
    const auto encode = [](float value) {
        if (!std::isfinite(value)) {
            value = 0.0F;
        }
        return static_cast<std::uint32_t>(std::lround(std::clamp(value, 0.0F, 1.0F) * 65535.0F));
    };
    return encode(low) | (encode(high) << 16U);
}

// The textured pipeline uses GGX and has no legacy rim/specular multipliers.
// Reuse their two lanes. Water has low=1-depth/8 and high=phase. Solids
// reserve low=0..0.25 for exposure to rain and high=0..1 for snow.
// The gap below 0.5 holds terrain and foliage with 12-bit wetness, plus
// five opt-in substrate bands from 0x4200..0x4aff with 8-bit wetness.
// Zero optical depth preserves the original water encoding.
[[nodiscard]] inline std::uint32_t packMeshSurfaceResponse(
    const RenderMesh3D& mesh, bool textured, float rim, float specular) {
    if (!textured) return packUnitPair(rim, specular);
    const float clock = mesh.surfaceRippleSeconds;
    if (mesh.layer != RenderMeshLayer::World || mesh.skyPanorama) return 0;
    if (clock < 0 || !std::isfinite(clock)) {
        if (mesh.surfaceWetness == 0 && mesh.surfaceSnow == 0 &&
            mesh.surfaceProfile == RenderSurfaceProfile::Standard) return 0;
        const auto wet = std::isfinite(mesh.surfaceWetness) ? std::clamp(mesh.surfaceWetness, 0.F, 1.F) : 0.F;
        if (mesh.surfaceProfile >= RenderSurfaceProfile::Meadow &&
            mesh.surfaceProfile <= RenderSurfaceProfile::WeatheredStone) {
            const auto layer = static_cast<unsigned>(mesh.surfaceProfile) -
                               static_cast<unsigned>(RenderSurfaceProfile::Meadow);
            return packUnitPair(wet / 257.F, mesh.surfaceSnow) + 0x4200U + layer * 0x200U;
        }
        // See materialProfileWetness in material_filter.glsl. Both bands
        // have a guard interval on either side for interpolated UNORMs.
        if (mesh.surfaceProfile == RenderSurfaceProfile::Terrain)
            return packUnitPair(0.0625F * wet, mesh.surfaceSnow) + 0x5000U;
        if (mesh.surfaceProfile == RenderSurfaceProfile::ThinFoliage)
            return packUnitPair(0.0625F * wet, mesh.surfaceSnow) + 0x6800U;
        return packUnitPair(0.25F * wet, mesh.surfaceSnow);
    }
    constexpr float period = 32.0F;
    const float depth = std::isfinite(mesh.waterDepthMeters) ?
        std::clamp(mesh.waterDepthMeters, 0.F, 3.75F) : 0.F;
    return packUnitPair(1.0F - depth * 0.125F, std::fmod(clock, period) / period);
}

// Octahedral unit-direction packing. Both hemispheres and zero components
// are explicit; GLSL decodes with unpackUnorm2x16 and normalizes the result.
[[nodiscard]] inline std::uint32_t packLightDirection(math::Vec3 direction) {
    const float lengthSquared = direction.lengthSquared();
    if (!std::isfinite(lengthSquared) || lengthSquared <= 0.000001F) {
        direction = {0.0F, 0.0F, 1.0F};
    }
    const float divisor = std::abs(direction.x) + std::abs(direction.y) + std::abs(direction.z);
    float x = direction.x / divisor;
    float y = direction.y / divisor;
    if (direction.z < 0.0F) {
        const float oldX = x;
        x = (1.0F - std::abs(y)) * (oldX < 0.0F ? -1.0F : 1.0F);
        y = (1.0F - std::abs(oldX)) * (y < 0.0F ? -1.0F : 1.0F);
    }
    return packUnitPair(x * 0.5F + 0.5F, y * 0.5F + 0.5F);
}

struct PackedMeshLayerLighting {
    std::uint32_t sunDirection;
    std::uint32_t fillDirection;
    std::uint32_t ambientFill;
};

[[nodiscard]] inline PackedMeshLayerLighting packMeshLayerLighting(const RenderWorldLighting& lighting) {
    return {
        packLightDirection(lighting.sunDirection),
        packLightDirection(lighting.fillDirection),
        packUnitPair(std::clamp(lighting.ambientIntensity, 0.02F, 0.95F),
                     std::clamp(lighting.fillIntensity, 0.0F, 1.0F)),
    };
}

} // namespace novacore::render::detail
