#pragma once
#include "document/ArrangeSelection.hpp"
#include "document/BuildingSelection.hpp"
#include "ui/EditorPanels.hpp"
#include "viewport/gizmos/TransformGizmo.hpp"
#include "viewport/MeshPlacement.hpp"
#include "novacore/world/WorldJson.hpp"
#include <limits>

namespace novacore::editor {
inline int arrangeContracts() {
    using namespace world;
    constexpr auto add=SelectionMode::Extend;
    const assets::StaticMeshBounds meshBounds{{1,0,0},{1,0.5F,2}};
    const auto bounds=[&](const WorldObject&){return &meshBounds;};
    const auto missing=[](const WorldObject&)->const assets::StaticMeshBounds*{return nullptr;};
    const auto bytes=[](const EditorSession& e) {
        std::string result;
        if (serializeWorldJson(e.doc,result)) return std::string{};
        return result;
    };
    EditorSession e;
    e.doc={kWorldMeshCollisionSchemaVersion,"plan",{
        {"a","Column",{0,2,2},WorldMeshInstance{"stone",{0,0,0},{2,1,1},true},"marble",3},
        {"b","Step",{3,0,2},WorldBox{{1,0.5F,2},true}},
        {"safe","Start",{},WorldMarker{"spawn"}},
        {"sky","Reference",{},WorldAssetReference{"sky"}},
    }};
    const auto original=bytes(e);
    if (original.empty()) return 551;
    const std::size_t all[]{0,1,2,3},first[]{0},second[]{1},bad[]{1,0};
    e.select("a");
    if (!e.selectGeometry(all,false)||e.selectionOrder()!=SelectionOrder{"b","a"}||
        e.selectGeometry(bad,false)||e.selected!="a"||e.history.size()) return 552;
    e.select("safe");
    if (e.selectGeometry(first,true)||e.selected!="safe") return 553;
    e.select("b",add);
    ArrangeSettings options;
    options.offset={4,0,0};
    if (planArrangement(e,options,bounds).ready()||!e.selectGeometry(first,false)||
        !e.selectGeometry(second,true)||e.selectionOrder()!=SelectionOrder{"b","a"}) return 554;
    if (planArrangement(e,options,missing).ready()) return 555;
    options.offset={};
    if (planArrangement(e,options,bounds).ready()) return 556;
    options.offset={10,0,0};
    options.yaw=45;
    if (planArrangement(e,options,bounds).ready()) return 557;
    options.yaw=90;
    options.copies=2;
    const auto next=e.nextId;
    const auto copies=planArrangement(e,options,bounds);
    if (!copies.ready()||copies.objects.size()!=4||e.nextId!=next||bytes(e)!=original||e.dirty) return 558;
    if (copies.objects[0].position.x!=10||copies.objects[0].position.z!=-1||
        std::get<WorldBox>(copies.objects[0].data).halfExtents.x!=2||
        std::get<WorldMeshInstance>(copies.objects[1].data).rotationDegrees.y!=90||
        !std::get<WorldMeshInstance>(copies.objects[1].data).blocksMovement.value_or(false)||
        copies.objects[1].textureAssetId!="marble"||copies.objects[1].textureTiling!=3) return 559;
    if (!copies.apply(e)||copies.apply(e)||e.history.size()!=1||e.selectionOrder().size()!=4||
        e.doc.objects.size()!=8||e.selected!=copies.objects.back().id) return 560;
    const auto expanded=bytes(e);
    e.undo();
    if (bytes(e)!=original||e.dirty||e.selectionOrder()!=SelectionOrder{"b","a"}) return 561;
    e.redo();
    if (expanded.empty()||bytes(e)!=expanded||e.cursor!=1) return 562;
    e.undo();
    options={};
    options.mode=ArrangeMode::Align;
    options.axis=0;
    options.edge=0;
    const auto aligned=planArrangement(e,options,bounds);
    // The active mesh's scaled local minimum is zero, the box center must be +1.
    if (!aligned.ready()||aligned.objects[0].position.x!=1||!aligned.apply(e)||e.selected!="a") return 563;
    e.undo();
    options.mode=ArrangeMode::Move;
    options.offset={0.37F,0,0};
    options.snapPivot=true;
    const auto moved=planArrangement(e,options,bounds);
    if (!moved.ready()||moved.objects.back().position.x!=0.25F) return 564;
    e.select("b");
    if (moved.apply(e)||e.dirty||bytes(e)!=original) return 565;
    options.offset.x=std::numeric_limits<float>::infinity();
    if (planArrangement(e,options,bounds).ready()) return 566;
    options.offset.x=2*kWorldCoordinateLimit;
    if (planArrangement(e,options,bounds).ready()) return 567;
    options={};options.offset={0,0,12};
    e.doc.objects[1].id="a-core";
    e.select("a");
    if (planArrangement(e,options,bounds).ready()) return 568;
    e.select("a-core",add);
    const auto building=planArrangement(e,options,bounds);
    if (!building.ready()||!building.apply(e)||!buildingParts(e.doc,*e.object())) return 569;
    e.projectMapSource="native";
    if (planArrangement(e,options,bounds).ready()||e.selectGeometry(all,false)||
        e.objectLimit()!=kWorldObjectLimit) return 570;
    // At a full playtest budget, no partial copies or ID allocation.
    EditorSession full;
    full.select("crate");
    full.doc.objects.resize(full.objectLimit());
    const auto id=full.nextId;
    if (full.room()||planArrangement(full,options,bounds).ready()||full.addMesh("stone",{})||
        full.appendObjects({{"","Box",{},WorldBox{}}},"test")) return 571;
    full.duplicateObject();
    full.addBox();
    if (full.nextId!=id||full.dirty||full.cursor||full.doc.objects.size()!=full.objectLimit()) return 572;

    // A hit on just the lintel should bring along the off-centre model, both
    // jambs and no unrelated object. Rotate from a box pivot using the actual
    // projected ring, not an angle injected into the document.
    EditorSession shop;
    shop.doc={kWorldMeshSchemaVersion,"linked",{
        {"shop","Store",{1,0,2},WorldMeshInstance{"house",{0,45,0}}},
        {"shop-core","Wall",{3,2,3},WorldBox{{4,2,1},true}},
        {"safe","Start",{},WorldMarker{"spawn"}},
        {"shop-core.extra","Unrelated",{2,3,7},WorldBox{}}
    }};
    shop.select("shop");
    if (!openPassage(shop,{true,2,2,1})) return 573;
    shop.select("safe");
    const std::size_t lintel[]{2,4};
    if (!shop.selectGeometry(lintel,false,true)||shop.selectionOrder().size()!=4||
        shop.selected!="shop-core.lintel"||shop.selectionRank("safe")||shop.selectionRank("shop-core.extra")) return 574;
    const auto order=shop.selectionOrder();
    const auto unturned=bytes(shop);
    const auto pivot=shop.object()->position;
    const Layout layout(1280,720);
    shop.gizmo.mode=GizmoMode::Rotate;
    shop.gizmo.local=true;
    render::RenderCamera3D camera;
    camera.position=pivot+math::Vec3{0,10,0}; camera.pitchDegrees=-90;
    const auto hit=placementOnPlane(camera,1280,720,640,360,pivot.y);
    if (!hit||math::length(*hit-pivot)>.001F||placementOnPlane(camera,1280,720,640,360,pivot.y+11)) return 575;
    const auto turn=[&] {
        // The projected gizmo radius is 75 logical pixels at this resolution.
        if (!hitGizmo(shop,camera,layout,640,285)||!shop.drag||shop.drag->constraint.increment!=90) return false;
        updateGizmo(shop,camera,layout,565,360);
        const auto& model=shop.doc.objects.front();
        return std::get<WorldMeshInstance>(model.data).rotationDegrees.y==135&&
            model.position.x==pivot.x+(2-pivot.z)&&model.position.z==pivot.z-(1-pivot.x)&&
            std::get<WorldBox>(shop.doc.objects[1].data).halfExtents.x==1;
    };
    if (!turn()) return 576;
    shop.finishDrag(true);
    if (shop.cursor!=1||bytes(shop)!=unturned||!turn()) return 577;
    shop.finishDrag(false);
    const auto turned=bytes(shop);
    if (shop.cursor!=2||shop.history.back().changes.size()!=4||turned==unturned) return 578;
    shop.undo();
    if (bytes(shop)!=unturned||shop.selectionOrder()!=order) return 579;
    shop.redo();
    if (bytes(shop)!=turned||shop.selectionOrder()!=order) return 580;
    options.yaw=90;
    const auto repeat=planArrangement(shop,options,bounds);
    if (!repeat.ready()||!repeat.apply(shop)||shop.cursor!=3||shop.selectionOrder().size()!=4) return 581;
    const auto linked=buildingParts(shop.doc,*shop.object());
    if (!linked||!linked->lintel||!linked->otherJamb||linked->model->id=="shop"||
        std::get<WorldMeshInstance>(linked->model->data).blocksMovement!=false) return 582;
    shop.undo();
    if (bytes(shop)!=turned||shop.selectionOrder()!=order) return 583;
    shop.select("safe",add);
    shop.select("shop-core.lintel",SelectionMode::Toggle);
    shop.select("shop-core.lintel",add);
    if (!hitGizmo(shop,camera,layout,640,285)||shop.drag||bytes(shop)!=turned||
        planArrangement(shop,options,bounds).ready()) return 584;
    return 0;
}
} // namespace novacore::editor
