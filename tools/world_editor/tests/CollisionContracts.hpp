#pragma once
#include "document/CollisionFit.hpp"
#include "viewport/EditorViewport.hpp"
#include "viewport/gizmos/TransformGizmo.hpp"
#include "ui/EditorPanels.hpp"
#include "novacore/render/Renderer.hpp"
#include "novacore/world/WorldJson.hpp"

namespace novacore::editor {
inline int collisionContracts() {
    using namespace world;
    using collision::Shape;
    EditorSession e;
    e.doc={kWorldMeshSchemaVersion,"fit",{
        {"steps","Stairs",{1,0,2},WorldMeshInstance{"mesh",{0,90,0},{2,1,1}}},
        {"spawn","Spawn",{10,0,0},WorldMarker{"spawn"}}
    }};
    e.select("steps");
    const auto json=[&] {
        std::string bytes;
        if (serializeWorldJson(e.doc,bytes)) bytes.clear();
        return bytes;
    };
    const auto original=json();
    assets::GltfMeshData data;
    auto& p=data.primitives.emplace_back();
    // Two upward treads, a vertical riser and an unreferenced outlier.
    p.positions={{0,.2F,-1},{0,.2F,1},{1,.2F,1},{1,.2F,-1},
                 {1,.4F,-1},{1,.4F,1},{2,.4F,1},{2,.4F,-1},
                 {0,0,-1},{0,0,1},{100,100,100}};
    p.indices={0,1,2,0,2,3,4,5,6,4,6,7,0,8,9,0,9,1};
    const auto close=[](float a,float b){return std::abs(a-b)<.0001F;};
    if (!collision::apply(e,data,Shape::Treads)||e.doc.objects.size()!=4||
        e.doc.schemaVersion!=kWorldMeshCollisionSchemaVersion||e.cursor!=1||
        !group::customMesh(*e.object())||e.selectionOrder().size()!=3||e.selectionRank("spawn")) return 601;
    const auto stairs=json();
    auto parts=group::colliders(e.doc,*e.object());
    if (!parts[0]||!parts[1]||!close(parts[0]->position.z,1)||!close(parts[1]->position.z,-1)||
        !close(std::get<WorldBox>(parts[1]->data).halfExtents.z,1)) return 602;
    e.undo();
    if (json()!=original||e.dirty||e.selectionOrder()!=SelectionOrder{"steps"}) return 603;
    e.redo();
    e.gizmo.mode=GizmoMode::Select;
    Layout layout(1280,720);
    render::RenderCamera3D camera;
    camera.position={1,10,0};camera.pitchDegrees=-90;
    const auto view=frameFor(e,camera,layout,false);
    if (!view.worldBoxes.empty()||view.debugLines.size()!=24||view.debugRects.size()!=4) return 604;
    const auto& h=view.debugRects[1];
    if (!hitGizmo(e,camera,layout,h.x+h.width/2,h.y+h.height/2)||e.selected!="steps.collider.1") return 605;
    e.toggleCollision();
    if (e.setTexture("stone",1)||json()!=stairs) return 606;
    e.setValue(1,.125F);
    const auto edit=json();
    if (edit==stairs||!close(e.doc.objects.back().position.y,.2F)) return 607;
    e.select("steps");
    e.setValue(4,135);
    e.setMeshCollision(true);
    if (json()!=edit||e.cursor!=2) return 608;
    e.setValue(4,180);
    e.setValue(0,5);
    e.setValue(6,4);
    parts=group::colliders(e.doc,*e.object());
    if (!parts[0]||!parts[1]||!close(parts[0]->position.y,.125F)||!close(parts[0]->position.x,3)||
        !close(parts[1]->position.x,-1)||!close(std::get<WorldBox>(parts[1]->data).halfExtents.x,2)) return 609;
    const auto moved=json();
    e.duplicateObject();
    if (e.doc.objects.size()!=7||e.selectionOrder().size()!=3||!group::hasColliders(e.doc,*e.object())) return 610;
    e.deleteObject();
    if (json()!=moved||!e.selectionOrder().empty()) return 611;
    e.undo();e.undo();
    if (json()!=moved||e.selected!="steps") return 612;
    if (!collision::apply(e,data,Shape::Box)||e.doc.objects.size()!=3||e.selectionOrder().size()!=2) return 613;
    e.undo();
    if (json()!=moved||e.selectionOrder().size()!=3) return 614;
    e.select("steps.collider.1"); e.deleteObject();
    if (e.selectionOrder().size()!=2||e.selected!="steps") return 615;
    if (!collision::apply(e,data,Shape::Box)||e.doc.objects.size()!=3||!findWorldObject(e.doc,"steps.collider.1")) return 616;
    e.undo();e.undo();
    if (json()!=moved) return 617;
    e.select("steps");
    p.indices.push_back(90);
    if (collision::apply(e,data,Shape::Treads)||json()!=moved) return 618;
    p.indices.pop_back();
    EditorSession full;
    full.doc={kWorldMeshSchemaVersion,"full",{{"model","Model",{},WorldMeshInstance{"mesh"}}}};
    full.select("model");
    full.doc.objects.resize(full.objectLimit()-1);
    if (collision::apply(full,data,Shape::Treads)||full.cursor||full.dirty||full.room()!=1) return 619;
    full.doc.objects.resize(1);
    full.doc.objects.push_back({"model.collider.2","Ordinary",{},WorldBox{}});
    if (collision::apply(full,data,Shape::Box)||full.cursor||group::colliderModel(full.doc,full.doc.objects.back())) return 620;
    return 0;
}
} // namespace novacore::editor
