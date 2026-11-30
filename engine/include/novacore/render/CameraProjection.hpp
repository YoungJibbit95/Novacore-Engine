#pragma once

#include "novacore/math/Types.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace novacore::render {

struct RenderCamera3D final {
    bool enabled = false;
    math::Vec3 position{0.0F, 1.7F, -8.0F};
    float yawDegrees = 0.0F;
    float pitchDegrees = 0.0F;
    float verticalFovDegrees = 74.0F;
    float nearPlane = 0.03F;
    float farPlane = 1000.0F;
    float rollDegrees = 0.0F;
};

// Shared framebuffer camera contract for rendering and authoring tools.
// Vulkan framebuffer Y points downward; use this same basis for picking.
struct CameraFrame final {
    math::Vec3 right{};
    math::Vec3 up{};
    math::Vec3 forward{};
};

// glTF world coordinates are right handed. Forward is the engine's logical
// look direction; the physical camera's local +Z points backward, so its
// proper rotation has columns (right, up, -forward). Positive pitch looks up.
// This analytic basis remains defined at vertical pitch.
[[nodiscard]] inline CameraFrame cameraFrame(const RenderCamera3D& camera) {
    constexpr float radians = 3.14159265358979323846F / 180.0F;
    const float yaw = camera.yawDegrees * radians;
    const float pitch = camera.pitchDegrees * radians;
    const float roll = camera.rollDegrees * radians;
    const math::Vec3 right{-std::cos(yaw), 0.0F, std::sin(yaw)};
    const math::Vec3 up{-std::sin(yaw) * std::sin(pitch), std::cos(pitch), -std::cos(yaw) * std::sin(pitch)};
    return {
        right * std::cos(roll) + up * std::sin(roll),
        up * std::cos(roll) - right * std::sin(roll),
        {std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch)},
    };
}

struct CameraProjection final {
    float horizontalRayScale = 1.0F;
    float verticalRayScale = 1.0F;
    float nearPlane = 0.03F;
    float farPlane = 1000.0F;
};

[[nodiscard]] inline CameraProjection cameraProjection(const RenderCamera3D& camera, std::uint32_t width,
                                                       std::uint32_t height) {
    constexpr float radians = 3.14159265358979323846F / 180.0F;
    const float aspect = static_cast<float>(std::max(width, 1U)) / static_cast<float>(std::max(height, 1U));
    const float vertical = std::tan(std::clamp(camera.verticalFovDegrees, 1.0F, 179.0F) * radians * 0.5F);
    const float nearPlane = std::max(0.001F, camera.nearPlane);
    return {vertical * aspect, vertical, nearPlane, std::max(nearPlane + 0.001F, camera.farPlane)};
}

// These vectors are also uploaded to sky.frag. Vulkan framebuffer NDC Y grows
// downward, so screen-up rays negate Y, matching the world projection Y flip.
struct SkyRayBasis final {
    math::Vec3 forward{};
    math::Vec3 right{};
    math::Vec3 down{};
};

[[nodiscard]] inline SkyRayBasis skyRayBasis(const RenderCamera3D& camera, std::uint32_t width, std::uint32_t height) {
    const auto basis = cameraFrame(camera);
    const auto projection = cameraProjection(camera, width, height);
    return {basis.forward, basis.right * projection.horizontalRayScale, basis.up * -projection.verticalRayScale};
}

} // namespace novacore::render
