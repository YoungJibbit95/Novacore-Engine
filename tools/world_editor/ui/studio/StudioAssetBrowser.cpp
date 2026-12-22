#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioMeshAudit.hpp"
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
    state.inMap=false;
    state.search[0]='\0';
    state.kind=0;
    state.tag.clear();
    state.folder.clear();
    state.category.clear();
}

void updateMatches(const AssetBrowser& browser,AssetBrowserState& state,const MapAssetUsage& usage) {
    const auto version=state.inMap?usage.version():0;
    if (state.mapVersionUsed==version&&state.revisionUsed==browser.catalogRevision()&&state.kindUsed==state.kind&&
        state.queryUsed==state.search.data()&&state.tagUsed==state.tag&&state.folderUsed==state.folder&&
        state.categoryUsed==state.category) return;
    const auto kind=state.kind==0?std::optional<assets::AssetKind>{}:kinds[state.kind-1];
    const auto* used=state.inMap?&usage:nullptr;
    state.matches=browser.filter(state.search.data(),kind,state.tag,state.folder,state.category,&state.categoryCounts,used);
    if (!state.categoryCounts.contains(state.category)) {
        state.category.clear();
        state.matches=browser.filter(state.search.data(),kind,state.tag,state.folder,{},nullptr,used);
    }
    state.categoryUsed=state.category;
    state.folderUsed=state.folder;
    state.revisionUsed=browser.catalogRevision();
    state.mapVersionUsed=version;
    state.kindUsed=state.kind;
    state.queryUsed=state.search.data();
    state.tagUsed=state.tag;
}

void drawCategory(AssetBrowserState& state,StudioPanelState& probes,float width,bool children) {
    const auto slash=state.category.find('/');
    const auto group=state.category.substr(0,slash);
    const auto parent=children?group:std::string{};
    const auto current=children?state.category:group;
    const auto all=children?"All subcategories":"All categories";
    const auto preview=current==parent?all:current.substr(children?slash+1:0);
    const auto id=children?"asset-subcategory":"asset-category";
    ImGui::SetNextItemWidth(width);
    if (current!=parent) ImGui::PushStyleColor(ImGuiCol_FrameBg,ImGui::GetStyleColorVec4(ImGuiCol_Header));
    const bool open=ImGui::BeginCombo(children?"##subcategory":"##category",preview.c_str(),ImGuiComboFlags_HeightLarge);
    if (current!=parent) ImGui::PopStyleColor();
    if (!open) {
        probeStudioWidget(probes,id);
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
            ImGui::SetTooltip("%s (%zu)",preview.c_str(),state.categoryCounts.at(current));
        return;
    }
    ImGui::PushID(id);
    const auto option=[&](const std::string& path,const std::string& label,std::size_t count) {
        const auto text=label+"  ("+std::to_string(count)+")";
        const bool selected=current==path;
        ImGui::PushID(path.c_str());
        if (ImGui::Selectable(text.c_str(),selected)) state.category=path;
        if (probes.probe) probeStudioWidget(probes,path==parent?std::string(id)+".all":"asset-category."+path);
        if (selected) ImGui::SetItemDefaultFocus();
        ImGui::PopID();
    };
    option(parent,all,state.categoryCounts.at(parent));
    ImGui::Separator();
    const auto prefix=children?parent+"/":std::string{};
    for (const auto& [path,count]:state.categoryCounts) {
        if (path.empty()||!path.starts_with(prefix)||path.find('/',prefix.size())!=path.npos) continue;
        option(path,path.substr(prefix.size()),count);
    }
    ImGui::PopID();
    ImGui::EndCombo();
}

