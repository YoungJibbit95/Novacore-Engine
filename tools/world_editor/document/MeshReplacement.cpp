#include "document/MeshReplacement.hpp"
#include "document/EditorSession.hpp"
#include "novacore/world/WorldJson.hpp"
#ifdef NOVACORE_EDITOR_PROJECT_MAP
#include "novacore/editor/ProjectMapFormat.hpp"
#endif
#include <utility>

namespace novacore::editor {
namespace {
bool editing(const EditorSession& editor) {
    return editor.drag || editor.numericRow || editor.pendingMesh || editor.wall.active;
}

// Validate the real save path once on request. Project adapters can reject
// fixed layers or unsupported overrides that generic world validation accepts.
std::optional<std::string> storageError(const EditorSession& editor,const WorldDocument& candidate) {
    std::string bytes;
    if (!editor.projectMapSource) return world::serializeWorldJson(candidate,bytes);
#ifdef NOVACORE_EDITOR_PROJECT_MAP
    return encodeProjectMap(*editor.projectMapSource,candidate,bytes);
#else
    return "Project maps require the game's Studio build";
#endif
}
} // namespace

bool MeshReplacement::prepare(EditorSession& editor,const std::string& target) {
    *this={};
    if (editing(editor)) {
        editor.status="Finish editing or cancel placement before replacing meshes";
        return false;
    }
    if (target.empty() || editor.selectionOrder().empty()) {
        editor.status="Choose a mesh and select its destinations in World";
        return false;
    }
    WorldDocument candidate=editor.doc;
    for (std::size_t i=0;i<candidate.objects.size();++i) {
        auto& object=candidate.objects[i];
        auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);
        if (!mesh || !editor.selectionRank(object.id) || mesh->assetId==target) continue;
        // The name, persistent ID, TRS, collision setting and per-instance
        // texture override all belong to the instance, not to the catalog row.
        mesh->assetId=target;
        if (!object.textureAssetId.empty()) ++overrides_;
        changes_.push_back({i,editor.doc.objects[i],object});
    }
    if (changes_.empty()) {
        editor.status="No selected mesh would change";
        return false;
    }
    if (auto error=storageError(editor,candidate)) {
        editor.status="Replacement unavailable: "+*error;
        changes_.clear();
        return false;
    }
    skipped_=editor.selectionOrder().size()-changes_.size();
    target_=target;
    owner_=&editor;
    generation_=editor.documentGeneration;
    revision_=editor.revision;
    selection_=editor.selectionVersion();
    return true;
}

bool MeshReplacement::current(const EditorSession& editor) const {
    return owner_==&editor && !changes_.empty() && generation_==editor.documentGeneration &&
        revision_==editor.revision && selection_==editor.selectionVersion() && !editing(editor);
}

bool MeshReplacement::commit(EditorSession& editor) {
    if (!current(editor)) {
        editor.status="The map or selection changed. Preview the replacement again.";
        return false;
    }
    const auto count=changes_.size();
    owner_=nullptr;
    editor.commitChanges(std::move(changes_),editor.selected,
        "Replaced "+std::to_string(count)+(count==1?" mesh with ":" meshes with ")+target_,editor.doc.schemaVersion);
    return true;
}
} // namespace novacore::editor
