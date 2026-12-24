#include "ui/studio/StudioAgent.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioTheme.hpp"
#include "document/EditorSession.hpp"
#include <SDL3/SDL_clipboard.h>
#include <algorithm>
#include <cstring>

namespace novacore::editor {
namespace {
void nextControl(const char* label) {
    const auto& style=ImGui::GetStyle();
    const float right=ImGui::GetCursorScreenPos().x+ImGui::GetContentRegionAvail().x;
    if (right-ImGui::GetItemRectMax().x>ImGui::CalcTextSize(label).x+
        ImGui::GetFrameHeight()+style.ItemInnerSpacing.x+style.ItemSpacing.x) ImGui::SameLine();
}

void heading(const char* label) {
    ImGui::PushFont(studioHeading());
    ImGui::TextColored(workspaceAccent(Workspace::Animation),"%s",label);
    ImGui::PopFont();
}

void compose(AgentDialog& d,StudioPanelState& panels) {
    const float line=ImGui::GetTextLineHeightWithSpacing();
    heading("01   Task");
    ImGui::InputTextMultiline("##request",d.task.data(),d.task.size(),{-1,3*line});
    probeStudioWidget(panels,"codex-task");
    ImGui::Checkbox("Project",&d.include.project);
    probeStudioWidget(panels,"codex-project");
    nextControl("Map");
    ImGui::Checkbox("Map",&d.include.map);
    probeStudioWidget(panels,"codex-map");
    nextControl("Selection");
    ImGui::Checkbox("Selection",&d.include.selection);
    probeStudioWidget(panels,"codex-selection");
    nextControl("Diagnostics");
    ImGui::Checkbox("Diagnostics",&d.include.diagnostics);
    probeStudioWidget(panels,"codex-diagnostics");
    const auto brief=agentBrief(d.context,d.include,d.task.data());
    heading("02   Review clipboard text");
    if (ImGui::BeginChild("##brief",{-1,std::clamp(ImGui::GetContentRegionAvail().y-4*line,4*line,11*line)},
                          ImGuiChildFlags_Borders)) {
        ImGui::PushTextWrapPos(0);
        ImGui::TextUnformatted(brief.data(),brief.data()+brief.size());
        ImGui::PopTextWrapPos();
    }
    ImGui::EndChild();
    const auto empty=std::string_view(d.task.data()).find_first_not_of(" \n\r\t")==std::string_view::npos;
    ImGui::BeginDisabled(empty);
    if (ImGui::Button("Copy for Codex")) {
        if (SDL_SetClipboardText(brief.c_str())) {
            d.copied=brief;
            d.message.clear();
            ImGui::SetScrollY(0);
        } else d.message="Clipboard unavailable. No request copied.";
    }
    probeStudioWidget(panels,"codex-copy");
    ImGui::EndDisabled();
    if (empty) ImGui::TextWrapped("Describe your task to enable copying.");
    if (d.context.request.empty())
        ImGui::TextWrapped("For a position proposal, open Codex in World with one selected object and no active edit.");
    else ImGui::TextWrapped("Include Map and Selection to review a proposed position here.");
}

bool receive(AgentDialog& d,EditorSession& editor,StudioPanelState& panels,bool allowMove) {
    heading("03   Copied to clipboard");
    ImGui::TextWrapped("Paste the reviewed request into your Codex conversation. Send it there when ready.");
    if (d.include.selection && d.include.map && !d.context.request.empty()) {
        ImGui::Separator();
        ImGui::TextWrapped("Copy the single NC_MOVE_V1 reply line in Codex. Studio accepts only a position for the original object.");
        if (ImGui::Button("Read reply from clipboard")) {
            d.reply.clear();
            d.confirm=false;
            d.message.clear();
            char* raw=SDL_GetClipboardText();
            if (raw && *raw && std::strlen(raw)<=128) d.reply=raw;
            else d.message="Expected a single reply line of up to 128 bytes.";
            SDL_free(raw);
        }
        probeStudioWidget(panels,"codex-read");
        if (!d.reply.empty()) {
            const auto to=reviewAgentMove(editor,d.context,d.reply);
            if (!to||!allowMove)
                ImGui::TextWrapped("Rejected. Check the request ID, selection and coordinates. Start a new request after edits.");
            else {
                const auto& from=d.context.origin;
                ImGui::TextWrapped("World object: %s",d.context.objectId.c_str());
                ImGui::TextWrapped("From    %.9g   %.9g   %.9g m",from.x,from.y,from.z);
                ImGui::TextWrapped("To         %.9g   %.9g   %.9g m",to->x,to->y,to->z);
                ImGui::Checkbox("I reviewed this move",&d.confirm);
                probeStudioWidget(panels,"codex-confirm");
                ImGui::BeginDisabled(!d.confirm);
                const bool apply=ImGui::Button("Apply position");
                probeStudioWidget(panels,"codex-apply");
                ImGui::EndDisabled();
                if (apply && d.confirm) {
                    if (applyAgentMove(editor,d.context,d.reply)) return true;
                    d.message="Position failed document validation. Nothing applied.";
                }
                ImGui::TextWrapped("One undo step. Saving remains manual.");
            }
        }
    }
    if (ImGui::Button("Edit request")) {
        d.copied.clear();
        d.reply.clear();
        d.message.clear();
        d.confirm=false;
        ImGui::SetScrollY(0);
    }
    probeStudioWidget(panels,"codex-edit");
    if (ImGui::TreeNode("Copied text")) {
        ImGui::PushTextWrapPos(0);
        ImGui::TextUnformatted(d.copied.c_str());
        ImGui::PopTextWrapPos();
        ImGui::TreePop();
    }
    return false;
}
}

void drawAgentDialog(AgentDialog& d,bool open,EditorSession& editor,const AssetBrowser* browser,
    Workspace workspace,const StudioOptions& options,const render::Renderer& renderer,
    std::string_view selectedAsset,StudioPanelState& panels,bool enabled,bool allowMove) {
    constexpr auto title="Codex  /  Local handoff";
    if (open && enabled) {
        d={};
        d.context=captureAgentContext(editor,browser,workspace,options,renderer,selectedAsset,allowMove);
        ImGui::OpenPopup(title);
    }
    if (!ImGui::IsPopupOpen(title)) return;
    const auto* viewport=ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(),ImGuiCond_Always,{0.5F,0.5F});
    const float font=ImGui::GetFontSize();
    ImGui::SetNextWindowSize({std::min(font*39,viewport->Size.x-16),std::min(font*34,viewport->Size.y-16)});
    bool keep=true;
    if (ImGui::BeginPopupModal(title,&keep,ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoResize|
                                      ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoMove)) {
        studioRibbon(Workspace::Animation,0.64F);
        ImGui::BeginDisabled(!enabled);
        ImGui::TextWrapped("Local clipboard only. Studio never sends requests or runs agent code.");
        bool done=false;
        if (d.copied.empty()) compose(d,panels);
        else {
            done=receive(d,editor,panels,allowMove);
            // Editing a copied request retires its reply ID.
            if (d.copied.empty())
                d.context=captureAgentContext(editor,browser,workspace,options,renderer,selectedAsset,allowMove);
        }
        if (!d.message.empty()) ImGui::TextWrapped("%s",d.message.c_str());
        if (ImGui::Button("Close") || done || ImGui::IsKeyPressed(ImGuiKey_Escape,false)) {
            keep=false;
            ImGui::CloseCurrentPopup();
        }
        probeStudioWidget(panels,"codex-close");
        ImGui::EndDisabled();
        ImGui::EndPopup();
    }
    if (!keep) d={};
}
} // namespace novacore::editor