void drawBrowserFilters(const AssetBrowser& browser,AssetBrowserState& state,StudioPanelState& probes,
                        float width,float commands) {
    updateMatches(browser,state,probes.mapUsage);
    const auto gap=ImGui::GetStyle().ItemSpacing.x;
    const auto pad=2*ImGui::GetStyle().FramePadding.x;
    const auto font=ImGui::GetFontSize();
    const auto prefix=state.category.substr(0,state.category.find('/'))+"/";
    const auto first=state.categoryCounts.lower_bound(prefix);
    const bool hasChildren=first!=state.categoryCounts.end()&&first->first.starts_with(prefix);
    const auto categoryWidth=ImGui::CalcTextSize("All categories").x+pad+ImGui::GetFrameHeight()+font;
    const auto childWidth=ImGui::CalcTextSize("All subcategories").x+pad+ImGui::GetFrameHeight();
    const auto categories=categoryWidth+(hasChildren?gap+childWidth:0);
    const auto clearWidth=ImGui::CalcTextSize("Clear").x+pad;
    const auto folderWidth=font*6.5F;
    const auto* filterLabel=state.kind||!state.tag.empty()?"Filters *":"Filters";
    const auto compact=ImGui::CalcTextSize("Filters *").x+pad;
    const auto fixed=categories+clearWidth+folderWidth+commands+5*gap;
    const bool expanded=width>=fixed+212+gap+font*9;
    const auto remaining=width-fixed-(expanded?212+gap:compact);
    const bool wrap=remaining<font*5;
    const bool stack=width<categories+clearWidth+font*5+2*gap;
    drawCategory(state,probes,stack?width*(hasChildren?0.48F:1):categoryWidth,false);
    if (hasChildren&&!state.category.empty()) {
        ImGui::SameLine();
        drawCategory(state,probes,stack?-1:childWidth,true);
    }
    if (!stack) ImGui::SameLine();
    const auto searchWidth=wrap?ImGui::GetContentRegionAvail().x-clearWidth-gap:remaining;
    ImGui::SetNextItemWidth(std::max(40.0F,searchWidth));
    ImGui::InputTextWithHint("##asset-search",searchWidth<font*13?"Search":"Search assets, paths or tags",
                             state.search.data(),state.search.size());
    probeStudioWidget(probes,"asset-search");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
        ImGui::SetTooltip("Search words across the asset ID, path, type, category and tags in any order.");
    ImGui::SameLine();
    ImGui::BeginDisabled(!state.inMap&&!state.search[0]&&!state.kind&&state.tag.empty()&&state.folder.empty()&&state.category.empty());
    if (ImGui::Button("Clear")) clearFilters(state);
    probeStudioWidget(probes,"asset-clear");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) ImGui::SetTooltip("Clear search and all filters");
    ImGui::EndDisabled();
    if (!wrap) ImGui::SameLine();
    if (expanded) drawFilters(browser,state);
    else {
        if (ImGui::Button(filterLabel,{compact,0})) ImGui::OpenPopup("Asset filters");
        if (ImGui::BeginPopup("Asset filters")) { drawFilters(browser,state); ImGui::EndPopup(); }
    }
    ImGui::SameLine();
    drawFolders(browser,state,probes,folderWidth);
    if (!wrap||width>=compact+folderWidth+commands+2*gap) ImGui::SameLine();
}

