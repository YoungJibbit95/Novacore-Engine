#pragma once

#include "ui/studio/StudioPanels.hpp"
#include "document/EditorSession.hpp"
#include "viewport/EditorCamera.hpp"
#include "imgui.h"
#include <algorithm>
#include <string_view>

namespace novacore::editor {
inline void drawProjectMaps(EditorSession& editor,StudioPanelState& panels,bool enabled,
                            const std::filesystem::path& projectRoot=".") {
    auto& picker=panels.maps;
    const auto refresh=[&] {
        picker.list=listProjectMaps(projectRoot);
        picker.selection.clear();
        picker.confirmDiscard=false;
    };
    constexpr auto title="Project Maps";
    if (picker.requested) {
        picker.requested=false;
        refresh();
        ImGui::OpenPopup(title);
    }
    if (!ImGui::IsPopupOpen(title)) return;
    std::error_code ec;
    auto currentSource=editor.source;
    if (!currentSource.empty()&&currentSource.is_relative())
        currentSource=std::filesystem::absolute(currentSource,ec);
    currentSource=currentSource.lexically_normal();
    const auto view=ImGui::GetMainViewport()->WorkSize;
    const float line=ImGui::GetFrameHeightWithSpacing();
    ImGui::SetNextWindowSize({std::min(view.x*0.94F,line*31),std::min(view.y*0.92F,line*21)},ImGuiCond_Appearing);
    bool visible=true;
    if (!ImGui::BeginPopupModal(title,&visible,ImGuiWindowFlags_NoSavedSettings)) return;
    ImGui::BeginDisabled(!enabled);
    if (ImGui::Button("Refresh")) refresh();
    probeStudioWidget(panels,"maps-refresh");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1);
    if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
    if (ImGui::InputTextWithHint("##find-map","Search path or world ID",picker.search.data(),picker.search.size())) {
        picker.selection.clear();
        picker.confirmDiscard=false;
    }
    probeStudioWidget(panels,"maps-search");
    if (!picker.list.warning.empty()) ImGui::TextWrapped("%s",picker.list.warning.c_str());
    const auto matches=[&](std::string_view text) {
        const auto fold=[](char c){ return c>='A'&&c<='Z'?c-'A'+'a':int(c); };
        const std::string_view query=picker.search.data();
        return query.empty()||std::ranges::search(text,query,{},fold,fold).begin()!=text.end();
    };
    const ProjectMapEntry* chosen=nullptr;
    const auto flags=ImGuiTableFlags_RowBg|ImGuiTableFlags_ScrollY|ImGuiTableFlags_BordersInnerV|ImGuiTableFlags_Resizable;
    if (ImGui::BeginTable("##project-maps",3,flags,{0,std::max(line*3,ImGui::GetContentRegionAvail().y-line*5.7F)})) {
        ImGui::TableSetupColumn("Project path",ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Objects",ImGuiTableColumnFlags_WidthFixed,line*3);
        ImGui::TableSetupColumn("Access",ImGuiTableColumnFlags_WidthFixed,line*4.6F);
        ImGui::TableSetupScrollFreeze(0,1);
        ImGui::TableHeadersRow();
        bool found=false;
        for (const auto& map:picker.list.entries) {
            if (!matches(map.relativeName)&&!matches(map.worldId)) continue;
            found=true;
            const bool active=picker.selection==map.relativeName;
            const bool current=currentSource==map.path;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::PushID(&map);
            if (ImGui::Selectable(map.relativeName.c_str(),active,ImGuiSelectableFlags_SpanAllColumns|
                ImGuiSelectableFlags_NoAutoClosePopups)) {
                picker.selection=map.relativeName;
                picker.confirmDiscard=false;
            }
            if (panels.probe) probeStudioWidget(panels,"map:"+map.relativeName);
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s",map.relativeName.c_str(),
                map.readOnlyReason.empty()?map.worldId.c_str():map.readOnlyReason.c_str());
            ImGui::PopID();
            if (picker.selection==map.relativeName) chosen=&map;
            ImGui::TableNextColumn();
            if (map.readOnlyReason.empty()) ImGui::Text("%zu",map.objects);
            else ImGui::TextDisabled("-");
            ImGui::TableNextColumn();
            if (!map.readOnlyReason.empty()) ImGui::TextDisabled("Read only");
            else if (current) ImGui::TextColored({0.36F,0.86F,0.75F,1},"Current");
            else ImGui::TextUnformatted("Edit in place");
        }
        if (!found) {
            ImGui::TableNextRow(); ImGui::TableNextColumn();
            ImGui::TextDisabled("%s",picker.list.entries.empty()?"No files in configs/maps or assets/maps":"No matching maps");
        }
        ImGui::EndTable();
    }
    const bool editable=chosen&&chosen->readOnlyReason.empty();
    if (chosen&&!editable) ImGui::TextWrapped("Read only - %s",chosen->readOnlyReason.c_str());
    else if (chosen) ImGui::TextWrapped("After opening, Save writes to %s",chosen->relativeName.c_str());
    else ImGui::TextDisabled("%zu project files. Select a map to open its source.",picker.list.entries.size());
    if (editor.dirty) {
        ImGui::TextColored({1,0.75F,0.35F,1},"Unsaved edits in %s",editor.doc.id.c_str());
        // --map and native Open can start a JSON document without a Save target.
        // Only the matching selected entry may explicitly authorize its source.
        const bool bind=editor.output.empty()&&editable&&chosen->path==currentSource;
        if (bind||!editor.output.empty()) {
            if (ImGui::Button(bind?"Save to source":"Save current")) {
                if (bind) editor.output=editor.source;
                if (!editor.save()&&bind) editor.output.clear();
                picker.confirmDiscard=false;
            }
            if (ImGui::IsItemHovered()) {
                const auto target=(bind?editor.source:editor.output).u8string();
                ImGui::SetTooltip("%s",std::string(target.begin(),target.end()).c_str());
            }
            probeStudioWidget(panels,"maps-save");
            ImGui::SameLine();
        }
        if (ImGui::Button("Save As...")) {
            editor.request=FileRequest::SaveAs;
            picker.confirmDiscard=false;
        }
        ImGui::SameLine();
        ImGui::Checkbox("Discard on open",&picker.confirmDiscard);
        probeStudioWidget(panels,"maps-discard");
    }
    ImGui::BeginDisabled(!editable||(editor.dirty&&!picker.confirmDiscard));
    if (ImGui::Button("Open map")&&editable&&editor.openProjectMap(*chosen,picker.confirmDiscard)) {
        panels.search.fill(0);
        panels.framePlayerStartRequested=playerStart(editor.doc)!=nullptr;
        ImGui::CloseCurrentPopup();
    }
    probeStudioWidget(panels,"maps-open");
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Cancel")||ImGui::IsKeyPressed(ImGuiKey_Escape,false)) ImGui::CloseCurrentPopup();
    probeStudioWidget(panels,"maps-cancel");
    ImGui::TextWrapped("%s",editor.status.c_str());
    ImGui::EndDisabled();
    ImGui::EndPopup();
}
} // namespace novacore::editor
