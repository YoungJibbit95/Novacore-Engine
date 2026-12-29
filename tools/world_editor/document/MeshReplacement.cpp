#include "document/MeshReplacement.hpp"
#include "document/EditorSession.hpp"
#include "novacore/assets/AssetManifest.hpp"
#include "novacore/assets/StaticWorldMesh.hpp"
#include "novacore/world/WorldJson.hpp"
#ifdef NOVACORE_EDITOR_PROJECT_MAP
#include "novacore/editor/ProjectMapFormat.hpp"
#endif
#include <algorithm>
#include <utility>

namespace novacore::editor {
namespace {
bool editing(const EditorSession& editor) {
    return editor.drag || editor.numericRow || editor.pendingMesh || editor.wall.active ||
        editor.request!=FileRequest::None;
}

std::optional<bool> inheritedBlocking(const world::WorldMeshInstance& mesh,const assets::AssetManifest& catalog) {
    const auto* asset=catalog.find(mesh.assetId);
    if (!asset || asset->kind!=assets::AssetKind::Mesh) return {};
    return assets::hasWorldCollisionBox(*asset);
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

void MovementImpact::include(const world::WorldMeshInstance& source,const assets::AssetManifest& catalog) {
    if (source.blocksMovement.has_value()) return;
    const auto blocks=inheritedBlocking(source,catalog);
    if (!blocks) ++unknown;
    else if (*blocks!=targetBlocks) ++changed;
}

MovementImpact MeshReplacement::movementImpact(const assets::AssetManifest& catalog) const {
    const auto* target=catalog.find(target_);
    MovementImpact impact{0,0,target && assets::hasWorldCollisionBox(*target)};
    for (const auto& change:changes_)
        impact.include(std::get<world::WorldMeshInstance>(change.before->data),catalog);
    return impact;
}

bool MeshReplacement::prepare(EditorSession& editor,const std::string& target,std::string_view onlySource) {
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
        if (!mesh || !editor.selectionRank(object.id) || mesh->assetId==target ||
            (!onlySource.empty() && mesh->assetId!=onlySource)) continue;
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

bool MeshReplacement::commit(EditorSession& editor,const assets::AssetManifest& catalog,MovementChoice choice) {
    if (!current(editor)) return commit(editor); // Supply the same stale-proposal diagnostic.
    const auto* target=catalog.find(target_);
    if (!target || target->kind!=assets::AssetKind::Mesh) {
        editor.status="Replacement mesh is no longer in the catalog";
        return false;
    }
    const auto impact=movementImpact(catalog);
    if (!impact.needsChoice() || choice==MovementChoice::InheritTarget) return commit(editor);
    if (choice!=MovementChoice::KeepBlockingState || impact.unknown) {
        editor.status="Review inherited movement changes before applying";
        return false;
    }
    // Schema 4 is required only when writing new explicit overrides. Check
    // the final project encoder before touching history or the current map.
    auto candidate=editor.doc;
    candidate.schemaVersion=std::max(candidate.schemaVersion,world::kWorldMeshCollisionSchemaVersion);
    for (const auto& change:changes_) {
        auto& object=candidate.objects[change.index];
        object=*change.after;
        auto& mesh=std::get<world::WorldMeshInstance>(object.data);
        if (mesh.blocksMovement.has_value()) continue;
        const auto old=inheritedBlocking(std::get<world::WorldMeshInstance>(change.before->data),catalog);
        if (old && *old!=impact.targetBlocks) mesh.blocksMovement=*old;
    }
    if (auto error=storageError(editor,candidate)) {
        editor.status="Cannot preserve movement: "+*error;
        return false;
    }
    for (auto& change:changes_) change.after=std::move(candidate.objects[change.index]);
    return commit(editor);
}

bool MeshReplacement::commit(EditorSession& editor) {
    if (!current(editor)) {
        editor.status="The map or selection changed. Preview the replacement again.";
        return false;
    }
    const auto count=changes_.size();
    auto version=editor.doc.schemaVersion;
    for (const auto& change:changes_)
        if (std::get<world::WorldMeshInstance>(change.after->data).blocksMovement.has_value()) {
            version=std::max(version,world::kWorldMeshCollisionSchemaVersion);
            break;
        }
    owner_=nullptr;
    editor.commitChanges(std::move(changes_),editor.selected,
        "Replaced "+std::to_string(count)+(count==1?" mesh with ":" meshes with ")+target_,version);
    return true;
}
} // namespace novacore::editor
