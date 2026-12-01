#include "ui/studio/StudioDockLayout.hpp"
#include "imgui.h"
#include "imgui_internal.h"

namespace novacore::editor {

namespace {
ImGuiID dockId(Workspace workspace) { return workspace==Workspace::World?0x4E435354U:0x4E434449U; }
}
void keepAliveWorkspaceDocks(Workspace active) {
    for (const auto& item:supportedWorkspaces) if (item.id!=active&&ImGui::DockBuilderGetNode(dockId(item.id)))
        ImGui::DockSpace(dockId(item.id),{0,0},ImGuiDockNodeFlags_KeepAliveOnly);
}
Rect drawStudioDock(bool reset,bool assetBrowser,Workspace workspace) {
    // All use of the pinned internal DockBuilder API stays in this module.
    const ImGuiID id=dockId(workspace);
    const ImGuiDockNodeFlags flags=workspace==Workspace::World?
        ImGuiDockNodeFlags_PassthruCentralNode|ImGuiDockNodeFlags_NoDockingOverCentralNode:ImGuiDockNodeFlags_None;
    auto* viewport=ImGui::GetMainViewport();
    if (reset||!ImGui::DockBuilderGetNode(id)) {
        ImGui::DockBuilderRemoveNode(id);
        ImGui::DockBuilderAddNode(id,flags|ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodePos(id,viewport->WorkPos);
        ImGui::DockBuilderSetNodeSize(id,viewport->WorkSize);
        if (workspace==Workspace::World) {
        ImGuiID center=id,left=0,right=0,bottom=0;
        ImGui::DockBuilderSplitNode(center,ImGuiDir_Left,0.20F,&left,&center);
        ImGui::DockBuilderSplitNode(center,ImGuiDir_Right,0.28F,&right,&center);
        ImGui::DockBuilderSplitNode(center,ImGuiDir_Down,0.24F,&bottom,&center);
        ImGui::DockBuilderDockWindow("Scene Hierarchy",left);
        ImGui::DockBuilderDockWindow("Inspector",right);
        ImGui::DockBuilderDockWindow("Project",bottom);
        if (assetBrowser) ImGui::DockBuilderDockWindow("Asset Browser",bottom);
        } else ImGui::DockBuilderDockWindow("Engine Diagnostics",id);
        ImGui::DockBuilderFinish(id);
    }
    ImGui::DockSpaceOverViewport(id,viewport,flags);
    const auto* center=ImGui::DockBuilderGetCentralNode(id);
    if (!center||center->Size.x<=0||center->Size.y<=0) {
        if (workspace==Workspace::Diagnostics) return {viewport->WorkPos.x-viewport->Pos.x,viewport->WorkPos.y-viewport->Pos.y,viewport->WorkSize.x,viewport->WorkSize.y};
        return {};
    }
    return {center->Pos.x-viewport->Pos.x,center->Pos.y-viewport->Pos.y,
            center->Size.x,center->Size.y};
}

} // namespace novacore::editor
