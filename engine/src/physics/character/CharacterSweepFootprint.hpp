#pragma once

#include "novacore/physics/CharacterController.hpp"

#include <algorithm>
#include <cmath>

namespace novacore::physics::detail::character {

inline constexpr float kFootprintEpsilon = 0.00001F;

struct SweptFootprintBounds final {
    float minX, maxX, minZ, maxZ;

    [[nodiscard]] static SweptFootprintBounds from(math::Vec3 start, math::Vec3 end, float radius) {
        // The narrow phase accepts fractions within epsilon of either endpoint.
        // Include that distance as well as skin/roundoff at the footprint edges.
        const float padX = radius + 0.005F + std::abs(end.x - start.x) * kFootprintEpsilon;
        const float padZ = radius + 0.005F + std::abs(end.z - start.z) * kFootprintEpsilon;
        return {std::min(start.x, end.x) - padX, std::max(start.x, end.x) + padX,
            std::min(start.z, end.z) - padZ, std::max(start.z, end.z) + padZ};
    }

    [[nodiscard]] bool overlaps(const StaticCollider& box) const {
        // For any yaw, each horizontal projection is bounded by the sum of
        // the two half-extents. Only nearby boxes need the exact rotated frame.
        const bool rotated = box.yawDegrees != 0.0F;
        const float rotatedExtent = box.halfExtents.x + box.halfExtents.z;
        const float x = rotated ? rotatedExtent : box.halfExtents.x;
        const float z = rotated ? rotatedExtent : box.halfExtents.z;
        return !(maxX < box.center.x - x || minX > box.center.x + x ||
            maxZ < box.center.z - z || minZ > box.center.z + z);
    }
};

struct FootprintHit final {
    bool hit = false;
    float fraction = 1.0F;
    math::Vec3 normal{};
};

[[nodiscard]] FootprintHit sweepCircleAgainstBox(math::Vec3 position, math::Vec3 displacement,
    const StaticCollider& collider, float radius);

} // namespace novacore::physics::detail::character
