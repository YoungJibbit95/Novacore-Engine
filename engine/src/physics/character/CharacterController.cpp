#include "novacore/physics/CharacterController.hpp"
#include "CharacterGeometry.hpp"
#include "CharacterContacts.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>

namespace novacore::physics {

namespace {

using namespace detail::character;

[[nodiscard]] bool canSnapToSurface(
    const CharacterResolveResult& result,
    const StaticCollider& collider,
    const CharacterQuery& query,
    float groundHeight,
    math::Vec3 normal) {
    if (!horizontalCircleOverlapsAabb(result.position, collider, query.radius + query.skinWidth)) {
        return false;
    }

    const float verticalDelta = groundHeight - result.position.y;
    const bool rampLike = collider.kind == SurfaceKind::Ramp || collider.kind == SurfaceKind::Slide;
    float maxStepUp = query.enableStepUp
        ? std::max(query.maxStepHeight, collider.stepOverrideHeight)
        : 0.001F;
    // groundHeight already samples the incline at the capsule. Its total
    // rise must not extend the requested reach below the feet.
    const float maxSnapDown = query.enableGroundSnap
        ? query.snapDownDistance
        : 0.001F;
    if (rampLike && query.enableStepUp) {
        const float rampRise = std::max(0.0F, maxY(collider) - minY(collider));
        maxStepUp = std::max(maxStepUp, rampRise + 0.04F);
    }
    if (verticalDelta > maxStepUp) {
        return false;
    }
    if (verticalDelta < -maxSnapDown) {
        return false;
    }
    return normalizeOrUp(normal).y >= query.walkableSlopeCosine;
}

void recordCorrection(CharacterResolveResult& result, math::Vec3 before, const StaticCollider& collider) {
    const auto delta = result.position - before;
    if (delta.lengthSquared() <= 0.000001F) {
        return;
    }

    result.correction = result.correction + delta;
    result.blocked = true;
    ++result.hitCount;
    if (result.lastColliderId.empty()) {
        result.lastColliderId = collider.id;
    }
}

void recordGround(
    CharacterResolveResult& result,
    const StaticCollider& collider,
    float groundHeight,
    math::Vec3 normal,
    bool stepped) {
    const auto before = result.position;
    result.position.y = groundHeight;
    result.groundHeight = groundHeight;
    result.groundNormal = normalizeOrUp(normal);
    result.grounded = true;
    result.stepped = result.stepped || stepped;
    result.onRamp = result.onRamp || collider.kind == SurfaceKind::Ramp || collider.kind == SurfaceKind::Slide;
    result.nearSlideSurface = result.nearSlideSurface || collider.kind == SurfaceKind::Slide;
    result.groundColliderId = collider.id;
    result.groundKind = collider.kind;
    result.groundVelocity = collider.velocity;
    const float verticalCorrection = groundHeight - before.y;
    if (verticalCorrection < 0.0F) {
        result.groundSnapDistance = std::max(result.groundSnapDistance, -verticalCorrection);
    }
    if (stepped && verticalCorrection > 0.0F) {
        result.stepHeight = std::max(result.stepHeight, verticalCorrection);
    }
    appendContact(
        result,
        CharacterContact{
            collider.id,
            collider.kind,
            stepped ? CharacterContactRole::Step : CharacterContactRole::Ground,
            {result.position.x, groundHeight, result.position.z},
            result.groundNormal,
            std::abs(groundHeight - before.y),
            1.0F,
            0.0F,
            false,
            true,
            collider.velocity,
        });

    const auto delta = result.position - before;
    if (delta.lengthSquared() > 0.000001F) {
        result.correction = result.correction + delta;
        ++result.hitCount;
        if (result.lastColliderId.empty()) {
            result.lastColliderId = collider.id;
        }
    }
}

[[nodiscard]] StaticCollider floorColliderForBounds(math::Vec3 boundsHalfExtents) {
    return StaticCollider{
        "floor_main",
        SurfaceKind::Floor,
        {0.0F, -0.05F, 0.0F},
        {boundsHalfExtents.x, 0.05F, boundsHalfExtents.z},
        true,
        RampDirection::None,
        0.0F,
    };
}

void resolveGroundSurfaces(
    CharacterResolveResult& result,
    math::Vec3 boundsHalfExtents,
    const std::vector<StaticCollider>& colliders,
    const CharacterQuery& query,
    bool implicitBoundaryCollision) {
    const auto floor = floorColliderForBounds(boundsHalfExtents);
    float bestHeight = 0.0F;
    math::Vec3 bestNormal{0.0F, 1.0F, 0.0F};
    const StaticCollider* bestCollider = nullptr;
    bool bestStepped = false;

    if (implicitBoundaryCollision && canSnapToSurface(result, floor, query, 0.0F, {0.0F, 1.0F, 0.0F})) {
        bestCollider = &floor;
    }

    for (const auto& collider : colliders) {
        if (!collider.blocksMovement || !isGroundSurface(collider.kind)) {
            continue;
        }

        const auto normal = (collider.kind == SurfaceKind::Ramp || collider.kind == SurfaceKind::Slide)
            ? rampNormal(collider)
            : math::Vec3{0.0F, 1.0F, 0.0F};
        const float height = surfaceHeightAt(collider, result.position);
        if (!canSnapToSurface(result, collider, query, height, normal)) {
            continue;
        }

        const bool higher = height > bestHeight + 0.00001F;
        const bool sameHeight = std::abs(height - bestHeight) <= 0.00001F;
        const bool stableTie = sameHeight && bestCollider != nullptr && collider.id < bestCollider->id;
        if (bestCollider == nullptr || bestCollider == &floor || higher || stableTie) {
            bestHeight = height;
            bestNormal = normal;
            bestCollider = &collider;
            // The second support pass starts at the corrected height. Compare
            // against the original feet so only an actual rise emits a step.
            bestStepped = query.enableStepUp && collider.kind == SurfaceKind::Cover &&
                height - query.position.y > 0.001F;
        }
    }

    if (bestCollider != nullptr) {
        recordGround(result, *bestCollider, bestHeight, bestNormal, bestStepped);
    }
}

void resolveBounds(CharacterResolveResult& result, math::Vec3 boundsHalfExtents, float radius) {
    const auto before = result.position;
    result.position.x = std::clamp(result.position.x, -boundsHalfExtents.x + radius, boundsHalfExtents.x - radius);
    result.position.z = std::clamp(result.position.z, -boundsHalfExtents.z + radius, boundsHalfExtents.z - radius);
    const auto delta = result.position - before;
    if (delta.lengthSquared() > 0.000001F) {
        StaticCollider bounds{};
        bounds.id = "world_bounds";
        bounds.kind = SurfaceKind::Wall;
        math::Vec3 normal{};
        if (std::abs(delta.x) >= std::abs(delta.z)) {
            normal = {delta.x < 0.0F ? -1.0F : 1.0F, 0.0F, 0.0F};
        } else {
            normal = {0.0F, 0.0F, delta.z < 0.0F ? -1.0F : 1.0F};
        }
        result.correction = result.correction + delta;
        result.blocked = true;
        ++result.hitCount;
        result.lastColliderId = bounds.id;
        appendContact(
            result,
            CharacterContact{
                bounds.id,
                bounds.kind,
                CharacterContactRole::Bounds,
                result.position,
                normal,
                0.0F,
                1.0F,
                horizontalLength(delta),
                true,
                false,
            });
    }
}

void recordWallContact(
    CharacterResolveResult& result,
    const StaticCollider& collider,
    math::Vec3 normal,
    float distance) {
    const auto normalized = normalizeOrZero(normal);
    appendContact(
        result,
        CharacterContact{
            collider.id,
            collider.kind,
            CharacterContactRole::Wall,
            result.position,
            normalized,
            distance,
            1.0F,
            0.0F,
            true,
            false,
            collider.velocity,
        });
    if (!result.wallColliderId.empty() && distance >= result.wallDistance) {
        return;
    }

    result.wallNormal = normalized;
    result.wallTangent = tangentForWallNormal(result.wallNormal);
    result.wallDistance = distance;
    result.wallColliderId = collider.id;
    result.wallKind = collider.kind;
    result.wallVelocity = collider.velocity;
    result.nearWallRunSurface = collider.kind == SurfaceKind::WallRun;
}

struct DepenetrationCandidate final {
    bool hit = false;
    const StaticCollider* collider = nullptr;
    math::Vec3 correction{};
    math::Vec3 normal{};
    float depth = 0.0F;
};

[[nodiscard]] DepenetrationCandidate depenetrationAgainstCollider(
    math::Vec3 position,
    const StaticCollider& collider,
    const CharacterQuery& query) {
    DepenetrationCandidate candidate{};
    if (!collider.blocksMovement || !isBlockingSideSurface(collider.kind) ||
        !verticalRangesOverlap(position.y, query.height, collider)) {
        return candidate;
    }

    const float effectiveRadius = query.radius + query.skinWidth;
    const BoxYawFrame frame(collider.yawDegrees);
    if (!frame.broadSweepMayOverlap(position, position, collider, effectiveRadius)) return candidate;
    position = frame.localPoint(position, collider.center);
    const float closestX = std::clamp(position.x, minX(collider), maxX(collider));
    const float closestZ = std::clamp(position.z, minZ(collider), maxZ(collider));
    const float dx = position.x - closestX;
    const float dz = position.z - closestZ;
    const float distanceSquared = (dx * dx) + (dz * dz);
    if (distanceSquared > (effectiveRadius * effectiveRadius) - 0.000001F) {
        return candidate;
    }

    math::Vec3 normal{};
    float depth = 0.0F;
    if (distanceSquared > 0.000001F) {
        const float distance = std::sqrt(distanceSquared);
        normal = {dx / distance, 0.0F, dz / distance};
        depth = effectiveRadius - distance;
    } else {
        const std::array<std::pair<float, math::Vec3>, 4> faces{{
            {position.x - minX(collider), {-1.0F, 0.0F, 0.0F}},
            {maxX(collider) - position.x, {1.0F, 0.0F, 0.0F}},
            {position.z - minZ(collider), {0.0F, 0.0F, -1.0F}},
            {maxZ(collider) - position.z, {0.0F, 0.0F, 1.0F}},
        }};
        const auto nearest = std::min_element(
            faces.begin(),
            faces.end(),
            [](const auto& lhs, const auto& rhs) {
                return lhs.first < rhs.first;
            });
        normal = nearest->second;
        depth = effectiveRadius + nearest->first;
    }

    if (depth <= 0.000001F) {
        return candidate;
    }
    candidate.hit = true;
    candidate.collider = &collider;
    candidate.normal = frame.worldVector(normal);
    candidate.depth = depth;
    candidate.correction = candidate.normal * depth;
    return candidate;
}

[[nodiscard]] bool preferDepenetration(
    const DepenetrationCandidate& candidate,
    const DepenetrationCandidate& current) {
    if (!candidate.hit) {
        return false;
    }
    if (!current.hit || candidate.depth > current.depth + 0.00001F) {
        return true;
    }
    if (std::abs(candidate.depth - current.depth) <= 0.00001F) {
        return candidate.collider->id < current.collider->id;
    }
    return false;
}

void resolveSidePenetrations(
    CharacterResolveResult& result,
    const std::vector<StaticCollider>& colliders,
    const CharacterQuery& query) {
    for (int iteration = 0; iteration < query.maxDepenetrationIterations; ++iteration) {
        DepenetrationCandidate best{};
        for (const auto& collider : colliders) {
            const auto candidate = depenetrationAgainstCollider(result.position, collider, query);
            if (preferDepenetration(candidate, best)) {
                best = candidate;
            }
        }
        if (!best.hit || best.collider == nullptr) {
            break;
        }

        const auto before = result.position;
        result.position = result.position + best.correction;
        recordWallContact(result, *best.collider, best.normal, best.depth);
        appendContact(
            result,
            CharacterContact{
                best.collider->id,
                best.collider->kind,
                CharacterContactRole::Wall,
                result.position,
                best.normal,
                0.0F,
                0.0F,
                best.depth,
                true,
                false,
                best.collider->velocity,
                static_cast<std::uint32_t>(iteration),
            });
        recordCorrection(result, before, *best.collider);
        ++result.depenetrationIterations;
    }
}

void clearGroundState(CharacterResolveResult& result) {
    result.groundNormal = {0.0F, 1.0F, 0.0F};
    result.groundHeight = 0.0F;
    result.grounded = false;
    result.stepped = false;
    result.onRamp = false;
    result.nearSlideSurface = false;
    result.groundColliderId.clear();
    result.groundKind = SurfaceKind::Floor;
    result.groundVelocity = {};
    result.contacts.erase(
        std::remove_if(
            result.contacts.begin(),
            result.contacts.end(),
            [](const CharacterContact& contact) {
                return contact.role == CharacterContactRole::Ground || contact.role == CharacterContactRole::Step;
            }),
        result.contacts.end());
}

} // namespace

void PhysicsWorld::setBounds(math::Vec3 halfExtents) {
    boundsHalfExtents_.x = std::max(0.01F, halfExtents.x);
    boundsHalfExtents_.y = std::max(0.01F, halfExtents.y);
    boundsHalfExtents_.z = std::max(0.01F, halfExtents.z);
}

math::Vec3 PhysicsWorld::boundsHalfExtents() const {
    return boundsHalfExtents_;
}

void PhysicsWorld::clearStaticColliders() {
    staticColliders_.clear();
}

void PhysicsWorld::addStaticCollider(StaticCollider collider) {
    if (!std::isfinite(collider.yawDegrees) || std::abs(collider.yawDegrees) > 360.0F ||
        (collider.yawDegrees != 0.0F && (collider.rampDirection != RampDirection::None ||
         collider.kind == SurfaceKind::Ramp || collider.kind == SurfaceKind::Slide ||
         !std::isfinite(collider.halfExtents.x) || !std::isfinite(collider.halfExtents.y) ||
         !std::isfinite(collider.halfExtents.z) ||
         collider.halfExtents.x < 0.001F || collider.halfExtents.y < 0.001F || collider.halfExtents.z < 0.001F ||
         !std::isfinite(collider.center.x) || !std::isfinite(collider.center.y) || !std::isfinite(collider.center.z))))
        throw std::invalid_argument("Unsupported or invalid upright box collider");
    collider.halfExtents.x = std::max(0.001F, collider.halfExtents.x);
    collider.halfExtents.y = std::max(0.001F, collider.halfExtents.y);
    collider.halfExtents.z = std::max(0.001F, collider.halfExtents.z);
    staticColliders_.push_back(std::move(collider));
}

bool PhysicsWorld::setColliderKinematics(
    std::string_view id,
    math::Vec3 center,
    math::Vec3 velocity) {
    const auto it = std::find_if(
        staticColliders_.begin(),
        staticColliders_.end(),
        [id](const StaticCollider& collider) { return collider.id == id; });
    if (it == staticColliders_.end()) {
        return false;
    }
    it->center = center;
    it->velocity = velocity;
    return true;
}

std::size_t PhysicsWorld::advanceKinematicColliders(float deltaSeconds) {
    const float dt = std::clamp(deltaSeconds, 0.0F, 0.10F);
    std::size_t movedCount = 0;
    for (auto& collider : staticColliders_) {
        if (collider.velocity.lengthSquared() <= 0.000001F) {
            continue;
        }
        collider.center = collider.center + (collider.velocity * dt);
        ++movedCount;
    }
    return movedCount;
}

const std::vector<StaticCollider>& PhysicsWorld::staticColliders() const {
    return staticColliders_;
}

const StaticCollider* PhysicsWorld::findStaticCollider(std::string_view id) const {
    const auto it = std::find_if(
        staticColliders_.begin(),
        staticColliders_.end(),
        [id](const StaticCollider& collider) {
            return collider.id == id;
        });
    return it == staticColliders_.end() ? nullptr : &(*it);
}

std::size_t PhysicsWorld::colliderCount() const {
    return staticColliders_.size();
}

CharacterResolveResult PhysicsWorld::resolveCharacter(CharacterQuery query) const {
    query.radius = std::max(0.01F, query.radius);
    query.height = std::max(0.01F, query.height);
    query.maxStepHeight = std::max(0.0F, query.maxStepHeight);
    query.snapDownDistance = std::max(0.0F, query.snapDownDistance);
    query.walkableSlopeCosine = std::clamp(query.walkableSlopeCosine, 0.0F, 1.0F);
    query.wallProbeDistance = std::max(0.0F, query.wallProbeDistance);
    query.skinWidth = std::clamp(query.skinWidth, 0.0001F, std::max(0.0001F, query.radius * 0.25F));
    query.maxDepenetrationIterations = std::clamp(query.maxDepenetrationIterations, 1, 16);

    CharacterResolveResult result{};
    result.position = query.position;

    if (implicitBoundaryCollision_ && result.position.y <= 0.0F) {
        const auto before = result.position;
        result.position.y = 0.0F;
        result.groundHeight = 0.0F;
        result.groundNormal = {0.0F, 1.0F, 0.0F};
        result.grounded = true;
        result.groundColliderId = "floor_main";
        result.groundKind = SurfaceKind::Floor;
        result.correction = result.correction + (result.position - before);
    }

    if (implicitBoundaryCollision_) resolveBounds(result, boundsHalfExtents_, query.radius);
    resolveGroundSurfaces(result, boundsHalfExtents_, staticColliders_, query, implicitBoundaryCollision_);
    resolveSidePenetrations(result, staticColliders_, query);
    clearGroundState(result);
    resolveGroundSurfaces(result, boundsHalfExtents_, staticColliders_, query, implicitBoundaryCollision_);

    const auto wall = probeWall(WallProbe{result.position, query.radius, query.height, query.wallProbeDistance});
    if (wall.hit) {
        if (const auto* collider = findStaticCollider(wall.colliderId)) {
            recordWallContact(result, *collider, wall.normal, wall.distance);
        }
    }

    finalizeContacts(result);

    return result;
}

const char* surfaceKindName(SurfaceKind kind) {
    switch (kind) {
    case SurfaceKind::Floor:
        return "floor";
    case SurfaceKind::Wall:
        return "wall";
    case SurfaceKind::Ramp:
        return "ramp";
    case SurfaceKind::Cover:
        return "cover";
    case SurfaceKind::WallRun:
        return "wall_run";
    case SurfaceKind::Slide:
        return "slide";
    case SurfaceKind::Ledge:
        return "ledge";
    case SurfaceKind::Trigger:
        return "trigger";
    }
    return "unknown";
}

const char* contactRoleName(CharacterContactRole role) {
    switch (role) {
    case CharacterContactRole::Ground:
        return "ground";
    case CharacterContactRole::Step:
        return "step";
    case CharacterContactRole::Wall:
        return "wall";
    case CharacterContactRole::Ceiling:
        return "ceiling";
    case CharacterContactRole::Bounds:
        return "bounds";
    case CharacterContactRole::Sweep:
        return "sweep";
    }
    return "unknown";
}

} // namespace novacore::physics
