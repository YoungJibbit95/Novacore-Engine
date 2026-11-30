#include "ui/studio/StudioDockLayout.hpp"
#include "imgui.h"
#include "imgui_internal.h"

namespace novacore::editor {

Rect drawStudioDock(bool reset,bool assetBrowser) {
    // All use of the pinned internal DockBuilder API stays in this module.
    constexpr ImGuiID id=0x4E435354U;
    constexpr ImGuiDockNodeFlags flags=ImGuiDockNodeFlags_PassthruCentralNode |
        ImGuiDockNodeFlags_NoDockingOverCentralNode;
    auto* viewport=ImGui::GetMainViewport();
    if (reset||!ImGui::DockBuilderGetNode(id)) {
        ImGui::DockBuilderRemoveNode(id);
        ImGui::DockBuilderAddNode(id,flags|ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodePos(id,viewport->WorkPos);
        ImGui::DockBuilderSetNodeSize(id,viewport->WorkSize);
        ImGuiID center=id,left=0,right=0,bottom=0;
        ImGui::DockBuilderSplitNode(center,ImGuiDir_Left,0.20F,&left,&center);
        ImGui::DockBuilderSplitNode(center,ImGuiDir_Right,0.28F,&right,&center);
        ImGui::DockBuilderSplitNode(center,ImGuiDir_Down,0.24F,&bottom,&center);
        ImGui::DockBuilderDockWindow("Scene Hierarchy",left);
        ImGui::DockBuilderDockWindow("Inspector",right);
        ImGui::DockBuilderDockWindow("Project",bottom);
        if (assetBrowser) ImGui::DockBuilderDockWindow("Asset Browser",bottom);
        ImGui::DockBuilderFinish(id);
    }
    ImGui::DockSpaceOverViewport(id,viewport,flags);
    const auto* center=ImGui::DockBuilderGetCentralNode(id);
    if (!center||center->Size.x<=0||center->Size.y<=0) return {};
    return {center->Pos.x-viewport->Pos.x,center->Pos.y-viewport->Pos.y,
            center->Size.x,center->Size.y};
}

} // namespace novacore::editor
