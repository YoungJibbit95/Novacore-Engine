#include "ui/studio/StudioDockLayout.hpp"
#include "imgui.h"
#include "imgui_internal.h"
#include <algorithm>

namespace novacore::editor {

namespace {
ImGuiID dockId(Workspace workspace) {
    switch (workspace) {
    case Workspace::World:return 0x4E435354U;
    case Workspace::Character:return 0x4E434348U;
    case Workspace::Animation:return 0x4E43414EU;
    case Workspace::Content:return 0x4E434342U;
    case Workspace::Diagnostics:return 0x4E434449U;
    }
    return 0x4E435354U;
}
}
void keepAliveWorkspaceDocks(Workspace active) {
    for (const auto& item:supportedWorkspaces) if (item.id!=active&&ImGui::DockBuilderGetNode(dockId(item.id)))
        ImGui::DockSpace(dockId(item.id),{0,0},ImGuiDockNodeFlags_KeepAliveOnly);
}
Rect drawStudioDock(bool reset,bool assetBrowser,Workspace workspace) {
    // All use of the pinned internal DockBuilder API stays in this module.
    const ImGuiID id=dockId(workspace);
    const ImGuiDockNodeFlags flags=workspace!=Workspace::Diagnostics?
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
        // Preserve the viewport while leaving enough room for search and
        // a usable result row on smaller displays. Saved layouts win.
        const float drawer=assetBrowser?std::clamp(12.F*ImGui::GetFontSize()/
            std::max(viewport->WorkSize.y,1.F),0.24F,0.36F):0.24F;
        ImGui::DockBuilderSplitNode(center,ImGuiDir_Down,drawer,&bottom,&center);
        ImGui::DockBuilderDockWindow("Scene Hierarchy",left);
        ImGui::DockBuilderDockWindow("Inspector",right);
        ImGui::DockBuilderDockWindow("Project",bottom);
        if (assetBrowser) ImGui::DockBuilderDockWindow("Asset Browser",bottom);
        } else if (workspace==Workspace::Content) {
            ImGuiID catalog=0;
            ImGui::DockBuilderSplitNode(id,ImGuiDir_Left,0.65F,&catalog,nullptr);
            ImGui::DockBuilderDockWindow("Content Browser",catalog);
        } else if (workspace==Workspace::Diagnostics) ImGui::DockBuilderDockWindow("Engine Diagnostics",id);
        else {
            ImGuiID center=id,left=0,right=0,bottom=0;
            ImGui::DockBuilderSplitNode(center,ImGuiDir_Left,0.24F,&left,&center);
            ImGui::DockBuilderSplitNode(center,ImGuiDir_Right,0.28F,&right,&center);
            // The clip selector, ruler and transport share this dock with actual joint tracks.
            const float bottomFraction=workspace==Workspace::Animation?0.36F:0.24F;
            ImGui::DockBuilderSplitNode(center,ImGuiDir_Down,bottomFraction,&bottom,&center);
            ImGui::DockBuilderDockWindow(workspace==Workspace::Character?"Character Assets":"Skeleton Hierarchy",left);
            ImGui::DockBuilderDockWindow(workspace==Workspace::Character?"Character Inspector":"Joint Inspector",right);
            ImGui::DockBuilderDockWindow(workspace==Workspace::Character?"Character Clips":"Animation Timeline",bottom);
        }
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
