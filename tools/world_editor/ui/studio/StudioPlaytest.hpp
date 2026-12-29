#pragma once
#include "document/EditorSession.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include <array>
#include <algorithm>

namespace novacore::editor {
inline const char* playMapUnavailable(const EditorSession& editor) {
    if (editor.playtest.checking) return "Waiting for game validation";
    if (editor.game.empty()) return "No game configured";
    if (editor.source.empty()) return "Save a map first";
    if (editor.dirty) return "Save changes before playing";
    return nullptr;
}

struct StudioPlaytest {
    std::array<char,4096> game{};
    std::string lastError;

    void draw(EditorSession& editor,StudioPanelState& panels,bool enabled,bool catalog) {
        const auto& detail=editor.playtest.error;
        if (detail.empty()) { lastError.clear(); return; }
        if (lastError!=detail) {
            lastError=detail;
            const auto path=editor.game.u8string();
            game.fill(0);
            if (path.size()<game.size()) std::copy(path.begin(),path.end(),game.begin());
            ImGui::SetNextWindowFocus();
        }
        const auto* screen=ImGui::GetMainViewport();
        ImGui::SetNextWindowSize({std::min(570.F,screen->WorkSize.x-16.F),
            std::min(360.F,screen->WorkSize.y-16.F)},ImGuiCond_Appearing);
        ImGui::SetNextWindowPos(screen->GetCenter(),ImGuiCond_Appearing,{.5F,.5F});
        bool open=true;
        if (ImGui::Begin("Play Map blocked",&open,ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoSavedSettings)) {
            const float reserve=ImGui::GetFrameHeightWithSpacing()*4.F;
            if (ImGui::BeginChild("##reason",{0,std::max(40.F,ImGui::GetContentRegionAvail().y-reserve)})) {
                ImGui::TextWrapped("%s",detail.c_str());
                probeStudioWidget(panels,"playtest-error");
            }
            ImGui::EndChild();
            ImGui::TextDisabled("Game executable");
            ImGui::SetNextItemWidth(-1);
            ImGui::InputText("##game-path",game.data(),game.size());
            probeStudioWidget(panels,"playtest-exe");
            ImGui::BeginDisabled(!enabled||editor.dirty||editor.playtest.checking||!game.front());
            if (ImGui::Button(catalog?"Reload game catalog and retry":"Retry Play Map")) {
                try {
                    editor.game=std::filesystem::path(std::u8string(game.begin(),std::find(game.begin(),game.end(),0)));
                    editor.playtest.retry=true;
                    editor.request=FileRequest::Play;
                    open=false;
                } catch (const std::filesystem::filesystem_error&) {
                    editor.status="Invalid game executable path";
                }
            }
            probeStudioWidget(panels,"playtest-retry");
            ImGui::EndDisabled();
            ImGui::SameLine();
            if (ImGui::Button("Dismiss")) open=false;
            if (editor.dirty) ImGui::TextDisabled("Save your changes before retrying.");
        }
        ImGui::End();
        if (!open) editor.playtest.error.clear();
    }
};
} // namespace novacore::editor
