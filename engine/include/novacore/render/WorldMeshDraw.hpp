#pragma once

#include "novacore/render/Renderer.hpp"
#include "novacore/world/WorldDocument.hpp"
#include <optional>

namespace novacore::render {
// Same authored instance -> draw conversion in editor and game.
// The caller owns resource registration and validates the document.
[[nodiscard]] inline std::optional<RenderMesh3D> worldMeshDraw(
    const world::WorldObject& object,MeshResourceHandle handle) {
    const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);
    if (!mesh||!handle.isValid()) return {};
    RenderMesh3D draw;
    draw.mesh=handle; draw.assetId=mesh->assetId;
    draw.position=object.position; draw.scale=mesh->scale;
    draw.pitchDegrees=mesh->rotationDegrees.x;
    draw.yawDegrees=mesh->rotationDegrees.y;
    draw.rollDegrees=mesh->rotationDegrees.z;
    draw.color={1,1,1,1};
    draw.geometryLodFromBounds=true;
    return draw;
}
} // namespace novacore::render
