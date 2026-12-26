#include "workspaces/character/TakeInspector.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "workspaces/character/CharacterWorkspace.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "assets/AssetBrowser.hpp"
#include "imgui.h"
#include <cfloat>

namespace novacore::editor {
namespace {
bool fullButton(const char* label) { return ImGui::Button(label,{-FLT_MIN,0}); }
void library(CharacterPreview& preview,const AssetBrowser* browser,
             CharacterWorkspaceState& state,StudioPanelState& probes) {
    if (!ImGui::CollapsingHeader("Clip files")) return;
    if (!browser || browser->projectRoot().empty()) {
        ImGui::TextWrapped("Open a project catalog to store a take.");
        return;
    }
    const auto& root=browser->projectRoot();
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputTextWithHint("##take-name","Take name",state.takeName.data(),state.takeName.size());
    probeStudioWidget(probes,"take-name");
    const auto name=std::string_view(state.takeName.data());
    ImGui::TextWrapped("StudioClips/take-%s/motion.nct",name.empty()?"<name>":state.takeName.data());
    ImGui::BeginDisabled(name.empty());
    if (auto* take=preview.take()) {
        if (fullButton("Save as new take")) (void)take->saveNew(root,preview.id(),name);
        probeStudioWidget(probes,"take-save");
    }
    ImGui::BeginDisabled(preview.take() && preview.take()->dirty());
    if (fullButton("Load by name")) (void)preview.openTake(root,name);
    probeStudioWidget(probes,"take-load");
    ImGui::EndDisabled();
    ImGui::EndDisabled();
    ImGui::TextWrapped("Use a new name for each version. Load requires the same character and bind pose.");
}
} // namespace

void drawTakeInspector(CharacterPreview& preview,const AssetBrowser* browser,
                       CharacterWorkspaceState& state,StudioPanelState& probes) {
    ImGui::PushID("take-inspector");
    ImGui::BeginDisabled(preview.draggingJoint());
    if (!preview.take()) {
        if (fullButton("New take from pose")) (void)preview.startTake();
        probeStudioWidget(probes,"take-new");
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("Start a 30 fps take at this pose. The imported clip stays unchanged.");
    }
    library(preview,browser,state,probes);
    if (auto* take=preview.take()) {
        const auto& io=ImGui::GetIO();
        if (io.KeyCtrl && !io.KeyAlt && !io.WantTextInput && !preview.draggingJoint() &&
            !ImGui::IsAnyItemActive() && !ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopup)) {
            const bool z=ImGui::IsKeyPressed(ImGuiKey_Z,false);
            const bool redo=ImGui::IsKeyPressed(ImGuiKey_Y,false) || (z && io.KeyShift);
            if (redo ? (take->canRedo() && take->redo()) : (z && take->canUndo() && take->undo()))
                (void)preview.refreshTake();
        }
        if (drawTakeKeys(*take,preview.animationAsset()->skeleton,preview.localPose(),
                         preview.selectedJoint,state,probes)) (void)preview.refreshTake();
        if (fullButton("Close take")) {
            if (take->dirty()) ImGui::OpenPopup("Discard take?");
            else (void)preview.closeTake();
        }
        if (ImGui::BeginPopup("Discard take?")) {
            ImGui::TextUnformatted("Discard unsaved keys?");
            if (ImGui::Button("Keep editing")) ImGui::CloseCurrentPopup();
            ImGui::SameLine();
            if (ImGui::Button("Discard")) { (void)preview.closeTake(true); ImGui::CloseCurrentPopup(); }
            ImGui::EndPopup();
        }
        ImGui::Separator();
    }
    ImGui::EndDisabled();
    ImGui::PopID();
}
} // namespace novacore::editor
