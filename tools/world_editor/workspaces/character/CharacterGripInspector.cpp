#include "workspaces/character/CharacterPreview.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"

#include <array>
#include <algorithm>

namespace novacore::editor {
namespace {
bool editVector(const char* label, math::Vec3& value, float speed, const char* format) {
    std::array components{value.x, value.y, value.z};
    if (!ImGui::DragFloat3(label, components.data(), speed, 0, 0, format)) return false;
    value = {components[0],components[1],components[2]};
    return true;
}
}

void CharacterGrip::inspect(const AssetBrowser& browser, CharacterPreview& character, StudioPanelState& probes) {
    if (profiles_.empty() && libraryError_.empty()) return;
    if (!ImGui::CollapsingHeader("Equipped weapon", ImGuiTreeNodeFlags_DefaultOpen)) return;
    if (!libraryError_.empty()) ImGui::TextWrapped("%s",libraryError_.c_str());
    if (profiles_.empty()) return;
    ImGui::BeginDisabled(dirty_);
    if (profiles_.size() > 1 && ImGui::BeginCombo("Grip profile",profiles_[selected_].path.filename().string().c_str())) {
        for (std::size_t i=0; i<profiles_.size(); ++i)
            if (ImGui::Selectable(profiles_[i].path.filename().string().c_str(),i==selected_)) select(i);
        ImGui::EndCombo();
    }
    ImGui::EndDisabled();
    ImGui::TextWrapped("%s",working_.weaponAsset.c_str());
    if (character.id() != working_.characterAsset) {
        ImGui::TextWrapped("Operator: %s",working_.characterAsset.c_str());
        if (ImGui::Button("Open equipped operator")) (void)character.open(browser,working_.characterAsset);
        return;
    }
    if (!error_.empty()) ImGui::TextWrapped("%s",error_.c_str());
    const auto* asset = character.animationAsset();
    if (!asset || !handle_.isValid()) return;
    if (firstPerson_) {
        ImGui::Checkbox("First person / eye socket",&character.eyeView);
        if (character.eyeView) {
            ImGui::SetNextItemWidth(-1.F);
            ImGui::SliderFloat("##eyeFov",&character.eyeFov,42.F,104.F,"Vertical FOV  %.0f deg");
            ImGui::SetNextItemWidth(-1.F);
            ImGui::SliderFloat("##eyePitch",&character.pitch,-55.F,20.F,"Look  %.1f deg");
            if (ImGui::Button("Inspect hands")) character.resetCamera();
            ImGui::SameLine();
            if (ImGui::Button("Level")) { character.pitch=0.F; character.eyeYaw=0.F; }
        }
        ImGui::TextWrapped("Ready mount / local offsets. Save, then reopen the game. ADS and runtime IK are evaluated in play.");
        if (ImGui::Button("Reset mount")) {
            working_.translation={};working_.rotationDegrees={};dirty_=true;
        }
    } else {
    if (ImGui::BeginCombo("Hand anchor",working_.handJoint.c_str())) {
        const auto choose = [&](const std::string& name) {
            if (ImGui::Selectable(name.c_str(),working_.handJoint==name)) {
                working_.handJoint=name;
                dirty_=true;
            }
        };
        for (const auto& socket : asset->skeleton.sockets) choose(socket.name);
        ImGui::SeparatorText("Joints");
        ImGui::PushID("joints");
        for (const auto& joint : asset->skeleton.joints) choose(joint.name);
        ImGui::PopID();
        ImGui::EndCombo();
    }
    if (ImGui::BeginCombo("Weapon socket",working_.weaponSocket.c_str())) {
        for (const auto& marker : markers_) {
            if (ImGui::Selectable(marker.name.c_str(),working_.weaponSocket==marker.name)) {
                working_.weaponSocket=marker.name;
                dirty_=true;
            }
        }
        ImGui::EndCombo();
    }
    if (ImGui::BeginCombo("Correction applies to",working_.clip.empty() ? "All clips" : working_.clip.c_str())) {
        if (ImGui::Selectable("All clips",working_.clip.empty())) {working_.clip.clear(); dirty_=true;}
        for (const auto& clip : asset->clips) {
            if (ImGui::Selectable(clip.name.c_str(),working_.clip==clip.name)) {working_.clip=clip.name; dirty_=true;}
        }
        ImGui::EndCombo();
    }
    }
    ImGui::TextUnformatted("Grip offset (m)");
    ImGui::SetNextItemWidth(-1.F);
    if (editVector("##Grip offset (m)",working_.translation,0.001F,"%.3f")) dirty_=true;
    probeStudioWidget(probes,"character-grip-offset");
    ImGui::TextUnformatted("Pitch / yaw / roll");
    ImGui::SetNextItemWidth(-1.F);
    if (editVector("##Pitch / yaw / roll",working_.rotationDegrees,0.25F,"%.1f deg")) dirty_=true;
    if (firstPerson_) {
        const auto limit=[](math::Vec3& v,float bound) {
            v={std::clamp(v.x,-bound,bound),std::clamp(v.y,-bound,bound),std::clamp(v.z,-bound,bound)};
        };
        limit(working_.translation,.06F);
        limit(working_.rotationDegrees,12.F);
    }
    const bool mounted = draw(character).has_value();
    if (!mounted) ImGui::TextWrapped("Choose an available hand anchor and weapon socket.");
    else if (!working_.clip.empty() && (character.clip()<0 ||
             asset->clips[static_cast<std::size_t>(character.clip())].name!=working_.clip))
        ImGui::TextWrapped("Play %s to preview its grip correction.",working_.clip.c_str());
    ImGui::BeginDisabled(!dirty_ || !mounted);
    if (ImGui::Button("Save gameplay grip")) {
        const auto error=animation::saveGripProfile(profiles_[selected_].path,working_);
        error_=error.value_or("");
        if (!error) { profiles_[selected_].saved=working_; dirty_=false; }
    }
    probeStudioWidget(probes,"character-grip-save");
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(!dirty_);
    if (ImGui::Button("Revert")) select(selected_);
    ImGui::EndDisabled();
    ImGui::TextWrapped("%s%s",profiles_[selected_].path.filename().string().c_str(),dirty_?" (unsaved)":"");
}
}
