#pragma once
#include "ui/studio/StudioPanels.hpp"
#include "viewport/WorldCost.hpp"
#include "imgui.h"
#include "imgui_internal.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <string_view>
#include <unordered_map>

namespace novacore::editor::cost {

inline Rect onScreen(const View& view,Rect pixels) {
    const auto* main=ImGui::GetMainViewport();
    const auto sx=main->Size.x/view.width,sy=main->Size.y/view.height;
    return {main->Pos.x+pixels.x*sx,main->Pos.y+pixels.y*sy,pixels.w*sx,pixels.h*sy};
}

// UI state only. The caller validates and executes every selection and edit.
struct StudioCost {
    bool open=false;

    // Viewport picks, hierarchy edits and undo can move the pivot without
    // touching the list. Never focus an old instance of the same model.
    void reflectSelection(const std::string& id) { picked=id; }

    Command draw(const Panel& p,StudioPanelState& panels) {
        if (!open) return {};
        Command command;
        const auto* main=ImGui::GetMainViewport();
        const auto width=std::min(main->WorkSize.x-12.F,ImGui::GetFontSize()*24.F);
        const auto height=std::min(main->WorkSize.y-12.F,ImGui::GetFrameHeightWithSpacing()*19.F);
        if (width<100||height<80) return {};
        ImGui::SetNextWindowSize({width,height},ImGuiCond_Appearing);
        ImGui::SetNextWindowSizeConstraints({std::min(width,280.F),std::min(height,180.F)},main->WorkSize);
        ImGui::SetNextWindowPos({main->WorkPos.x+main->WorkSize.x-width-6.F,main->WorkPos.y+6.F},ImGuiCond_Appearing);
        const auto& report=p.after&&p.showingAfter?*p.after:p.before;
        Rect panel{};
        hovered.clear();
        if (ImGui::Begin("Geometry cost",&open,ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_NoSavedSettings)) {
            const auto pos=ImGui::GetWindowPos(),size=ImGui::GetWindowSize();
            panel={pos.x,pos.y,size.x,size.y};
            ImGui::BeginDisabled(!p.enabled);
            ImGui::TextColored(accent,"%s triangles",number(report.triangles).c_str());
            ImGui::SameLine();
            ImGui::TextDisabled("/ %zu meshes",report.items.size());
            ImGui::PushTextWrapPos(0);
            ImGui::TextDisabled("Conservative CPU estimate  /  no GPU data");
            ImGui::PopTextWrapPos();
            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("Projected mesh bounds and estimated detail levels.\nOccluded surfaces can still contribute.");
            if (report.missing) ImGui::TextWrapped("%zu missing mesh instances in map",report.missing);
            if (p.after) compare(p,panels,command);
            else browse(p,panels,command);
            if (!p.notice.empty()) ImGui::TextWrapped("%s",p.notice.c_str());
            if (p.enabled&&!ImGui::GetIO().WantTextInput&&!ImGui::IsAnyItemActive()&&
                !ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopupId|ImGuiPopupFlags_AnyPopupLevel)&&
                ImGui::IsKeyPressed(ImGuiKey_Escape,false)) {
                if (p.after) command={Action::Cancel,{}};
                else open=false;
            }
            ImGui::EndDisabled();
        }
        ImGui::End();
        if (!open) return p.after?Command{Action::Cancel,{}}:Command{};
        if (labels&&panel.w>0) markers(p,report,panel,panels,command);
        return command;
    }

private:
    static constexpr ImVec4 accent{.35F,.87F,.9F,1},good{.46F,.91F,.7F,1},warn{1.F,.67F,.35F,1};
    char filter[96]{},variant[96]{};
    bool labels=true,grouped=false;
    std::string picked,hovered,source;

