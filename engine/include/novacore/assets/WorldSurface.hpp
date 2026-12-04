#pragma once

#include "novacore/assets/AssetTypes.hpp"
#include "novacore/assets/GltfDocument.hpp"

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace novacore::assets {

// Resolve a cooked catalog PNG or JPEG beneath projectRoot. Successful results retain immutable
// encoded bytes; callers can cache one image per catalog entry and share it across meshes.
[[nodiscard]] std::optional<std::string> loadWorldSurfaceTexture(
    const AssetRecord& record, const std::filesystem::path& projectRoot, GltfImageData& out);

// Apply to a newly constructed box or a private copy of an imported static mesh.
// Existing UVs and non-base material maps retain their coordinates. Errors leave mesh unchanged.
[[nodiscard]] std::optional<std::string> applyWorldSurfaceTexture(
    GltfMeshData& mesh, const GltfImageData& texture, float tiling);

// Centered, outward-facing cube spanning [-0.5, 0.5] on each axis with one UV island per face.
[[nodiscard]] GltfMeshData makeWorldUnitBox();

// Use an empty geometryId for the generated box. Untextured mesh IDs remain unchanged.
[[nodiscard]] std::string worldSurfaceResourceKey(
    std::string_view geometryId, std::string_view textureAssetId, float tiling);

} // namespace novacore::assets

