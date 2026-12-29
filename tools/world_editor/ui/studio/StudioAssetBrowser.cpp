#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioAssetBrowserComparison.hpp"
#include "ui/studio/StudioMeshAudit.hpp"
#include "assets/AssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioDrawData.hpp"
#include "ui/studio/StudioTheme.hpp"
#include "ui/studio/StudioKits.hpp"
#include "ui/studio/StudioPalettes.hpp"
#include "imgui.h"
#include <cmath>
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
    state.objectTag.clear();
    state.tag.clear();
    state.folder.clear();
    state.category.clear();
}

void updateMatches(const AssetBrowser& browser,AssetBrowserState& state,const MapAssetUsage& usage) {
    if (!state.objectTag.empty()&&!browser.objectCounts().contains(state.objectTag)) state.objectTag.clear();
    const auto version=state.inMap?usage.version():0;
    if (state.mapVersionUsed==version&&state.revisionUsed==browser.catalogRevision()&&state.kindUsed==state.kind&&
        state.queryUsed==state.search.data()&&state.tagUsed==state.tag&&state.folderUsed==state.folder&&
        state.categoryUsed==state.category&&state.objectTag==state.objectUsed) return;
    const auto kind=state.kind==0?std::optional<assets::AssetKind>{}:kinds[state.kind-1];
    const auto* used=state.inMap?&usage:nullptr;
    state.matches=browser.filter(state.search.data(),kind,state.tag,state.folder,state.category,&state.categoryCounts,used,state.objectTag);
    if (!state.categoryCounts.contains(state.category)) {
        state.category.clear();
        state.matches=browser.filter(state.search.data(),kind,state.tag,state.folder,{},nullptr,used,state.objectTag);
    }
    state.resetScroll=true;

    state.objectUsed=state.objectTag;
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
    ImGui::BeginDisabled(!state.inMap&&!state.search[0]&&!state.kind&&state.tag.empty()&&state.folder.empty()&&state.category.empty()&&state.objectTag.empty());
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

bool viewButton(const char* label,bool tiles,bool selected) {
    const auto size=ImGui::GetFrameHeight();
    if (selected) ImGui::PushStyleColor(ImGuiCol_Button,ImGui::GetStyleColorVec4(ImGuiCol_Header));
    const bool clicked=ImGui::Button(label,{size,size});
    if (selected) ImGui::PopStyleColor();
    const auto a=ImGui::GetItemRectMin();
    auto* draw=ImGui::GetWindowDrawList();
    const auto color=ImGui::GetColorU32(selected?ImGuiCol_CheckMark:ImGuiCol_Text);
    const auto x=a.x+size*0.5F,y=a.y+size*0.5F;
    if (tiles) {
        for (float dx:{-6.F,1.F}) for (float dy:{-6.F,1.F})
            draw->AddRectFilled({x+dx,y+dy},{x+dx+5,y+dy+5},color,1.F);
    } else for (float dy:{-5.F,0.F,5.F}) {
        draw->AddRectFilled({x-6,y+dy-1},{x-4,y+dy+1},color);
        draw->AddRectFilled({x-2,y+dy-1},{x+6,y+dy+1},color);
    }
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
        ImGui::SetTooltip("%s",tiles?"Thumbnail tiles":"Compact list");
    return clicked;
}

// Presentation only. Search, drag, selection and tooltips keep the exact ID.
std::string displayName(std::string_view id) {
    const auto slash=id.find_last_of("/\\");
    if (slash!=id.npos && slash+1<id.size()) id.remove_prefix(slash+1);
    for (std::string_view prefix:{"map_","mesh_","tex_","texture_"}) {
        if (id.starts_with(prefix) && id.size()>prefix.size()) {
            id.remove_prefix(prefix.size());
            break;
        }
    }
    std::string name{id};
    std::ranges::replace(name,'_',' ');
    if (!name.empty() && name[0]>='a' && name[0]<='z')
        name[0]=static_cast<char>(name[0]-'a'+'A');
    return name;
}

void drawTile(const AssetBrowser& browser,const assets::AssetRecord& item,ImVec2 pos,float width,float height,
              bool selected,bool hovered,const MapAssetReferences* uses) {
    const auto font=ImGui::GetFontSize();
    auto* draw=ImGui::GetWindowDrawList();
    const ImVec2 end{pos.x+width,pos.y+height};
    const auto accent=ImGui::GetColorU32(ImGuiCol_CheckMark);
    const auto text=ImGui::GetColorU32(ImGuiCol_Text);
    const auto muted=ImGui::GetColorU32(ImGuiCol_TextDisabled);
    if (selected) studioHalo(*draw,pos,end,accent,7);
    draw->AddRectFilled(pos,end,ImGui::GetColorU32(selected?ImGuiCol_Header:
        hovered?ImGuiCol_ButtonHovered:ImGuiCol_FrameBg),7);
    draw->AddRect(pos,end,selected?accent:ImGui::GetColorU32(ImGuiCol_Border),7,0,selected?2.F:1.F);
    draw->PushClipRect({pos.x+4,pos.y+3},{end.x-4,end.y-3},true);
    const float caption=end.y-2*font-8;
    const float side=std::min(width-12,caption-pos.y-8);
    const auto center=ImVec2{pos.x+width*0.5F,(pos.y+caption)*0.5F};
    const auto tile=browser.thumbnails().uv.find(item.id);
    if (tile!=browser.thumbnails().uv.end()&&side>0) {
        const auto& uv=tile->second;
        const float h=side*0.5F;
        draw->AddImageRounded(studioThumbnailTextureId,{center.x-h,center.y-h},{center.x+h,center.y+h},
            {uv[0],uv[1]},{uv[2],uv[3]},ImGui::GetColorU32(ImVec4{1,1,1,1}),5);
    } else {
        const auto color=ImGui::GetColorU32(ImGuiCol_TextDisabled,0.64F);
        const float x=center.x,y=center.y;
        draw->AddRect({x-12,y-10},{x+12,y+10},color,4,0,1.5F);
        draw->AddCircleFilled({x+5,y-4},2.4F,color,10);
        draw->AddTriangleFilled({x-9,y+6},{x-2,y-3},{x+6,y+6},color);
    }
    if (selected) {
        draw->AddCircleFilled({end.x-13,pos.y+13},7,accent,16);
        const auto ink=ImGui::GetColorU32(ImGuiCol_ChildBg);
        draw->AddLine({end.x-17,pos.y+13},{end.x-14,pos.y+16},ink,1.8F);
        draw->AddLine({end.x-14,pos.y+16},{end.x-9,pos.y+10},ink,1.8F);
    }
    // Preserve distinguishing numeric suffixes on long IDs, cutting at UTF-8 boundaries.
    const auto name=displayName(item.id);
    const char* first=name.data();
    const char* last=first+name.size();
    float left=pos.x+7;
    if (ImGui::CalcTextSize(first,last).x>width-14) {
        draw->AddText({left,caption},muted,"...");
        left+=ImGui::CalcTextSize("...").x;
        const float available=end.x-7-left;
        first=last;
        float used=0;
        while (first>name.data()) {
            auto* before=first-1;
            while (before>name.data()&&(*before&0xc0)==0x80) --before;
            used+=ImGui::CalcTextSize(before,first).x;
            if (used>available) break;
            first=before;
        }
    }
    draw->AddText({left,caption},text,first,last);
    const auto kind=assets::assetKindName(item.kind);
    const float line=caption+font+2;
    draw->AddText({pos.x+7,line},selected?accent:muted,kind.data(),kind.data()+kind.size());
    if (uses && (uses->meshInstances || uses->textureOverrides)) {
        const auto count="x"+std::to_string(uses->meshInstances+uses->textureOverrides);
        const auto start=end.x-7-ImGui::CalcTextSize(count.c_str()).x;
        if (start>pos.x+12+ImGui::CalcTextSize(kind.data(),kind.data()+kind.size()).x)
            draw->AddText({start,line},accent,count.c_str());
    }
    draw->PopClipRect();
}

void drawCatalogItems(const AssetBrowser& browser,AssetBrowserState& state,StudioPanelState& probes,
                      bool canDrag,bool catalogWorkspace,std::optional<std::string>& dragAsset,bool tiles) {
    const auto font=ImGui::GetFontSize();
    const auto available=ImGui::GetContentRegionAvail();
    const auto gap=ImGui::GetStyle().ItemSpacing;
    const int columns=tiles?std::max(1,static_cast<int>((available.x+gap.x)/(6.2F*font+gap.x))):1;
    const float width=std::max(1.F,std::floor((available.x+gap.x)/static_cast<float>(columns)-gap.x));
    const bool showFile=catalogWorkspace&&available.y>=font*10;
    const float idealHeight=std::clamp(width*0.70F,font*3.4F,font*6.4F)+2*font+14;
    const float rowHeight=tiles?std::floor(std::clamp(available.y,4*font+10,idealHeight)):
        (showFile?2*font+8:font+8);
    const int count=static_cast<int>(state.matches.size());
    ImGuiListClipper clip;
    clip.Begin((count+columns-1)/columns,rowHeight+gap.y);
    if (state.resetScroll) ImGui::SetScrollY(0);
    const int layout=tiles?columns:0;
    if (state.revealSelected || (!state.selected.empty() && layout!=state.previousColumns)) {
        const auto row=std::ranges::find_if(state.matches,[&](auto index){return browser.records()[index].id==state.selected;});
        if (row!=state.matches.end()) {
            clip.IncludeItemByIndex(static_cast<int>(row-state.matches.begin())/columns);
            state.revealSelected=true;
        }
    }
    state.previousColumns=layout;
    state.resetScroll=false;
    while (clip.Step()) for (int i=clip.DisplayStart*columns;i<std::min(count,clip.DisplayEnd*columns);++i) {
        if (i%columns) ImGui::SameLine();
        const auto& item=browser.records()[state.matches[static_cast<std::size_t>(i)]];
        const bool selected=item.id==state.selected;
        ImGui::PushID(item.id.c_str());
        const auto pos=ImGui::GetCursorScreenPos();
        if (tiles) {
            ImGui::PushStyleColor(ImGuiCol_Header,IM_COL32(0,0,0,0));
            ImGui::PushStyleColor(ImGuiCol_HeaderHovered,IM_COL32(0,0,0,0));
            ImGui::PushStyleColor(ImGuiCol_HeaderActive,IM_COL32(0,0,0,0));
        }
        const bool activated=ImGui::Selectable("##record",selected,0,{width,rowHeight});
        if (tiles) ImGui::PopStyleColor(3);
        if (activated) {
            state.selected=item.id;
            state.details=true;
            if (catalogWorkspace) state.inspected.clear();
        }
        if (probes.probe) probeStudioWidget(probes,"asset."+item.id);
        // Keep ownership after a genuine row drag leaves the clipped list.
        if (canDrag&&item.kind==assets::AssetKind::Mesh&&!item.cookedPath.empty()&&
            ImGui::IsItemActive()&&ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            // A Content drag is independent of the pinned comparison. Don't
            // load a second GLB or replace the selected A/B sample on hover.
            if (!catalogWorkspace) state.selected=item.id;
            dragAsset=item.id;
        }
        const auto* uses=probes.mapUsage.find(item.id);
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) {
            if (ImGui::BeginTooltip()) {
                ImGui::TextUnformatted(item.id.c_str());
                if (canDrag && item.kind==assets::AssetKind::Mesh && !item.cookedPath.empty())
                    ImGui::TextDisabled("Drag into World to place  /  Esc cancels");
                if (uses && uses->meshInstances) ImGui::Text("%zu mesh instances",uses->meshInstances);
                else if (uses && uses->textureOverrides) ImGui::Text("%zu texture overrides",uses->textureOverrides);
                if (!browser.thumbnails().uv.contains(item.id))
                    ImGui::TextDisabled("%s",browser.thumbnails().atlas
                        ?"Missing tile. Rebuild the catalog thumbnails."
                        :"Thumbnail atlas missing or invalid.");
                ImGui::EndTooltip();
            }
        }
        if (state.revealSelected&&selected) ImGui::SetScrollHereY(0.5F);
        if (tiles) {
            drawTile(browser,item,pos,width,rowHeight,selected,ImGui::IsItemHovered(),uses);
            ImGui::PopID();
            continue;
        }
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
        draw->AddText({start,pos.y+1},ImGui::GetColorU32(ImGuiCol_Text),displayName(item.id).c_str());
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

// Resolve both channels, including an override on a mesh. Dependency-only
// references never masquerade as objects that can be framed.
void updateMapLinks(const AssetBrowser& browser,EditorSession& editor,AssetBrowserState& state,
                    const MapAssetUsage& usage) {
    if (state.linksInitialized && state.linkVersion==usage.version() &&
        state.linkSelection==editor.selectionVersion()) return;
    state.linksInitialized=true;
    state.linkVersion=usage.version();
    state.linkSelection=editor.selectionVersion();
    state.activeMesh.clear();
    state.activeTexture.clear();
    const auto* active=editor.object();
    if (!active) return;
    if (const auto* mesh=std::get_if<world::WorldMeshInstance>(&active->data)) {
        const auto* record=browser.find(mesh->assetId);
        if (record && record->kind==assets::AssetKind::Mesh) state.activeMesh=record->id;
    }
    if (!active->textureAssetId.empty()) {
        const auto* record=browser.find(active->textureAssetId);
        if (record && record->kind==assets::AssetKind::Texture) state.activeTexture=record->id;
    }
}

void fromMap(const AssetBrowser& browser,AssetBrowserState& state,StudioPanelState& panels,const char* label) {
    const bool mesh=!state.activeMesh.empty(),surface=!state.activeTexture.empty();
    ImGui::BeginDisabled(!mesh&&!surface);
    ImGui::PushStyleColor(ImGuiCol_Text,workspaceAccent(Workspace::World));
    const bool pressed=ImGui::Button(label);
    ImGui::PopStyleColor();
    probeStudioWidget(panels,"asset-from-map");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled|ImGuiHoveredFlags_ForTooltip)) {
        if (!mesh&&!surface) ImGui::SetTooltip("Select a mapped mesh or textured object in World.");
        else ImGui::SetTooltip("Clear filters and reveal the active object's asset.\n%s%s%s",
            state.activeMesh.c_str(),mesh&&surface?"\n":"",state.activeTexture.c_str());
    }
    ImGui::EndDisabled();
    const auto reveal=[&](const std::string& id) {
        if (revealStudioAsset(browser,state,id)) {
            state.inspected.clear();
            updateMatches(browser,state,panels.mapUsage);
        }
    };
    if (pressed) {
        if (mesh&&surface) ImGui::OpenPopup("##map-links");
        else reveal(mesh?state.activeMesh:state.activeTexture);
    }
    if (ImGui::BeginPopup("##map-links")) {
        const auto option=[&](const char* title,const std::string& id,const char* probe) {
            if (id.empty()) return;
            if (ImGui::MenuItem(title)) reveal(id);
            probeStudioWidget(panels,probe);
            ImGui::PushTextWrapPos(ImGui::GetFontSize()*17);
            ImGui::TextDisabled("%s",id.c_str());
            ImGui::PopTextWrapPos();
        };
        option("Mesh",state.activeMesh,"asset-from-mesh");
        option("Base color",state.activeTexture,"asset-from-texture");
        ImGui::EndPopup();
    }
}

