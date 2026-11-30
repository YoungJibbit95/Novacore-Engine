#pragma once

#include "novacore/assets/AssetTypes.hpp"
#include <filesystem>
#include <optional>
#include <string>

namespace novacore::assets {
struct GltfMeshData;
struct StaticMeshBounds {
    math::Vec3 center{};
    math::Vec3 halfExtents{};
};
// Shared trusted-project import contract for static authored meshes.
// CPU-only; no editor or GPU dependencies. Transactional on failure.
[[nodiscard]] std::optional<std::string> loadStaticWorldMesh(
    const AssetRecord& record,const std::filesystem::path& projectRoot,
    GltfMeshData& mesh,StaticMeshBounds& bounds);
} // namespace novacore::assets
