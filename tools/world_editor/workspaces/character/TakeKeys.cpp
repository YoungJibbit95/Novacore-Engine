#include "workspaces/character/TakeInspector.hpp"
#include "workspaces/character/PoseTake.hpp"
#include "workspaces/character/CharacterWorkspace.hpp"
#include "ui/studio/StudioNumericField.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include <algorithm>
#include <array>
#include <cfloat>
#include <cmath>
#include <numbers>

namespace novacore::editor {
namespace {
constexpr ImVec4 gold{1,0.78F,0.35F,1},mint{0.33F,0.94F,0.68F,1};
bool fullButton(const char* label) { return ImGui::Button(label,{-FLT_MIN,0}); }
bool halfButton(const char* label,bool enabled,float width) {
    ImGui::BeginDisabled(!enabled);
    const bool clicked=ImGui::Button(label,{width,0});
    ImGui::EndDisabled();
    return clicked;
}
float halfWidth() {
    return std::max(1.0F,(ImGui::GetContentRegionAvail().x-ImGui::GetStyle().ItemSpacing.x)*0.5F);
}
bool keyStrip(PoseTake& take,animation::JointIndex joint,StudioPanelState& probes) {
    const float w=std::max(12.0F,ImGui::GetContentRegionAvail().x);
    const float h=ImGui::GetFrameHeight();
    const auto p=ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton("##bone-keys",{w,h});
    probeStudioWidget(probes,"take-joint-time");
    auto* list=ImGui::GetWindowDrawList();
    list->AddRectFilled(p,{p.x+w,p.y+h},ImGui::GetColorU32(ImGuiCol_FrameBg),3);
    const float range=w-10;
    auto x=[&](int f){ return p.x+5+range*static_cast<float>(f)/static_cast<float>(take.last()); };
    int target=std::clamp(static_cast<int>(std::round(std::clamp((ImGui::GetIO().MousePos.x-p.x-5)/range,
        0.0F,1.0F)*static_cast<float>(take.last()))),0,take.last());
    float nearest=5;
    const auto first=std::ranges::lower_bound(take.keys(),joint,{},&PoseKey::joint);
    for (auto it=first;it!=take.keys().end() && it->joint==joint;++it) {
        const float cx=x(it->frame),cy=p.y+h*0.5F;
        const float d=std::abs(cx-ImGui::GetIO().MousePos.x);
        if (d<nearest) { nearest=d; target=it->frame; }
        list->AddQuadFilled({cx,cy-4},{cx+4,cy},{cx,cy+4},{cx-4,cy},ImGui::GetColorU32(gold));
    }
    const float head=x(take.frame());
    list->AddLine({head,p.y},{head,p.y+h},ImGui::GetColorU32(mint),2);
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Frame %d",target);
    return ImGui::IsItemActive() && target!=take.frame() && take.seek(target);
}

bool jointTools(PoseTake& take,const animation::Skeleton& skeleton,const animation::LocalPose& pose,
                int selected,CharacterWorkspaceState& state,StudioPanelState& probes) {
    const auto& joints=skeleton.joints;
    const auto joint=static_cast<animation::JointIndex>(selected);
    if (joint>=joints.size() || joint>=pose.joints.size()) {
        ImGui::TextWrapped("Select a bone in Animation or pick a visible joint in the viewport.");
        return false;
    }
    bool changed=false;
    const auto apply=[&](bool ok){ if (ok) changed=true; };
    ImGui::SeparatorText("Local joint");
    ImGui::TextWrapped("%s",joints[joint].name.c_str());
    apply(keyStrip(take,joint,probes));
    const int f=take.frame();
    const bool keyed=take.at(joint,f)!=nullptr;
    ImGui::TextColored(keyed?gold:mint,"Frame %d / %s",f,keyed?"Key":"Sample");
    const float width=halfWidth();
    const auto current=pose.joints[joint];
    if (halfButton("Set key",!keyed,width)) apply(take.key(joint,current));
    probeStudioWidget(probes,"take-key");
    ImGui::SameLine();
    if (halfButton("Delete",keyed && f>0,width)) apply(take.erase(joint));
    probeStudioWidget(probes,"take-delete");
    if (halfButton("Key -1",keyed && f>1,width)) apply(take.moveKey(joint,f-1));
    ImGui::SameLine();
    if (halfButton("Key +1",keyed && f>0 && f<take.last(),width)) apply(take.moveKey(joint,f+1));

    const auto limits=take.limits(joint);
    if (limits.locked) {
        if (limits.fixed()) {
            ImGui::TextWrapped("Helper follows its parent. Select a limb or spine joint to rotate.");
            return changed;
        }
        ImGui::TextWrapped("Local correction (deg). Length and scale locked.");
        const auto source=take.reference(joint).rotation;
        const auto offsets=limits.angles(source,current.rotation);
        ImGui::PushID(selected);
        ImGui::PushID(f);
        const auto axis=[&](const char* label,float value,float lo,float hi,float math::Vec3::* component) {
            ImGui::PushID(label);
            ImGui::Text("%s    %+.0f to %+.0f",label,lo,hi);
            ImGui::SetNextItemWidth(-FLT_MIN);
            const auto group=ImGui::GetID("##key-group");
            auto* store=ImGui::GetStateStorage();
            const bool edited=ImGui::SliderFloat("##offset",&value,lo,hi,"%+.1f deg",ImGuiSliderFlags_AlwaysClamp);
            if (ImGui::IsItemActivated()) store->SetBool(group,false);
            if (edited && std::isfinite(value)) {
                auto angle=offsets;
                angle.*component=value;
                auto next=current;
                next.rotation=limits.rotate(source,angle);
                const bool ok=take.key(joint,next,store->GetBool(group,false));
                store->SetBool(group,ok);
                apply(ok);
            }
            if (!ImGui::IsItemActive()) store->SetBool(group,false);
            ImGui::PopID();
        };
        axis("X   Bend",offsets.x,limits.low.x,limits.high.x,&math::Vec3::x);
        axis("Y   Twist",offsets.y,limits.low.y,limits.high.y,&math::Vec3::y);
        axis("Z   Side",offsets.z,limits.low.z,limits.high.z,&math::Vec3::z);
        ImGui::PopID();
        ImGui::PopID();
        if (fullButton("Reset to source pose")) apply(take.resetJoint(joint));
        probeStudioWidget(probes,"take-reset");
        ImGui::TextWrapped("These controls rotate the selected joint. Move anchors bends its parent joints.");
        return changed;
    }
    ImGui::TextWrapped("Local position (m). Enter sets a key.");
    ImGui::PushID(selected);
    ImGui::PushID(f);
    constexpr std::array names{"X","Y","Z"};
    for (int i=0;i<3;++i) {
        ImGui::PushID(i);
        ImGui::TextUnformatted(names[static_cast<std::size_t>(i)]);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-FLT_MIN);
        const auto t=current.translation;
        if (auto v=studioNumericField("##position",i==0?t.x:i==1?t.y:t.z)) {
            auto next=current;
            (i==0?next.translation.x:i==1?next.translation.y:next.translation.z)=*v;
            apply(take.key(joint,next));
        }
        ImGui::PopID();
    }
    ImGui::PopID();
    ImGui::PopID();
    ImGui::TextUnformatted("Rotation step");
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::DragFloat("##turn",&state.turnDegrees,0.25F,0.1F,180.0F,"%.1f deg",ImGuiSliderFlags_AlwaysClamp);
    constexpr std::array axes{math::Vec3{1,0,0},math::Vec3{0,1,0},math::Vec3{0,0,1}};
    constexpr std::array labels{"- X","+ X","- Y","+ Y","- Z","+ Z"};
    for (std::size_t i=0;i<labels.size();++i) {
        if (i%2) ImGui::SameLine();
        if (ImGui::Button(labels[i],{width,0})) {
            const float half=(i%2?1.0F:-1.0F)*state.turnDegrees*std::numbers::pi_v<float>/360;
            const auto v=axes[i/2]*std::sin(half);
            const math::Quat delta{v.x,v.y,v.z,std::cos(half)};
            auto next=current;
            next.rotation=animation::normalize(animation::multiply(current.rotation,delta));
            apply(take.key(joint,next));
        }
        if (probes.probe) probeStudioWidget(probes,"take-turn."+std::to_string(i));
    }
    if (fullButton("Key bind transform")) apply(take.resetJoint(joint));
    probeStudioWidget(probes,"take-reset");
    ImGui::TextWrapped("Dragging a joint keys its local position on release. Esc cancels the drag.");
    return changed;
}
}