bool focusOccurrence(EditorSession& editor,StudioPanelState& panels,const assets::AssetRecord& item) {
    const auto* usage=panels.mapUsage.find(item.id);
    if (!usage) return false;
    const bool mesh=item.kind==assets::AssetKind::Mesh;
    const auto count=mesh?usage->meshInstances:item.kind==assets::AssetKind::Texture?usage->textureOverrides:0;
    if (!count) return false;
    const bool busy=editor.drag || editor.pendingMesh || editor.numericRow || editor.wall.active ||
                    editor.request!=FileRequest::None;
    ImGui::BeginDisabled(busy);
    ImGui::PushStyleColor(ImGuiCol_Button,ImVec4{0.065F,0.28F,0.31F,1});
    bool previous=false;
    if (count>1) {
        previous=ImGui::Button("Prev");
        probeStudioWidget(panels,"asset-previous-map");
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Frame the previous use of this asset in the map.");
        ImGui::SameLine();
    }
    const bool clicked=ImGui::Button(count==1?"Focus in map":"Next in map",{-1,0}) || previous;
    ImGui::PopStyleColor();
    probeStudioWidget(panels,"asset-focus-map");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled|ImGuiHoveredFlags_ForTooltip)) {
        if (busy) ImGui::SetTooltip("Finish the current edit first.");
        else ImGui::SetTooltip("Select and frame one of %zu %s in document order.\nClears the hierarchy search.",
            count,mesh?"mesh instances":"texture overrides");
    }
    ImGui::EndDisabled();
    if (!clicked||busy) return false;

    // Scan in the requested direction only on activation and wrap once.
    const auto& objects=editor.doc.objects;
    const auto* active=editor.object();
    auto index=active?static_cast<std::size_t>(active-objects.data()):(previous?0:objects.size());
    for (std::size_t i=0;i<objects.size();++i) {
        if (previous) index=index==0?objects.size()-1:index-1;
        else index=index>=objects.size()-1?0:index+1;
        const auto& object=objects[index];
        const auto* instance=std::get_if<world::WorldMeshInstance>(&object.data);
        if (mesh?(!instance||instance->assetId!=item.id):object.textureAssetId!=item.id) continue;
        editor.select(object.id);
        panels.search[0]='\0';
        panels.lastPressedObject.clear();
        panels.revealActiveMesh=true;
        panels.frameSelectionRequested=true;
        return true;
    }
    return false;
}

