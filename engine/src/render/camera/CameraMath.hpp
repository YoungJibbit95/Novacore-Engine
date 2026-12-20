#pragma once

#include "RenderMath.hpp"

#include "novacore/render/Renderer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace novacore::render::detail {

// Preserve existing internal names without duplicating camera algorithms.
using ::novacore::render::CameraFrame;
using ::novacore::render::CameraProjection;
using ::novacore::render::SkyRayBasis;
using ::novacore::render::cameraFrame;
using ::novacore::render::cameraProjection;
using ::novacore::render::skyRayBasis;

[[nodiscard]] inline RenderCamera3D viewModelCamera(RenderCamera3D camera) {
    camera.verticalFovDegrees = std::clamp(camera.verticalFovDegrees - 6.0F, 52.0F, 82.0F);
    camera.nearPlane = 0.004F;
    camera.farPlane = 8.0F;
    return camera;
}

[[nodiscard]] inline Mat4 cameraViewProjection(const RenderCamera3D& camera, std::uint32_t width,
                                               std::uint32_t height) {
    const auto basis = cameraFrame(camera);
    const auto projection = cameraProjection(camera, width, height);
    Mat4 view = identity();
    const std::array<math::Vec3, 3> axes{basis.right, basis.up, basis.forward * -1.0F};
    for (std::size_t row = 0; row < axes.size(); ++row) {
        view.at(row, 0) = axes[row].x;
        view.at(row, 1) = axes[row].y;
        view.at(row, 2) = axes[row].z;
        view.at(row, 3) =
            -(axes[row].x * camera.position.x + axes[row].y * camera.position.y + axes[row].z * camera.position.z);
    }
    Mat4 perspective{};
    perspective.at(0, 0) = 1.0F / projection.horizontalRayScale;
    perspective.at(1, 1) = -1.0F / projection.verticalRayScale;
    perspective.at(2, 2) = -projection.farPlane / (projection.farPlane - projection.nearPlane);
    perspective.at(2, 3) = -(projection.nearPlane * projection.farPlane) / (projection.farPlane - projection.nearPlane);
    perspective.at(3, 2) = -1.0F;
    return multiply(perspective, view);
}

} // namespace novacore::render::detail
