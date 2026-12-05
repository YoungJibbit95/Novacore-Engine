#pragma once

#include "novacore/assets/AssetTypes.hpp"
#include <algorithm>
#include <filesystem>
#include <optional>
#include <string>

namespace novacore::assets {
struct GltfMeshData;
struct StaticMeshBounds {
    math::Vec3 center{};
    math::Vec3 halfExtents{};
};
// Only explicitly tagged scenery gets a default movement collider.
[[nodiscard]] inline bool hasWorldCollisionBox(const AssetRecord& record) {
    return record.kind==AssetKind::Mesh && std::ranges::find(record.tags,"collision-box")!=record.tags.end();
}
// Shared trusted-project import contract for static authored meshes.
// CPU-only; no editor or GPU dependencies. Transactional on failure.
[[nodiscard]] std::optional<std::string> loadStaticWorldMesh(
    const AssetRecord& record,const std::filesystem::path& projectRoot,
    GltfMeshData& mesh,StaticMeshBounds& bounds);
} // namespace novacore::assets
