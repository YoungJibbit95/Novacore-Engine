#include "ui/studio/StudioChrome.hpp"
#include "assets/AssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorCommands.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioPlaytest.hpp"
#include "viewport/EditorCamera.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "ui/studio/StudioTheme.hpp"
#include "imgui.h"
#include "imgui_internal.h"
#include <algorithm>

namespace novacore::editor {
namespace {
constexpr auto barFlags=ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoScrollbar|
    ImGuiWindowFlags_NoScrollWithMouse;

void brand(Workspace workspace,float width) {
    const auto p=ImGui::GetCursorScreenPos();
    const float h=ImGui::GetTextLineHeight();
    auto* draw=ImGui::GetWindowDrawList();
    const auto accent=ImGui::GetColorU32(workspaceAccent(workspace));
    for (int i=3;i>0;--i)
        draw->AddCircleFilled({p.x+h*.5F,p.y+h*.5F},h*.45F+2.F*static_cast<float>(i),
            (accent&~IM_COL32_A_MASK)|(12U<<IM_COL32_A_SHIFT),16);
    draw->AddQuadFilled({p.x,p.y+h},{p.x+h*.36F,p.y},{p.x+h*.58F,p.y},{p.x+h*.23F,p.y+h},accent);
    draw->AddTriangleFilled({p.x+h*.47F,p.y+h*.62F},{p.x+h*.68F,p.y+h*.13F},
                            {p.x+h,p.y+h},ImGui::GetColorU32(ImGuiCol_Text));
    ImGui::Dummy({h,h});
    if (width>=37*h) {
        ImGui::PushFont(studioHeading());
        ImGui::TextUnformatted("NovaCore Studio");
        ImGui::PopFont();
    }
}

void focusPanel(const char* label) {
    if (ImGui::MenuItem(label)) ImGui::SetWindowFocus(label);
}

void worldTools(EditorSession& editor,AssetPreview* preview,StudioPanelState& panels,bool mapEditing,
                bool* assemblies,bool* costs,bool* links,bool* routes) {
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
    probeStudioWidget(panels,"toolbar-redo");
    ImGui::EndDisabled();
    ImGui::SameLine(0,14);
    const auto* unavailable=playMapUnavailable(editor);
    ImGui::BeginDisabled(unavailable!=nullptr);
    ImGui::PushStyleColor(ImGuiCol_Button,{0.11F,0.31F,0.20F,1});
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered,{0.16F,0.41F,0.26F,1});
    if (ImGui::Button(editor.playtest.checking?"Checking...":"Play Map")) editor.request=FileRequest::Play;
    probeStudioWidget(panels,"play-map");
    if (unavailable&&ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
        ImGui::SetTooltip("%s",unavailable);
    ImGui::PopStyleColor(2);
    ImGui::EndDisabled();
    ImGui::EndDisabled();
    if (routes) {
        ImGui::SameLine();
        ImGui::BeginDisabled(!mapEditing||editor.projectMapSource.has_value());
        if (ImGui::Button("Walk routes")) {
            *routes=!*routes;
            if (links) *links=false;
            if (assemblies) *assemblies=false;
            if (costs) *costs=false;
        }
        probeStudioWidget(panels,"route-open");
        ImGui::EndDisabled();
    }
    if (links) {
        ImGui::SameLine();
        ImGui::BeginDisabled(!mapEditing||editor.projectMapSource.has_value());
        if (ImGui::Button("Body links")) {
            *links=!*links;
            if (routes) *routes=false;
            if (assemblies) *assemblies=false;
            if (costs) *costs=false;
        }
        probeStudioWidget(panels,"body-links-open");
        ImGui::EndDisabled();
    }
    if (preview) {
        ImGui::SameLine();
        if (ImGui::Button("Asset Browser")) ImGui::SetWindowFocus("Asset Browser");
        probeStudioWidget(panels,"asset-browser");
        if (assemblies) {
            ImGui::SameLine();
            ImGui::BeginDisabled(!mapEditing);
            if (ImGui::Button("Assemblies")) {
                *assemblies=true;
                if (routes) *routes=false;
                if (links) *links=false;
                if (costs) *costs=false;
            }
            probeStudioWidget(panels,"assembly-open");
            ImGui::EndDisabled();
        }
        if (costs) {
            ImGui::SameLine();
            ImGui::BeginDisabled(!mapEditing);
            if (ImGui::Button("View costs")) {
                *costs=true;
                panels.inspectSurface=false;
                if (routes) *routes=false;
                if (links) *links=false;
                if (assemblies) *assemblies=false;
            }
            probeStudioWidget(panels,"cost-open");
            ImGui::EndDisabled();
        }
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
    ImGui::BeginDisabled(character.take()!=nullptr);
    if (ImGui::Button("Bind pose")) (void)character.bindPose();
    ImGui::EndDisabled();
    ImGui::SameLine();
    const auto* asset=character.animationAsset();
    ImGui::BeginDisabled(!asset||(!character.take()&&asset->clips.empty()));
    if (ImGui::Button(character.playing()?"Pause":"Play clip")) (void)character.setPlaying(!character.playing());
    ImGui::EndDisabled();
    ImGui::SameLine(0,14);
    ImGui::Checkbox("Bones",&character.skeletonOverlay);
    if (character.hasEye) {
        ImGui::SameLine();
        if (ImGui::Button(character.eyeView?"Orbit":"Eyes")) {
            if (character.eyeView) character.eyeView=false;
            else character.resetCamera();
        }
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(character.selectedJoint<0);
    if (ImGui::Button("Focus [F]")) character.focusJoint();
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Reset [Home]")) character.resetCamera();
    if (ImGui::GetContentRegionAvail().x>300.F) {
        ImGui::SameLine();
        ImGui::TextDisabled(character.eyeView?"RMB look   Wheel FOV":"RMB orbit   MMB pan   Wheel zoom");
    }
    ImGui::EndDisabled();
}
}

bool drawStudioHeader(EditorSession& editor,const EditorKeymap& keys,Workspace workspace,
    const AssetBrowser* browser,AssetPreview* preview,StudioPanelState& panels,bool enabled,bool mapEditing) {
    if (!ImGui::BeginMainMenuBar()) return false;
    const float width=ImGui::GetMainViewport()->Size.x;
    const float font=ImGui::GetFontSize();
    const bool compact=width<font*64;
    studioRibbon(workspace);
    brand(workspace,width);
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
        if (ImGui::MenuItem("Project Maps...",nullptr,false,workspace==Workspace::World&&mapEditing&&!panels.help))
            panels.maps.requested=true;
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
            ImGui::SetTooltip("Open a map at its project path from the World workspace.");
        ImGui::EndMenu();
    }
    if (browser&&width>=font*82) {
        const auto name=browser->catalogName();
        const float width=std::min(170.F,ImGui::CalcTextSize(name.data(),name.data()+name.size()).x);
        const auto p=ImGui::GetCursorScreenPos();
        ImGui::Dummy({width,ImGui::GetTextLineHeight()});
        ImGui::RenderTextEllipsis(ImGui::GetWindowDrawList(),p,{p.x+width,p.y+ImGui::GetTextLineHeight()},
            p.x+width,p.x+width,name.data(),name.data()+name.size(),nullptr);
    }
    ImGui::Separator();
    if (workspace==Workspace::World) {
        if (!compact || ImGui::BeginMenu("World")) {
            drawWorldMenus(editor,keys,panels,mapEditing,preview);
            if (compact) ImGui::EndMenu();
        }
    }
    ImGui::PushStyleColor(ImGuiCol_Text,workspaceAccent(Workspace::Animation));
    const bool handoff=ImGui::MenuItem("Codex",nullptr,false,enabled&&!panels.help);
    ImGui::PopStyleColor();
    probeStudioWidget(panels,"codex-menu");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
        ImGui::SetTooltip("Review context and copy a request for your coding agent.");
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
    return handoff;
}

void drawStudioToolbar(EditorSession& editor,Workspace workspace,AssetPreview* preview,
    CharacterPreview& character,StudioPanelState& panels,bool enabled,bool mapEditing,bool* assemblies,bool* costs,bool* links,bool* routes) {
    if (workspace==Workspace::Diagnostics||workspace==Workspace::Content) return;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,{10,4});
    if (ImGui::BeginViewportSideBar("##studio-actions",ImGui::GetMainViewport(),ImGuiDir_Up,
        ImGui::GetFrameHeight()+8,barFlags)) {
        ImGui::BeginDisabled(!enabled);
        studioRibbon(workspace,0.55F);
        if (workspace==Workspace::World) worldTools(editor,preview,panels,mapEditing,assemblies,costs,links,routes);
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
        studioRibbon(Workspace::Diagnostics,0.36F);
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
        studioRibbon(workspace,0.62F);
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
