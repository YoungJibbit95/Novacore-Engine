#pragma once
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/KitLibrary.hpp"
#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include "imgui_internal.h"

namespace novacore::editor::palettes {
using State=AssetBrowserState::Palettes;
using Edit=State::Edit;

// Resolve a catalog model as a one-object local source. This gives it the
// same bounds, pivot, preview, ID allocation and history as a project kit.
inline State::Row resolve(const AssetBrowser& browser,const palette::Entry& item,WorldDocument& source) {
    if (item.kit) {
        if (auto error=kit::load(browser.projectRoot(),item.id,source);!error.empty()) return {0,error};
    } else {
        const auto* asset=browser.find(item.id);
        if (!asset||asset->kind!=assets::AssetKind::Mesh||asset->cookedPath.empty())
            return {0,"Missing catalog mesh: "+item.id};
        source={world::kWorldMeshSchemaVersion,item.id,{{"model",item.id,{},world::WorldMeshInstance{item.id}}}};
    }
    return {source.objects.size(),WorldMeshResources::kitAssetsError(browser,source)};
}

// File checks run on refresh or selection. Only the chosen source is imported.
inline bool select(State& s,int row,const AssetBrowser& browser,WorldMeshResources& resources,EditorSession& editor) {
    resources.clearKit();
    s.selected=row;
    if (!s.entry()) { s.selected=-1; return false; }
    auto source=std::make_shared<WorldDocument>();
    auto& status=s.rows[row];
    status=resolve(browser,*s.entry(),*source);
    if (status.error.empty()) status.error=resources.prepareKit(browser,editor,std::move(source));
    return status.error.empty();
}

inline void inspect(State& s,const AssetBrowser& browser,WorldMeshResources& resources,EditorSession& editor) {
    s.rows.clear();
    s.pending=-1;
    s.edit=Edit::None;
    if (const auto* list=s.list()) for (const auto& entry:list->entries) {
        WorldDocument source;
        s.rows.push_back(resolve(browser,entry,source));
    }
    select(s,s.selected,browser,resources,editor);
}

inline bool button(StudioPanelState& probes,const char* text,const char* id,bool enabled=true) {
    ImGui::BeginDisabled(!enabled);
    const bool pressed=ImGui::Button(text);
    probeStudioWidget(probes,id);
    ImGui::EndDisabled();
    return pressed;
}

// The same list drives both the browser and the in-viewport quick picker.
// In Content a broken row stays selectable for inspection and replacement.
inline int rows(const State& s,StudioPanelState& probes,std::size_t room,bool inWorld) {
    int picked=-1;
    const auto* palette=s.list();
    if (!palette) return picked;
    for (std::size_t i=0;i<s.rows.size();++i) {
        const auto& item=palette->entries[i];
        const auto& status=s.rows[i];
        const bool missing=!status.error.empty();
        const bool full=status.count>room;
        if (!inWorld&&s.missingOnly&&!missing) continue;
        const auto label=std::string(missing?"Missing  /  ":full?"No room  /  ":"")+
            (item.kit?"Kit   ":"Mesh   ")+item.id;
        ImGui::PushID(static_cast<int>(i));
        ImGui::BeginDisabled(inWorld&&(missing||full));
        if (missing||full) ImGui::PushStyleColor(ImGuiCol_Text,ImVec4{1.F,.73F,.4F,1.F});
        if (ImGui::Selectable(label.c_str(),s.selected==static_cast<int>(i))) picked=static_cast<int>(i);
        if (probes.probe) probeStudioWidget(probes,(inWorld?"palette-switch-":"palette-row-")+item.id);
        if (missing||full) ImGui::PopStyleColor();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
            if (missing) ImGui::SetTooltip("%s\n%s",item.id.c_str(),status.error.c_str());
            else ImGui::SetTooltip("%s\n%zu objects  /  %zu free",item.id.c_str(),status.count,room);
        }
        ImGui::EndDisabled();
        ImGui::PopID();
    }
    return picked;
}

inline void switcher(State& s,StudioPanelState& probes,std::size_t room) {
    if (!s.entry()) return;
    ImGui::TextDisabled("%s",s.list()->name.c_str());
    ImGui::SetNextItemWidth(-1);
    const bool open=ImGui::BeginCombo("##palette-switch",s.entry()->id.c_str());
    probeStudioWidget(probes,"palette-switch");
    if (open) {
        const auto row=rows(s,probes,room,true);
        if (row>=0) s.pending=row;
        ImGui::EndCombo();
    }
}

