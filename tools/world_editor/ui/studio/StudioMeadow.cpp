#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "assets/WorldMeshResources.hpp"
#include "assets/AssetPreview.hpp"
#include "document/EditorSession.hpp"
#include "imgui.h"
#include <algorithm>
#include <memory>

namespace novacore::editor {
namespace {
void drawFootprint(const MeadowSettings& s) {
    auto* draw=ImGui::GetWindowDrawList();
    const auto at=ImGui::GetCursorScreenPos();
    const float cell=ImGui::GetFontSize()*.81F;
    const auto tint=s.density==0?IM_COL32(147,171,104,235):
                    s.density==1?IM_COL32(105,195,126,255):IM_COL32(46,189,139,255);
    for (int z=0;z<8;++z) for (int x=0;x<8;++x) {
        const float u=at.x+x*cell,v=at.y+(7-z)*cell;
        draw->AddRectFilled({u,v},{u+cell-2,v+cell-2},x<s.width&&z<s.depth?tint:IM_COL32(57,68,85,200),2);
        if (!x&&!z) draw->AddCircleFilled({u+cell*.42F,v+cell*.42F},cell*.21F,IM_COL32_WHITE);
    }
    ImGui::Dummy({8*cell,8*cell});
}
} // namespace

bool drawMeadowButton(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,
                      EditorSession& editor,AssetBrowserState& state,StudioPanelState& probes) {
    const auto& palette=state.meadowPalette;
    ImGui::PushStyleColor(ImGuiCol_Button,ImVec4{.075F,.35F,.255F,1.F});
    const bool clicked=ImGui::Button("Grass");
    ImGui::PopStyleColor();
    probeStudioWidget(probes,"grass-menu");
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Create or resize a mixed meadow on flat ground.");
    auto& s=state.meadow;
    if (clicked) {
        if (const auto* active=editor.object())
            if (const auto group=meadowSelection(*active)) s=group->settings;
        ImGui::OpenPopup("Grass field");
    }
    if (!ImGui::BeginPopup("Grass field")) return false;
    bool placed=false;
    const auto* active=editor.object();
    const auto group=active?meadowSelection(*active):std::nullopt;
    const float em=ImGui::GetFontSize();
    ImGui::TextColored({.56F,.96F,.72F,1},"GRASS FIELD");
    ImGui::SameLine();
    ImGui::TextDisabled(" /  4 m tiles");
    ImGui::Separator();
    drawFootprint(s);
    ImGui::SameLine(0,em);
    ImGui::BeginGroup();
    ImGui::Text("%d x %d m    %d m2",4*s.width,4*s.depth,16*s.width*s.depth);
    ImGui::PushItemWidth(14*em);
    ImGui::SliderInt("Width",&s.width,1,8,"%d tiles",ImGuiSliderFlags_AlwaysClamp);
    probeStudioWidget(probes,"grass-width");
    ImGui::SliderInt("Depth",&s.depth,1,8,"%d tiles",ImGuiSliderFlags_AlwaysClamp);
    probeStudioWidget(probes,"grass-depth");
    ImGui::PopItemWidth();
    ImGui::EndGroup();
    const char* labels[]={"Open","Meadow","Dense"};
    for (int i=0;i<3;++i) {
        if (i) ImGui::SameLine();
        if (ImGui::RadioButton(labels[i],s.density==i)) s.density=i;
        probeStudioWidget(probes,i==0?"grass-open":i==1?"grass-normal":"grass-dense");
    }
    ImGui::TextDisabled("%s",s.density==0?"Open lanes with tall, uneven clumps":
        s.density==1?"Mixed tufts and small flowering plants":"Full 1 m carpet with overlapping tufts");
    ImGui::SetNextItemWidth(13*em);
    ImGui::SliderInt("Seed",&s.seed,0,9999,"%d",ImGuiSliderFlags_AlwaysClamp);
    ImGui::SameLine();
    if (ImGui::SmallButton("Remix")) s.seed=(s.seed+1)%10000;
    ImGui::Checkbox("Snap to flat surface",&state.meadowSurface);
    ImGui::TextDisabled("Dot = first tile center. Grows along X and Z.");
    const auto count=editor.doc.objects.size();
    const auto total=count+s.count();
    ImGui::Separator();
    ImGui::Text("%zu meshes   /   %zu free in map",s.count(),palette.limit-std::min(count,palette.limit));
    const auto perform=[&](bool replace) {
        const auto plan=std::make_shared<MeadowPlan>(makeMeadow(palette,s));
        if (!resources.prepareMeadow(browser,editor,*plan)) return;
        if (replace&&group) {
            const auto prior=makeMeadow(palette,group->settings);
            if (!editor.applyMeadow(*plan,{},0,&prior)) return;
        } else {
            editor.wall.leave();
            editor.placement.surface=state.meadowSurface;
            editor.pendingMesh=PendingMesh{palette.base,0,plan};
            editor.status="GRASS / CLICK FIRST TILE CENTER / ESC CANCEL";
        }
        preview.close();
        ImGui::CloseCurrentPopup();
        placed=true;
    };
    ImGui::BeginDisabled(total>palette.limit||editor.projectMapSource.has_value());
    if (ImGui::Button("Place field",{10*em,0})) perform(false);
    probeStudioWidget(probes,"grass-place");
    ImGui::EndDisabled();
    if (group) {
        ImGui::SameLine();
        ImGui::BeginDisabled(total>palette.limit+group->settings.count()||editor.projectMapSource.has_value());
        if (ImGui::Button("Resize selected")) perform(true);
        probeStudioWidget(probes,"grass-resize");
        ImGui::EndDisabled();
    }
    if (editor.pendingMesh&&editor.pendingMesh->meadow) {
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) {editor.pendingMesh.reset();ImGui::CloseCurrentPopup();}
    }
    if (editor.projectMapSource) ImGui::TextDisabled("Open a World JSON document to place grass.");
    else if (total>palette.limit) ImGui::TextDisabled("Reduce the size or density to place a new field.");
    ImGui::EndPopup();
    return placed;
}
} // namespace novacore::editor
