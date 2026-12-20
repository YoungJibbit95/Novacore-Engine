#pragma once

#include "../geometry/MeshBounds.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace novacore::render::detail {

struct CameraBounds final {
    math::Vec3 center{}, extent{};
    bool valid = false;
};

// The procedural box shader draws at least a millimetre of half extent on
// each axis. Use this same extent for the frustum test and the draw.
[[nodiscard]] inline CameraBounds worldBoxCameraBounds(math::Vec3 center, math::Vec3 halfExtents) {
    return {center, {std::max(0.001F, halfExtents.x), std::max(0.001F, halfExtents.y),
                     std::max(0.001F, halfExtents.z)}, true};
}

[[nodiscard]] inline CameraBounds cameraBounds(const MeshBounds& local) {
    return {local.center(), local.halfExtents(), local.valid};
}

// The absolute linear transform encloses all eight corners, including mirrors
// and nonuniform scales. Only the instance bound needs to enter world space.
[[nodiscard]] inline CameraBounds worldCameraBounds(const CameraBounds& local, const Mat4& model) {
    const auto& e = local.extent;
    const auto extent = [&](int row) {
        return std::abs(model.at(row,0))*e.x + std::abs(model.at(row,1))*e.y + std::abs(model.at(row,2))*e.z;
    };
    return {transformAffinePoint(model, local.center), {extent(0), extent(1), extent(2)}, local.valid};
}

enum class FrustumRelation { Outside, Intersecting, Inside };

struct CameraFrustum final {
    struct Plane {
        math::Vec3 normal{}, absolute{};
        float offset{};
    };
    std::array<Plane, 6> planes{};
    std::array<float, 4> coefficientScale{};
    bool valid = true;

    [[nodiscard]] FrustumRelation classify(const CameraBounds& box) const {
        if (!valid || !box.valid || !finiteVec3(box.center) || !finiteVec3(box.extent)) {
            return FrustumRelation::Intersecting;
        }
        // Allow the roundoff of the original clip coordinates even on the far
        // plane, where subtracting the Z/W rows cancels most coefficients.
        const auto magnitude = (std::abs(box.center.x) + box.extent.x) * coefficientScale[0] +
            (std::abs(box.center.y) + box.extent.y) * coefficientScale[1] +
            (std::abs(box.center.z) + box.extent.z) * coefficientScale[2] + coefficientScale[3];
        const float tolerance = 16 * std::numeric_limits<float>::epsilon() * (1 + magnitude);
        auto result = FrustumRelation::Inside;
        for (const auto& plane : planes) {
            const float distance = dotVec3(plane.normal, box.center) + plane.offset;
            const float support = dotVec3(plane.absolute, box.extent);
            if (distance + support < -tolerance) return FrustumRelation::Outside;
            if (distance - support <= tolerance) result = FrustumRelation::Intersecting;
        }
        return result;
    }
};

[[nodiscard]] inline CameraFrustum cameraFrustum(const Mat4& clip) {
    CameraFrustum result;
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            const float coefficient = clip.at(row, col);
            if (!std::isfinite(coefficient)) { result.valid = false; return result; }
            result.coefficientScale[col] = std::max(result.coefficientScale[col], std::abs(coefficient));
        }
    }
    // Vulkan clip volume: -W <= X,Y <= W and 0 <= Z <= W.
    for (int i = 0; i < 6; ++i) {
        const auto value = [&](int col) {
            if (i == 4) return clip.at(2, col);
            const float axis = clip.at(i / 2, col);
            return i % 2 ? clip.at(3, col) - axis : clip.at(3, col) + axis;
        };
        const math::Vec3 n{value(0), value(1), value(2)};
        result.planes[i] = {n, {std::abs(n.x), std::abs(n.y), std::abs(n.z)}, value(3)};
    }
    return result;
}

} // namespace novacore::render::detail
