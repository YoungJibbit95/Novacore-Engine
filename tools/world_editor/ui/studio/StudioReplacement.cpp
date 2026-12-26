#include "ui/studio/StudioReplacement.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "assets/AssetBrowserReplacement.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "imgui.h"
#include <algorithm>
#include <cmath>

namespace novacore::editor {
namespace {
constexpr auto replacementNotice="Collision bounds and project-defined surface properties come from the replacement model.";

bool action(StudioPanelState& panels,const char* label,const char* id,float width,bool active=false) {
    if (active) ImGui::PushStyleColor(ImGuiCol_Button,ImGui::GetStyleColorVec4(ImGuiCol_Header));
    const bool clicked=ImGui::Button(label,{width,0});
    if (active) ImGui::PopStyleColor();
    probeStudioWidget(panels,id);
    return clicked;
}

bool reviewMovement(EditorSession& editor,const AssetBrowser& browser,WorldMeshResources& resources,
                    StudioPanelState& panels,bool apply) {
    constexpr auto popup="Movement collision";
    if (!apply && !ImGui::IsPopupOpen(popup)) return false;
    const auto impact=resources.replacement()->movementImpact(browser.manifest());
    if (apply && !impact.needsChoice()) return resources.applyReplacement(browser,editor);
    if (apply) ImGui::OpenPopup(popup);
    ImGui::SetNextWindowSize({std::min(ImGui::GetFontSize()*24,ImGui::GetIO().DisplaySize.x-16),0});
    if (!ImGui::BeginPopupModal(popup,nullptr,ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoSavedSettings))
        return false;
    if (impact.changed)
        ImGui::TextWrapped("%zu selected meshes would %s movement.",impact.changed,
            impact.targetBlocks?"start blocking":"stop blocking");
    if (impact.unknown)
        ImGui::TextWrapped("Missing original catalog defaults for %zu meshes. Cannot preserve their prior state.",impact.unknown);
    ImGui::TextWrapped("Explicit overrides stay unchanged. %s",replacementNotice);
    ImGui::Separator();
    ImGui::BeginDisabled(impact.unknown!=0);
    const bool keep=action(panels,"Keep blocking state","replace-keep",-1,true);
    ImGui::EndDisabled();
    ImGui::TextWrapped("Set per-instance overrides only where the default changes. Requires map schema 4.");
    const bool inherit=action(panels,impact.targetBlocks?"Use default / Block":"Use default / Pass through",
                              "replace-inherit",-1);
    const bool back=action(panels,"Back to preview","replace-review-back",-1) ||
        ImGui::IsKeyPressed(ImGuiKey_Escape,false);
    if (back || keep || inherit) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
    if (!keep && !inherit) return false;
    return applyReviewedReplacement(resources,browser,editor,
        keep?MovementChoice::KeepBlockingState:MovementChoice::InheritTarget);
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
    ImGui::TextWrapped("%s Apply checks inherited blocking.",replacementNotice);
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
        (enabled && !ImGui::IsPopupOpen("Movement collision") && ImGui::IsKeyPressed(ImGuiKey_Escape,false));
    ImGui::SameLine();
    ImGui::BeginDisabled(!resources.showingReplacement());
    const bool apply=action(panels,"Apply","replace-apply",third,true);
    ImGui::EndDisabled();
    if (cancel) {
        resources.cancelReplacement();
        editor.status="Replacement cancelled";
        return true;
    }
    return reviewMovement(editor,browser,resources,panels,apply);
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
