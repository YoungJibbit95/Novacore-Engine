#pragma once

#include "../camera/CameraMath.hpp"
#include "../geometry/MeshBounds.hpp"

#include <algorithm>

#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>

namespace novacore::render::detail {

[[nodiscard]] inline bool validShadowReceiverCamera(const RenderCamera3D& camera) {
    return finiteVec3(camera.position) && std::isfinite(camera.yawDegrees) &&
           std::isfinite(camera.pitchDegrees) && std::isfinite(camera.rollDegrees) &&
           std::isfinite(camera.verticalFovDegrees) && std::isfinite(camera.nearPlane) &&
           std::isfinite(camera.farPlane);
}

[[nodiscard]] inline bool validDirectionalShadowSettings(std::uint32_t resolution, float distance, float depthBias,
                                                         float normalBias) {
    return (resolution == 256 || resolution == 512 || resolution == 1024 || resolution == 2048) &&
           std::isfinite(distance) && distance >= 1.0F && distance <= 150.0F && std::isfinite(depthBias) &&
           depthBias >= 0.0F && depthBias <= 0.05F && std::isfinite(normalBias) && normalBias >= 0.0F &&
           normalBias <= 0.05F;
}

struct DirectionalShadowCamera final {
    Mat4 viewProjection{};
    math::Vec3 towardSun{};
    math::Vec3 right{};
    math::Vec3 up{};
    math::Vec3 forward{};
    math::Vec3 center{};
    float radius = 0;
    float texelWorldSize = 0;
    float receiverDistance = 0;
    bool stableFiltering = false;
};

// Covers a camera-centred receiver sphere of radius distance. Casters may lie
// outside that sphere toward the sun, but must intersect the bounded light
// frustum: XY +/-extent and depth 0..4*extent.
[[nodiscard]] inline std::optional<DirectionalShadowCamera>
directionalShadowCamera(math::Vec3 cameraPosition, math::Vec3 towardSun, float distance, std::uint32_t resolution,
                        bool stableFiltering = false) {
    if (!finiteVec3(cameraPosition) || !finiteVec3(towardSun) ||
        !validDirectionalShadowSettings(resolution, distance, 0, 0)) {
        return std::nullopt;
    }
    const float magnitude = std::max({std::abs(towardSun.x), std::abs(towardSun.y), std::abs(towardSun.z)});
    if (magnitude == 0) {
        return std::nullopt;
    }
    towardSun = {towardSun.x / magnitude, towardSun.y / magnitude, towardSun.z / magnitude};
    towardSun = towardSun * (1.0F / std::sqrt(towardSun.lengthSquared()));
    const auto forward = towardSun * -1.0F;
    const math::Vec3 referenceUp = std::abs(forward.y) > 0.98F ? math::Vec3{0, 0, 1} : math::Vec3{0, 1, 0};
    auto right = crossVec3(referenceUp, forward);
    right = right * (1.0F / std::sqrt(right.lengthSquared()));
    const auto up = crossVec3(forward, right);
    // One texel of border contains the whole receiver sphere even when its
    // light-space centre moves by half a texel during snapping.
    const float texel = 2.0F * distance / static_cast<float>(resolution - 2U);
    const float extent = distance + texel;
    const float centerX = std::round(dotVec3(cameraPosition, right) / texel) * texel;
    const float centerY = std::round(dotVec3(cameraPosition, up) / texel) * texel;
    const float eyeDepth = dotVec3(cameraPosition, forward);
    const float centerZ = stableFiltering ? std::round(eyeDepth / texel) * texel : eyeDepth;
    const auto center = right * centerX + up * centerY + forward * centerZ;
    if (!finiteVec3(center)) {
        return std::nullopt;
    }
    const auto eye = center - forward * (2.0F * extent);
    Mat4 view = identity();
    const std::array<math::Vec3, 3> axes{right, up, forward};
    for (std::size_t row = 0; row < axes.size(); ++row) {
        view.at(row, 0) = axes[row].x;
        view.at(row, 1) = axes[row].y;
        view.at(row, 2) = axes[row].z;
        view.at(row, 3) = -dotVec3(axes[row], eye);
    }
    Mat4 projection = identity();
    projection.at(0, 0) = 1.0F / extent;
    projection.at(1, 1) = -1.0F / extent; // same Vulkan Y convention as world geometry
    projection.at(2, 2) = 1.0F / (4.0F * extent);
    auto clip = multiply(projection, view);
    if (stableFiltering) {
        // Build translation directly from integer grid cells. Projecting
        // the eye back through the basis lets depth movement perturb XY.
        const float step = 2.0F / static_cast<float>(resolution);
        clip.at(0, 3) = -std::round(centerX / texel) * step;
        clip.at(1, 3) = std::round(centerY / texel) * step;
        clip.at(2, 3) = 0.5F - std::round(centerZ / texel) * (0.25F * step);
    }
    return DirectionalShadowCamera{clip, towardSun, right, up, forward, center, extent, texel, distance, stableFiltering};
}

// Crop the far light in XY only. At grazing angles a building well outside
// the near receiver sphere can still cast a shadow on the player's feet.
[[nodiscard]] inline std::optional<DirectionalShadowCamera>
nearShadowCamera(const DirectionalShadowCamera& farLight, math::Vec3 cameraPosition, std::uint32_t resolution) {
    constexpr float scale = 4.0F;
    const float distance = farLight.receiverDistance / scale;
    if (!finiteVec3(cameraPosition) || !validDirectionalShadowSettings(resolution, distance, 0, 0) ||
        !(farLight.texelWorldSize > 0) ||
        std::round(2.0F * farLight.radius / farLight.texelWorldSize) != static_cast<float>(resolution)) {
        return std::nullopt;
    }

    auto light = farLight;
    light.radius /= scale;
    light.texelWorldSize /= scale;
    // End the radial blend three texels inside the projection. Half a texel
    // can go to snapping and the 4x4 gather reaches two more in each axis.
    light.receiverDistance = distance - 2.0F * light.texelWorldSize;

    // Snap the actual eye, not the already snapped far centre. Write the
    // translation in integer texel steps so motion along Z cannot perturb XY.
    const float x = std::round(dotVec3(cameraPosition, light.right) / light.texelWorldSize);
    const float y = std::round(dotVec3(cameraPosition, light.up) / light.texelWorldSize);
    light.center = light.right * (x * light.texelWorldSize) + light.up * (y * light.texelWorldSize) +
                   light.forward * dotVec3(farLight.stableFiltering ? farLight.center : cameraPosition, light.forward);
    if (!finiteVec3(light.center)) return std::nullopt;
    for (std::size_t column = 0; column < 3; ++column) {
        light.viewProjection.at(0, column) *= scale;
        light.viewProjection.at(1, column) *= scale;
    }
    const float clipStep = 2.0F / static_cast<float>(resolution);
    light.viewProjection.at(0, 3) = -x * clipStep;
    light.viewProjection.at(1, 3) = y * clipStep; // Vulkan Y is inverted
    return light;
}

// An affine projection of a local box has an exact interval on each shadow
// clip axis. Reject only disjoint intervals, retaining offscreen casters that
// can enter the directional light volume even if the eye cannot see them.
[[nodiscard]] inline bool shadowCasterBoxVisible(const Mat4& lightFromLocal, math::Vec3 center,
                                                 math::Vec3 halfExtents) {
    if (!finiteVec3(center) || !finiteVec3(halfExtents)) {
        return false;
    }
    for (std::size_t axis = 0; axis < 3; ++axis) {
        const float x = lightFromLocal.at(axis, 0);
        const float y = lightFromLocal.at(axis, 1);
        const float z = lightFromLocal.at(axis, 2);
        const float translation = lightFromLocal.at(axis, 3);
        const float projectedCenter = x * center.x + y * center.y + z * center.z + translation;
        const float projectedHalfExtent = std::abs(x * halfExtents.x) + std::abs(y * halfExtents.y) +
            std::abs(z * halfExtents.z);
        if (!std::isfinite(projectedCenter) || !std::isfinite(projectedHalfExtent)) {
            return false;
        }
        // The same matrix is used by the caster shader, which may compose dot
        // products differently. Grow the interval by a small rounding margin.
        const float roundingMargin = 8.0F * std::numeric_limits<float>::epsilon() *
            (1.0F + projectedHalfExtent + std::abs(translation) +
             std::abs(x * center.x) + std::abs(y * center.y) + std::abs(z * center.z));
        const float minimum = axis == 2 ? 0.0F : -1.0F;
        if (projectedCenter + projectedHalfExtent + roundingMargin < minimum ||
            projectedCenter - projectedHalfExtent - roundingMargin > 1.0F) {
            return false;
        }
    }
    return true;
}

[[nodiscard]] inline bool shadowCasterBoundsVisible(const Mat4& lightFromLocal, const MeshBounds& bounds) {
    return bounds.valid && shadowCasterBoxVisible(lightFromLocal, bounds.center(), bounds.halfExtents());
}

// std140 layout, shared with shadow_data.glsl. Camera rays reconstruct world
// position from clip.x/y/w without an inverse-depth divide or another model
// transform, preserving the existing 128-byte instance push block.
struct DirectionalShadowUniforms final {
    std::array<float, 16> lightViewProjection{};
    std::array<float, 4> cameraRight{}; // xyz ray basis, w world metres per shadow texel
    std::array<float, 4> cameraDown{}; // xyz ray basis, w wind clock in cycles
    std::array<float, 4> cameraForward{};
    std::array<float, 4> cameraPositionDistance{};
    std::array<float, 4> parameters{}; // depth bias, normal bias, texel size, mode (0 off, 1 classic, 2 stable)
    std::array<float, 4> towardSun{}; // xyz light direction, w penumbra texels per unit of light depth
    std::array<float, 4> cascade{}; // clip XY scale, offset X/Y, near blend end in metres (zero for one map)
};
static_assert(sizeof(DirectionalShadowUniforms) == 176);
static_assert(offsetof(DirectionalShadowUniforms, cameraRight) == 64);
static_assert(offsetof(DirectionalShadowUniforms, cameraDown) == 80);
static_assert(offsetof(DirectionalShadowUniforms, cameraForward) == 96);
static_assert(offsetof(DirectionalShadowUniforms, cameraPositionDistance) == 112);
static_assert(offsetof(DirectionalShadowUniforms, parameters) == 128);
static_assert(offsetof(DirectionalShadowUniforms, towardSun) == 144);
static_assert(offsetof(DirectionalShadowUniforms, cascade) == 160);

inline void setNearShadow(DirectionalShadowUniforms& uniforms, const DirectionalShadowCamera& farLight,
                          const DirectionalShadowCamera& nearLight) {
    const float scale = farLight.radius / nearLight.radius;
    uniforms.cascade = {
        scale,
        nearLight.viewProjection.at(0, 3) - scale * farLight.viewProjection.at(0, 3),
        nearLight.viewProjection.at(1, 3) - scale * farLight.viewProjection.at(1, 3),
        nearLight.receiverDistance,
    };
}

// Use the same integrated wind clock as solar clouds. A paused or scrubbed
// presentation remains deterministic. Both bank waves wrap in whole turns.
[[nodiscard]] inline float shadowWindCycle(const RenderSky& sky) {
    const float seconds = sky.solarAtmosphere ? sky.cloudSeconds : sky.panoramaSeconds;
    return std::isfinite(seconds) ? std::fmod(seconds, 2048.F) / 2048.F : 0.F;
}

[[nodiscard]] inline DirectionalShadowUniforms
directionalShadowUniforms(const DirectionalShadowCamera& light, const RenderCamera3D& camera, std::uint32_t width,
                          std::uint32_t height, float depthBias, float normalBias, bool enabled,
                          float sunAngularRadiusDegrees = 0.27F) {
    const auto rays = skyRayBasis(camera, width, height);
    const auto angularRadius = std::isfinite(sunAngularRadiusDegrees)
        ? std::clamp(sunAngularRadiusDegrees, 0.05F, 12.0F) : 0.27F;
    // Convert blocker/receiver separation in normalized light depth to penumbra
    // radius in shadow texels for the solar disk used by the sky pass.
    const float penumbraScale = 4.0F * light.radius * std::tan(renderDegreesToRadians(angularRadius))
        / light.texelWorldSize;
    return {
        light.viewProjection.value,
        {rays.right.x, rays.right.y, rays.right.z, light.texelWorldSize},
        {rays.down.x, rays.down.y, rays.down.z, 0},
        {rays.forward.x, rays.forward.y, rays.forward.z, 0},
        {camera.position.x, camera.position.y, camera.position.z, light.receiverDistance},
        {depthBias, normalBias, light.texelWorldSize / (2.0F * light.radius),
         enabled ? (light.stableFiltering ? 2.0F : 1.0F) : 0.0F},
        {light.towardSun.x, light.towardSun.y, light.towardSun.z, penumbraScale},
    };
}

} // namespace novacore::render::detail
