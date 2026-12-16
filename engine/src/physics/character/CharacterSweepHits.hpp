#pragma once

#include "novacore/physics/CharacterController.hpp"

#include <string>
#include <vector>

namespace novacore::physics::detail::character {

struct SweepHitCandidate final {
    bool hit = false;
    float fraction = 1.0F;
    math::Vec3 normal{};
    const StaticCollider* collider = nullptr;
    std::string colliderId;
    SurfaceKind kind = SurfaceKind::Wall;
    math::Vec3 surfaceVelocity{};
    bool walkable = false;
};

struct SweepHitSet final {
    SweepHitCandidate primary{};
    std::vector<SweepHitCandidate> contacts;
};

[[nodiscard]] SweepHitSet findEarliestSweepHits(
    const std::vector<StaticCollider>& colliders,
    math::Vec3 boundsHalfExtents,
    const CharacterSweepQuery& query,
    math::Vec3 position,
    math::Vec3 displacement,
    float sweepDeltaSeconds,
    bool implicitBoundaryCollision);

} // namespace novacore::physics::detail::character
