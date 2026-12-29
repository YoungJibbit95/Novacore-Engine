#pragma once
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "document/KitLibrary.hpp"
#include "imgui.h"

namespace novacore::editor {
inline bool drawKitNavigation(AssetBrowserState& assets,AssetPreview& preview,
                              WorldMeshResources& resources,StudioPanelState& probes) {
    auto& state=assets.kits;
    auto& palettes=assets.palettes;
    if (ImGui::RadioButton("Catalog##kit-scope",!state.active&&!palettes.active)) {
        state.active=palettes.active=false;
        resources.clearKit();
    }
    probeStudioWidget(probes,"kit-catalog");
    ImGui::SameLine();
    if (ImGui::RadioButton("Kits",state.active)&&!state.active) {
        palettes.active=false;
        state.active=state.refresh=true;
        preview.close();
    }
    probeStudioWidget(probes,"kit-tab");
    ImGui::SameLine();
    if (ImGui::RadioButton("Palettes",palettes.active)&&!palettes.active) {
        state.active=false;
        palettes.active=palettes.refresh=true;
        preview.close();
    }
    probeStudioWidget(probes,"palette-tab");
    if (state.active||palettes.active) {
        const auto right=ImGui::GetCursorScreenPos().x+ImGui::GetContentRegionAvail().x;
        if (ImGui::GetItemRectMax().x+ImGui::GetStyle().ItemSpacing.x+
            ImGui::CalcTextSize("Refresh").x+2*ImGui::GetStyle().FramePadding.x<right) ImGui::SameLine();
        if (ImGui::Button("Refresh")) state.refresh=palettes.refresh=true;
        probeStudioWidget(probes,palettes.active?"palette-refresh":"kit-refresh");
    }
    return state.active||palettes.active;
}

inline bool drawKitLibrary(AssetBrowserState::KitLibrary& state,const AssetBrowser& browser,AssetPreview& preview,
                           WorldMeshResources& resources,EditorSession& editor,StudioPanelState& probes) {
    const auto& root=browser.projectRoot();
    const auto select=[&] {
        resources.clearKit();
        auto source=std::make_shared<WorldDocument>();
        state.error=kit::load(root,state.selected,*source);
        if (state.error.empty()) state.error=resources.prepareKit(browser,editor,std::move(source));
        preview.yaw=-36; preview.pitch=-20; preview.zoom=1;
    };
    const bool editable=buildingEditable(editor);
    ImGui::Separator();
    ImGui::Text("Save selection  /  %zu objects",editor.selectionOrder().size());
    ImGui::BeginDisabled(!editable||editor.selectionOrder().empty());
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputTextWithHint("##kit-name","Kit name",state.name.data(),state.name.size()))
        state.saveError.clear();
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Letters A-Z, digits, hyphens and underscores. Saved in configs/studio/kits.");
    probeStudioWidget(probes,"kit-name");
    if (ImGui::Button("Save selection as kit",{-1,0})) {
        state.saveError=kit::save(root,state.name.data(),editor);
        if (state.saveError.empty()) {
            state.selected=state.name.data();
            state.name.fill(0);
            state.refresh=true;
            editor.status="Saved kit "+state.selected;
        }
    }
    probeStudioWidget(probes,"kit-save");
    ImGui::EndDisabled();
    if (!state.saveError.empty()) ImGui::TextWrapped("%s",state.saveError.c_str());
    if (state.refresh) {
        state.refresh=false;
        resources.clearKit();
        state.names.clear();
        state.error=kit::list(root,state.names);
        if (state.error.empty()&&!state.selected.empty()) select();
    }
    ImGui::Separator();
    ImGui::Text("Project kits  /  %zu",state.names.size());
    if (state.names.empty()) ImGui::TextWrapped("Select geometry in World and save it here for reuse.");
    else {
        const auto rows=std::clamp(ImGui::GetContentRegionAvail().y*.38F,ImGui::GetTextLineHeightWithSpacing()*2,
                                   ImGui::GetTextLineHeightWithSpacing()*10);
        if (ImGui::BeginListBox("##kits",{-1,rows})) {
            ImGuiListClipper clip;
            clip.Begin(static_cast<int>(state.names.size()));
            while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                const auto& name=state.names[i];
                if (ImGui::Selectable(name.c_str(),name==state.selected)) {
                    state.selected=name;
                    select();
                }
                if (probes.probe) probeStudioWidget(probes,"kit-item-"+name);
            }
            ImGui::EndListBox();
        }
    }
    if (!state.error.empty()) {
        ImGui::TextWrapped("%s",state.error.c_str());
        probeStudioWidget(probes,"kit-error");
        return false;
    }
    const auto& source=resources.kit();
    if (!source) return false;
    const auto count=source->objects.size();
    ImGui::TextWrapped("%s",source->id.c_str());
    ImGui::Text("%zu objects  /  %zu free",count,editor.room());
    const bool enough=count<=editor.room();
    if (!enough) {
        ImGui::TextWrapped("%s",objectBudgetError(count,editor.room()).c_str());
        probeStudioWidget(probes,"kit-budget");
    } else if (!editable) ImGui::TextWrapped("Open an editable World map to place this kit.");
    ImGui::BeginDisabled(!enough||!editable);
    const bool place=ImGui::Button("Place in World",{-1,0});
    probeStudioWidget(probes,"kit-place");
    ImGui::EndDisabled();
    if (!place) return false;
    state.error=resources.kitAssetsError();
    if (!state.error.empty()) resources.clearKit();
    return state.error.empty();
}
} // namespace novacore::editor
