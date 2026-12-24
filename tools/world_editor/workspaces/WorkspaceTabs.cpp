#include "workspaces/WorkspaceTabs.hpp"
#include "ui/studio/StudioDockLayout.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioTheme.hpp"
#include "imgui.h"
#include "imgui_internal.h"
#include <string>

namespace novacore::editor {
namespace {
void workspaceIcon(Workspace id) {
    if (!ImGui::IsItemVisible()) return;
    const auto min=ImGui::GetItemRectMin(),max=ImGui::GetItemRectMax();
    const float x=min.x+12,y=(min.y+max.y)*.5F;
    const auto color=ImGui::GetColorU32(workspaceAccent(id));
    auto* draw=ImGui::GetWindowDrawList();
    const auto* bar=ImGui::GetCurrentTabBar();
    draw->PushClipRect({bar->ScrollingRectMinX,min.y},{bar->ScrollingRectMaxX,max.y},true);
    const auto line=[&](float x1,float y1,float x2,float y2) {
        draw->AddLine({x+x1,y+y1},{x+x2,y+y2},color,1.3F);
    };
    switch (id) {
    case Workspace::World:
        line(0,-6,6,-3); line(6,-3,6,3); line(6,3,0,6); line(0,6,-6,3);
        line(-6,3,-6,-3); line(-6,-3,0,-6); line(-6,-3,0,0); line(0,0,6,-3); line(0,0,0,6);
        break;
    case Workspace::Character:
        draw->AddCircle({x,y-3},2.7F,color,12,1.3F);
        draw->PathArcTo({x,y+6},5.F,3.14159F,6.28318F,12);
        draw->PathStroke(color,ImDrawFlags_None,1.3F); line(-5,6,5,6);
        break;
    case Workspace::Animation:
        line(-4,4,0,-3); line(0,-3,5,2);
        for (const ImVec2 joint:{ImVec2{x-4,y+4},ImVec2{x,y-3},ImVec2{x+5,y+2}})
            draw->AddCircleFilled(joint,2.F,color,8);
        break;
    case Workspace::Content:
        line(-6,-3,-2,-3); line(-2,-3,0,-1); line(0,-1,6,-1); line(6,-1,6,5);
        line(6,5,-6,5); line(-6,5,-6,-3);
        break;
    case Workspace::Diagnostics:
        draw->AddRect({x-6,y-5},{x+6,y+5},color,1.F);
        line(-5,1,-2,1); line(-2,1,0,-2); line(0,-2,2,2); line(2,2,5,-1);
        break;
    }
    draw->PopClipRect();
}
}
void drawWorkspaceTabs(WorkspaceState& workspace,StudioPanelState& probes,bool enabled) {
    const auto flags=ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoResize|
        ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoScrollbar|ImGuiWindowFlags_NoSavedSettings|
        ImGuiWindowFlags_NoDocking;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,{8,3});
    const bool visible=ImGui::BeginViewportSideBar("##studio-workspaces",ImGui::GetMainViewport(),
        ImGuiDir_Up,ImGui::GetFrameHeight()+8.0F,flags);
    if (visible) {
        ImGui::BeginDisabled(!enabled);
        studioRibbon(workspace.active,0.48F);
        bool showPlan=false;
        const auto font=ImGui::GetFontSize();
        const auto width=ImGui::GetContentRegionAvail().x;
        const bool compact=width<font*63;
        ImGui::PushFont(studioHeading());
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,{compact?19.F:24.F,5});
        if (ImGui::BeginTabBar("##workspace-tabs",ImGuiTabBarFlags_FittingPolicyScroll|ImGuiTabBarFlags_DrawSelectedOverline)) {
            bool toggle=false;
            if (workspace.firstPersonAvailable) {
                ImGui::PushStyleColor(ImGuiCol_Text,workspaceAccent(Workspace::Animation));
                toggle=ImGui::TabItemButton(workspace.firstPerson?"Body rig":compact?"FPV":"First Person",
                                           ImGuiTabItemFlags_Leading);
                ImGui::PopStyleColor();
                probeStudioWidget(probes,"workspace.first-person");
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("Switch rigs. Each keeps its own pose and camera.");
            }
            for (const auto& item:supportedWorkspaces) {
                const auto tabFlags=workspace.initialSelection&&item.id==workspace.active?
                    ImGuiTabItemFlags_SetSelected:ImGuiTabItemFlags_None;
                constexpr std::array shortNames{"World","Character","Animation","Engine","Assets"};
                const auto* label=compact?shortNames[static_cast<std::size_t>(item.id)]:item.label.data();
                const auto title=std::string(label)+"###workspace-"+std::string(item.key);
                const auto accent=workspaceAccent(item.id);
                ImGui::PushStyleColor(ImGuiCol_TabSelectedOverline,accent);
                ImGui::PushStyleColor(ImGuiCol_TabSelected,ImVec4{0.06F+accent.x*.18F,
                    0.07F+accent.y*.18F,0.10F+accent.z*.18F,1});
                const bool open=ImGui::BeginTabItem(title.c_str(),nullptr,tabFlags);
                ImGui::PopStyleColor(2);
                probeStudioWidget(probes,"workspace."+std::string(item.key));
                workspaceIcon(item.id);
                if (open) {
                    if (!workspace.initialSelection) (void)workspace.select(item.id,!enabled);
                    ImGui::EndTabItem();
                } else if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
                    // ImGui's overlap-aware tab needs a prior hover frame for
                    // its normal press. These fixed tabs have no close or
                    // reorder controls. Accept a move and press in one frame,
                    // still using the item's hit, popup and disabled checks.
                    ImGui::TabBarQueueFocus(ImGui::GetCurrentTabBar(),title.c_str());
                }
            }
            showPlan=ImGui::TabItemButton(compact?"Plan":"Planned workspaces",ImGuiTabItemFlags_Trailing);
            ImGui::EndTabBar();
            workspace.initialSelection=toggle;
            if (toggle) {
                workspace.active=Workspace::Animation;
                workspace.firstPerson=!workspace.firstPerson;
            } else if (workspace.active!=Workspace::Animation) workspace.firstPerson=false;
        }
        ImGui::PopStyleVar();
        ImGui::PopFont();
        if (showPlan) ImGui::OpenPopup("##planned-workspaces");
        if (ImGui::BeginPopup("##planned-workspaces")) {
            ImGui::TextDisabled("Roadmap - not available for editing");
            for (const auto* label:plannedWorkspaces) ImGui::TextUnformatted(label);
            ImGui::EndPopup();
        }
        ImGui::EndDisabled();
        keepAliveWorkspaceDocks(workspace.active);
    }
    ImGui::End();
    ImGui::PopStyleVar();
}
}
