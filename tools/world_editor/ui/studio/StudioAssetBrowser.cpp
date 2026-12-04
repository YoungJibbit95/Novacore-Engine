#include "ui/studio/StudioAssetBrowser.hpp"
#include "assets/AssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioDrawData.hpp"
#include "imgui.h"
#include <algorithm>
#include <array>

namespace novacore::editor {
namespace {
constexpr auto kinds=std::array{assets::AssetKind::Mesh,assets::AssetKind::Material,assets::AssetKind::Texture,
    assets::AssetKind::Scene,assets::AssetKind::Animation,assets::AssetKind::Audio,assets::AssetKind::Shader,assets::AssetKind::Data};
constexpr auto labels=std::array{"Mesh","Material","Texture","Scene","Animation","Audio","Shader","Data"};

void drawFilters(const AssetBrowser& browser,AssetBrowserState& state) {
    ImGui::SetNextItemWidth(100);
    if (ImGui::BeginCombo("##asset-type",state.kind==0?"All types":labels[state.kind-1])) {
        if (ImGui::Selectable("All types",state.kind==0)) { state.kind=0; state.folder.clear(); }
        for (std::size_t i=0;i<kinds.size();++i) {
            if (std::ranges::none_of(browser.records(),[&](const auto& record){return record.kind==kinds[i];})) continue;
            if (ImGui::Selectable(labels[i],state.kind==static_cast<int>(i+1))) {
                state.kind=static_cast<int>(i+1);
                state.folder.clear();
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(112);
    if (ImGui::BeginCombo("##asset-tag",state.tag.empty()?"All tags":state.tag.c_str())) {
        if (ImGui::Selectable("All tags",state.tag.empty())) state.tag.clear();
        for (const auto& tag:browser.tags())
            if (ImGui::Selectable(tag.c_str(),state.tag==tag)) state.tag=tag;
        ImGui::EndCombo();
    }
}

void drawFolders(const AssetBrowser& browser,AssetBrowserState& state,StudioPanelState& probes,float width) {
    ImGui::SetNextItemWidth(width);
    const auto* label=state.folder.empty()?"All folders":state.folder.c_str();
    const bool open=ImGui::BeginCombo("##asset-folders",label);
    probeStudioWidget(probes,"asset-folders");
    if (!open) return;
    if (!state.folder.empty()) {
        if (ImGui::Selectable("All folders")) state.folder.clear();
        if (ImGui::Selectable("..")) state.folder=std::filesystem::path(state.folder).parent_path().generic_string();
        ImGui::Separator();
    }
    const auto kind=state.kind==0?std::optional<assets::AssetKind>{}:kinds[state.kind-1];
    for (const auto& child:browser.childFolders(state.folder,kind)) {
        const auto name=std::filesystem::path(child).filename().string();
        if (ImGui::Selectable(name.c_str())) state.folder=child;
        if (probes.probe) probeStudioWidget(probes,"asset-folder."+child);
    }
    ImGui::EndCombo();
}

void clearFilters(AssetBrowserState& state) {
    state.search[0]='\0';
    state.kind=0;
    state.tag.clear();
    state.folder.clear();
}

void updateMatches(const AssetBrowser& browser,AssetBrowserState& state) {
    if (state.revisionUsed==browser.catalogRevision()&&state.kindUsed==state.kind&&
        state.queryUsed==state.search.data()&&state.tagUsed==state.tag&&state.folderUsed==state.folder) return;
    const auto kind=state.kind==0?std::optional<assets::AssetKind>{}:kinds[state.kind-1];
    state.matches=browser.filter(state.search.data(),kind,state.tag,state.folder);
    state.folderUsed=state.folder;
    state.revisionUsed=browser.catalogRevision();
    state.kindUsed=state.kind;
    state.queryUsed=state.search.data();
    state.tagUsed=state.tag;
}

void drawCatalogRows(const AssetBrowser& browser,AssetBrowserState& state,StudioPanelState& probes,
                     bool canDrag,bool catalogWorkspace,std::optional<std::string>& dragAsset) {
    ImGui::TextDisabled("%zu of %zu assets",state.matches.size(),browser.records().size());
    if (state.matches.empty()) {
        if (browser.records().empty()) ImGui::TextWrapped("This catalog contains no assets.");
        else {
            ImGui::TextWrapped("No matching assets.");
            if (ImGui::SmallButton("Clear filters")) clearFilters(state);
        }
        return;
    }
    ImGuiListClipper clip;
    clip.Begin(static_cast<int>(state.matches.size()));
    const bool showFile=catalogWorkspace&&ImGui::GetContentRegionAvail().y>=ImGui::GetFontSize()*10;
    if (state.revealSelected) {
        const auto row=std::ranges::find_if(state.matches,[&](auto index){return browser.records()[index].id==state.selected;});
        if (row!=state.matches.end()) clip.IncludeItemByIndex(static_cast<int>(row-state.matches.begin()));
    }
    while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
        const auto& item=browser.records()[state.matches[static_cast<std::size_t>(i)]];
        const bool selected=item.id==state.selected;
        ImGui::PushID(item.id.c_str());
        const auto pos=ImGui::GetCursorScreenPos();
        const float width=ImGui::GetContentRegionAvail().x;
        const float font=ImGui::GetFontSize();
        const float rowHeight=showFile?2*font+8:font+8;
        if (ImGui::Selectable("##record",selected,0,{0,rowHeight})) state.selected=item.id;
        if (probes.probe) probeStudioWidget(probes,"asset."+item.id);
        // Keep ownership after a genuine row drag leaves the clipped list.
        if (canDrag&&item.kind==assets::AssetKind::Mesh&&!item.cookedPath.empty()&&
            ImGui::IsItemActive()&&ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            state.selected=item.id;
            dragAsset=item.id;
        }
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) ImGui::SetTooltip("%s",item.id.c_str());
        if (state.revealSelected&&selected) ImGui::SetScrollHereY(0.5F);
        auto* draw=ImGui::GetWindowDrawList();
        const bool showKind=width>=font*12;
        float start=pos.x+3;
        const auto tile=browser.thumbnails().uv.find(item.id);
        if (tile!=browser.thumbnails().uv.end()) {
            const auto& uv=tile->second;
            const auto side=rowHeight-2;
            draw->AddImage(studioThumbnailTextureId,{start,pos.y+1},{start+side,pos.y+1+side},{uv[0],uv[1]},{uv[2],uv[3]});
            start+=side+5;
        }
        if (showKind) {
            const auto kind=assets::assetKindName(item.kind);
            draw->AddText({start,pos.y+1},ImGui::GetColorU32(ImGuiCol_TextDisabled),kind.data(),kind.data()+kind.size());
            start+=font*4.4F;
        }
        draw->PushClipRect({start,pos.y},{pos.x+width,pos.y+rowHeight},true);
        draw->AddText({start,pos.y+1},ImGui::GetColorU32(ImGuiCol_Text),item.id.c_str());
        if (showFile) {
            const auto& path=item.cookedPath.empty()?item.sourcePath:item.cookedPath;
            const auto file=path.filename().u8string();
            const auto line=file.empty()&&!item.tags.empty()?item.tags.front().c_str():reinterpret_cast<const char*>(file.c_str());
            draw->AddText({start,pos.y+font+4},ImGui::GetColorU32(ImGuiCol_TextDisabled),line);
        }
        draw->PopClipRect();
        if (showFile)
            draw->AddLine({pos.x,pos.y+rowHeight+1},{pos.x+width,pos.y+rowHeight+1},ImGui::GetColorU32(ImGuiCol_Separator));
        ImGui::PopID();
    }
    state.revealSelected=false;
}

void drawFile(const char* label,const std::filesystem::path& path) {
    if (path.empty()) return;
    ImGui::TextDisabled("%s",label);
    const auto value=path.generic_u8string();
    ImGui::TextWrapped("%s",reinterpret_cast<const char*>(value.c_str()));
}

void drawRecord(const AssetBrowser& browser,const assets::AssetRecord& item,AssetBrowserState& state,StudioPanelState& probes) {
    if (const auto tile=browser.thumbnails().uv.find(item.id);tile!=browser.thumbnails().uv.end()) {
        const auto& uv=tile->second;
        const float side=std::min(80.0F,ImGui::GetContentRegionAvail().x);
        ImGui::Image(studioThumbnailTextureId,{side,side},{uv[0],uv[1]},{uv[2],uv[3]});
        if (probes.probe) probeStudioWidget(probes,"asset-thumbnail."+item.id);
    }
    ImGui::TextWrapped("%s",item.id.c_str());
    const auto kind=assets::assetKindName(item.kind);
    ImGui::TextDisabled("%.*s",static_cast<int>(kind.size()),kind.data());
    if (item.estimatedBytes) {
        ImGui::SameLine();
        if (item.estimatedBytes<1024) ImGui::TextDisabled("|  %llu B estimated",static_cast<unsigned long long>(item.estimatedBytes));
        else if (item.estimatedBytes<1024*1024) ImGui::TextDisabled("|  %.1f KiB estimated",item.estimatedBytes/1024.0);
        else ImGui::TextDisabled("|  %.1f MiB estimated",item.estimatedBytes/(1024.0*1024.0));
    }
    if (!item.tags.empty()) {
        const float right=ImGui::GetCursorScreenPos().x+ImGui::GetContentRegionAvail().x;
        ImGui::TextDisabled("Tags");
        for (const auto& tag:item.tags) {
            const float tagWidth=ImGui::CalcTextSize(tag.c_str()).x+2*ImGui::GetStyle().FramePadding.x;
            if (ImGui::GetItemRectMax().x+ImGui::GetStyle().ItemSpacing.x+tagWidth<=right)
                ImGui::SameLine();
            ImGui::PushID(tag.c_str());
            if (ImGui::SmallButton(tag.c_str())) state.tag=state.tag==tag?std::string{}:tag;
            ImGui::PopID();
        }
    }
    if (!item.dependencies.empty()) {
        ImGui::TextDisabled("Dependencies");
        for (const auto& id:item.dependencies) {
            const auto* target=browser.find(id);
            if (!target) { ImGui::TextWrapped("%s (missing)",id.c_str()); continue; }
            ImGui::PushID("dependency");
            if (ImGui::TextLink(id.c_str())) {
                const auto index=static_cast<std::size_t>(target-browser.records().data());
                if (std::ranges::find(state.matches,index)==state.matches.end()) clearFilters(state);
                state.selected=id;
                state.revealSelected=true;
            }
            if (probes.probe) probeStudioWidget(probes,"asset-dependency."+id);
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) ImGui::SetTooltip("%s",id.c_str());
            ImGui::PopID();
        }
    }
    drawFile("Source",item.sourcePath);
    drawFile("Cooked",item.cookedPath);
}

void drawPreviewControls(AssetPreview& preview,bool catalogWorkspace) {
    ImGui::TextWrapped("Previewing %s",std::string(preview.assetId()).c_str());
    const auto size=preview.bounds().halfExtents*2;
    ImGui::Text("%.2f x %.2f x %.2f m",size.x,size.y,size.z);
    ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##yaw",&preview.yaw,-180,180,"Yaw %.0f deg");
    ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##pitch",&preview.pitch,-80,80,"Pitch %.0f deg");
    ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##zoom",&preview.zoom,0.6F,3,"Distance %.2fx");
    if (ImGui::Button(catalogWorkspace?"Close preview":"Return to Map")) preview.close();
    ImGui::Separator();
}
}

bool drawStudioAssets(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,EditorSession& editor,
    AssetBrowserState& state,StudioPanelState& probes,bool enabled,std::optional<std::string>& dragAsset,bool catalogWorkspace) {
    bool placed=false;
    if (ImGui::Begin(catalogWorkspace?"Content Browser":"Asset Browser",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::BeginDisabled(!enabled);
        const auto width=ImGui::GetContentRegionAvail().x;
        const float gap=ImGui::GetStyle().ItemSpacing.x;
        const float buttonPadding=2*ImGui::GetStyle().FramePadding.x;
        const auto* filterLabel=state.kind||!state.tag.empty()?"Filters *":"Filters";
        const bool expanded=width>=ImGui::GetFontSize()*41;
        const float folderWidth=ImGui::GetFontSize()*6.5F;
        const float filters=(expanded?212+gap:ImGui::CalcTextSize(filterLabel).x+buttonPadding)+gap+folderWidth;
        const auto* selected=browser.find(state.selected);
        const bool texture=selected&&selected->kind==assets::AssetKind::Texture;
        const char* placeLabel=catalogWorkspace?"Place in World":"Place";
        const float commands=texture?ImGui::CalcTextSize("Apply to selection").x+buttonPadding:
            ImGui::CalcTextSize("Preview").x+ImGui::CalcTextSize(placeLabel).x+2*buttonPadding+gap;
        const bool wrap=width-filters-commands-2*gap<96;
        ImGui::SetNextItemWidth(wrap?std::max(72.0F,width-filters-gap):width-filters-commands-2*gap);
        ImGui::InputTextWithHint("##asset-search","Search assets, paths or tags",state.search.data(),state.search.size());
        probeStudioWidget(probes,"asset-search");
        ImGui::SameLine();
        if (expanded) drawFilters(browser,state);
        else {
            if (ImGui::Button(filterLabel)) ImGui::OpenPopup("Asset filters");
            if (ImGui::BeginPopup("Asset filters")) { drawFilters(browser,state); ImGui::EndPopup(); }
        }
        ImGui::SameLine();
        drawFolders(browser,state,probes,folderWidth);
        if (!wrap) ImGui::SameLine();
        if (texture) {
            const auto* target=editor.object();
            const bool canApply=target&&(std::holds_alternative<world::WorldBox>(target->data)||
                                        std::holds_alternative<world::WorldMeshInstance>(target->data));
            ImGui::BeginDisabled(!canApply||selected->cookedPath.empty());
            if (ImGui::Button("Apply to selection")) {
                if (resources.applyTexture(browser,editor,selected->id,target->textureTiling)) {
                    preview.close();
                    placed=catalogWorkspace;
                }
            }
            probeStudioWidget(probes,"asset-apply-texture");
            ImGui::EndDisabled();
            if (!canApply&&ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
                ImGui::SetTooltip("Select a box or mesh in Map & World first.");
        } else {
        ImGui::BeginDisabled(!selected||selected->kind!=assets::AssetKind::Mesh||selected->cookedPath.empty());
        if (ImGui::Button("Preview")&&selected) (void)preview.open(browser,selected->id);
        probeStudioWidget(probes,"asset-preview");
        ImGui::SameLine();
        if (ImGui::Button(placeLabel)&&selected&&resources.arm(browser,editor,selected->id)) {
            preview.close();
            placed=true;
        }
        probeStudioWidget(probes,"asset-place");
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) ImGui::SetTooltip("Choose a surface in World to place this mesh. Esc cancels.");
        ImGui::EndDisabled();
        }
        updateMatches(browser,state);
        if (ImGui::BeginChild("##asset-list",{(width-gap)*0.51F,0},ImGuiChildFlags_Borders))
            drawCatalogRows(browser,state,probes,enabled&&!catalogWorkspace,catalogWorkspace,dragAsset);
        ImGui::EndChild();
        ImGui::SameLine();
        if (ImGui::BeginChild("##asset-details",{0,0},ImGuiChildFlags_Borders)) {
            if (state.inspected!=state.selected) {
                ImGui::SetScrollY(0);
                state.inspected=state.selected;
                if (catalogWorkspace) {
                    preview.close();
                    const auto* asset=browser.find(state.selected);
                    if (asset&&asset->kind==assets::AssetKind::Mesh&&!asset->cookedPath.empty())
                        (void)preview.open(browser,asset->id);
                }
            }
            if (!resources.error().empty()) ImGui::TextWrapped("%s",resources.error().c_str());
            if (!preview.error().empty()) ImGui::TextWrapped("%s",std::string(preview.error()).c_str());
            if (editor.pendingMesh)
                ImGui::TextWrapped("Place on %s | %.0f deg | Esc cancels",editor.placement.surface?"surface":"grid",editor.placement.yawDegrees);
            if (preview.active()) drawPreviewControls(preview,catalogWorkspace);
            if (const auto* item=browser.find(state.selected)) drawRecord(browser,*item,state,probes);
            else ImGui::TextWrapped(catalogWorkspace?"Select a catalog asset to see its files and dependencies.":"Select an asset to inspect.");
        }
        ImGui::EndChild();
        ImGui::EndDisabled();
    }
    ImGui::End();
    return placed;
}

} // namespace novacore::editor
