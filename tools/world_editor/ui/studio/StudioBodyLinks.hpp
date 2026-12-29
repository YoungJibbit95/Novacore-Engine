#pragma once
#include "document/BodyOperations.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include "imgui_internal.h"
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace novacore::editor {

// Checking a row stages a link operation independently of the scene selection.
// In particular, framing a box must leave its target and the other checks intact.
struct StudioBodyLinks {
    bool open=false;

    bool draw(EditorSession& e,StudioPanelState& panels,bool enabled) {
        if (!open) return false;
        const auto* main=ImGui::GetMainViewport();
        const auto width=std::min(main->WorkSize.x-12.F,ImGui::GetFontSize()*30.F);
        const auto height=std::min(main->WorkSize.y-12.F,ImGui::GetFrameHeightWithSpacing()*19.F);
        if (width<100||height<80) return false;
        ImGui::SetNextWindowSize({width,height},ImGuiCond_Appearing);
        ImGui::SetNextWindowSizeConstraints({std::min(width,ImGui::GetFontSize()*24.F),std::min(height,240.F)},main->WorkSize);
        ImGui::SetNextWindowPos({main->WorkPos.x+main->WorkSize.x-width-6.F,main->WorkPos.y+6.F},ImGuiCond_Appearing);
        bool consumed=false;
        if (ImGui::Begin("Collision links",&open,ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_NoSavedSettings)) {
            if (e.projectMapSource) ImGui::TextWrapped("Open a World JSON document to link collision boxes.");
            else {
                refresh(e);
                ImGui::BeginDisabled(!enabled||!buildingEditable(e));
                consumed=controls(e,panels);
                ImGui::EndDisabled();
            }
        }
        ImGui::End();
        return consumed||!open;
    }

private:
    enum class Kind { Linked, Free, Other, Fitted, Structure };
    struct Row {
        std::size_t index;
        Kind kind;
        bool checked=false;
        bool editable() const { return kind==Kind::Free||kind==Kind::Linked; }
    };
    const EditorSession* session{};
    std::uint64_t generation{},revision{},selection{};
    const BodyLinks* project{};
    std::string model;
    std::size_t modelIndex{};
    std::vector<Row> rows;
    std::vector<std::size_t> hits;
    std::vector<std::string> linked;
    char query[192]{};
    bool resetScroll=false;

    // Keep only indices until the next edit, never pointers into the document.
    void refresh(EditorSession& e) {
        const bool changed=session!=&e||generation!=e.documentGeneration;
        if (changed) {
            session=&e;
            generation=e.documentGeneration;
            model.clear();
            query[0]=0;
        }
        const bool rebuild=changed||revision!=e.revision||project!=e.projectLinks();
        if (!rebuild&&selection==e.selectionVersion()) return;
        selection=e.selectionVersion();
        revision=e.revision;
        project=e.projectLinks();
        std::string_view target=model;
        if (const auto* active=e.object()) {
            if (std::holds_alternative<world::WorldMeshInstance>(active->data)) target=active->id;
            else if (model.empty()) {
                for (const auto& o:e.doc.objects) {
                    if (!std::holds_alternative<world::WorldMeshInstance>(o.data)||!e.selectionRank(o.id)) continue;
                    if (!target.empty()) { target={}; break; }
                    target=o.id;
                }
                if (target.empty()) target=body::owner(*active,project);
            }
        }
        if (!rebuild&&target==model) return;
        const auto& objects=e.doc.objects;
        const auto* mesh=world::findWorldObject(e.doc,target);
        if (!mesh||!std::holds_alternative<world::WorldMeshInstance>(mesh->data)) mesh=nullptr;
        if (!mesh||model!=mesh->id) query[0]=0;
        model=mesh?mesh->id:std::string{};
        rows.clear();
        linked.clear();
        hits.clear();
        if (!mesh) return;
        modelIndex=static_cast<std::size_t>(mesh-objects.data());
        std::vector<Kind> kinds(objects.size(),Kind::Free);
        group::buildings(e,[&](std::size_t parent,std::size_t part,std::string_view suffix) {
            kinds[part]=!suffix.empty()?Kind::Structure:parent==modelIndex?Kind::Linked:Kind::Other;
        });
        for (std::size_t i=0;i<objects.size();++i) {
            const auto& box=objects[i];
            const auto* shape=std::get_if<world::WorldBox>(&box.data);
            if (!shape||(!shape->blocksMovement&&kinds[i]!=Kind::Linked)) continue;
            auto kind=kinds[i];
            if (kind==Kind::Free&&!body::owner(box,project).empty()) kind=Kind::Other;
            for (auto ending:group::colliderEnds) if (box.id.ends_with(ending)) kind=Kind::Fitted;
            if (kind==Kind::Linked) linked.push_back(box.id);
            rows.push_back({i,kind});
        }
        std::stable_partition(rows.begin(),rows.end(),[](const Row& row){return row.kind==Kind::Linked;});
        filter(e);
    }

    static std::string_view displayName(const WorldObject& o) {
        const std::string_view name=o.name;
        return body::marked(o)?name.substr(0,name.rfind(body::marker)):name;
    }
    void filter(const EditorSession& e) {
        hits.clear();
        for (std::size_t i=0;i<rows.size();++i) {
            const auto& box=e.doc.objects[rows[i].index];
            const auto name=displayName(box);
            if (!*query||ImStristr(box.id.c_str(),nullptr,query,nullptr)||
                ImStristr(name.data(),name.data()+name.size(),query,nullptr)) hits.push_back(i);
        }
        resetScroll=true;
    }

    static bool button(StudioPanelState& panels,const char* label,const char* probe,float width,bool enabled=true) {
        ImGui::BeginDisabled(!enabled);
        const auto pressed=ImGui::Button(label,{width,0});
        probeStudioWidget(panels,probe);
        ImGui::EndDisabled();
        return pressed;
    }
    static float column(int n) {
        return (ImGui::GetContentRegionAvail().x-ImGui::GetStyle().ItemSpacing.x*(n-1))/n;
    }

    bool drawRow(EditorSession& e,StudioPanelState& panels,Row& row) {
        const auto& box=e.doc.objects[row.index];
        ImGui::PushID(box.id.c_str());
        ImGui::BeginDisabled(!row.editable());
        ImGui::Checkbox("##check",&row.checked);
        if (panels.probe) probeStudioWidget(panels,"body-links-check-"+box.id);
        ImGui::EndDisabled();
        ImGui::SameLine();
        const auto status=row.kind==Kind::Linked?"Linked":row.kind==Kind::Free?"Free":
            row.kind==Kind::Other?"Taken":row.kind==Kind::Fitted?"Fitted":"Built-in";
        const auto start=ImGui::GetCursorScreenPos();
        const float width=ImGui::GetContentRegionAvail().x,height=ImGui::GetFrameHeight();
        const bool focus=ImGui::Selectable("##focus",e.selected==box.id,ImGuiSelectableFlags_None,{width,height});
        if (panels.probe) probeStudioWidget(panels,"body-links-focus-"+box.id);
        const auto name=displayName(box);
        if (ImGui::IsItemHovered()) {
            ImGui::BeginTooltip();
            ImGui::TextUnformatted(box.id.c_str());
            ImGui::TextUnformatted(name.data(),name.data()+name.size());
            const auto owner=body::owner(box,project);
            if (!owner.empty()) ImGui::Text("Model  %.*s",static_cast<int>(owner.size()),owner.data());
            if (row.kind==Kind::Other) ImGui::TextUnformatted("Detach from its model first.");
            ImGui::TextUnformatted("Click to focus this box.");
            ImGui::EndTooltip();
        }
        auto* draw=ImGui::GetWindowDrawList();
        const float x=start.x+width-ImGui::CalcTextSize(status).x-4.F;
        const float y=start.y+(height-ImGui::GetTextLineHeight())*.5F;
        draw->PushClipRect(start,{std::max(start.x,x-8.F),start.y+height},true);
        draw->AddText({start.x+3.F,y},ImGui::GetColorU32(ImGuiCol_Text),box.id.c_str());
        draw->AddText({start.x+ImGui::CalcTextSize(box.id.c_str()).x+13.F,y},ImGui::GetColorU32(ImGuiCol_TextDisabled),
                      name.data(),name.data()+name.size());
        draw->PopClipRect();
        draw->AddText({x,y},row.kind==Kind::Linked?ImGui::GetColorU32(ImVec4{.35F,.87F,.9F,1}):
                      ImGui::GetColorU32(ImGuiCol_TextDisabled),status);
        ImGui::PopID();
        return focus;
    }

    bool controls(EditorSession& e,StudioPanelState& panels) {
        if (model.empty()) {
            ImGui::TextWrapped("Select a model in the viewport or hierarchy, then check the boxes that belong to it.");
            return false;
        }
        ImGui::TextColored({.35F,.87F,.9F,1},"%zu linked",linked.size());
        ImGui::SameLine();
        ImGui::TextWrapped("%s",model.c_str());
        const auto third=column(3);
        const bool focusModel=button(panels,"Focus model","body-links-model",third);
        ImGui::SameLine();
        const bool group=button(panels,"Select group","body-links-group",third);
        ImGui::SameLine();
        const bool release=button(panels,"Detach all","body-links-detach-all",third,!linked.empty());
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Release all %zu links on this model, including hidden rows.",linked.size());
        ImGui::Separator();
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputTextWithHint("##search","Find blocking boxes by ID or name",query,sizeof query)) filter(e);
        probeStudioWidget(panels,"body-links-search");
        if (button(panels,"Check hits","body-links-all",third,*query&&!hits.empty()))
            for (auto i:hits) rows[i].checked=rows[i].editable();
        ImGui::SameLine();
        if (button(panels,"Check selection","body-links-selection",third))
            for (auto& row:rows) if (row.editable()&&e.selectionRank(e.doc.objects[row.index].id)) row.checked=true;
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Check editable boxes from the scene selection.");
        ImGui::SameLine();
        if (button(panels,"Clear checks","body-links-clear",third)) for (auto& row:rows) row.checked=false;
        std::string focus;
        const auto step=ImGui::GetFrameHeightWithSpacing();
        const auto height=std::max(step*3.F,ImGui::GetContentRegionAvail().y-2.F*step);
        if (ImGui::BeginListBox("##boxes",{-1,height})) {
            if (resetScroll) { ImGui::SetScrollY(0); resetScroll=false; }
            if (hits.empty()) ImGui::TextDisabled("No matching boxes");
            ImGuiListClipper clip;
            clip.Begin(static_cast<int>(hits.size()),step);
            while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                auto& row=rows[hits[i]];
                if (drawRow(e,panels,row)) focus=e.doc.objects[row.index].id;
            }
            ImGui::EndListBox();
        }
        std::size_t freeCount=0,linkedCount=0;
        for (const auto& row:rows) if (row.checked) {
            if (row.kind==Kind::Free) ++freeCount;
            else ++linkedCount;
        }
        ImGui::TextDisabled("%zu hits  /  Checked  %zu free, %zu linked",hits.size(),freeCount,linkedCount);
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Checks include rows hidden by the search.");
        const auto half=column(2);
        const bool assign=button(panels,"Link checked","body-links-assign",half,freeCount>0);
        ImGui::SameLine();
        const bool detach=button(panels,"Detach checked","body-links-detach",half,linkedCount>0);
        if (focusModel||!focus.empty()) {
            e.select(focusModel?model:focus);
            panels.frameSelectionRequested=true;
            return true;
        }
        if (group) {
            // selectGeometry retains an already selected hit as pivot. Reset
            // a previously focused child before expanding the model's group.
            if (e.selected!=model) e.select(model);
            e.selectGeometry({&modelIndex,1},false,true);
            return true;
        }
        if (!assign&&!detach&&!release) return false;
        std::vector<std::string> ids;
        if (release) ids=linked;
        else for (const auto& row:rows)
            if (row.checked&&row.kind==(assign?Kind::Free:Kind::Linked)) ids.push_back(e.doc.objects[row.index].id);
        if (assign) body::assign(e,model,ids);
        else if (body::detach(e,ids)) {
            refresh(e);
            const std::unordered_set<std::string_view> released(ids.begin(),ids.end());
            for (auto& row:rows) if (row.kind==Kind::Free)
                row.checked=released.contains(e.doc.objects[row.index].id);
            std::stable_partition(rows.begin(),rows.end(),[](const Row& row){return row.kind==Kind::Linked||row.checked;});
            filter(e);
        }
        return true;
    }
};
} // namespace novacore::editor