    static std::string number(std::uint64_t value) {
        auto s=std::to_string(value);
        for (auto i=s.size();i>3;i-=3) s.insert(i-3,1,',');
        return s;
    }
    static bool matches(const std::string& value,const char* query) {
        return !*query||ImStristr(value.c_str(),nullptr,query,nullptr);
    }
    static bool button(StudioPanelState& panels,const char* label,const char* probe,float width,bool active=false) {
        if (active) ImGui::PushStyleColor(ImGuiCol_Button,ImGui::GetStyleColorVec4(ImGuiCol_Header));
        const auto pressed=ImGui::Button(label,{width,0});
        probeStudioWidget(panels,probe);
        if (active) ImGui::PopStyleColor();
        return pressed;
    }
    static float column(int n) {
        return (ImGui::GetContentRegionAvail().x-ImGui::GetStyle().ItemSpacing.x*(n-1))/n;
    }
    // Clip long asset IDs independently of the right-aligned metric.
    static bool line(const std::string& key,const std::string& title,const std::string& metric,
                     bool selected,float fraction,ImVec4 color) {
        ImGui::PushID(key.c_str());
        const auto start=ImGui::GetCursorScreenPos();
        const auto width=ImGui::GetContentRegionAvail().x;
        const auto height=ImGui::GetFrameHeight();
        const bool clicked=ImGui::Selectable("##row",selected,ImGuiSelectableFlags_None,{width,height});
        auto* draw=ImGui::GetWindowDrawList();
        const auto right=start.x+width;
        const float divider=std::max(start.x,right-ImGui::CalcTextSize(metric.c_str()).x-4.F);
        const float y=start.y+(height-ImGui::GetTextLineHeight())*.5F;
        draw->PushClipRect(start,{std::max(start.x,divider-6.F),start.y+height},true);
        draw->AddText({start.x+4.F,y},ImGui::GetColorU32(ImGuiCol_Text),title.c_str());
        draw->PopClipRect();
        draw->AddText({divider,y},ImGui::GetColorU32(color),metric.c_str());
        if (fraction>0)
            draw->AddRectFilled({start.x,start.y+height-2.F},{start.x+width*fraction,start.y+height},ImGui::GetColorU32(color));
        ImGui::PopID();
        return clicked;
    }

