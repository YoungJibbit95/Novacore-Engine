#include "assets/MapAssetUsage.hpp"
#include "document/EditorSession.hpp"
#include "novacore/assets/AssetManifest.hpp"
#include <limits>
#include <utility>

namespace novacore::editor {
namespace {
using namespace world;
using assets::AssetKind;
using assets::AssetManifest;

WorldDocument instanceMap() {
    return {kWorldSurfaceSchemaVersion,"asset-map",{
        {"oak-a","Tree",{1,0,0},WorldMeshInstance{"oak"}},
        {"other","Tree",{2,0,0},WorldMeshInstance{"oak-small"}},
        {"oak-b","Painted",{3,0,0},WorldMeshInstance{"oak"},"paint",2},
        {"proxy","Reference",{4,0,0},WorldAssetReference{"oak"}},
        {"oak-c","Tree",{5,0,0},WorldMeshInstance{"oak"}},
        {"floor","Deck",{6,0,0},WorldBox{},"paint",1},
        {"ghost-a","Missing",{7,0,0},WorldMeshInstance{"ghost"}},
        {"ghost-b","Missing",{8,0,0},WorldMeshInstance{"ghost"}}
    }};
}

bool addAssetRecord(AssetManifest& catalog,std::string id,AssetKind kind,std::uint64_t bytes,
         std::vector<std::string> dependencies={}) {
    assets::AssetRecord record;
    record.id=std::move(id);
    record.kind=kind;
    record.estimatedBytes=bytes;
    record.dependencies=std::move(dependencies);
    return catalog.addRecord(std::move(record));
}

bool budgetContract() {
    EditorSession e;
    e.doc=instanceMap();
    AssetManifest catalog;
    MapAssetUsage usage;
    if (!addAssetRecord(catalog,"oak",AssetKind::Mesh,1024,{"bark","paint"}) ||
        !addAssetRecord(catalog,"oak-small",AssetKind::Mesh,0,{"bark"}) ||
        !addAssetRecord(catalog,"bark",AssetKind::Material,64,{"paint","oak","lost"}) ||
        !addAssetRecord(catalog,"paint",AssetKind::Texture,512) ||
        !addAssetRecord(catalog,"unused",AssetKind::Mesh,4096)) return false;
    if (!usage.update(e,&catalog,1) || usage.size()!=6 || usage.find("unused")) return false;
    const auto& b=usage.budget();
    if (b.knownBytes!=1600 || b.overflow || b.known!=3 || b.unpriced!=1 || b.missing!=2 || b.mismatched) return false;
    const auto* oak=usage.find("oak");
    const auto* paint=usage.find("paint");
    if (!oak || oak->meshInstances!=3 || !paint || paint->textureOverrides!=2 || paint->meshInstances) return false;
    e.select("other");
    e.beginDrag(0,0,0,100,0,1);
    e.updateDrag(100,0);
    if (usage.update(e,&catalog,1) || e.selectMeshInstances("oak") || !e.drag) return false;
    e.finishDrag(true);
    if (usage.update(e,&catalog,1) || usage.version()!=1) return false;
    // The catalog object itself can be reused with a new revision.
    catalog.clear();
    if (!addAssetRecord(catalog,"oak",AssetKind::Texture,32) || !usage.update(e,&catalog,2) ||
        usage.find("bark") || b.mismatched!=1 || b.missing!=3 || b.knownBytes!=32) return false;
    if (!addAssetRecord(catalog,"ghost",AssetKind::Mesh,std::numeric_limits<std::uint64_t>::max()) ||
        !usage.update(e,&catalog,3) || !b.overflow) return false;
    return usage.update(e,nullptr,0) && !b.overflow && !b.knownBytes && b.missing==4;
}

bool instanceSelectionContract() {
    EditorSession e;
    e.doc=instanceMap();
    MapAssetUsage usage;
    e.select("other");
    e.select("oak-b",SelectionMode::Extend);
    e.pendingMesh=PendingMesh{"oak",0};
    e.wall.active=true;
    if (e.selectMeshInstances("absent") || e.selectMeshInstances("paint") ||
        e.selectionOrder()!=SelectionOrder{"other","oak-b"} || !e.pendingMesh) return false;
    const SelectionOrder ordered{"oak-a","oak-c","oak-b"};
    if (!e.selectMeshInstances("oak") || e.selected!="oak-b" || e.selectionOrder()!=ordered ||
        e.dirty || !e.history.empty() || e.pendingMesh || e.wall.active) return false;
    if (!e.selectMeshInstances("oak") || e.selectionOrder()!=ordered) return false;
    e.change(0,2);
    if (e.cursor!=1 || e.history.front().changes.size()!=3 || e.doc.objects[0].position.x!=3 ||
        e.doc.objects[1].position.x!=2 || e.doc.objects[2].position.x!=5 ||
        e.doc.objects[3].position.x!=4 || e.doc.objects[4].position.x!=7) return false;
    e.undo();
    if (e.dirty || e.selectionOrder()!=ordered || e.doc.objects[2].position.x!=3) return false;
    if (!e.selectMeshInstances("ghost") || e.selectionOrder()!=SelectionOrder{"ghost-a","ghost-b"}) return false;
    e.redo();
    if (e.cursor!=1 || e.selectionOrder()!=ordered || e.selected!="oak-b") return false;
    const auto count=[&](std::size_t expected) {
        if (!usage.update(e,nullptr,0)) return false;
        const auto* refs=usage.find("oak");
        return refs && refs->meshInstances==expected;
    };
    if (!count(3)) return false;
    e.deleteObject();
    if (!count(2)) return false;
    e.undo();
    if (!count(3) || e.selectionOrder()!=ordered) return false;
    e.duplicateObject();
    if (!count(4)) return false;
    e.select("other");
    if (!e.selectMeshInstances("oak") || e.selectionOrder().size()!=4 ||
        e.selected!=e.doc.objects.back().id) return false;
    e.select("oak-a",SelectionMode::Toggle);
    return e.selectionOrder().size()==3 && !e.selectionRank("oak-a") && !usage.update(e,nullptr,0);
}

bool mapReplacementContract(const std::filesystem::path& directory) {
    EditorSession e;
    MapAssetUsage usage;
    e.doc=instanceMap();
    e.output=directory/"instances.world.json";
    if (!e.save() || !e.selectMeshInstances("oak") || !usage.update(e,nullptr,0)) return false;
    if (e.load(directory/"not-here.json") || usage.update(e,nullptr,0) || e.selected!="oak-c") return false;
    EditorSession other;
    other.output=directory/"other.world.json";
    if (!other.save() || !e.load(other.output) || e.revision || !usage.update(e,nullptr,0) ||
        usage.size() || !e.selected.empty() || e.selectMeshInstances("oak")) return false;
    return e.load(directory/"instances.world.json") && usage.update(e,nullptr,0) &&
        usage.find("oak") && usage.find("oak")->meshInstances==3 && !e.dirty;
}
} // namespace

int mapAssetContracts(const std::filesystem::path& directory) {
    if (!budgetContract()) return 93;
    if (!instanceSelectionContract()) return 94;
    if (!mapReplacementContract(directory)) return 95;
    return 0;
}
} // namespace novacore::editor
