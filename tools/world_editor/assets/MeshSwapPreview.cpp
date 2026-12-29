#include "assets/WorldMeshResources.hpp"
#include "assets/AssetBrowserReplacement.hpp"
#include "document/EditorSession.hpp"
#include <utility>

namespace novacore::editor {

bool WorldMeshResources::previewReplacement(const AssetBrowser& browser,EditorSession& editor,const std::string& id,
                                            std::string_view onlySource) {
    if (trial_||texture_) return false;
    const auto* record=browser.find(id);
    if (!record || record->kind!=assets::AssetKind::Mesh || record->cookedPath.empty()) {
        editor.status="Choose a catalog mesh with a cooked file";
        return false;
    }
    MeshReplacement proposal;
    if (!proposal.prepare(editor,id,onlySource)) return false;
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
    return applyReviewedReplacement(*this,browser,editor,MovementChoice::Unreviewed);
}

bool applyReviewedReplacement(WorldMeshResources& resources,const AssetBrowser& browser,
                              EditorSession& editor,MovementChoice choice) {
    if (!resources.showingReplacement()) return false;
    // Refresh rejects stale catalog identity/revision and stale map edits.
    resources.refresh(browser,editor);
    if (!resources.showingReplacement()) {
        editor.status="Catalog, map or selection changed. Preview the replacement again.";
        return false;
    }
    // Only the reviewed copy is mutable. On validation failure the original
    // trial is still available for comparison, a different choice or Cancel.
    auto proposal=*resources.replacement();
    const bool applied=proposal.commit(editor,browser.manifest(),choice);
    if (!applied) return false;
    resources.cancelReplacement();
    resources.refresh(browser,editor);
    return applied;
}

} // namespace novacore::editor
