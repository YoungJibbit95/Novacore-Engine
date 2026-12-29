#pragma once
#include "document/CostSelection.hpp"
#include "document/MeshReplacement.hpp"
#include "novacore/assets/AssetManifest.hpp"

namespace novacore::editor {
inline int costSelectionContracts() {
    using namespace world;
    EditorSession e;
    e.doc={kWorldMeshCollisionSchemaVersion,"market",{
        {"asm.Market.1.p0","Canopy",{2,3,4},WorldMeshInstance{"silk",{0,90,0},{2,3,4},false},"linen",2},
        {"asm.Market.1.p0.collider.1","Post",{2,1,4},WorldBox{{.1F,1,.1F},true}},
        {"asm.Market.1.p1","Lamp",{3,2,4},WorldMeshInstance{"brass"},"gold",4},
        {"asm.Market.1.p2","Canopy | asm Red 1 0 3 4",{4,3,4},WorldMeshInstance{"silk"}},
        {"asm.Market.10.p0","Other stall",{8,3,4},WorldMeshInstance{"silk"}},
        {"shop","Store",{1,2,3},WorldMeshInstance{"silk"}},
        {"shop-core","Wall",{0,1,3},WorldBox{}},
        {"shop-core.lintel","Lintel",{1,3,3},WorldBox{}},
        {"shop-core.jamb","Jamb",{2,1,3},WorldBox{}},
        {"spawn","Spawn",{},WorldMarker{"spawn"}},
        {"box-10","Meadow box-10 1x1 D1 S41",{},WorldMeshInstance{"grass"}},
        {"box-11","Meadow box-10 1x1 D1 S41",{1,0,1},WorldMeshInstance{"leaf"}}
    }};
    const auto bytes=[](const WorldDocument& doc) {
        std::string json;
        if (serializeWorldJson(doc,json)) return std::string{};
        return json;
    };
    const auto initial=bytes(e.doc);
    if (initial.empty()||!cost::selectGroup(e,"asm.Market.1.p0.collider.1")||
        e.selected!="asm.Market.1.p0"||e.selectionOrder().size()!=4||!e.selectionRank("asm.Market.1.p1")||
        e.selectionRank("asm.Market.10.p0")) return 851;
    const auto order=e.selectionOrder();
    MeshReplacement swap;
    if (swap.prepare(e,"silk","silk")||swap.prepare(e,"low","missing")||swap.prepare(e,"bad/id","silk")||
        !swap.prepare(e,"low","silk")||swap.changes().size()!=2||swap.skipped()!=2||swap.overrides()!=1||
        !e.history.empty()||bytes(e.doc)!=initial) return 852;
    assets::AssetManifest catalog;
    assets::AssetRecord model;
    model.kind=assets::AssetKind::Mesh;
    model.id="silk";
    if (!catalog.addRecord(model)||swap.commit(e,catalog,MovementChoice::KeepBlockingState)) return 853;
    model.id="low";
    model.tags={"collision-box"};
    if (!catalog.addRecord(model)||swap.movementImpact(catalog).changed!=1||
        swap.commit(e,catalog,MovementChoice::Unreviewed)||!e.history.empty()||bytes(e.doc)!=initial) return 854;
    auto expected=e.doc;
    for (auto i:{0,3}) {
        auto& mesh=std::get<WorldMeshInstance>(expected.objects[i].data);
        mesh.assetId="low";
        mesh.blocksMovement=false;
    }
    if (!swap.commit(e,catalog,MovementChoice::KeepBlockingState)||e.cursor!=1||e.history.size()!=1||
        e.history[0].changes.size()!=2||bytes(e.doc)!=bytes(expected)||e.selectionOrder()!=order) return 855;
    EditorSession restored;
    if (deserializeWorldJson(bytes(e.doc),restored.doc)||
        group::colliderModel(restored.doc,restored.doc.objects[1])!=&restored.doc.objects[0]||
        !cost::selectGroup(restored,"asm.Market.1.p0")||restored.selectionOrder()!=order) return 856;
    assembly::Settings settings;
    std::vector<std::size_t> members;
    if (!assembly::selected(restored,"Market",settings,members).empty()||members.size()!=4) return 857;
    e.undo();
    if (e.dirty||e.cursor||bytes(e.doc)!=initial||e.selectionOrder()!=order) return 858;
    e.redo();
    if (bytes(e.doc)!=bytes(expected)||e.selectionOrder()!=order) return 859;
    e.undo();
    if (!cost::selectGroup(e,"shop-core.jamb")||e.selected!="shop"||e.selectionOrder().size()!=4||
        !e.selectionRank("shop-core")||!e.selectionRank("shop-core.lintel")) return 860;
    if (!cost::selectGroup(e,"box-10")||e.selected!="box-10"||e.selectionOrder().size()!=2||
        !e.selectionRank("box-11")||cost::selectGroup(e,"spawn")) return 861;
    cost::Report view;
    view.items={{3,"asm.Market.1.p2","silk",90,{}},{2,"asm.Market.1.p1","brass",60,{}},
                {0,"asm.Market.1.p0","silk",20,{}}};
    e.select("asm.Market.1.p0.collider.1");
    if (!cost::selectInstances(e,"silk",&view)||e.selected!="asm.Market.1.p2"||
        e.selectionOrder().size()!=3||!e.selectionRank("asm.Market.1.p0.collider.1")||
        e.selectionRank("asm.Market.1.p1")||e.selectionRank("asm.Market.10.p0")) return 862;
    const auto version=e.selectionVersion();
    view.items.back().row=4;
    if (cost::selectInstances(e,"silk",&view)||cost::selectInstances(e,"absent")||
        e.selectionVersion()!=version||!swap.prepare(e,"low","silk")) return 863;
    if (!cost::selectInstances(e,"silk")||e.selected!="asm.Market.1.p2"||e.selectionOrder().size()!=8||
        !e.selectionRank("shop-core.lintel")||!e.selectionRank("asm.Market.10.p0")||
        swap.commit(e)||e.history.size()!=1||e.cursor||bytes(e.doc)!=initial) return 864;
    e.redo();
    if (bytes(e.doc)!=bytes(expected)) return 865;
    return 0;
}
} // namespace novacore::editor
