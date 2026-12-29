#include "document/BuildingSelection.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

namespace novacore::editor {
namespace {
using world::WorldBox;
using world::WorldMeshInstance;
constexpr std::string_view coreSuffix="-core", lintelSuffix="-core.lintel", jambSuffix="-core.jamb";

bool blocking(const WorldObject* object) {
    const auto* box=object?std::get_if<WorldBox>(&object->data):nullptr;
    return box && box->blocksMovement;
}
ObjectDelta replacement(const WorldDocument& doc,const WorldObject& before,WorldObject after) {
    return {static_cast<std::size_t>(&before-doc.objects.data()),before,std::move(after)};
}
std::optional<BuildingParts> activeBuilding(EditorSession& editor) {
    if (!buildingEditable(editor)) return {};
    const auto* active=editor.object();
    return active?buildingParts(editor.doc,*active,editor.projectLinks()):std::nullopt;
}
}

bool buildingEditable(const EditorSession& e) {
    return !e.drag && !e.numericRow && !e.pendingMesh && !e.wall.active &&
        !e.projectMapSource && e.request==FileRequest::None;
}

std::optional<BuildingParts> buildingParts(const WorldDocument& doc,const WorldObject& active,const BodyLinks* project) {
    const auto* model=&active;
    if (!std::holds_alternative<WorldMeshInstance>(active.data)) {
        if (!blocking(&active)) return {};
        const std::string_view id=active.id;
        for (auto suffix:{coreSuffix,lintelSuffix,jambSuffix})
            if (id.ends_with(suffix)) {
                model=world::findWorldObject(doc,id.substr(0,id.size()-suffix.size()));
                break;
            }
        if (!model || !std::holds_alternative<WorldMeshInstance>(model->data)) return {};
    }
    const auto* core=world::findWorldObject(doc,model->id+"-core");
    if (!blocking(core)) return {};
    const auto* lintel=world::findWorldObject(doc,core->id+".lintel");
    const auto* jamb=world::findWorldObject(doc,core->id+".jamb");
    if ((lintel || jamb) && !(blocking(lintel) && blocking(jamb))) return {};
    // The facade tool edits a fixed set of pieces. Defer to group tools
    // when any piece has been released/reassigned or the model has extras.
    for (const auto* part:{core,lintel,jamb})
        if (part&&(body::marked(*part)||!body::owner(*part,project).empty())) return {};
    for (const auto& part:doc.objects)
        if (body::owner(part,project)==model->id) return {};
    return BuildingParts{model,core,lintel,jamb};
}

void selectBuilding(EditorSession& editor,const BuildingParts& parts) {
    if (!buildingEditable(editor)) return;
    editor.select(parts.core->id);
    if (parts.lintel) {
        editor.select(parts.lintel->id,SelectionMode::Extend);
        editor.select(parts.otherJamb->id,SelectionMode::Extend);
    }
    editor.select(parts.model->id,SelectionMode::Extend);
    editor.status="Building selected. Move with Position or the translation gizmo.";
}

bool transformBuilding(EditorSession& editor,int turn,float factor) {
    const auto parts=activeBuilding(editor);
    if (!parts || turn < -1 || turn > 1 || !std::isfinite(factor) || factor<=0 ||
        (!turn && factor==1)) return false;
    auto model=*parts->model;
    auto& mesh=std::get<WorldMeshInstance>(model.data);
    // Yaw is the outermost rotation in T * Ry * Rx * Rz * S. Quarter
    // turns keep world boxes exact, even for an off-centre mesh origin.
    if (turn) mesh.rotationDegrees.y=std::remainder(mesh.rotationDegrees.y+90.F*turn,360.F);
    mesh.scale=mesh.scale*factor;
    if (!editor.valid(model)) return false;
    const auto pivot=model.position;
    std::vector<ObjectDelta> changes;
    changes.push_back(replacement(editor.doc,*parts->model,std::move(model)));
    for (const auto* part:{parts->core,parts->lintel,parts->otherJamb}) {
        if (!part) continue;
        auto next=*part;
        auto offset=(part->position-pivot)*factor;
        auto& half=std::get<WorldBox>(next.data).halfExtents;
        half=half*factor;
        if (turn) {
            offset={turn*offset.z,offset.y,-turn*offset.x};
            std::swap(half.x,half.z);
        }
        next.position=pivot+offset;
        if (!editor.valid(next)) return false;
        changes.push_back(replacement(editor.doc,*part,std::move(next)));
    }
    if (factor<1 && parts->lintel) {
        // Individual edits can move either jamb independently of the lintel.
        // Test the final rounded inner faces, including unequal floor levels.
        const auto& a=*changes[1].after;
        const auto& top=*changes[2].after;
        const auto& b=*changes[3].after;
        const auto ha=std::get<WorldBox>(a.data).halfExtents;
        const auto hb=std::get<WorldBox>(b.data).halfExtents;
        const auto ht=std::get<WorldBox>(top.data).halfExtents;
        const float gapX=std::abs(a.position.x-b.position.x)-ha.x-hb.x;
        const float gapZ=std::abs(a.position.z-b.position.z)-ha.z-hb.z;
        const float floor=std::max(a.position.y-ha.y,b.position.y-hb.y);
        if (std::max(gapX,gapZ)<.9F || top.position.y-ht.y-floor<1.9F) {
            editor.status="Scaling would close the passage. Keep 0.90 x 1.90 m clear.";
            return false;
        }
    }
    editor.commitChanges(std::move(changes),editor.selected,"BUILDING TRANSFORMED",editor.doc.schemaVersion);
    return true;
}

bool openPassage(EditorSession& editor,Passage cut) {
    const auto parts=activeBuilding(editor);
    if (!parts || parts->lintel) return false;
    const auto& core=*parts->core;
    const auto h=std::get<WorldBox>(core.data).halfExtents;
    const float span=cut.alongZ?h.x:h.z;
    const float left=cut.offset-cut.width*.5F,right=cut.offset+cut.width*.5F;
    if (!(cut.width>=.9F && cut.height>=1.9F && cut.height<=2*h.y-.05F &&
          left>=-span+.05F && right<=span-.05F)) {
        editor.status="Allow 0.90 x 1.90 m clearance and 0.05 m on both sides and above.";
        return false;
    }
    if (editor.room()<2) {
        editor.status="No room for two additional parts.";
        return false;
    }
    // A deep building core may span many metres. Preserve its full depth
    // and original surface, including when a door is off the centre line.
    auto piece=[&](std::string_view suffix,float a,float b,float bottom) {
        auto object=core;
        object.id+=suffix;
        auto& half=std::get<WorldBox>(object.data).halfExtents;
        (cut.alongZ?half.x:half.z)=(b-a)*.5F;
        (cut.alongZ?object.position.x:object.position.z)+=(a+b)*.5F;
        half.y-=bottom*.5F;
        object.position.y+=bottom*.5F;
        return object;
    };
    auto first=piece("",-span,left,0);
    auto lintel=piece(".lintel",left,right,cut.height);
    auto other=piece(".jamb",right,span,0);
    auto model=*parts->model;
    std::get<WorldMeshInstance>(model.data).blocksMovement=false;
    if (!editor.valid(first) || !editor.valid(lintel) || !editor.valid(other) || !editor.valid(model)) return false;
    const auto n=editor.doc.objects.size();
    std::vector<ObjectDelta> changes;
    changes.push_back(replacement(editor.doc,*parts->model,std::move(model)));
    changes.push_back(replacement(editor.doc,core,std::move(first)));
    changes.push_back({n,{},std::move(lintel)});
    changes.push_back({n+1,{},std::move(other)});
    SelectionOrder group{core.id,core.id+".lintel",core.id+".jamb",parts->model->id};
    editor.commitOrdered(std::move(changes),std::move(group),
        "CORE OPENED / Check the visible mesh and playtest the passage.",world::kWorldMeshCollisionSchemaVersion);
    return true;
}
} // namespace novacore::editor
