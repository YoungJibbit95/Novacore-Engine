#include "novacore/physics/CharacterController.hpp"
#include "CharacterGeometry.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace novacore::physics {
namespace {
using namespace detail::character;

[[nodiscard]] float distanceOutsideAabb1D(float value, float minValue, float maxValue) {
    if (value < minValue) {
        return minValue - value;
    }
    if (value > maxValue) {
        return value - maxValue;
    }
    return 0.0F;
}

[[nodiscard]] WallProbeResult probeCollider(const StaticCollider& collider, WallProbe probe) {
    WallProbeResult result{};
    if (!collider.blocksMovement || !isBlockingSideSurface(collider.kind)) {
        return result;
    }
    if (!verticalRangesOverlap(probe.position.y, probe.height, collider)) {
        return result;
    }

    const BoxYawFrame frame(collider.yawDegrees);
    if (!frame.broadSweepMayOverlap(probe.position, probe.position, collider, probe.radius + probe.maxDistance)) return result;
    probe.position = frame.localPoint(probe.position, collider.center);
    const float dx = distanceOutsideAabb1D(probe.position.x, minX(collider), maxX(collider));
    const float dz = distanceOutsideAabb1D(probe.position.z, minZ(collider), maxZ(collider));
    const float distance = std::sqrt((dx * dx) + (dz * dz));
    const float allowed = std::max(0.0F, probe.radius + probe.maxDistance);
    if (distance > allowed) {
        return result;
    }

    const float clampedX = std::clamp(probe.position.x, minX(collider), maxX(collider));
    const float clampedZ = std::clamp(probe.position.z, minZ(collider), maxZ(collider));
    math::Vec3 normal = normalizeOrZero({probe.position.x - clampedX, 0.0F, probe.position.z - clampedZ});
    if (normal.lengthSquared() <= 0.000001F) {
        const std::array<std::pair<float, math::Vec3>, 4> faceDistances{{
            {std::abs(probe.position.x - minX(collider)), {-1.0F, 0.0F, 0.0F}},
            {std::abs(maxX(collider) - probe.position.x), {1.0F, 0.0F, 0.0F}},
            {std::abs(probe.position.z - minZ(collider)), {0.0F, 0.0F, -1.0F}},
            {std::abs(maxZ(collider) - probe.position.z), {0.0F, 0.0F, 1.0F}},
        }};
        const auto nearest = std::min_element(
            faceDistances.begin(),
            faceDistances.end(),
            [](const auto& lhs, const auto& rhs) {
                return lhs.first < rhs.first;
            });
        normal = nearest->second;
    }

    result.hit = true;
    result.point = frame.worldPoint({clampedX, probe.position.y, clampedZ}, collider.center);
    result.normal = frame.worldVector(normal);
    result.tangent = tangentForWallNormal(result.normal);
    result.distance = std::max(0.0F, distance - probe.radius);
    result.kind = collider.kind;
    result.colliderId = collider.id;
    return result;
}

[[nodiscard]] bool rayIntersectsExpandedAabb2D(
    math::Vec3 origin,
    math::Vec3 direction,
    const StaticCollider& collider,
    float expansion,
    float maxDistance,
    float& outDistance,
    math::Vec3& outNormal) {
    const BoxYawFrame frame(collider.yawDegrees);
    if (!frame.broadSweepMayOverlap(origin, origin + direction*maxDistance, collider, expansion)) return false;
    origin = frame.localPoint(origin, collider.center);
    direction = frame.localVector(direction);
    constexpr float kEpsilon = 0.00001F;
    float tMin = 0.0F;
    float tMax = std::max(0.0F, maxDistance);
    math::Vec3 normal{};

    const auto testAxis = [&](float originValue, float directionValue, float minValue, float maxValue, math::Vec3 minNormal, math::Vec3 maxNormal) {
        if (std::abs(directionValue) <= kEpsilon) {
            return originValue >= minValue && originValue <= maxValue;
        }

        float nearT = (minValue - originValue) / directionValue;
        float farT = (maxValue - originValue) / directionValue;
        math::Vec3 nearNormal = minNormal;
        if (nearT > farT) {
            std::swap(nearT, farT);
            nearNormal = maxNormal;
        }

        if (nearT > tMin) {
            tMin = nearT;
            normal = nearNormal;
        }
        tMax = std::min(tMax, farT);
        return tMin <= tMax;
    };

    if (!testAxis(
            origin.x,
            direction.x,
            minX(collider) - expansion,
            maxX(collider) + expansion,
            {-1.0F, 0.0F, 0.0F},
            {1.0F, 0.0F, 0.0F})) {
        return false;
    }
    if (!testAxis(
            origin.z,
            direction.z,
            minZ(collider) - expansion,
            maxZ(collider) + expansion,
            {0.0F, 0.0F, -1.0F},
            {0.0F, 0.0F, 1.0F})) {
        return false;
    }

    outDistance = std::clamp(tMin, 0.0F, maxDistance);
    if (normal.lengthSquared() <= 0.000001F) {
        normal = normalizeOrZero({-direction.x, 0.0F, -direction.z});
    }
    outNormal = frame.worldVector(normal);
    return tMax >= 0.0F && tMin <= maxDistance;
}

[[nodiscard]] float clampToInset(float value, float minValue, float maxValue, float inset) {
    const float low = minValue + inset;
    const float high = maxValue - inset;
    if (low > high) {
        return (minValue + maxValue) * 0.5F;
    }
    return std::clamp(value, low, high);
}

[[nodiscard]] bool mantleTargetHasClearance(
    const std::vector<StaticCollider>& colliders,
    const StaticCollider& mantleCollider,
    math::Vec3 target,
    float radius,
    float height) {
    for (const auto& collider : colliders) {
        if (&collider == &mantleCollider || !collider.blocksMovement || collider.kind == SurfaceKind::Trigger) {
            continue;
        }
        if (!verticalRangesOverlap(target.y + 0.04F, height - 0.08F, collider)) {
            continue;
        }
        if (collider.yawDegrees != 0.0F ? horizontalCircleOverlapsAabb(target, collider, radius * 0.85F) :
            horizontalPointInsideExpanded(target, collider, radius * 0.85F)) {
            return false;
        }
    }
    return true;
}

[[nodiscard]] MantleProbeResult probeMantleCollider(
    const StaticCollider& collider,
    const std::vector<StaticCollider>& colliders,
    MantleProbe probe,
    math::Vec3 forward) {
    MantleProbeResult result{};
    if (!collider.blocksMovement || !isMantleSurface(collider.kind)) {
        return result;
    }

    const float topY = maxY(collider);
    const float mantleHeight = topY - probe.position.y;
    if (mantleHeight < probe.minHeight || mantleHeight > probe.maxHeight) {
        return result;
    }

    float distance = 0.0F;
    math::Vec3 normal{};
    if (!rayIntersectsExpandedAabb2D(
            probe.position,
            forward,
            collider,
            probe.radius,
            probe.maxDistance + probe.radius,
            distance,
            normal)) {
        return result;
    }

    const BoxYawFrame frame(collider.yawDegrees);
    const auto hit = frame.localPoint(probe.position + (forward * distance), collider.center);
    const float inset = std::max(0.02F, probe.radius + probe.landingInset);
    const auto desiredTarget = frame.localPoint(probe.position + (forward * (distance + inset)), collider.center);
    const auto target = frame.worldPoint({
        clampToInset(desiredTarget.x, minX(collider), maxX(collider), probe.radius),
        topY,
        clampToInset(desiredTarget.z, minZ(collider), maxZ(collider), probe.radius),
    }, collider.center);

    if (!mantleTargetHasClearance(colliders, collider, target, probe.radius, probe.height)) {
        return result;
    }

    result.hit = true;
    result.obstaclePoint = frame.worldPoint({
        std::clamp(hit.x, minX(collider), maxX(collider)),
        topY,
        std::clamp(hit.z, minZ(collider), maxZ(collider)),
    }, collider.center);
    result.targetPosition = target;
    result.normal = normal;
    result.distance = std::max(0.0F, distance - probe.radius);
    result.height = mantleHeight;
    result.kind = collider.kind;
    result.colliderId = collider.id;
    return result;
}

} // namespace

