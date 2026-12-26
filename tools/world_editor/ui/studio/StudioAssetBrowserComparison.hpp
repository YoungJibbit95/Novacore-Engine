#pragma once

#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "assets/AssetPreview.hpp"
#include "imgui.h"
#include <algorithm>

namespace novacore::editor::catalog {

inline CatalogSample sample(const assets::AssetRecord& record,const AssetPreview& preview) {
    return {record.id,preview.bounds().halfExtents*2,assets::hasWorldCollisionBox(record),record.estimatedBytes};
}

// Keep the comparison camera, even after temporarily viewing a non-mesh
// record. AssetPreview::open normally resets the camera to its fit view.
inline bool show(const AssetBrowser& browser,AssetPreview& preview,AssetBrowserState& state,
                 const assets::AssetRecord& record) {
    const auto yaw=preview.yaw,pitch=preview.pitch,zoom=preview.zoom;
    state.previewError.clear();
    if (!preview.open(browser,record.id)) {
        state.previewError=record.id+" / "+std::string(preview.error());
        return false;
    }
    if (!state.reference.id.empty()) {
        preview.yaw=yaw;
        preview.pitch=pitch;
        preview.zoom=zoom;
        if (record.kind==assets::AssetKind::Mesh) {
            auto& slot=record.id==state.reference.id?state.reference:state.candidate;
            slot=sample(record,preview);
        }
    }
    return true;
}

inline void inspect(const AssetBrowser& browser,AssetPreview& preview,AssetBrowserState& state) {
    const auto* asset=browser.find(state.selected);
    if (asset && !asset->cookedPath.empty() &&
        (asset->kind==assets::AssetKind::Mesh || asset->kind==assets::AssetKind::Texture)) {
        if (show(browser,preview,state,*asset)) return;
    }
    // A failed row must never show the previous model as the new selection.
    // Keep the last valid pair available for explicit recovery.
    preview.close();
}

inline void measurements(const CatalogSample& model,const char* slot,bool active) {
    if (model.id.empty()) return;
    ImGui::PushStyleColor(ImGuiCol_Text,ImGui::GetStyleColorVec4(active?ImGuiCol_CheckMark:ImGuiCol_Text));
    ImGui::TextWrapped("%s  %s",slot,model.id.c_str());
    ImGui::PopStyleColor();
    const auto size=model.size;
    ImGui::TextWrapped("%.2f x %.2f x %.2f m  /  %s",size.x,size.y,size.z,model.blocks?"Blocks":"Pass through");
    if (model.estimatedBytes)
        ImGui::TextDisabled("%.1f KiB estimated",model.estimatedBytes/1024.);
}

// The selected catalog record and visible model move together, so Place and
// Try on always refer to the displayed side. Keep the current filters intact.
inline void compare(const AssetBrowser& browser,AssetPreview& preview,AssetBrowserState& state,StudioPanelState& panels) {
    if (state.reference.id.empty()) {
        if (!preview.active() || preview.surfaceSample() || preview.assetId()!=state.selected) return;
        if (ImGui::Button("Pin A to compare",{-1,0}))
            if (const auto* record=browser.find(state.selected)) state.reference=sample(*record,preview);
        probeStudioWidget(panels,"asset-pin-a");
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
            ImGui::SetTooltip("Keep this mesh as A. Select another mesh for B, even under a different filter.");
        return;
    }
    const auto width=ImGui::GetContentRegionAvail().x;
    const auto gap=ImGui::GetStyle().ItemSpacing.x;
    const bool stacked=width<ImGui::GetFontSize()*10;
    const float slotWidth=stacked?(width-gap)*.5F:(width-2*gap)*.26F;
    const auto select=[&](const CatalogSample& slot,const char* label,const char* probe) {
        const auto* record=browser.find(slot.id);
        const bool active=preview.active() && preview.assetId()==slot.id;
        if (active) ImGui::PushStyleColor(ImGuiCol_Button,ImGui::GetStyleColorVec4(ImGuiCol_Header));
        ImGui::BeginDisabled(!record);
        if (ImGui::Button(label,{std::max(1.F,slotWidth),0}) && record && show(browser,preview,state,*record)) {
            state.selected=record->id;
            state.inspected=record->id;
            state.revealSelected=true;
            state.replacementError.clear();
        }
        probeStudioWidget(panels,probe);
        ImGui::EndDisabled();
        if (active) ImGui::PopStyleColor();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled|ImGuiHoveredFlags_ForTooltip))
            ImGui::SetTooltip("%s",record?record->id.c_str():"Choose another mesh in Assets.");
    };
    select(state.reference,"A","asset-compare-a");
    ImGui::SameLine();
    select(state.candidate,"B","asset-compare-b");
    if (!stacked) ImGui::SameLine();
    const bool clear=ImGui::Button("Unpin",{-1,0});
    probeStudioWidget(panels,"asset-unpin");
    if (clear) {
        state.reference={};
        state.candidate={};
        return;
    }
    if (state.candidate.id.empty()) ImGui::TextWrapped("Choose another mesh for B.");
    ImGui::TextDisabled("X / Y / Z  +  catalog collision");
    measurements(state.reference,"A",preview.assetId()==state.reference.id);
    measurements(state.candidate,"B",preview.assetId()==state.candidate.id);
    ImGui::Separator();
}
} // namespace novacore::editor::catalog