void drawCatalogRows(const AssetBrowser& browser,AssetBrowserState& state,StudioPanelState& probes,
                     bool canDrag,bool catalogWorkspace,std::optional<std::string>& dragAsset) {
    if (!browser.objectCounts().empty()) {
        const auto room=ImGui::GetContentRegionAvail().x;
        const auto gap=ImGui::GetStyle().ItemSpacing.x;
        const float spare=room-ImGui::CalcTextSize("In mapFind").x-3*ImGui::GetFrameHeight()-
            2*ImGui::GetStyle().FramePadding.x-6*gap;
        const bool inlineMenu=spare>=ImGui::GetFontSize()*6;
        ImGui::SetNextItemWidth(inlineMenu?std::min(spare,ImGui::GetFontSize()*11):-1.F);
        const auto prefix=AssetBrowser::objectPrefix.size();
        const auto* label=state.objectTag.empty()?"All objects":state.objectTag.c_str()+prefix;
        const bool open=ImGui::BeginCombo("##objects",label,ImGuiComboFlags_HeightLarge);
        if (!open) {
            probeStudioWidget(probes,"asset-objects");
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
                ImGui::SetTooltip("%s - Filter by object. Counts cover the full catalog.",label);
        } else {
            if (ImGui::Selectable("All objects",state.objectTag.empty())) state.objectTag.clear();
            probeStudioWidget(probes,"asset-objects.all");
            ImGui::Separator();
            for (const auto& [tag,total]:browser.objectCounts()) {
                const auto name=tag.substr(prefix);
                const auto option=name+"  ("+std::to_string(total)+")";
                if (ImGui::Selectable(option.c_str(),state.objectTag==tag)) state.objectTag=tag;
                if (probes.probe) probeStudioWidget(probes,"asset-objects."+name);
                if (state.objectTag==tag) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
            updateMatches(browser,state,probes.mapUsage);
        }
        if (inlineMenu) ImGui::SameLine();
    }
    if (ImGui::Checkbox("In map",&state.inMap)) updateMatches(browser,state,probes.mapUsage);
    probeStudioWidget(probes,"asset-in-map");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip) && ImGui::BeginTooltip()) {
        ImGui::PushTextWrapPos(ImGui::GetFontSize()*19);
        drawMapBudget(probes.mapUsage);
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
    }
    using View=AssetBrowserState::View;
    const auto width=ImGui::GetContentRegionAvail().x;
    const auto size=ImGui::GetFrameHeight();
    const auto gap=ImGui::GetStyle().ItemSpacing.x;
    const bool adaptive=ImGui::GetContentRegionAvail().y>=12*ImGui::GetFontSize();
    bool tiles=state.view==View::Tiles||(state.view==View::Adaptive&&adaptive);
    const float right=ImGui::GetCursorPosX()+width;
    const float controls=right-2*size-gap;
    const float start=ImGui::GetItemRectMax().x-ImGui::GetWindowPos().x+gap;
    const auto* label=controls-start>ImGui::GetFontSize()*6?"From map":"Find";
    if (start+ImGui::CalcTextSize(label).x+2*ImGui::GetStyle().FramePadding.x<right)
        ImGui::SameLine();
    fromMap(browser,state,probes,label);
    const float left=ImGui::GetItemRectMax().x-ImGui::GetWindowPos().x+gap;
    if (controls-left>ImGui::GetFontSize()*9) {
        ImGui::SameLine();
        ImGui::TextDisabled("%zu / %zu",state.matches.size(),browser.records().size());
    }
    if (controls>=left) ImGui::SameLine(controls);
    if (viewButton("##tiles",true,tiles)) { state.view=View::Tiles; tiles=true; }
    probeStudioWidget(probes,"asset-tiles");
    ImGui::SameLine();
    if (viewButton("##list",false,!tiles)) { state.view=View::List; tiles=false; }
    probeStudioWidget(probes,"asset-rows");
    if (state.matches.empty()) {
        if (browser.records().empty()) ImGui::TextWrapped("This catalog contains no assets.");
        else {
            ImGui::TextWrapped("No matching assets.");
            if (ImGui::SmallButton("Clear filters")) clearFilters(state);
            probeStudioWidget(probes,"asset-reset-empty");
        }
        return;
    }
    // A very shallow drawer still has a scrollable surface for the first record.
    if (ImGui::BeginChild("##records",{0,std::max(ImGui::GetContentRegionAvail().y,ImGui::GetFrameHeight())}))
        drawCatalogItems(browser,state,probes,canDrag,catalogWorkspace,dragAsset,tiles);
    ImGui::EndChild();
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
        const auto width=ImGui::GetContentRegionAvail().x;
        const float side=std::min(width,ImGui::GetFontSize()*3.5F);
        ImGui::Image(studioThumbnailTextureId,{side,side},{uv[0],uv[1]},{uv[2],uv[3]});
        if (probes.probe) probeStudioWidget(probes,"asset-thumbnail."+item.id);
        if (width>side+ImGui::GetFontSize()*8) {
            ImGui::SameLine();
            ImGui::BeginGroup();
            ImGui::PushFont(studioHeading());
            ImGui::PushTextWrapPos(0);
            ImGui::TextColored(workspaceAccent(Workspace::Content),"%s",displayName(item.id).c_str());
            ImGui::PopTextWrapPos();
            ImGui::PopFont();
            ImGui::TextWrapped("%s",item.id.c_str());
            ImGui::EndGroup();
        } else ImGui::TextWrapped("%s",item.id.c_str());
    } else ImGui::TextWrapped("%s",item.id.c_str());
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
            auto& filter=browser.objectCounts().contains(tag)?state.objectTag:state.tag;
            if (ImGui::SmallButton(tag.c_str())) filter=filter==tag?std::string{}:tag;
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
    if (browserButton("Assets",half,!state.details)) {
        state.details=false;
        state.revealSelected=!state.selected.empty();
    }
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
        state.movement={0,0,assets::hasWorldCollisionBox(*asset)};
        for (const auto& o:editor.doc.objects) {
            const auto* mesh=std::get_if<world::WorldMeshInstance>(&o.data);
            if (!mesh || mesh->assetId==asset->id || !editor.selectionRank(o.id)) continue;
            ++state.replaceable;
            state.movement.include(*mesh,browser.manifest());
        }
    }
    const bool busy=editor.drag || editor.numericRow || editor.pendingMesh || editor.wall.active ||
        editor.request!=FileRequest::None;
    const auto* reason=asset->cookedPath.empty()?"No cooked mesh":
        !state.replaceable?"No different meshes selected":busy?"Finish the current edit first":nullptr;
    if (reason) { ImGui::TextWrapped("%s",reason); return false; }
    if (state.movement.needsChoice()) {
        ImGui::PushStyleColor(ImGuiCol_Text,ImVec4{1.F,.76F,.4F,1.F});
        if (state.movement.changed)
            ImGui::TextWrapped("New default would %s movement on %zu. Review on Apply.",
                state.movement.targetBlocks?"block":"allow",state.movement.changed);
        if (state.movement.unknown)
            ImGui::TextWrapped("Unknown movement defaults on %zu. Review on Apply.",state.movement.unknown);
        ImGui::PopStyleColor();
    }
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
    const auto* asset=browser.find(id);
    if (id.empty() || !asset) return false;
    state.selected=std::string(id);
    clearFilters(state);
    state.revealSelected=true;
    state.details=true;
    state.previewInContent=!asset->cookedPath.empty() &&
        (asset->kind==assets::AssetKind::Mesh || asset->kind==assets::AssetKind::Texture);
    return true;
}

