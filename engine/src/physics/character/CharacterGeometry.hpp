#pragma once

#include "novacore/physics/CharacterController.hpp"
#include "BoxYawFrame.hpp"
#include <algorithm>
#include <cmath>

namespace novacore::physics::detail::character {

// Canonical axis-aligned and ramp query math, shared by resolve and sweep.
// Box bounds below use the collider-local frame; Y is unchanged by yaw.
[[nodiscard]] inline float clamp01(float value) {
    return std::clamp(value, 0.0F, 1.0F);
}

[[nodiscard]] inline float minX(const StaticCollider& collider) {
    return collider.center.x - collider.halfExtents.x;
}

[[nodiscard]] inline float maxX(const StaticCollider& collider) {
    return collider.center.x + collider.halfExtents.x;
}

[[nodiscard]] inline float minY(const StaticCollider& collider) {
    return collider.center.y - collider.halfExtents.y;
}

[[nodiscard]] inline float maxY(const StaticCollider& collider) {
    return collider.center.y + collider.halfExtents.y;
}

[[nodiscard]] inline float minZ(const StaticCollider& collider) {
    return collider.center.z - collider.halfExtents.z;
}

[[nodiscard]] inline float maxZ(const StaticCollider& collider) {
    return collider.center.z + collider.halfExtents.z;
}

[[nodiscard]] inline math::Vec3 normalizeOrZero(math::Vec3 value) {
    const float lengthSquared = value.lengthSquared();
    if (lengthSquared <= 0.000001F) {
        return {};
    }

    const float inverseLength = 1.0F / std::sqrt(lengthSquared);
    return value * inverseLength;
}

[[nodiscard]] inline math::Vec3 normalizeOrUp(math::Vec3 value) {
    const auto normalized = normalizeOrZero(value);
    return normalized.lengthSquared() <= 0.000001F ? math::Vec3{0.0F, 1.0F, 0.0F} : normalized;
}

[[nodiscard]] inline math::Vec3 tangentForWallNormal(math::Vec3 normal) {
    const math::Vec3 tangent{-normal.z, 0.0F, normal.x};
    return normalizeOrZero(tangent);
}

[[nodiscard]] inline float horizontalLength(math::Vec3 value) {
    return std::sqrt((value.x * value.x) + (value.z * value.z));
}

[[nodiscard]] inline float dotHorizontal(math::Vec3 lhs, math::Vec3 rhs) {
    return (lhs.x * rhs.x) + (lhs.z * rhs.z);
}

[[nodiscard]] inline float dot(math::Vec3 lhs, math::Vec3 rhs) {
    return (lhs.x * rhs.x) + (lhs.y * rhs.y) + (lhs.z * rhs.z);
}

[[nodiscard]] inline math::Vec3 cross(math::Vec3 lhs, math::Vec3 rhs) {
    return {
        (lhs.y * rhs.z) - (lhs.z * rhs.y),
        (lhs.z * rhs.x) - (lhs.x * rhs.z),
        (lhs.x * rhs.y) - (lhs.y * rhs.x),
    };
}

[[nodiscard]] inline bool equivalentPlane(math::Vec3 lhs, math::Vec3 rhs) {
    return dot(lhs, rhs) >= 0.9995F;
}

[[nodiscard]] inline bool verticalRangesOverlap(float playerFeetY, float playerHeight, const StaticCollider& collider) {
    constexpr float kVerticalEpsilon = 0.0001F;
    const float playerMinY = playerFeetY;
    const float playerMaxY = playerFeetY + playerHeight;
    return playerMaxY > minY(collider) + kVerticalEpsilon && playerMinY < maxY(collider) - kVerticalEpsilon;
}

[[nodiscard]] inline bool horizontalPointInsideExpanded(math::Vec3 position, const StaticCollider& collider, float expansion) {
    const BoxYawFrame frame(collider.yawDegrees);
    position = frame.localPoint(position, collider.center);
    return position.x >= minX(collider) - expansion &&
        position.x <= maxX(collider) + expansion &&
        position.z >= minZ(collider) - expansion &&
        position.z <= maxZ(collider) + expansion;
}

[[nodiscard]] inline bool horizontalCircleOverlapsAabb(
    math::Vec3 position,
    const StaticCollider& collider,
    float radius) {
    const BoxYawFrame frame(collider.yawDegrees);
    if (!frame.broadSweepMayOverlap(position, position, collider, std::max(0.0F, radius))) return false;
    position = frame.localPoint(position, collider.center);
    const float closestX = std::clamp(position.x, minX(collider), maxX(collider));
    const float closestZ = std::clamp(position.z, minZ(collider), maxZ(collider));
    const float dx = position.x - closestX;
    const float dz = position.z - closestZ;
    const float safeRadius = std::max(0.0F, radius);
    return (dx * dx) + (dz * dz) <= (safeRadius * safeRadius) + 0.000001F;
}

[[nodiscard]] inline float rampT(const StaticCollider& collider, math::Vec3 position) {
    switch (collider.rampDirection) {
    case RampDirection::PositiveZ:
        return clamp01((position.z - minZ(collider)) / std::max(0.001F, collider.halfExtents.z * 2.0F));
    case RampDirection::NegativeZ:
        return 1.0F - clamp01((position.z - minZ(collider)) / std::max(0.001F, collider.halfExtents.z * 2.0F));
    case RampDirection::PositiveX:
        return clamp01((position.x - minX(collider)) / std::max(0.001F, collider.halfExtents.x * 2.0F));
    case RampDirection::NegativeX:
        return 1.0F - clamp01((position.x - minX(collider)) / std::max(0.001F, collider.halfExtents.x * 2.0F));
    case RampDirection::None:
        break;
    }
    return 0.0F;
}

[[nodiscard]] inline float surfaceHeightAt(const StaticCollider& collider, math::Vec3 position) {
    if (collider.kind != SurfaceKind::Ramp && collider.kind != SurfaceKind::Slide) {
        return maxY(collider);
    }
    if (collider.rampDirection == RampDirection::None) {
        return maxY(collider);
    }

    const float low = minY(collider);
    const float high = maxY(collider);
    return low + ((high - low) * rampT(collider, position));
}

[[nodiscard]] inline math::Vec3 rampNormal(const StaticCollider& collider) {
    if (collider.rampDirection == RampDirection::None) {
        return {0.0F, 1.0F, 0.0F};
    }

    const float rise = collider.halfExtents.y * 2.0F;
    switch (collider.rampDirection) {
    case RampDirection::PositiveZ: {
        const float run = std::max(0.001F, collider.halfExtents.z * 2.0F);
        return normalizeOrUp({0.0F, 1.0F, -(rise / run)});
    }
    case RampDirection::NegativeZ: {
        const float run = std::max(0.001F, collider.halfExtents.z * 2.0F);
        return normalizeOrUp({0.0F, 1.0F, rise / run});
    }
    case RampDirection::PositiveX: {
        const float run = std::max(0.001F, collider.halfExtents.x * 2.0F);
        return normalizeOrUp({-(rise / run), 1.0F, 0.0F});
    }
    case RampDirection::NegativeX: {
        const float run = std::max(0.001F, collider.halfExtents.x * 2.0F);
        return normalizeOrUp({rise / run, 1.0F, 0.0F});
    }
    case RampDirection::None:
        break;
    }
    return {0.0F, 1.0F, 0.0F};
}

[[nodiscard]] inline bool isGroundSurface(SurfaceKind kind) {
    return kind == SurfaceKind::Floor ||
        kind == SurfaceKind::Ramp ||
        kind == SurfaceKind::Cover ||
        kind == SurfaceKind::Slide ||
        kind == SurfaceKind::Ledge;
}

[[nodiscard]] inline bool isBlockingSideSurface(SurfaceKind kind) {
    return kind == SurfaceKind::Wall ||
        kind == SurfaceKind::Cover ||
        kind == SurfaceKind::WallRun ||
        kind == SurfaceKind::Ledge;
}

[[nodiscard]] inline bool isStandableTopSurface(SurfaceKind kind) {
    return kind == SurfaceKind::Cover || kind == SurfaceKind::Ledge;
}

[[nodiscard]] inline bool isMantleSurface(SurfaceKind kind) {
    return kind == SurfaceKind::Cover || kind == SurfaceKind::Ledge;
}

} // namespace novacore::physics::detail::character
