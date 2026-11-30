#pragma once

#include "novacore/assets/StaticWorldMesh.hpp"
#include "novacore/world/WorldDocument.hpp"
#include <optional>

namespace novacore::assets { struct GltfMeshData; }
namespace novacore::editor {

// Intersect imported indexed triangles, not their bounds. Distances remain
// world-space metres even under non-uniform authored instance scale.
// The bounds are the existing validated local-space static-mesh bounds.
// This is an editor-only geometric query, not an authored physics collider.
[[nodiscard]] std::optional<double> meshRayDistance(
    const world::WorldObject& object,const assets::GltfMeshData& geometry,
    const assets::StaticMeshBounds& bounds,math::Vec3 origin,math::Vec3 direction,
    double maxDistance);

} // namespace novacore::editor