void drawCatalogRows(const AssetBrowser& browser,AssetBrowserState& state,StudioPanelState& probes,
                     bool canDrag,bool catalogWorkspace,std::optional<std::string>& dragAsset) {
    if (ImGui::Checkbox("In map",&state.inMap)) updateMatches(browser,state,probes.mapUsage);
    probeStudioWidget(probes,"asset-in-map");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip) && ImGui::BeginTooltip()) {
        ImGui::PushTextWrapPos(ImGui::GetFontSize()*19);
        drawMapBudget(probes.mapUsage);
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
    }
    if (ImGui::GetContentRegionAvail().x>ImGui::GetFontSize()*13) ImGui::SameLine();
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
        if (ImGui::Selectable("##record",selected,0,{0,rowHeight})) {
            state.selected=item.id;
            state.details=true;
        }
        if (probes.probe) probeStudioWidget(probes,"asset."+item.id);
        // Keep ownership after a genuine row drag leaves the clipped list.
        if (canDrag&&item.kind==assets::AssetKind::Mesh&&!item.cookedPath.empty()&&
            ImGui::IsItemActive()&&ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            state.selected=item.id;
            dragAsset=item.id;
        }
        const auto* uses=probes.mapUsage.find(item.id);
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) {
            if (uses && uses->meshInstances) ImGui::SetTooltip("%s\n%zu mesh instances",item.id.c_str(),uses->meshInstances);
            else if (uses && uses->textureOverrides) ImGui::SetTooltip("%s\n%zu texture overrides",item.id.c_str(),uses->textureOverrides);
            else ImGui::SetTooltip("%s",item.id.c_str());
        }
        if (state.revealSelected&&selected) ImGui::SetScrollHereY(0.5F);
        auto* draw=ImGui::GetWindowDrawList();
        const bool showKind=width>=font*12;
        if (selected) draw->AddRectFilled(pos,{pos.x+3,pos.y+rowHeight},ImGui::GetColorU32(ImGuiCol_CheckMark));
        float start=pos.x+6;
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
        float right=pos.x+width;
        if (uses && uses->meshInstances && right-start>font*10) {
            const auto quantity="x"+std::to_string(uses->meshInstances);
            right-=ImGui::CalcTextSize(quantity.c_str()).x+5;
            draw->AddText({right+3,pos.y+1},ImGui::GetColorU32(ImGuiCol_TextDisabled),quantity.c_str());
        }
        draw->PushClipRect({start,pos.y},{right,pos.y+rowHeight},true);
        draw->AddText({start,pos.y+1},ImGui::GetColorU32(ImGuiCol_Text),item.id.c_str());
        if (showFile) {
            const auto& path=item.cookedPath.empty()?item.sourcePath:item.cookedPath;
            const auto file=path.filename().u8string();
            const auto line=file.empty()?AssetBrowser::categoryPath(item).data():reinterpret_cast<const char*>(file.c_str());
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
        drawAssetEstimate(item.estimatedBytes);
    }
    const auto category=AssetBrowser::categoryPath(item);
    if (category!="Uncategorized") {
        ImGui::TextDisabled("Category");
        ImGui::SameLine();
        ImGui::TextWrapped("%s",category.data());
    }
    if (std::ranges::any_of(item.tags,[](const auto& tag){return !tag.starts_with(AssetBrowser::categoryPrefix);})) {
        const float right=ImGui::GetCursorScreenPos().x+ImGui::GetContentRegionAvail().x;
        ImGui::TextDisabled("Tags");
        for (const auto& tag:item.tags) {
            if (tag.starts_with(AssetBrowser::categoryPrefix)) continue;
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
    if (preview.surfaceSample()) ImGui::TextWrapped("World box sample / 1x tiling");
    const auto size=preview.bounds().halfExtents*2;
    ImGui::TextWrapped("%.2f x %.2f x %.2f m",size.x,size.y,size.z);
    ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##yaw",&preview.yaw,-180,180,"Yaw %.0f deg");
    ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##pitch",&preview.pitch,-80,80,"Pitch %.0f deg");
    ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##zoom",&preview.zoom,0.6F,3,"Distance %.2fx");
    if (ImGui::Button("Reset view")) { preview.yaw=-36; preview.pitch=-20; preview.zoom=1; }
    if (ImGui::GetContentRegionAvail().x>ImGui::GetFontSize()*16) ImGui::SameLine();
    if (ImGui::Button(catalogWorkspace?"Close preview":"Return to Map")) preview.close();
    if (preview.active() && ImGui::TreeNode("Preview materials")) {
        if (const auto mesh=preview.sourceMesh()) drawSourceMaterials(*mesh);
        else ImGui::TextWrapped("Material information unavailable.");
        ImGui::TreePop();
    }
    ImGui::Separator();
}

bool browserButton(const char* label,float width,bool active) {
    if (active) ImGui::PushStyleColor(ImGuiCol_Button,ImGui::GetStyleColorVec4(ImGuiCol_Header));
    const bool clicked=ImGui::Button(label,{width,0});
    if (active) ImGui::PopStyleColor();
    return clicked;
}

void compactNavigation(const AssetBrowser& browser,AssetBrowserState& state,StudioPanelState& probes,float width) {
    const auto gap=ImGui::GetStyle().ItemSpacing.x;
    const float half=(width-gap)*0.5F;
    if (browserButton("Assets",half,!state.details)) state.details=false;
    probeStudioWidget(probes,"asset-list-tab");
    ImGui::SameLine();
    ImGui::BeginDisabled(!browser.find(state.selected));
    if (browserButton("Details",half,state.details)) state.details=true;
    probeStudioWidget(probes,"asset-details-tab");
    ImGui::EndDisabled();
    if (state.details) return;
    updateMatches(browser,state,probes.mapUsage);
    const auto clearWidth=ImGui::CalcTextSize("Clear").x+2*ImGui::GetStyle().FramePadding.x;
    ImGui::SetNextItemWidth(std::max(32.0F,width-gap-clearWidth));
    ImGui::InputTextWithHint("##asset-search","Search assets",state.search.data(),state.search.size());
    probeStudioWidget(probes,"asset-search");
    ImGui::SameLine();
    if (ImGui::Button("Clear")) clearFilters(state);
    probeStudioWidget(probes,"asset-clear");
    const bool filtered=state.kind || !state.tag.empty() || !state.category.empty() || !state.folder.empty();
    if (browserButton(filtered?"Filters active":"Filters",-1,filtered)) ImGui::OpenPopup("Asset filters");
    probeStudioWidget(probes,"asset-filters");
    if (ImGui::BeginPopup("Asset filters")) {
        drawCategory(state,probes,220,false);
        const auto prefix=state.category.substr(0,state.category.find('/'))+"/";
        const auto first=state.categoryCounts.lower_bound(prefix);
        if (!state.category.empty() && first!=state.categoryCounts.end() && first->first.starts_with(prefix))
            drawCategory(state,probes,220,true);
        drawFolders(browser,state,probes,220);
        drawFilters(browser,state);
        ImGui::EndPopup();
    }
}

bool drawReplacementAction(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,
                           EditorSession& editor,AssetBrowserState& state,StudioPanelState& probes) {
    const auto* asset=browser.find(state.selected);
    if (!asset || asset->kind!=assets::AssetKind::Mesh || editor.selectionOrder().empty()) return false;
    if (state.replacementTarget!=asset->id || state.selectionUsed!=editor.selectionVersion() ||
        state.generationUsed!=editor.documentGeneration || state.editUsed!=editor.revision) {
        state.replacementTarget=asset->id;
        state.selectionUsed=editor.selectionVersion();
        state.generationUsed=editor.documentGeneration;
        state.editUsed=editor.revision;
        state.replacementError.clear();
        state.replaceable=0;
        for (const auto& o:editor.doc.objects) {
            const auto* mesh=std::get_if<world::WorldMeshInstance>(&o.data);
            if (mesh && mesh->assetId!=asset->id && editor.selectionRank(o.id)) ++state.replaceable;
        }
    }
    const bool busy=editor.drag || editor.numericRow || editor.pendingMesh || editor.wall.active;
    const auto* reason=asset->cookedPath.empty()?"No cooked mesh":
        !state.replaceable?"No different meshes selected":busy?"Finish the current edit first":nullptr;
    if (reason) { ImGui::TextWrapped("%s",reason); return false; }
    const auto label="Try on "+std::to_string(state.replaceable)+(state.replaceable==1?" mesh":" meshes");
    const bool trySwap=ImGui::Button(label.c_str(),{-1,0});
    probeStudioWidget(probes,"asset-try-selection");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
        ImGui::SetTooltip("Compare in World before applying. Keeps per-instance texture overrides.\n"
                          "Skips non-mesh objects and meshes already using this asset.");
    if (trySwap) {
        if (resources.previewReplacement(browser,editor,asset->id)) {
            preview.close();
            state.replacementError.clear();
            return true;
        }
        state.replacementError=editor.status;
    }
    if (!state.replacementError.empty()) ImGui::TextWrapped("%s",state.replacementError.c_str());
    return false;
}
}