bool drawStudioAssets(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,EditorSession& editor,
    AssetBrowserState& state,StudioPanelState& probes,bool enabled,std::optional<std::string>& dragAsset,bool catalogWorkspace) {
    bool placed=false;
    // Invalidate before any lookup, including while the dock tab is hidden.
    // Different project catalogs can have the same local revision number.
    if (state.catalog!=&browser || state.catalogRevision!=browser.catalogRevision()) {
        resources.clearKit();
        state.kits={};
        state.palettes={};
        if (state.catalog) {
            preview.close();
            if (!state.reference.id.empty()) editor.status="Catalog changed. Pin a new comparison.";
        }
        state.catalog=&browser;
        state.catalogRevision=browser.catalogRevision();
        state.revisionUsed=0;
        state.kindUsed=-1;
        state.reference={};
        state.candidate={};
        state.meadowPalette=meadowPalette(browser);
        state.inspected.clear();
        state.previewError.clear();
        state.replacementTarget.clear();
        state.replacementError.clear();
        if (!browser.find(state.selected)) state.selected.clear();
    }
    if (ImGui::Begin(catalogWorkspace?"Content Browser":"Asset Browser",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::BeginDisabled(!enabled);
        if (catalogWorkspace&&drawKitNavigation(state,preview,resources,probes)) {
            // Reopen the catalog sample when returning from a kit preview.
            state.inspected.clear();
            placed=state.palettes.active?palettes::draw(state.palettes,browser,preview,resources,editor,probes):
                drawKitLibrary(state.kits,browser,preview,resources,editor,probes);
            ImGui::EndDisabled();
            ImGui::End();
            return placed;
        }
        probes.mapUsage.update(editor,&browser.manifest(),browser.catalogRevision());
        updateMapLinks(browser,editor,state,probes.mapUsage);
        const auto width=ImGui::GetContentRegionAvail().x;
        const float gap=ImGui::GetStyle().ItemSpacing.x;
        const float buttonPadding=2*ImGui::GetStyle().FramePadding.x;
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
        const bool grass=state.meadowPalette.ready();
        const float grassWidth=grass?ImGui::CalcTextSize("Grass").x+buttonPadding+gap:0.F;
        const float commands=grassWidth+ImGui::CalcTextSize(previewLabel).x+
            ImGui::CalcTextSize(texture?applyLabel:placeLabel).x+2*buttonPadding+gap;
        if (!narrow) drawBrowserFilters(browser,state,probes,width,commands);
        if (grass) {
            placed=drawMeadowButton(browser,preview,resources,editor,state,probes);
            if (!narrow) ImGui::SameLine();
        }
        const float size=narrow?(width-gap)*0.5F:0;
        if (details) {
            ImGui::BeginDisabled(!selected||(!texture&&selected->kind!=assets::AssetKind::Mesh)||selected->cookedPath.empty());
            if (browserButton(previewLabel,size,inspecting)&&selected) {
                if (inspecting) {
                    preview.close();
                    state.previewError.clear();
                } else if (catalog::show(browser,preview,state,*selected)) editor.pendingMesh.reset();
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
            if (!placing && ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip|ImGuiHoveredFlags_AllowWhenDisabled)) {
                if (!selected || selected->kind!=assets::AssetKind::Mesh)
                    ImGui::SetTooltip("Select a mesh to place on the map.");
                else if (selected->cookedPath.empty())
                    ImGui::SetTooltip("No runtime mesh yet. Import and cook this asset before placing it.");
                else ImGui::SetTooltip("Choose a surface in World to place this mesh. Esc cancels.");
            }
            ImGui::EndDisabled();
        }
        updateMatches(browser,state,probes.mapUsage);
        if (narrow&&!details&&!resources.error().empty()&&editor.status==resources.error()) {
            // The Details pane is hidden while dragging from a compact list.
            ImGui::TextColored({1,0.75F,0.35F,1},"Cannot place mesh");
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s",resources.error().c_str());
        }
        if (!narrow || !details) {
            if (ImGui::BeginChild("##asset-list",{narrow?0:(width-gap)*0.56F,0},ImGuiChildFlags_Borders))
                drawCatalogRows(browser,state,probes,enabled,catalogWorkspace,dragAsset);
            ImGui::EndChild();
            if (!narrow) ImGui::SameLine();
        }
        const bool selectionChanged=state.inspected!=state.selected;
        if (selectionChanged) {
            state.inspected=state.selected;
            state.replacementError.clear();
            state.previewError.clear();
            if (catalogWorkspace && !placed) catalog::inspect(browser,preview,state);
        }
        if (details && ImGui::BeginChild("##asset-details",{0,0},ImGuiChildFlags_Borders)) {
            if (selectionChanged) ImGui::SetScrollY(0);
            if (catalogWorkspace) {
                if (ImGui::Button("Back to World",{-1,0})) {
                    preview.close();
                    placed=true;
                }
                probeStudioWidget(probes,"asset-back-world");
                if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
                    ImGui::SetTooltip("Return to the same selection and World camera.");
                catalog::compare(browser,preview,state,probes);
            }
            ImGui::PushID(state.selected.c_str());
            const auto* current=browser.find(state.selected);
            if (current && focusOccurrence(editor,probes,*current)) {
                preview.close();
                placed=catalogWorkspace;
            }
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
            if (!state.previewError.empty()) ImGui::TextWrapped("%s",state.previewError.c_str());
            else if (!preview.error().empty()) ImGui::TextWrapped("%s",std::string(preview.error()).c_str());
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
            else {
                ImGui::PushFont(studioHeading());
                ImGui::TextColored(workspaceAccent(Workspace::World),"Map selection");
                ImGui::PopFont();
                if (state.activeMesh.empty() && state.activeTexture.empty()) {
                    ImGui::TextWrapped("Select a mesh or textured object in World to find its assets here.");
                } else {
                    const auto link=[&](const char* title,const std::string& id) {
                        if (id.empty()) return;
                        ImGui::PushID(title);
                        ImGui::TextDisabled("%s",title);
                        if (ImGui::Button(displayName(id).c_str(),{-1,0}))
                            revealStudioAsset(browser,state,id);
                        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s",id.c_str());
                        ImGui::PopID();
                    };
                    link("Mesh",state.activeMesh);
                    link("Base color",state.activeTexture);
                }
                ImGui::Separator();
                ImGui::TextWrapped(catalogWorkspace?"Choose a mesh or texture for a 3D preview.":
                    "Drag a cooked mesh onto the map, or select it and choose Place.");
            }
        }
        if (details) ImGui::EndChild();
        ImGui::EndDisabled();
    }
    ImGui::End();
    return placed;
}

} // namespace novacore::editor
