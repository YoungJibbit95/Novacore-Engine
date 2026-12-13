#include "ui/studio/StudioChrome.hpp"
#include "assets/AssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorCommands.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "viewport/EditorCamera.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "imgui.h"
#include "imgui_internal.h"
#include <algorithm>

namespace novacore::editor {
namespace {
constexpr auto barFlags=ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoScrollbar|
    ImGuiWindowFlags_NoScrollWithMouse;

void brand() {
    const auto p=ImGui::GetCursorScreenPos();
    const float h=ImGui::GetTextLineHeight();
    auto* draw=ImGui::GetWindowDrawList();
    draw->AddTriangleFilled({p.x,p.y+h},{p.x+h*.52F,p.y},{p.x+h,p.y+h},IM_COL32(133,76,216,255));
    draw->AddTriangleFilled({p.x+h*.52F,p.y},{p.x+h,p.y+h},{p.x+h*.57F,p.y+h*.72F},
                            IM_COL32(202,167,251,255));
    ImGui::Dummy({h,h});
    ImGui::TextUnformatted("NovaCore Studio");
}

void focusPanel(const char* label) {
    if (ImGui::MenuItem(label)) ImGui::SetWindowFocus(label);
}

void worldTools(EditorSession& editor,AssetPreview* preview,StudioPanelState& panels,bool mapEditing) {
    using A=EditorAction;
    ImGui::BeginDisabled(!mapEditing);
    if (ImGui::Button("Save")) (void)executeDocumentCommand(editor,A::Save);
    probeStudioWidget(panels,"toolbar-save");
    ImGui::SameLine();
    ImGui::BeginDisabled(!editor.cursor);
    if (ImGui::Button("Undo")) (void)executeDocumentCommand(editor,A::Undo);
    probeStudioWidget(panels,"toolbar-undo");
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(editor.cursor>=editor.history.size());
    if (ImGui::Button("Redo")) (void)executeDocumentCommand(editor,A::Redo);
    ImGui::EndDisabled();
    ImGui::SameLine(0,14);
    ImGui::BeginDisabled(editor.game.empty()||editor.source.empty()||editor.dirty);
    ImGui::PushStyleColor(ImGuiCol_Button,{0.11F,0.31F,0.20F,1});
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered,{0.16F,0.41F,0.26F,1});
    if (ImGui::Button("Play Map")) editor.request=FileRequest::Play;
    probeStudioWidget(panels,"play-map");
    ImGui::PopStyleColor(2);
    ImGui::EndDisabled();
    ImGui::EndDisabled();
    if (preview) {
        ImGui::SameLine();
        if (ImGui::Button("Asset Browser")) ImGui::SetWindowFocus("Asset Browser");
        probeStudioWidget(panels,"asset-browser");
        if (preview->active()) {
            ImGui::SameLine();
            if (ImGui::Button("Return to Map")) preview->close();
            probeStudioWidget(panels,"asset-return");
        }
    }

    // At small widths every tool and snap increment remains in Transform.
    const float right=ImGui::GetCursorScreenPos().x+ImGui::GetContentRegionAvail().x;
    if (right-ImGui::GetItemRectMax().x<300) return;
    ImGui::BeginDisabled(!mapEditing);
    struct Tool {const char* label; GizmoMode mode; A action;};
    constexpr Tool tools[]={{"Select",GizmoMode::Select,A::SelectTool},{"Move",GizmoMode::Translate,A::TranslateTool},
                            {"Rotate",GizmoMode::Rotate,A::RotateTool},{"Scale",GizmoMode::Scale,A::ScaleTool}};
    for (const auto& tool:tools) {
        ImGui::SameLine(0,tool.mode==GizmoMode::Select?22.F:3.F);
        const bool active=!editor.wall.active&&!editor.pendingMesh&&editor.gizmo.mode==tool.mode;
        if (active) ImGui::PushStyleColor(ImGuiCol_Button,ImGui::GetStyleColorVec4(ImGuiCol_TabSelected));
        if (ImGui::Button(tool.label)) (void)executeDocumentCommand(editor,tool.action);
        if (active) ImGui::PopStyleColor();
    }
    ImGui::EndDisabled();
}

void previewTools(Workspace workspace,CharacterPreview& character) {
    const char* list=workspace==Workspace::Character?"Character Assets":"Skeleton Hierarchy";
    if (ImGui::Button(list)) ImGui::SetWindowFocus(list);
    ImGui::SameLine(0,14);
    ImGui::BeginDisabled(!character.drawable());
    if (ImGui::Button("Bind pose")) (void)character.bindPose();
    ImGui::SameLine();
    const auto* asset=character.animationAsset();
    ImGui::BeginDisabled(!asset||asset->clips.empty());
    if (ImGui::Button(character.playing()?"Pause":"Play clip")) (void)character.setPlaying(!character.playing());
    ImGui::EndDisabled();
    ImGui::SameLine(0,14);
    ImGui::Checkbox("Skeleton overlay",&character.skeletonOverlay);
    ImGui::EndDisabled();
}
}

