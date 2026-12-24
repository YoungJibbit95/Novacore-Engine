#include "ui/studio/StudioConstruction.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "document/EditorSession.hpp"
#include "imgui.h"
#include <algorithm>

namespace novacore::editor {
bool studioConstructionContract() {
    auto& io=ImGui::GetIO();
    const auto previous=io.DisplaySize;
    io.DisplaySize={640,1500};
    struct Restore { ImGuiIO& io; ImVec2 size; ~Restore() { io.DisplaySize=size; } } restore{io,previous};
    EditorSession e;
    StudioPanelState state;
    state.probe=true;
    const auto frame=[&]() {
        ImGui::NewFrame();
        state.probes.clear();
        ImGui::SetNextWindowPos({12,12});
        ImGui::SetNextWindowSize({208,1460});
        ImGui::Begin("##Construction contract",nullptr,ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoDocking);
        drawConstructionInspector(e,state);
        ImGui::End();
        ImGui::Render();
    };
    const auto click=[&](const char* id) {
        frame(); frame();
        const auto it=std::ranges::find(state.probes,id,&StudioWidgetProbe::id);
        if (it==state.probes.end()) return false;
        const auto r=it->logicalRect;
        if (r.x<12 || r.x+r.w>220 || r.w<=0 || r.h<=0) return false;
        io.AddMousePosEvent(r.x+r.w*0.5F,r.y+r.h*0.5F);
        frame();
        io.AddMouseButtonEvent(0,true);
        frame();
        io.AddMouseButtonEvent(0,false);
        frame();
        return true;
    };
    if (!beginRun(e,false) || !click("run-place") || !e.wall.run || e.dirty) return false;
    if (!click("run-origin") || !e.wall.run->origin || !click("run-plus-x") ||
        e.wall.run->count!=1 || !click("run-back") || e.wall.run->count) return false;
    if (!click("run-plus-z") || !click("run-cancel") || e.wall.active || e.dirty || !e.history.empty()) return false;
    if (!beginRun(e,true) || !wallClick(e,{1,0,1}) || !wallClick(e,{1,0,5}) ||
        !click("run-collision") || e.wall.run->blocking || !click("run-place")) return false;
    io.AddMousePosEvent(-1,-1);
    frame();
    return !e.wall.active && e.history.size()==1 && e.selectionOrder().size()==8 &&
           e.object() && !std::get<world::WorldBox>(e.object()->data).blocksMovement;
}
} // namespace novacore::editor
