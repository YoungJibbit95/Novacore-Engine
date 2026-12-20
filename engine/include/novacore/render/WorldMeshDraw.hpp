#pragma once

#include "novacore/render/Renderer.hpp"
#include "novacore/world/WorldDocument.hpp"
#include <optional>
#include <utility>

namespace novacore::render {
// Refresh every field from the same defaults as a new Studio draw. A reused
// slot may have held a different mesh, an animated surface or a viewmodel.
// Only the string allocation is reusable. Invalid input leaves the slot alone.
[[nodiscard]] inline bool writeWorldMeshDraw(
    RenderMesh3D& slot, const world::WorldObject& object, MeshResourceHandle handle) {
    const auto* mesh = std::get_if<world::WorldMeshInstance>(&object.data);
    if (!mesh || !handle.isValid()) return false;
    RenderMesh3D draw{};
    draw.assetId.swap(slot.assetId);
    draw.assetId.assign(mesh->assetId);
    draw.mesh = handle;
    draw.position = object.position;
    draw.scale = mesh->scale;
    draw.pitchDegrees = mesh->rotationDegrees.x;
    draw.yawDegrees = mesh->rotationDegrees.y;
    draw.rollDegrees = mesh->rotationDegrees.z;
    draw.color = {1, 1, 1, 1};
    draw.geometryLodFromBounds = true;
    slot = std::move(draw);
    return true;
}

// The caller owns resource registration and validates the document.
[[nodiscard]] inline std::optional<RenderMesh3D> worldMeshDraw(
    const world::WorldObject& object, MeshResourceHandle handle) {
    RenderMesh3D draw;
    if (!writeWorldMeshDraw(draw, object, handle)) return {};
    return draw;
}
} // namespace novacore::render
