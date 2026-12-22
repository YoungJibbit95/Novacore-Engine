#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include <utility>

namespace novacore::editor {

bool WorldMeshResources::previewReplacement(const AssetBrowser& browser,EditorSession& editor,const std::string& id) {
    if (trial_) return false;
    const auto* record=browser.find(id);
    if (!record || record->kind!=assets::AssetKind::Mesh || record->cookedPath.empty()) {
        editor.status="Choose a catalog mesh with a cooked file";
        return false;
    }
    MeshReplacement proposal;
    if (!proposal.prepare(editor,id)) return false;
    refresh(browser,editor);
    // Retain every original while comparing. A failed variant must not leave
    // a partly substituted scene. Refresh prunes only the speculative entries.
    std::unordered_map<std::string,TrialDraw> draws;
    draws.reserve(proposal.changes().size());
    for (std::size_t i=0;i<proposal.changes().size();++i) {
        const auto& object=*proposal.changes()[i].after;
        const auto key=assets::worldSurfaceResourceKey(id,object.textureAssetId,object.textureTiling);
        if (!entries_.contains(key) && !ensure(browser,id,object.textureAssetId,object.textureTiling)) {
            const auto reason=error_;
            generation_=~std::uint64_t{};
            refresh(browser,editor);
            editor.status="Cannot preview "+object.id+": "+reason;
            return false;
        }
        draws.emplace(object.id,TrialDraw{i,&entries_.at(key)});
    }
    trial_.emplace(std::move(proposal));
    trialDraws_=std::move(draws);
    showTrial_=true;
    editor.status="Preview only. Compare the meshes, then apply or cancel.";
    return true;
}

void WorldMeshResources::cancelReplacement() {
    if (!trial_) return;
    trialDraws_.clear();
    trial_.reset();
    showTrial_=false;
    generation_=~std::uint64_t{};
}

bool WorldMeshResources::applyReplacement(const AssetBrowser& browser,EditorSession& editor) {
    if (!showingReplacement()) return false;
    const bool sameCatalog=catalog_==&browser && catalogRevision_==browser.catalogRevision();
    const bool applied=sameCatalog && trial_->commit(editor);
    if (!sameCatalog) editor.status="Catalog changed. Preview the replacement again.";
    cancelReplacement();
    refresh(browser,editor);
    return applied;
}

} // namespace novacore::editor
