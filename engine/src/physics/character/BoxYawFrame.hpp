#pragma once
#include "novacore/physics/CharacterController.hpp"
#include <cmath>

namespace novacore::physics::detail::character {

// An upright box is exactly axis-aligned in this local frame. Preserve the
// legacy world-coordinate arithmetic for zero yaw; no string/shape copies.
struct BoxYawFrame {
    float cosine = 1.0F;
    float sine = 0.0F;
    bool rotated = false;

    explicit BoxYawFrame(float yaw) {
        if (yaw == 0.0F) return;
        constexpr float radians = 3.14159265358979323846F / 180.0F;
        cosine = std::cos(yaw * radians);
        sine = std::sin(yaw * radians);
        rotated = true;
    }
    [[nodiscard]] math::Vec3 localVector(math::Vec3 v) const {
        if (!rotated) return v;
        return {cosine*v.x - sine*v.z, v.y, sine*v.x + cosine*v.z};
    }
    [[nodiscard]] math::Vec3 worldVector(math::Vec3 v) const {
        if (!rotated) return v;
        return {cosine*v.x + sine*v.z, v.y, -sine*v.x + cosine*v.z};
    }
    [[nodiscard]] math::Vec3 localPoint(math::Vec3 p, math::Vec3 center) const {
        if (!rotated) return p;
        return center + localVector(p-center);
    }
    [[nodiscard]] math::Vec3 worldPoint(math::Vec3 p, math::Vec3 center) const {
        if (!rotated) return p;
        return center + worldVector(p-center);
    }
    [[nodiscard]] math::Vec3 broadHalfExtents(math::Vec3 h) const {
        if (!rotated) return h;
        return {std::abs(cosine)*h.x + std::abs(sine)*h.z, h.y,
                std::abs(sine)*h.x + std::abs(cosine)*h.z};
    }
    [[nodiscard]] bool broadSweepMayOverlap(math::Vec3 start, math::Vec3 end,
        const StaticCollider& box, float radius) const {
        if (!rotated) return true;
        const auto h = broadHalfExtents(box.halfExtents);
        // Inflate only broad phase for roundoff; narrow phase is the actual box.
        const float pad = radius + 0.005F;
        return !(start.x < box.center.x-h.x-pad && end.x < box.center.x-h.x-pad) &&
               !(start.x > box.center.x+h.x+pad && end.x > box.center.x+h.x+pad) &&
               !(start.z < box.center.z-h.z-pad && end.z < box.center.z-h.z-pad) &&
               !(start.z > box.center.z+h.z+pad && end.z > box.center.z+h.z+pad);
    }
};
[[nodiscard]] inline math::Quat boxYawRotation(float yaw) {
    if (yaw == 0.0F) return {};
    constexpr float radiansHalf = 3.14159265358979323846F / 360.0F;
    return {0, std::sin(yaw*radiansHalf), 0, std::cos(yaw*radiansHalf)};
}

} // namespace novacore::physics::detail::character