void drawStudioHeader(EditorSession& editor,const EditorKeymap& keys,Workspace workspace,
    const AssetBrowser* browser,AssetPreview* preview,StudioPanelState& panels,bool enabled,bool mapEditing) {
    if (!ImGui::BeginMainMenuBar()) return;
    brand();
    ImGui::Separator();
    if (ImGui::BeginMenu("Project")) {
        if (browser) {
            ImGui::TextDisabled("Asset catalog");
            ImGui::TextUnformatted(browser->catalogName().data());
            ImGui::Text("%zu catalog entries",browser->records().size());
        } else ImGui::TextDisabled("No project catalog loaded");
        ImGui::Separator();
        ImGui::TextDisabled("World document");
        ImGui::TextUnformatted(editor.doc.id.c_str());
        ImGui::EndMenu();
    }
    if (browser&&ImGui::GetMainViewport()->Size.x>=1000) {
        const auto name=browser->catalogName();
        const float width=std::min(170.F,ImGui::CalcTextSize(name.data(),name.data()+name.size()).x);
        const auto p=ImGui::GetCursorScreenPos();
        ImGui::Dummy({width,ImGui::GetTextLineHeight()});
        ImGui::RenderTextEllipsis(ImGui::GetWindowDrawList(),p,{p.x+width,p.y+ImGui::GetTextLineHeight()},
            p.x+width,p.x+width,name.data(),name.data()+name.size(),nullptr);
    }
    ImGui::Separator();
    if (workspace==Workspace::World) drawWorldMenus(editor,keys,panels,mapEditing,preview);
    ImGui::BeginDisabled(!enabled);
    const bool windowMenu=ImGui::BeginMenu("Window");
    if (!windowMenu) probeStudioWidget(panels,"window-menu");
    if (windowMenu) {
        if (workspace==Workspace::World) {
            if (ImGui::MenuItem("Frame Player Start",nullptr,false,mapEditing&&!panels.help&&playerStart(editor.doc)))
                panels.framePlayerStartRequested=true;
            probeStudioWidget(panels,"frame-player-start");
            ImGui::Separator();
            focusPanel("Scene Hierarchy"); focusPanel("Inspector"); focusPanel("Project");
            if (browser) focusPanel("Asset Browser");
        } else if (workspace==Workspace::Content) focusPanel("Content Browser");
        else if (workspace==Workspace::Diagnostics) focusPanel("Engine Diagnostics");
        else {
            focusPanel(workspace==Workspace::Character?"Character Assets":"Skeleton Hierarchy");
            focusPanel(workspace==Workspace::Character?"Character Inspector":"Joint Inspector");
            focusPanel(workspace==Workspace::Character?"Character Clips":"Animation Timeline");
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Reset workspace layout")) panels.resetLayout=true;
        ImGui::EndMenu();
    }
    if (workspace==Workspace::World&&ImGui::BeginMenu("Help")) {
        if (ImGui::MenuItem("Keyboard shortcuts",keys.label(EditorAction::Help).c_str())) panels.help=true;
        ImGui::EndMenu();
    }
    ImGui::EndDisabled();
    ImGui::EndMainMenuBar();
}

void drawStudioToolbar(EditorSession& editor,Workspace workspace,AssetPreview* preview,
    CharacterPreview& character,StudioPanelState& panels,bool enabled,bool mapEditing) {
    if (workspace==Workspace::Diagnostics||workspace==Workspace::Content) return;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,{10,4});
    if (ImGui::BeginViewportSideBar("##studio-actions",ImGui::GetMainViewport(),ImGuiDir_Up,
        ImGui::GetFrameHeight()+8,barFlags)) {
        ImGui::BeginDisabled(!enabled);
        if (workspace==Workspace::World) worldTools(editor,preview,panels,mapEditing);
        else previewTools(workspace,character);
        ImGui::EndDisabled();
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

void drawStudioRenderBar(StudioPanelState& panels,const render::RenderBackendFrameStats& stats,bool enabled) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,{10,4});
    if (ImGui::BeginViewportSideBar("##studio-render",ImGui::GetMainViewport(),ImGuiDir_Up,
        ImGui::GetFrameHeight()+8,barFlags)) {
        ImGui::BeginDisabled(!enabled);
        drawStudioRenderControls(panels,stats);
        ImGui::EndDisabled();
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

void drawStudioStatus(const EditorSession& editor,Workspace workspace,std::string_view backend) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,{10,3});
    if (ImGui::BeginViewportSideBar("##studio-status",ImGui::GetMainViewport(),ImGuiDir_Down,
        ImGui::GetTextLineHeight()+6,barFlags)) {
        const auto p=ImGui::GetCursorScreenPos();
        const float half=ImGui::GetTextLineHeight()*.5F;
        ImGui::GetWindowDrawList()->AddCircleFilled({p.x+4,p.y+half},3.5F,
            editor.dirty?IM_COL32(245,184,89,255):IM_COL32(115,188,149,255));
        ImGui::Dummy({8,2*half});
        ImGui::SameLine();
        ImGui::TextUnformatted(editor.dirty?"Unsaved changes":(editor.source.empty()?"New document":"Saved"));
        ImGui::SameLine(0,16);
        const float right=ImGui::GetCursorPosX()+ImGui::GetContentRegionAvail().x;
        const float backendWidth=ImGui::CalcTextSize(backend.data(),backend.data()+backend.size()).x;
        const float left=ImGui::GetCursorPosX();
        const float limit=right-backendWidth-22;
        if (limit>left) {
            const auto start=ImGui::GetCursorScreenPos();
            const float edge=start.x+limit-left;
            ImGui::PushClipRect(start,{edge,start.y+2*half},true);
            ImGui::TextDisabled("%s",editor.doc.id.c_str());
            if (workspace==Workspace::World&&right>800) {
                ImGui::SameLine(0,16);
                ImGui::TextDisabled("%s",editor.status.c_str());
            }
            ImGui::PopClipRect();
        }
        if (right-backendWidth>left) {
            ImGui::SameLine(right-backendWidth);
            ImGui::TextUnformatted(backend.data(),backend.data()+backend.size());
        }
    }
    ImGui::End();
    ImGui::PopStyleVar();
}
}