WallProbeResult PhysicsWorld::probeWall(WallProbe probe) const {
    probe.radius = std::max(0.01F, probe.radius);
    probe.height = std::max(0.01F, probe.height);
    probe.maxDistance = std::max(0.0F, probe.maxDistance);

    WallProbeResult best{};
    best.distance = std::numeric_limits<float>::max();
    for (const auto& collider : staticColliders_) {
        auto candidate = probeCollider(collider, probe);
        if (!candidate.hit) {
            continue;
        }
        if (!best.hit || candidate.distance < best.distance - 0.00001F ||
            (std::abs(candidate.distance - best.distance) <= 0.00001F && candidate.colliderId < best.colliderId)) {
            best = std::move(candidate);
        }
    }

    if (!best.hit) {
        best.distance = 0.0F;
    }
    return best;
}

MantleProbeResult PhysicsWorld::probeMantle(MantleProbe probe) const {
    probe.radius = std::max(0.01F, probe.radius);
    probe.height = std::max(0.20F, probe.height);
    probe.maxDistance = std::max(0.0F, probe.maxDistance);
    probe.minHeight = std::max(0.0F, probe.minHeight);
    probe.maxHeight = std::max(probe.minHeight, probe.maxHeight);
    probe.landingInset = std::max(0.0F, probe.landingInset);

    math::Vec3 forward{probe.forward.x, 0.0F, probe.forward.z};
    forward = normalizeOrZero(forward);
    if (forward.lengthSquared() <= 0.000001F) {
        return {};
    }

    MantleProbeResult best{};
    best.distance = std::numeric_limits<float>::max();
    for (const auto& collider : staticColliders_) {
        auto candidate = probeMantleCollider(collider, staticColliders_, probe, forward);
        if (!candidate.hit) {
            continue;
        }
        if (!best.hit || candidate.distance < best.distance - 0.00001F ||
            (std::abs(candidate.distance - best.distance) <= 0.00001F && candidate.colliderId < best.colliderId)) {
            best = std::move(candidate);
        }
    }

    if (!best.hit) {
        best.distance = 0.0F;
    }
    return best;
}

} // namespace novacore::physics
