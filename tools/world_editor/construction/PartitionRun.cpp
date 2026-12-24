#include "construction/PartitionRun.hpp"
#include "document/EditorSession.hpp"
#include <cmath>
#include <utility>

namespace novacore::editor {
namespace {
using math::Vec3;
float snapped(float value,float grid) { return std::round(value/grid)*grid; }

const char* append(PartitionRun& run,bool x,float distance) {
    if (!run.extendible()) return "Finish this run before adding more.";
    if (run.editing>=0) return "Choose Continue drawing in the Inspector first.";
    if (!run.origin) return "Choose a start point first.";
    if (!(run.grid>=0.01F && run.grid<=10)) return "Choose a valid grid.";
    run.spans[run.count++]={x,snapped(distance,run.grid),run.next};
    run.next={};
    run.editing=-1;
    return nullptr;
}

const char* addPoint(PartitionRun& run,Vec3 point) {
    if (!std::isfinite(point.y) || !(std::abs(point.x)<=world::kWorldCoordinateLimit) ||
        !(std::abs(point.z)<=world::kWorldCoordinateLimit)) return "Choose a point inside the world.";
    if (!(run.grid>=0.01F && run.grid<=10)) return "Choose a valid grid.";
    if (!run.origin) {
        run.origin=Vec3{snapped(point.x,run.grid),run.baseY,snapped(point.z,run.grid)};
        return nullptr;
    }
    const auto fixed=runGeometry(run);
    if (fixed.error) return fixed.error;
    const auto delta=point-fixed.end;
    const bool x=run.axis==RunAxis::X ||
        (run.axis==RunAxis::Dominant && std::abs(delta.x)>=std::abs(delta.z));
    return append(run,x,x?delta.x:delta.z);
}

template<class Update>
bool tryDraft(EditorSession& editor,Update update) {
    if (!editor.wall.active || !editor.wall.run || editor.drag) return false;
    auto draft=*editor.wall.run;
    if (auto error=update(draft)) { editor.status=error; return false; }
    const auto result=runGeometry(draft,editor.doc.objects.size());
    if (result.error) { editor.status=result.error; return false; }
    editor.wall.run=draft;
    editor.wall.hover.reset();
    editor.status=draft.count?"DRAFT UPDATED / PLACE IN INSPECTOR":"START SET / CLICK END";
    return true;
}
}

RunGeometry hoverGeometry(const PartitionRun& run,Vec3 point,std::size_t existing) {
    auto draft=run;
    if (auto error=addPoint(draft,point)) {
        RunGeometry result;
        result.error=error;
        return result;
    }
    return runGeometry(draft,existing);
}

bool beginRun(EditorSession& editor,bool stairs) {
    if (editor.drag || editor.numericRow || editor.projectMapSource) {
        editor.status="Finish editing and open a World JSON document.";
        return false;
    }
    editor.pendingMesh.reset();
    editor.wall.leave();
    editor.wall.active=true;
    editor.wall.room=false;
    auto& run=editor.wall.run.emplace();
    run.stairs=stairs;
    if (editor.placement.gridStep>=0.01F && editor.placement.gridStep<=10)
        run.grid=editor.placement.gridStep;
    editor.status="DRAFT / CLICK START OR SET COORDINATES IN INSPECTOR";
    return true;
}
bool addRunPoint(EditorSession& editor,Vec3 point) {
    return tryDraft(editor,[&](PartitionRun& draft) { return addPoint(draft,point); });
}
bool extendRun(EditorSession& editor,bool alongX,float distance) {
    return tryDraft(editor,[&](PartitionRun& draft) { return append(draft,alongX,distance); });
}
void backRun(EditorSession& editor) {
    if (!editor.wall.run) return;
    auto& run=*editor.wall.run;
    if (run.count && run.count<=run.maxSpans) run.next=run.spans[--run.count].opening;
    else run.clearPath();
    run.editing=-1;
    editor.wall.hover.reset();
    editor.status=run.origin?"LAST SPAN REMOVED":"CHOOSE A START POINT";
}
bool placeRun(EditorSession& editor) {
    if (!editor.wall.active || !editor.wall.run || editor.drag || editor.projectMapSource) return false;
    const auto& run=*editor.wall.run;
    const auto result=runGeometry(run,editor.doc.objects.size());
    if (!result.ready()) {
        editor.status=result.error?result.error:"Draw a complete span first.";
        return false;
    }
    std::vector<world::WorldObject> batch;
    batch.reserve(result.count);
    for (std::size_t i=0;i<result.count;++i) {
        const auto& part=result.boxes[i];
        batch.push_back({{},std::string(part.name),part.center,world::WorldBox{part.half,run.blocking},
                         editor.wall.runTexture,editor.wall.runTiling});
    }
    if (!editor.appendObjects(std::move(batch),run.stairs?"STAIR FLIGHT PLACED":"PARTITION PLACED",
                              EditorSession::BatchSelection::All)) return false;
    editor.wall.leave();
    return true;
}
} // namespace novacore::editor