bool drawTakeKeys(PoseTake& take,const animation::Skeleton& skeleton,const animation::LocalPose& pose,
                  int selected,CharacterWorkspaceState& state,StudioPanelState& probes) {
    bool changed=false;
    const auto apply=[&](bool ok){ if (ok) changed=true; };
    ImGui::TextColored(take.dirty()?gold:mint,"%s",take.dirty()?"TAKE / UNSAVED":"TAKE / SAVED");
    if (!take.message().empty()) ImGui::TextWrapped("%s",take.message().c_str());
    const float width=halfWidth();
    if (halfButton("Undo",take.canUndo(),width)) apply(take.undo());
    probeStudioWidget(probes,"take-undo");
    ImGui::SameLine();
    if (halfButton("Redo",take.canRedo(),width)) apply(take.redo());
    probeStudioWidget(probes,"take-redo");
    int mode=take.step()?1:0;
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::Combo("##interpolation",&mode,"Linear + SLERP\0Step / hold\0"))
        apply(take.setStep(mode==1));
    ImGui::TextUnformatted("End frame");
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (const auto f=studioNumericField("##duration",static_cast<float>(take.last()))) {
        const int last=*f>=1 && *f<=PoseTake::maxFrame && *f==std::floor(*f)?static_cast<int>(*f):0;
        apply(take.resize(last));
    }
    ImGui::BeginDisabled(take.playing());
    apply(jointTools(take,skeleton,pose,selected,state,probes));
    ImGui::EndDisabled();
    return changed;
}
} // namespace novacore::editor
