#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>

namespace novacore::assets { class AssetManifest; }
namespace novacore::editor {
struct EditorSession;

struct MapAssetReferences {
    std::size_t meshInstances{};
    std::size_t textureOverrides{};
};

// Estimates describe catalog IDs, not allocations. A texture shared by
// multiple materials and overrides contributes its estimate only once.
struct MapAssetBudget {
    std::uint64_t knownBytes{};
    std::size_t known{}, unpriced{}, missing{}, mismatched{};
    bool overflow{};
};

class MapAssetUsage {
public:
    // True on rebuild. Selection, hover and drag previews need no scan.
    bool update(const EditorSession& editor,const assets::AssetManifest* catalog,std::size_t catalogRevision);
    [[nodiscard]] const MapAssetReferences* find(const std::string& id) const;
    [[nodiscard]] const MapAssetBudget& budget() const { return budget_; }
    [[nodiscard]] std::size_t size() const { return entries_.size(); }
    [[nodiscard]] std::uint64_t version() const { return version_; }
private:
    std::unordered_map<std::string,MapAssetReferences> entries_;
    MapAssetBudget budget_;
    const EditorSession* owner_{};
    const assets::AssetManifest* catalog_{};
    std::uint64_t generation_{},revision_{},version_{};
    std::size_t catalogRevision_{};
};
} // namespace novacore::editor
