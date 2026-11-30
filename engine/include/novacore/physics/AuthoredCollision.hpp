#pragma once

#include "novacore/physics/CharacterController.hpp"
#include <optional>

namespace novacore::world { struct WorldObject; }

namespace novacore::physics {

// Explicit local-space boxes from trusted authored collision metadata, not
// render-mesh bounds. Multiple boxes form a compound in canonical KCC space.
struct AuthoredMeshBoxProxy final {
    std::string id;
    math::Vec3 localCenter{};
    math::Vec3 localHalfExtents{0.5F, 0.5F, 0.5F};
    SurfaceKind kind = SurfaceKind::Wall;
    bool blocksMovement = true;
};

// Apply the same T*Ry*Rx*Rz*S convention as WorldMeshInstance. This first
// slice supports positive scale, arbitrary upright yaw, and exact signed-axis
// pitch/roll when all rotations are multiples of 90 degrees. Unsupported
// transforms/shapes fail explicitly and leave out unchanged. The caller owns
// catalog lookup, collision authoring, and publication to PhysicsWorld; use
// the resulting single canonical collider list for KCC and optional Jolt.
[[nodiscard]] std::optional<std::string> buildAuthoredMeshBoxColliders(
    const world::WorldObject& object, std::span<const AuthoredMeshBoxProxy> proxies,
    std::vector<StaticCollider>& out);

} // namespace novacore::physics
