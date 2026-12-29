#pragma once
#include "document/ArrangeSelection.hpp"
#include "novacore/world/WorldJson.hpp"

namespace novacore::editor {
inline int kitPlacementContracts(const std::filesystem::path& temp) {
    using namespace world;
    const auto source=std::make_shared<const WorldDocument>(WorldDocument{kWorldMeshCollisionSchemaVersion,"Landing",{
        {"steps.collider.2","Upper",{2,.25F,1},WorldBox{{.5F,.25F,1}}},
        {"steps.collider.1","Lower",{1,.125F,1},WorldBox{{.5F,.125F,1}}},
        {"facade-core","Core",{0,1,1},WorldBox{{.5F,1,1}},"brick",2},
        {"facade","Facade",{0,1,1},WorldMeshInstance{"wall"}},
        {"steps","Steps",{},WorldMeshInstance{"steps",{0,45,0},{1,1,1},false}}
    }});
    const assets::StaticMeshBounds mesh{{0,.5F,0},{1,.5F,1}};
    const auto bounds=[&](const WorldObject&) { return &mesh; };
    const auto bytes=[](const EditorSession& e) {
        std::string result;
        if (serializeWorldJson(e.doc,result)) result.clear();
        return result;
    };
    EditorSession e;
    e.doc={kWorldSchemaVersion,"target",{
        {"steps","Unrelated",{},WorldMarker{"spawn"}},
        {"box-1.collider.1","Reserved",{},WorldBox{}}
    }};
    e.select("steps");
    ArrangeSettings s;
    s.offset={-5,0,1};
    const auto initial=bytes(e);
    auto plan=planArrangement(e,s,bounds,source);
    if (!plan.ready()||e.nextId!=1||e.dirty||!plan.apply(e)||plan.apply(e)||
        e.doc.schemaVersion!=kWorldMeshCollisionSchemaVersion||e.history.size()!=1) return 751;
    const auto first=e.selected;
    const auto once=bytes(e);
    if (first=="steps"||first=="box-1"||!group::hasColliders(e.doc,*e.object())||
        !findWorldObject(e.doc,plan.objects[3].id+"-core")||plan.objects[2].textureAssetId!="brick"||
        planArrangement(e,s,bounds,source).ready()) return 752;
    e.undo();
    if (bytes(e)!=initial||e.dirty||e.selected!="steps") return 753;
    e.redo();
    s.offset={5.12F,1.1F,2};
    s.snapPivot=true;
    s.yaw=90;
    plan=planArrangement(e,s,bounds,source);
    if (!plan.ready()||plan.objects[0].position.x!=6||plan.objects[0].position.z!=0||
        std::get<WorldBox>(plan.objects[0].data).halfExtents.x!=1||
        plan.objects.back().position.y!=1||!plan.apply(e)) return 754;
    const auto second=e.selected;
    const auto twice=bytes(e);
    if (second==first||twice.empty()||e.cursor!=2||e.selectionOrder().size()!=5||
        !findWorldObject(e.doc,second+".collider.2")||!findWorldObject(e.doc,first+".collider.2")) return 755;
    e.undo();
    const auto next=e.nextId;
    const auto missing=[](const WorldObject&)->const assets::StaticMeshBounds* { return nullptr; };
    if (bytes(e)!=once||e.selected!=first||planArrangement(e,s,missing,source).ready()) return 756;
    s.yaw=30;
    if (planArrangement(e,s,bounds,source).ready()||e.cursor!=1||e.history.size()!=2||e.nextId!=next) return 757;
    e.redo();
    e.output=temp/"placed.world.json";
    if (bytes(e)!=twice||!e.save()||!e.load(e.output)||bytes(e)!=twice) return 758;
    e.select(second);
    e.setValue(0,7);
    if (findWorldObject(e.doc,second+".collider.2")->position.x!=8||
        findWorldObject(e.doc,first+".collider.2")->position.x!=-3) return 759;
    e.undo();
    if (bytes(e)!=twice) return 760;
    s.yaw=90;
    s.pivot=ArrangePivot::Base;
    s.offset={15,2,10};
    e.doc.objects.resize(e.objectLimit()-source->objects.size());
    const auto exact=planArrangement(e,s,bounds,source);
    if (!exact.ready()||exact.previewBounds.low.y!=2) return 761;
    e.doc.objects.emplace_back();
    const auto blocked=planArrangement(e,s,bounds,source);
    if (blocked.ready()||blocked.error!=objectBudgetError(5,4)||exact.apply(e)||e.cursor||e.history.size()!=1) return 762;
    return 0;
}
} // namespace novacore::editor