inline void choices(State& s,const AssetBrowser& browser) {
    s.choices.clear();
    std::vector<std::string> kits;
    s.choiceError=kit::list(browser.projectRoot(),kits);
    for (const auto& name:kits)
        if (!s.search[0]||ImStristr(name.c_str(),nullptr,s.search.data(),nullptr)) s.choices.push_back({true,name});
    for (auto index:browser.filter(s.search.data(),assets::AssetKind::Mesh,{})) {
        const auto& asset=browser.records()[index];
        if (!asset.cookedPath.empty()) s.choices.push_back({false,asset.id});
    }
}

inline bool draw(State& s,const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,
                 EditorSession& editor,StudioPanelState& probes) {
    const auto& root=browser.projectRoot();
    if (std::exchange(s.refresh,false)) {
        palette::Library loaded;
        s.error=palette::load(root,loaded);
        const auto previous=s.list()?s.list()->name:std::string{};
        const auto entry=s.entry()?*s.entry():palette::Entry{};
        s.library=std::move(loaded);
        const auto row=std::ranges::find(s.library.palettes,previous,&palette::Palette::name);
        s.current=row==s.library.palettes.end()?0:static_cast<int>(row-s.library.palettes.begin());
        s.selected=-1;
        if (row!=s.library.palettes.end()) {
            const auto item=std::ranges::find(row->entries,entry);
            if (item!=row->entries.end()) s.selected=static_cast<int>(item-row->entries.begin());
        }
        s.missingOnly=false;
        inspect(s,browser,resources,editor);
    }
    const auto save=[&](palette::Library next,int index,int row) {
        s.error=palette::save(root,next);
        if (!s.error.empty()) return;
        s.library=std::move(next);
        s.current=index;
        s.selected=row;
        s.missingOnly=false;
        inspect(s,browser,resources,editor);
        editor.status="Saved project palette "+s.list()->name;
    };
    const auto line=ImGui::GetFrameHeightWithSpacing();
    ImGui::Separator();
    if (!s.error.empty()) ImGui::TextWrapped("%s",s.error.c_str());
    if (s.edit==Edit::New||s.edit==Edit::Rename) {
        const bool create=s.edit==Edit::New;
        ImGui::TextUnformatted(create?"New project palette":"Rename project palette");
        ImGui::SetNextItemWidth(-1);
        const bool enter=ImGui::InputTextWithHint("##palette-name","Palette name",s.name.data(),s.name.size(),
            ImGuiInputTextFlags_EnterReturnsTrue);
        probeStudioWidget(probes,"palette-name");
        if ((button(probes,create?"Create":"Save name","palette-save",s.name[0])||enter)&&s.name[0]) {
            auto next=s.library;
            if (create) next.palettes.push_back({s.name.data(),{}});
            else next.palettes[s.current].name=s.name.data();
            const auto index=create?static_cast<int>(next.palettes.size())-1:s.current;
            save(std::move(next),index,create?-1:s.selected);
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) s.edit=Edit::None;
        return false;
    }
    if (s.edit==Edit::Add||s.edit==Edit::Replace) {
        ImGui::TextWrapped("%s  /  %s",s.list()->name.c_str(),s.edit==Edit::Add?"Choose an entry to add":"Choose a replacement");
        if (button(probes,"Back","palette-back")) { s.edit=Edit::None; return false; }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputTextWithHint("##choice","Search kits and meshes",s.search.data(),s.search.size())) choices(s,browser);
        probeStudioWidget(probes,"palette-search");
        if (!s.choiceError.empty()) ImGui::TextWrapped("%s",s.choiceError.c_str());
        if (s.choices.empty()) ImGui::TextDisabled("No matching kits or cooked meshes.");
        if (ImGui::BeginListBox("##choices",{-1,-1})) {
            ImGuiListClipper clip;
            clip.Begin(static_cast<int>(s.choices.size()));
            while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                const auto& item=s.choices[i];
                const bool present=std::ranges::find(s.list()->entries,item)!=s.list()->entries.end();
                ImGui::BeginDisabled(present);
                const auto label=(item.kit?"Kit   ":"Mesh   ")+item.id+(present?"   /   In palette":"");
                const bool pick=ImGui::Selectable(label.c_str());
                if (probes.probe) probeStudioWidget(probes,"palette-pick-"+item.id);
                ImGui::EndDisabled();
                if (pick) {
                    auto next=s.library;
                    auto& entries=next.palettes[s.current].entries;
                    const auto row=s.edit==Edit::Add?static_cast<int>(entries.size()):s.selected;
                    if (s.edit==Edit::Add) entries.push_back(item);
                    else entries[row]=item;
                    save(std::move(next),s.current,row);
                }
            }
            ImGui::EndListBox();
        }
        return false;
    }
    if (s.list()) {
        ImGui::SetNextItemWidth(-1);
        if (ImGui::BeginCombo("##project-palette",s.list()->name.c_str())) {
            for (std::size_t i=0;i<s.library.palettes.size();++i)
                if (ImGui::Selectable(s.library.palettes[i].name.c_str(),i==std::size_t(s.current))) {
                    s.current=static_cast<int>(i);
                    s.selected=-1;
                    s.missingOnly=false;
                    inspect(s,browser,resources,editor);
                }
            ImGui::EndCombo();
        }
    }
    if (button(probes,"New palette","palette-new")) {
        s.name.fill(0);
        s.edit=Edit::New;
    }
    if (!s.list()) {
        ImGui::TextWrapped("Combine project kits and catalog meshes for reuse across maps.");
        return false;
    }
    ImGui::SameLine();
    if (button(probes,"Rename","palette-rename")) {
        s.name.fill(0);
        s.list()->name.copy(s.name.data(),s.name.size()-1);
        s.edit=Edit::Rename;
    }
    const auto picker=[&](Edit edit) {
        s.edit=edit;
        s.search.fill(0);
        choices(s,browser);
    };
    ImGui::Separator();
    if (button(probes,"Add entry","palette-add")) picker(Edit::Add);
    ImGui::SameLine();
    if (button(probes,"Replace","palette-replace",s.entry())) picker(Edit::Replace);
    const auto right=ImGui::GetCursorScreenPos().x+ImGui::GetContentRegionAvail().x;
    if (ImGui::GetItemRectMax().x+line*4<right) ImGui::SameLine();
    if (button(probes,"Remove","palette-remove",s.entry())) {
        auto next=s.library;
        auto& entries=next.palettes[s.current].entries;
        entries.erase(entries.begin()+s.selected);
        save(std::move(next),s.current,-1);
    }
    const auto missing=std::ranges::count_if(s.rows,[](const auto& r){ return !r.error.empty(); });
    ImGui::Text("%zu entries  /  %zu missing",s.rows.size(),static_cast<std::size_t>(missing));
    if (missing||s.missingOnly) {
        if (ImGui::GetItemRectMax().x+line*5<right) ImGui::SameLine();
        if (ImGui::Checkbox("Missing only",&s.missingOnly)) select(s,-1,browser,resources,editor);
        probeStudioWidget(probes,"palette-missing");
    }
    if (ImGui::BeginListBox("##palette-entries",{-1,std::max(line*3,ImGui::GetContentRegionAvail().y-line*5)})) {
        const auto row=rows(s,probes,editor.room(),false);
        if (row>=0) {
            select(s,row,browser,resources,editor);
            preview.yaw=-36; preview.pitch=-20; preview.zoom=1;
        }
        ImGui::EndListBox();
    }
    if (!s.entry()) { ImGui::TextDisabled("Add an entry or select one to preview."); return false; }
    const auto& status=s.rows[s.selected];
    if (!status.error.empty()) {
        ImGui::TextWrapped("%s  /  %s",s.entry()->id.c_str(),status.error.c_str());
        probeStudioWidget(probes,"palette-error");
        return false;
    }
    const bool enough=status.count<=editor.room();
    ImGui::Text("%zu objects  /  %zu free",status.count,editor.room());
    if (!enough) {
        ImGui::TextWrapped("%s",objectBudgetError(status.count,editor.room()).c_str());
        probeStudioWidget(probes,"palette-budget");
    } else if (!buildingEditable(editor)) ImGui::TextWrapped("Open an editable World map to place entries.");
    if (!button(probes,"Place in World","palette-place",enough&&buildingEditable(editor))) return false;
    if (auto error=resources.kitAssetsError(s.entry()->kit);!error.empty()) {
        s.rows[s.selected].error=std::move(error);
        resources.clearKit();
        return false;
    }
    return true;
}
} // namespace novacore::editor::palettes
