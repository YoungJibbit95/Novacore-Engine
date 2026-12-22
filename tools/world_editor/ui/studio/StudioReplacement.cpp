#include "ui/studio/StudioReplacement.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "imgui.h"
#include <algorithm>
#include <cmath>

namespace novacore::editor {
namespace {
bool action(StudioPanelState& panels,const char* label,const char* id,float width,bool active=false) {
    if (active) ImGui::PushStyleColor(ImGuiCol_Button,ImGui::GetStyleColorVec4(ImGuiCol_Header));
    const bool clicked=ImGui::Button(label,{width,0});
    if (active) ImGui::PopStyleColor();
    probeStudioWidget(panels,id);
    return clicked;
}

bool compare(EditorSession& editor,const AssetBrowser& browser,WorldMeshResources& resources,
             StudioPanelState& panels,bool enabled) {
    const auto& edit=*resources.replacement();
    const auto count=edit.changes().size();
    ImGui::TextColored(ImGui::GetStyleColorVec4(ImGuiCol_CheckMark),"%s",
                       resources.showingReplacement()?"PREVIEW  /  REPLACEMENT":"PREVIEW  /  ORIGINAL");
    ImGui::TextWrapped("%s",edit.target().c_str());
    ImGui::TextWrapped("%zu to change   /   %zu unchanged   /   %zu texture overrides kept",
                       count,edit.skipped(),edit.overrides());
    ImGui::TextWrapped("Inherited collision follows the new asset.");
    const auto gap=ImGui::GetStyle().ItemSpacing.x;
    const float half=(ImGui::GetContentRegionAvail().x-gap)*0.5F;
    if (action(panels,"Original","replace-before",half,!resources.showingReplacement()))
        resources.showReplacement(false);
    ImGui::SameLine();
    if (action(panels,"Replacement","replace-after",half,resources.showingReplacement()))
        resources.showReplacement(true);
    const float third=(ImGui::GetContentRegionAvail().x-2*gap)/3;
    if (action(panels,"Focus active","replace-focus",third)) panels.frameSelectionRequested=true;
    ImGui::SameLine();
    const bool cancel=action(panels,"Cancel","replace-cancel",third) ||
        (enabled && ImGui::IsKeyPressed(ImGuiKey_Escape,false));
    ImGui::SameLine();
    ImGui::BeginDisabled(!resources.showingReplacement());
    const bool apply=action(panels,"Apply","replace-apply",third,true);
    ImGui::EndDisabled();
    if (cancel) {
        resources.cancelReplacement();
        editor.status="Replacement cancelled";
        return true;
    }
    if (apply) {
        (void)resources.applyReplacement(browser,editor);
        return true;
    }
    return false;
}

bool placement(EditorSession& editor,StudioPanelState& panels) {
    auto& p=editor.placement;
    ImGui::TextColored(ImGui::GetStyleColorVec4(ImGuiCol_CheckMark),"PLACING  /  CLICK TO CONFIRM");
    ImGui::TextWrapped("%s",editor.pendingMesh->assetId.c_str());
    ImGui::Checkbox("Use support surface",&p.surface);
    probeStudioWidget(panels,"placement-support");
    ImGui::TextDisabled("Yaw %.0f deg   /   %.3g m grid",p.yawDegrees,p.gridStep);
    const float third=(ImGui::GetContentRegionAvail().x-2*ImGui::GetStyle().ItemSpacing.x)/3;
    const auto rotate=[&](float delta) {
        p.yawDegrees=std::remainder(p.yawDegrees+delta,360.0F);
    };
    if (action(panels,"Turn -","placement-left",third)) rotate(-p.angleStep);
    ImGui::SameLine();
    if (action(panels,"Turn +","placement-right",third)) rotate(p.angleStep);
    ImGui::SameLine();
    if (!action(panels,"Cancel","placement-stop",third)) return false;
    editor.pendingMesh.reset();
    editor.status="Placement cancelled";
    return true;
}
} // namespace

bool drawMeshOperation(EditorSession& editor,const AssetBrowser& browser,WorldMeshResources& resources,
                       StudioPanelState& panels,Rect viewport,bool enabled) {
    if (!resources.replacement() && !editor.pendingMesh) return false;
    const auto* main=ImGui::GetMainViewport();
    const auto font=ImGui::GetFontSize();
    // Keep the command reachable after resizing or collapsing the central dock.
    if (viewport.w<font*19 || viewport.h<font*15) viewport={0,0,main->Size.x,main->Size.y};
    const float width=std::min(font*25,std::max(1.0F,viewport.w-16));
    ImGui::SetNextWindowPos({main->Pos.x+viewport.x+8,main->Pos.y+viewport.y+8},ImGuiCond_Always);
    ImGui::SetNextWindowSizeConstraints({width,0},{width,std::max(font*4,viewport.h-16)});
    ImGui::SetNextWindowBgAlpha(0.97F);
    constexpr auto flags=ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoResize|
        ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoFocusOnAppearing|
        ImGuiWindowFlags_AlwaysAutoResize;
    bool closed=false;
    if (ImGui::Begin("##world-mesh-operation",nullptr,flags)) {
        ImGui::BeginDisabled(!enabled);
        closed=resources.replacement()?compare(editor,browser,resources,panels,enabled):placement(editor,panels);
        ImGui::EndDisabled();
    }
    ImGui::End();
    return closed;
}
} // namespace novacore::editor
