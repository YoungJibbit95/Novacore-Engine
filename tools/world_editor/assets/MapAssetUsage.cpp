#include "assets/MapAssetUsage.hpp"
#include "document/EditorSession.hpp"
#include "novacore/assets/AssetManifest.hpp"
#include <limits>
#include <vector>

namespace novacore::editor {

const MapAssetReferences* MapAssetUsage::find(const std::string& id) const {
    const auto it=entries_.find(id);
    return it==entries_.end()?nullptr:&it->second;
}

bool MapAssetUsage::update(const EditorSession& editor,const assets::AssetManifest* catalog,std::size_t catalogRevision) {
    if (owner_==&editor && generation_==editor.documentGeneration && revision_==editor.revision &&
        catalog_==catalog && catalogRevision_==catalogRevision) return false;
    entries_.clear();
    budget_={};
    // References to unordered_map elements survive rehash. Only the local
    // work list borrows keys. No pointers to meshes or catalog records persist.
    std::vector<const std::string*> pending;
    const auto include=[&](const std::string& id)->MapAssetReferences& {
        const auto [it,inserted]=entries_.try_emplace(id);
        if (inserted) pending.push_back(&it->first);
        return it->second;
    };
    for (const auto& object:editor.doc.objects) {
        if (const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data))
            ++include(mesh->assetId).meshInstances;
        if (!object.textureAssetId.empty()) ++include(object.textureAssetId).textureOverrides;
    }
    // Visit each declared dependency once, even for nested or cyclic graphs.
    for (std::size_t i=0;i<pending.size();++i) {
        const auto& id=*pending[i];
        const auto* record=catalog?catalog->find(id):nullptr;
        if (!record) { ++budget_.missing; continue; }
        const auto& uses=entries_.at(id);
        if ((uses.meshInstances && record->kind!=assets::AssetKind::Mesh) ||
            (uses.textureOverrides && record->kind!=assets::AssetKind::Texture))
            ++budget_.mismatched;
        if (!record->estimatedBytes) ++budget_.unpriced;
        else {
            ++budget_.known;
            if (record->estimatedBytes>std::numeric_limits<std::uint64_t>::max()-budget_.knownBytes)
                budget_.overflow=true;
            else if (!budget_.overflow) budget_.knownBytes+=record->estimatedBytes;
        }
        for (const auto& dependency:record->dependencies) include(dependency);
    }
    owner_=&editor;
    generation_=editor.documentGeneration;
    revision_=editor.revision;
    catalog_=catalog;
    catalogRevision_=catalogRevision;
    ++version_;
    return true;
}

} // namespace novacore::editor
