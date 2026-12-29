#pragma once

#include "assets/CatalogThumbnails.hpp"
#include "novacore/assets/AssetManifest.hpp"
#include "novacore/assets/StaticWorldMesh.hpp"
#include "novacore/math/Types.hpp"
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::assets { struct GltfMeshData; struct WorldSurfaceMaterial; }
namespace novacore::editor {
class MapAssetUsage;

using PreviewBounds=assets::StaticMeshBounds;

// Paths are "Group" or "Group/Child". The empty key counts all records
// matching the other active filters, including uncategorized records.
using AssetCategoryCounts=std::map<std::string,std::size_t,std::less<>>;

// View of the project's existing asset manifest, not a second asset registry.
// A single explicitly selected project root resolves cooked project paths.
class AssetBrowser final {
public:
    [[nodiscard]] std::optional<std::string> load(const std::filesystem::path& manifest,
                                                  const std::filesystem::path& projectRoot);
    [[nodiscard]] bool loaded() const { return manifest_.recordCount()!=0; }
    [[nodiscard]] std::string_view catalogName() const { return manifest_.name(); }
    [[nodiscard]] std::size_t catalogRevision() const { return revision_; }
    [[nodiscard]] const assets::AssetManifest& manifest() const { return manifest_; }
    [[nodiscard]] const std::filesystem::path& projectRoot() const { return root_; }
    [[nodiscard]] const std::string& manifestBytes() const { return manifestBytes_; }
    [[nodiscard]] const assets::AssetRecord* find(std::string_view id) const { return manifest_.find(id); }
    [[nodiscard]] const std::vector<assets::AssetRecord>& records() const { return manifest_.records(); }
    [[nodiscard]] const std::vector<std::string>& tags() const { return tags_; }
    static constexpr std::string_view objectPrefix="object:";
    [[nodiscard]] const AssetCategoryCounts& objectCounts() const { return objectCounts_; }
    static constexpr std::string_view categoryPrefix="category:";
    [[nodiscard]] static std::string_view categoryPath(const assets::AssetRecord& record);
    [[nodiscard]] std::vector<std::size_t> filter(std::string_view query,
        std::optional<assets::AssetKind> kind,std::string_view tag,std::string_view folder={},
        std::string_view category={},AssetCategoryCounts* counts=nullptr,const MapAssetUsage* used=nullptr,
        std::string_view objectTag={}) const;
    [[nodiscard]] std::vector<std::string> childFolders(std::string_view folder,std::optional<assets::AssetKind> kind) const;
    [[nodiscard]] const CatalogThumbnails& thumbnails() const { return thumbnails_; }
    [[nodiscard]] std::optional<std::string> loadStaticPreview(std::string_view id,
        assets::GltfMeshData& mesh,PreviewBounds& bounds) const;
    [[nodiscard]] std::optional<std::string> loadSurfaceMaterial(std::string_view id,assets::WorldSurfaceMaterial& surface) const;
    [[nodiscard]] std::optional<std::string> loadCharacterPreview(std::string_view id,assets::GltfMeshData& mesh) const;
private:
    assets::AssetManifest manifest_;
    std::string manifestBytes_;
    std::filesystem::path root_;
    CatalogThumbnails thumbnails_;
    AssetCategoryCounts objectCounts_;
    std::vector<std::string> searchable_,folders_,categories_;
    std::vector<std::string> tags_;
    std::size_t revision_=0;
};

} // namespace novacore::editor
