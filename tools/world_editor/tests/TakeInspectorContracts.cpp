#include "workspaces/character/TakeInspector.hpp"
#include "workspaces/character/PoseTake.hpp"
#include "workspaces/character/CharacterWorkspace.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include <algorithm>
#include <cmath>

namespace novacore::editor {
bool takeInspectorContract() {
    animation::Skeleton rig;
    rig.name="Studio";
    rig.joints={{"Hip",-1,{}},{"Hand",0,{{0,1,0},{},{1,1,1}}}};
    PoseTake take(rig);
    auto pose=animation::makeBindPose(rig);
    if (!take.capture(pose)) return false;
    CharacterWorkspaceState state;
    StudioPanelState probes;
    probes.probe=true;
    auto& io=ImGui::GetIO();
    struct Restore { ImGuiIO& io; ImVec2 old; ~Restore() { io.DisplaySize=old; } } restore{io,io.DisplaySize};
    io.DisplaySize={640,1120};
    auto frame=[&] {
        ImGui::NewFrame();
        probes.probes.clear();
        ImGui::SetNextWindowPos({16,16});
        ImGui::SetNextWindowSize({208,1000});
        ImGui::Begin("##Take inspector test",nullptr,ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoSavedSettings);
        if (drawTakeKeys(take,rig,pose,1,state,probes)) take.sample(pose);
        ImGui::End();
        ImGui::Render();
    };
    auto click=[&](const char* id) {
        frame(); frame();
        const auto it=std::ranges::find(probes.probes,id,&StudioWidgetProbe::id);
        if (it==probes.probes.end()) return false;
        const auto r=it->logicalRect;
        if (r.x<16 || r.x+r.w>224 || r.w<=0 || r.h<=0) return false;
        io.AddMousePosEvent(r.x+r.w*0.5F,r.y+r.h*0.5F);
        frame();
        io.AddMouseButtonEvent(0,true);
        frame();
        io.AddMouseButtonEvent(0,false);
        frame();
        return true;
    };
    if (!click("take-joint-time") || take.frame()!=30 || !click("take-key") || !take.at(1,30) ||
        !click("take-turn.5") || pose.joints[1].rotation.z<=0 || !click("take-undo") ||
        pose.joints[1].rotation.z!=0 || !click("take-redo") || pose.joints[1].rotation.z<=0 ||
        !click("take-reset") || pose.joints[1].rotation.z!=0 || !click("take-delete") ||
        take.at(1,30) || !click("take-undo")) return false;
    io.AddMousePosEvent(-1,-1);
    frame();
    return take.at(1,30) && take.frame()==30 && pose.joints[0].translation.x==0;
}
} // namespace novacore::editor
