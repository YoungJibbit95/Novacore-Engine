#include "document/EditorSession.hpp"
#include "document/MeshReplacement.hpp"
#include "novacore/world/WorldJson.hpp"
#include <iostream>

namespace novacore::editor {
namespace {
EditorSession replacementSession() {
    EditorSession e;
    e.doc={world::kWorldMeshCollisionSchemaVersion,"swap",{
        {"a","First",{2,3,4},world::WorldMeshInstance{"old",{0,90,0},{2,3,4},false},"stone",2},
        {"box","Box",{1,2,3},world::WorldBox{}},
        {"b","Second",{5,6,7},world::WorldMeshInstance{"other"}},
        {"keep","Unselected",{},world::WorldMeshInstance{"old"}},
        {"same","Already matches",{},world::WorldMeshInstance{"new"}}
    }};
    for (const auto* id:{"b","same","a","box"}) e.select(id,SelectionMode::Extend);
    return e;
}

bool sameBytes(const EditorSession& e,const std::string& expected) {
    std::string bytes;
    return !world::serializeWorldJson(e.doc,bytes) && bytes==expected;
}

bool swapAndReopen(const std::filesystem::path& directory) {
    auto e=replacementSession();
    const auto selection=e.selectionOrder();
    auto expected=e.doc;
    for (const auto i:{0,2}) std::get<world::WorldMeshInstance>(expected.objects[i].data).assetId="new";
    std::string before,after;
    if (world::serializeWorldJson(e.doc,before) || world::serializeWorldJson(expected,after)) return false;
    MeshReplacement proposal;
    if (!proposal.prepare(e,"new") || !proposal.current(e) || proposal.changes().size()!=2 ||
        proposal.overrides()!=1 || proposal.skipped()!=2 || !sameBytes(e,before) || e.dirty || e.cursor) return false;
    if (!proposal.commit(e) || proposal.commit(e) || !sameBytes(e,after) || e.cursor!=1 || !e.dirty ||
        e.history.size()!=1 || e.history.front().changes.size()!=2 || e.selected!="box" ||
        e.selectionOrder()!=selection || e.nextId!=1 || proposal.prepare(e,"new")) return false;
    e.undo();
    if (e.dirty || !sameBytes(e,before) || e.selectionOrder()!=selection || e.selected!="box") return false;
    e.redo();
    if (!sameBytes(e,after) || e.selectionOrder()!=selection || e.selected!="box") return false;
    e.output=directory/"replacement.world.json";
    if (!e.save() || e.dirty) return false;
    e.undo();
    if (!e.dirty || !sameBytes(e,before)) return false;
    e.redo();
    EditorSession reopened;
    return !e.dirty && reopened.load(e.output) && sameBytes(reopened,after);
}

bool rejectStaleProposal(const std::filesystem::path& directory) {
    auto e=replacementSession();
    MeshReplacement proposal;
    if (proposal.prepare(e,"")) return false;
    e.pendingMesh=PendingMesh{"plant",1};
    if (proposal.prepare(e,"new")) return false;
    e.pendingMesh.reset();
    e.numericRow=0;
    if (proposal.prepare(e,"new")) return false;
    e.numericRow.reset();
    e.projectMapSource="invalid project source";
    if (proposal.prepare(e,"new")) return false;
    e.projectMapSource.reset();
    if (!proposal.prepare(e,"new")) return false;
    e.select("a");
    if (proposal.commit(e) || !e.history.empty() || !proposal.prepare(e,"new")) return false;
    auto other=e;
    if (proposal.current(other)) return false;
    e.setValue(0,42);
    if (proposal.commit(e) || e.cursor!=1) return false;
    e.undo();
    if (proposal.current(e) || !proposal.prepare(e,"new")) return false;
    e.output=directory/"swap-reload.world.json";
    if (!e.save() || !e.load(e.output)) return false;
    e.select("a");
    if (proposal.commit(e) || e.dirty || e.cursor || !e.history.empty()) return false;
    e.select("box");
    return !proposal.prepare(e,"new") && !proposal.current(e);
}
} // namespace

int meshReplacementContracts(const std::filesystem::path& directory) {
    if (!swapAndReopen(directory)) { std::cerr<<"Replacement broke persistence or group history\n"; return 91; }
    if (!rejectStaleProposal(directory)) { std::cerr<<"Replacement accepted a stale or busy session\n"; return 92; }
    return 0;
}
} // namespace novacore::editor
