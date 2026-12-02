#include "workspaces/WorkspaceTabs.hpp"
#include "ui/studio/StudioDockLayout.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include "imgui_internal.h"
#include <string>

namespace novacore::editor {
void drawWorkspaceTabs(WorkspaceState& workspace,StudioPanelState& probes,bool enabled) {
    const auto flags=ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoResize|
        ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoScrollbar|ImGuiWindowFlags_NoSavedSettings|
        ImGuiWindowFlags_NoDocking;
    const bool visible=ImGui::BeginViewportSideBar("##studio-workspaces",ImGui::GetMainViewport(),
        ImGuiDir_Up,ImGui::GetFrameHeight()+8.0F,flags);
    if (visible) {
        ImGui::BeginDisabled(!enabled);
        bool showPlan=false;
        if (ImGui::BeginTabBar("##workspace-tabs",ImGuiTabBarFlags_FittingPolicyScroll)) {
            for (const auto& item:supportedWorkspaces) {
                const auto tabFlags=workspace.initialSelection&&item.id==workspace.active?
                    ImGuiTabItemFlags_SetSelected:ImGuiTabItemFlags_None;
                const bool open=ImGui::BeginTabItem(item.label.data(),nullptr,tabFlags);
                probeStudioWidget(probes,"workspace."+std::string(item.key));
                if (open) {
                    if (!workspace.initialSelection) (void)workspace.select(item.id,!enabled);
                    ImGui::EndTabItem();
                } else if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
                    // ImGui's overlap-aware tab needs a prior hover frame for
                    // its normal press. These fixed tabs have no close or
                    // reorder controls. Accept a move and press in one frame,
                    // still using the item's hit, popup and disabled checks.
                    ImGui::TabBarQueueFocus(ImGui::GetCurrentTabBar(),item.label.data());
                }
            }
            showPlan=ImGui::TabItemButton("Planned workspaces",ImGuiTabItemFlags_Trailing);
            ImGui::EndTabBar();
            workspace.initialSelection=false;
        }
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
}
}
