#include "CharacterSweepFootprint.hpp"
#include "CharacterGeometry.hpp"

#include <array>
#include <cmath>

namespace novacore::physics::detail::character {

FootprintHit sweepCircleAgainstBox(
    math::Vec3 position,
    math::Vec3 displacement,
    const StaticCollider& collider,
    float radius) {
    FootprintHit best{};
    const BoxYawFrame frame(collider.yawDegrees);
    if (!frame.broadSweepMayOverlap(position, position + displacement, collider, radius)) return best;
    position = frame.localPoint(position, collider.center);
    displacement = frame.localVector(displacement);

    const auto consider = [&](float fraction, math::Vec3 normal) {
        if (fraction < -kFootprintEpsilon || fraction > 1.0F + kFootprintEpsilon ||
            dotHorizontal(displacement, normal) >= -kFootprintEpsilon) {
            return;
        }
        const float t = std::clamp(fraction, 0.0F, 1.0F);
        if (!best.hit || t < best.fraction - kFootprintEpsilon) {
            best = {true, t, frame.worldVector(normal)};
        }
    };

    if (displacement.x > kFootprintEpsilon) {
        const float t = ((minX(collider) - radius) - position.x) / displacement.x;
        const float z = position.z + (displacement.z * t);
        if (z >= minZ(collider) - kFootprintEpsilon && z <= maxZ(collider) + kFootprintEpsilon) {
            consider(t, {-1.0F, 0.0F, 0.0F});
        }
    } else if (displacement.x < -kFootprintEpsilon) {
        const float t = ((maxX(collider) + radius) - position.x) / displacement.x;
        const float z = position.z + (displacement.z * t);
        if (z >= minZ(collider) - kFootprintEpsilon && z <= maxZ(collider) + kFootprintEpsilon) {
            consider(t, {1.0F, 0.0F, 0.0F});
        }
    }

    if (displacement.z > kFootprintEpsilon) {
        const float t = ((minZ(collider) - radius) - position.z) / displacement.z;
        const float x = position.x + (displacement.x * t);
        if (x >= minX(collider) - kFootprintEpsilon && x <= maxX(collider) + kFootprintEpsilon) {
            consider(t, {0.0F, 0.0F, -1.0F});
        }
    } else if (displacement.z < -kFootprintEpsilon) {
        const float t = ((maxZ(collider) + radius) - position.z) / displacement.z;
        const float x = position.x + (displacement.x * t);
        if (x >= minX(collider) - kFootprintEpsilon && x <= maxX(collider) + kFootprintEpsilon) {
            consider(t, {0.0F, 0.0F, 1.0F});
        }
    }

    const float a = (displacement.x * displacement.x) + (displacement.z * displacement.z);
    if (a <= kFootprintEpsilon) {
        return best;
    }
    const std::array<math::Vec3, 4> corners{{
        {minX(collider), 0.0F, minZ(collider)},
        {minX(collider), 0.0F, maxZ(collider)},
        {maxX(collider), 0.0F, minZ(collider)},
        {maxX(collider), 0.0F, maxZ(collider)},
    }};
    for (const auto corner : corners) {
        const float rx = position.x - corner.x;
        const float rz = position.z - corner.z;
        const float b = 2.0F * ((rx * displacement.x) + (rz * displacement.z));
        const float c = (rx * rx) + (rz * rz) - (radius * radius);
        const float discriminant = (b * b) - (4.0F * a * c);
        if (discriminant < 0.0F) {
            continue;
        }
        const float t = (-b - std::sqrt(discriminant)) / (2.0F * a);
        if (t < -kFootprintEpsilon || t > 1.0F + kFootprintEpsilon) {
            continue;
        }
        const auto impact = position + (displacement * t);
        const bool xOutside = corner.x == minX(collider)
            ? impact.x <= minX(collider) + kFootprintEpsilon
            : impact.x >= maxX(collider) - kFootprintEpsilon;
        const bool zOutside = corner.z == minZ(collider)
            ? impact.z <= minZ(collider) + kFootprintEpsilon
            : impact.z >= maxZ(collider) - kFootprintEpsilon;
        if (!xOutside || !zOutside) {
            continue;
        }
        const auto normal = normalizeOrZero({impact.x - corner.x, 0.0F, impact.z - corner.z});
        consider(t, normal);
    }
    return best;
}

} // namespace novacore::physics::detail::character