bool revealStudioAsset(const AssetBrowser& browser,AssetBrowserState& state,std::string_view id) {
    if (id.empty() || !browser.find(id)) return false;
    state.selected=std::string(id);
    clearFilters(state);
    state.revealSelected=true;
    state.details=true;
    return true;
}

bool drawStudioAssets(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,EditorSession& editor,
    AssetBrowserState& state,StudioPanelState& probes,bool enabled,std::optional<std::string>& dragAsset,bool catalogWorkspace) {
    bool placed=false;
    if (ImGui::Begin(catalogWorkspace?"Content Browser":"Asset Browser",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::BeginDisabled(!enabled);
        probes.mapUsage.update(editor,&browser.manifest(),browser.catalogRevision());
        const auto width=ImGui::GetContentRegionAvail().x;
        const float gap=ImGui::GetStyle().ItemSpacing.x;
        const float buttonPadding=2*ImGui::GetStyle().FramePadding.x;
        if (state.revisionUsed!=browser.catalogRevision()) {
            state.inspected.clear();
            state.replacementError.clear();
            if (state.revisionUsed) preview.close();
        }
        const auto* selected=browser.find(state.selected);
        if (!selected) state.details=false;
        const bool narrow=width<ImGui::GetFontSize()*30;
        if (narrow) compactNavigation(browser,state,probes,width);
        const bool details=!narrow || state.details;
        const bool texture=selected&&selected->kind==assets::AssetKind::Texture;
        const bool inspecting=preview.active() && preview.assetId()==state.selected;
        const bool placing=editor.pendingMesh && editor.pendingMesh->assetId==state.selected;
        const char* previewLabel=inspecting?"Close":"Preview";
        const char* placeLabel=placing?"Cancel":catalogWorkspace&&!narrow?"Place in World":"Place";
        const char* applyLabel=narrow?"Apply":"Apply to active";
        const float commands=ImGui::CalcTextSize(previewLabel).x+
            ImGui::CalcTextSize(texture?applyLabel:placeLabel).x+2*buttonPadding+gap;
        if (!narrow) drawBrowserFilters(browser,state,probes,width,commands);
        const float size=narrow?(width-gap)*0.5F:0;
        if (details) {
            ImGui::BeginDisabled(!selected||(!texture&&selected->kind!=assets::AssetKind::Mesh)||selected->cookedPath.empty());
            if (browserButton(previewLabel,size,inspecting)&&selected) {
                if (inspecting) preview.close();
                else if (preview.open(browser,selected->id)) editor.pendingMesh.reset();
            }
            probeStudioWidget(probes,"asset-preview");
            ImGui::EndDisabled();
            ImGui::SameLine();
        }
        if (details && texture) {
            const auto* target=editor.object();
            const bool canApply=target&&(std::holds_alternative<world::WorldBox>(target->data)||
                                        std::holds_alternative<world::WorldMeshInstance>(target->data));
            ImGui::BeginDisabled(!canApply||selected->cookedPath.empty());
            if (ImGui::Button(applyLabel,{size,0})) {
                if (resources.applyTexture(browser,editor,selected->id,target->textureTiling)) {
                    preview.close();
                    placed=catalogWorkspace;
                }
            }
            probeStudioWidget(probes,"asset-apply-texture");
            ImGui::EndDisabled();
            if (!canApply&&ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
                ImGui::SetTooltip("Select a box or mesh in Map & World first.");
        } else if (details) {
            ImGui::BeginDisabled(!selected||selected->kind!=assets::AssetKind::Mesh||selected->cookedPath.empty());
            if (browserButton(placeLabel,size,placing)&&selected) {
                if (placing) { editor.pendingMesh.reset(); editor.status="Placement cancelled"; }
                else if (resources.arm(browser,editor,selected->id)) {
                    preview.close();
                    placed=true;
                }
            }
            probeStudioWidget(probes,"asset-place");
            if (!placing && ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
                ImGui::SetTooltip("Choose a surface in World to place this mesh. Esc cancels.");
            ImGui::EndDisabled();
        }
        updateMatches(browser,state,probes.mapUsage);
        if (!narrow || !details) {
            if (ImGui::BeginChild("##asset-list",{narrow?0:(width-gap)*0.51F,0},ImGuiChildFlags_Borders))
                drawCatalogRows(browser,state,probes,enabled&&!catalogWorkspace,catalogWorkspace,dragAsset);
            ImGui::EndChild();
            if (!narrow) ImGui::SameLine();
        }
        if (details && ImGui::BeginChild("##asset-details",{0,0},ImGuiChildFlags_Borders)) {
            if (state.inspected!=state.selected) {
                ImGui::SetScrollY(0);
                state.inspected=state.selected;
                state.replacementError.clear();
                if (catalogWorkspace && !placed) {
                    preview.close();
                    const auto* asset=browser.find(state.selected);
                    if (asset && !asset->cookedPath.empty() &&
                        (asset->kind==assets::AssetKind::Mesh || asset->kind==assets::AssetKind::Texture))
                        (void)preview.open(browser,asset->id);
                }
            }
            ImGui::PushID(state.selected.c_str());
            if (drawSelectInstances(editor,probes,state.selected)) {
                preview.close();
                placed=catalogWorkspace;
            }
            if (drawReplacementAction(browser,preview,resources,editor,state,probes)) placed=catalogWorkspace;
            ImGui::PopID();
            if (const auto* item=browser.find(state.selected); item && item->kind==assets::AssetKind::Texture) {
                if (const auto* target=editor.object()) {
                    ImGui::TextWrapped("Active / %s",target->id.c_str());
                    ImGui::TextWrapped("Surface / %s   %.2fx",target->textureAssetId.empty()?"Original":
                                       target->textureAssetId.c_str(),target->textureTiling);
                    if (std::holds_alternative<world::WorldMeshInstance>(target->data))
                        ImGui::TextWrapped("Applies base color only. Keeps the mesh's other maps.");
                    else if (std::holds_alternative<world::WorldBox>(target->data))
                        ImGui::TextWrapped("Applies the surface and its available PBR layers.");
                    else ImGui::TextWrapped("Select a mesh or box in World.");
                } else ImGui::TextWrapped("Select a mesh or box in World to apply this texture.");
            }
            if (!resources.error().empty()) ImGui::TextWrapped("%s",resources.error().c_str());
            if (!preview.error().empty()) ImGui::TextWrapped("%s",std::string(preview.error()).c_str());
            if (editor.pendingMesh)
                ImGui::TextWrapped("Place on %s | %.0f deg | Esc cancels",editor.placement.surface?"surface":"grid",editor.placement.yawDegrees);
            if (preview.active()) drawPreviewControls(preview,catalogWorkspace);
            if (const auto* item=browser.find(state.selected)) {
                drawRecord(browser,*item,state,probes);
                if (const auto* uses=probes.mapUsage.find(item->id)) {
                    if (uses->textureOverrides) ImGui::TextWrapped("%zu texture overrides in map",uses->textureOverrides);
                    if (ImGui::TreeNode("Map estimates")) {
                        drawMapBudget(probes.mapUsage);
                        ImGui::TreePop();
                    }
                } else if (catalogWorkspace) ImGui::TextDisabled("Not used in this map");
            }
            else ImGui::TextWrapped(catalogWorkspace?"Select a catalog asset to see its files and dependencies.":"Select an asset to inspect.");
        }
        if (details) ImGui::EndChild();
        ImGui::EndDisabled();
    }
    ImGui::End();
    return placed;
}

} // namespace novacore::editor