    struct Row {
        const Item* item{};
        std::uint64_t count{},total{};
    };
    void pick(const Item& item,Command& command) {
        picked=item.id;
        command={Action::Pick,item.id};
    }
    void browse(const Panel& p,StudioPanelState& panels,Command& command) {
        if (source!=p.activeAsset) { source=p.activeAsset; variant[0]=0; }
        ImGui::Checkbox("By model",&grouped);
        probeStudioWidget(panels,"cost-by-model");
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Rank by the total across all matching instances in view");
        ImGui::SameLine();
        ImGui::Checkbox("Labels",&labels);
        probeStudioWidget(panels,"cost-labels");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##find","Filter",filter,sizeof filter);
        probeStudioWidget(panels,"cost-search");
        std::vector<Row> rows;
        std::unordered_map<std::string_view,std::size_t> models;
        const Item* active=nullptr;
        for (const auto& item:p.before.items) {
            if (item.id==picked&&item.asset==p.activeAsset) active=&item;
            if (!matches(item.id,filter)&&!matches(item.asset,filter)) continue;
            if (grouped) {
                auto [it,first]=models.try_emplace(item.asset,rows.size());
                if (!first) {
                    auto& row=rows[it->second];
                    ++row.count;
                    row.total+=item.triangles;
                    continue;
                }
            }
            rows.push_back({&item,1,item.triangles});
        }
        if (grouped) std::stable_sort(rows.begin(),rows.end(),[](auto& a,auto& b){return a.total>b.total;});
        const float step=ImGui::GetFrameHeightWithSpacing();
        const float lines=std::clamp(std::floor(ImGui::GetContentRegionAvail().y/step)-10.F,3.F,6.F);
        if (ImGui::BeginListBox("##rank",{-1,step*lines+8.F})) {
            if (rows.empty()) ImGui::TextWrapped("%s",*filter?"No matching objects":"No loaded mesh in this view");
            ImGuiListClipper clip;
            clip.Begin(static_cast<int>(rows.size()),step);
            while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                const auto& row=rows[i];
                const auto& item=*row.item;
                const auto share=static_cast<float>(row.total)/std::max<std::uint64_t>(1,rows.front().total);
                const auto title=grouped?item.asset:item.id+"  /  "+item.asset;
                const auto metric=(grouped?std::to_string(row.count)+"x   ":"")+number(row.total);
                if (line(item.id,title,metric,grouped?item.asset==p.activeAsset:active==&item,
                         share,share>.66F?warn:accent)) pick(item,command);
                if (panels.probe) probeStudioWidget(panels,"cost-pick-"+item.id);
                if (ImGui::IsItemHovered()) {
                    hovered=item.id;
                    ImGui::SetTooltip("%s\n%s\n%s triangles in view",item.asset.c_str(),item.id.c_str(),number(row.total).c_str());
                }
            }
            ImGui::EndListBox();
        }
        ImGui::BeginDisabled(picked.empty()||p.activeAsset.empty());
        const auto width=column(4);
        if (button(panels,"Focus","cost-focus",width)) command={Action::Focus,picked};
        ImGui::SameLine();
        if (button(panels,"Group","cost-group",width)) command={Action::Group,picked};
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Select the assembly or linked parts of this instance");
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::BeginDisabled(p.activeAsset.empty());
        if (button(panels,"Visible","cost-visible",width)) command={Action::Visible,p.activeAsset};
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Select matching instances in the current view");
        ImGui::SameLine();
        if (button(panels,"All","cost-all",width)) command={Action::All,p.activeAsset};
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Select matching instances across the map");
        ImGui::EndDisabled();
        if (p.activeAsset.empty()||!p.selected) {
            ImGui::TextWrapped("Pick a label or ranked object to see its details and variants.");
            return;
        }
        ImGui::Separator();
        if (p.canInspect) {
            // Keep the press on the active instance even in grouped mode.
            ImGui::PushID(picked.c_str());
            if (button(panels,"Inspect","cost-inspect",0)) command={Action::Inspect,picked};
            ImGui::SetItemDefaultFocus();
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("Open Material & LOD for %s",picked.c_str());
            ImGui::PopID();
            ImGui::SameLine();
        } else ImGui::TextWrapped("Material inspection requires an editable World JSON mesh.");
        ImGui::TextWrapped("%s  /  %s",picked.c_str(),p.activeAsset.c_str());
        ImGui::TextDisabled("%zu selected for variant comparison",p.selected);
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##variants","Filter variants, then click to preview",variant,sizeof variant);
        probeStudioWidget(panels,"cost-variant-search");
        if (ImGui::BeginListBox("##choices",{-1,std::max(step*3.F+8.F,ImGui::GetContentRegionAvail().y-step)})) {
            std::vector<const Option*> choices;
            for (const auto& option:p.options) {
                if (matches(option.asset,variant)) choices.push_back(&option);
            }
            if (choices.empty()) ImGui::TextWrapped("No matching variants");
            ImGuiListClipper clip;
            clip.Begin(static_cast<int>(choices.size()),step);
            while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                const auto& option=*choices[i];
                const auto metric=option.triangles?number(option.triangles):"Preview";
                if (line(option.asset,option.asset,(option.recommended?"Suggested   ":"")+metric,
                         false,0,option.recommended?good:accent)) command={Action::Preview,option.asset};
                if (panels.probe) probeStudioWidget(panels,"cost-option-"+option.asset);
                if (ImGui::IsItemHovered()) {
                    if (option.triangles) ImGui::SetTooltip("%s\n%s triangles per instance at full detail",option.asset.c_str(),metric.c_str());
                    else ImGui::SetTooltip("%s\nPreview to load geometry and estimate cost",option.asset.c_str());
                }
            }
            ImGui::EndListBox();
        }
    }

    static void compare(const Panel& p,StudioPanelState& panels,Command& command) {
        ImGui::SeparatorText("Compare in World");
        ImGui::TextWrapped("From  %s",p.activeAsset.c_str());
        ImGui::TextWrapped("To      %s",p.target.c_str());
        ImGui::TextDisabled("%zu to replace  /  %zu in the original view",p.selected,p.selectedInView);
        const auto before=p.before.triangles,after=p.after->triangles;
        const auto diff=after>before?after-before:before-after;
        const auto relative=before?std::format(" ({:.1f}%)",100.*diff/before):"";
        ImGui::TextColored(after<before?good:after>before?warn:accent,"%s%s triangles%s",
            after>before?"+":after<before?"-":"",number(diff).c_str(),relative.c_str());
        const auto width=column(2);
        if (button(panels,"Before","cost-before",width,!p.showingAfter)) command={Action::Before,{}};
        ImGui::SameLine();
        if (button(panels,"After","cost-after",width,p.showingAfter)) command={Action::After,{}};
        ImGui::TextUnformatted(number(before).c_str());
        ImGui::SameLine(width+ImGui::GetStyle().WindowPadding.x+ImGui::GetStyle().ItemSpacing.x);
        ImGui::TextUnformatted(number(after).c_str());
        ImGui::Separator();
        ImGui::BeginDisabled(!p.applyReady||!p.showingAfter);
        if (button(panels,"Apply","cost-apply",width,true)) command={Action::Apply,{}};
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (button(panels,"Cancel","cost-cancel",width)) command={Action::Cancel,{}};
        if (!p.showingAfter) ImGui::TextDisabled("Show After to apply the change.");
        else if (!p.applyReady&&p.notice.empty()) ImGui::TextDisabled("Waiting for the viewport...");
    }

    static bool intersects(Rect a,Rect b) {
        return a.x<b.x+b.w&&a.x+a.w>b.x&&a.y<b.y+b.h&&a.y+a.h>b.y;
    }
    void markers(const Panel& p,const Report& report,Rect panel,StudioPanelState& panels,Command& command) {
        const auto& view=p.view;
        if (!view.width||!view.height||report.items.empty()) return;
        const auto dock=onScreen(view,view.region);
        const auto h=ImGui::GetFrameHeight(),w=std::ceil(ImGui::GetFontSize()*5.4F);
        if (dock.w<w+16||dock.h<h+16) return;
        auto* background=ImGui::GetBackgroundDrawList();
        background->PushClipRect({dock.x,dock.y},{dock.x+dock.w,dock.y+dock.h},true);
        std::array<Rect,6> used{};
        std::size_t count=0;
        for (const auto& item:report.items) {
            const auto box=onScreen(view,item.pixels);
            if (box.w<=0||box.h<=0||!intersects(dock,box)) continue;
            const auto share=static_cast<float>(item.triangles)/std::max<std::uint64_t>(1,report.items.front().triangles);
            const auto color=ImGui::GetColorU32(share>.66F?warn:accent);
            bool highlight=item.id==hovered||(picked==item.id&&(item.asset==p.activeAsset||item.asset==p.target));
            if (count<used.size()&&item.triangles) {
                Rect tag{std::floor(std::clamp(box.x+(box.w-w)*.5F,dock.x+5,dock.x+dock.w-w-5)),
                         std::floor(std::clamp(box.y+(box.h-h)*.5F,dock.y+5,dock.y+dock.h-h-5)),w,h};
                const Rect gap{tag.x-4,tag.y-4,tag.w+8,tag.h+8};
                const bool blocked=intersects(gap,panel)||std::any_of(used.begin(),used.begin()+count,
                    [&](Rect other){return intersects(other,gap);});
                if (!blocked) {
                    used[count]=tag;
                    highlight|=badge(count++,item,tag,color,p.enabled&&!p.after,panels,command);
                }
            }
            if (highlight) background->AddRect({box.x,box.y},{box.x+box.w,box.y+box.h},color,3.F,0,2.F);
            if (count==used.size()&&hovered.empty()&&picked.empty()) break;
        }
        background->PopClipRect();
    }

    // Only the label itself participates in hit testing. Keep its window
    // behind every panel, including popups and detached inspectors.
    bool badge(std::size_t slot,const Item& item,Rect r,ImU32 color,bool enabled,
               StudioPanelState& panels,Command& command) {
        auto flags=ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoNav|
            ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoFocusOnAppearing|
            ImGuiWindowFlags_NoBringToFrontOnFocus|ImGuiWindowFlags_NoBackground;
        if (!enabled) flags|=ImGuiWindowFlags_NoInputs;
        ImGui::SetNextWindowPos({r.x,r.y});
        ImGui::SetNextWindowSize({r.w,r.h});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,{0,0});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize,{1,1});
        bool hot=false;
        if (ImGui::Begin(("##cost-tag-"+std::to_string(slot)).c_str(),nullptr,flags)) {
            ImGui::BringWindowToDisplayBack(ImGui::GetCurrentWindow());
            ImGui::PushID(item.id.c_str());
            if (ImGui::InvisibleButton("##hit",{r.w,r.h})&&enabled) pick(item,command);
            if (enabled&&panels.probe) probeStudioWidget(panels,"cost-marker-"+item.id);
            hot=enabled&&ImGui::IsItemHovered();
            if (hot) {
                ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                ImGui::SetTooltip("%s\n%s\n%s estimated triangles",item.asset.c_str(),item.id.c_str(),number(item.triangles).c_str());
            }
            const auto amount=item.triangles>=1000000?std::format("{:.2f}M",item.triangles/1000000.):
                item.triangles>=10000?std::format("{:.1f}k",item.triangles/1000.):number(item.triangles);
            auto* draw=ImGui::GetWindowDrawList();
            draw->AddRectFilled({r.x,r.y},{r.x+r.w,r.y+r.h},IM_COL32(13,20,33,237),5.F);
            draw->AddRect({r.x,r.y},{r.x+r.w,r.y+r.h},color,5.F,0,hot?2.F:1.F);
            draw->AddCircleFilled({r.x+10,r.y+r.h*.5F},3.F,color);
            draw->AddText({r.x+19,r.y+(r.h-ImGui::GetTextLineHeight())*.5F},IM_COL32_WHITE,amount.c_str());
            ImGui::PopID();
        }
        ImGui::End();
        ImGui::PopStyleVar(2);
        return hot;
    }
};
} // namespace novacore::editor::cost
