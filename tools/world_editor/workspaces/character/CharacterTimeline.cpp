#include "workspaces/character/CharacterTimeline.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace novacore::editor {
namespace {
void chooseClip(CharacterPreview& preview,StudioPanelState& probes) {
    const auto& clips=preview.animationAsset()->clips;
    const int selected=preview.clip();
    const char* label=selected<0?"Bind pose":clips[static_cast<std::size_t>(selected)].name.c_str();
    if (preview.hasWorkingPose()) label="Edited pose";
    if (!ImGui::BeginCombo("##clip",label)) {
        probeStudioWidget(probes,"animation-clip");
        return;
    }
    if (ImGui::Selectable("Bind pose",selected<0&&!preview.hasWorkingPose())) (void)preview.bindPose();
    for (std::size_t i=0;i<clips.size();++i) {
        ImGui::PushID(static_cast<int>(i));
        auto name=clips[i].name;
        std::replace(name.begin(),name.end(),'#','?');
        if (ImGui::Selectable(name.c_str(),selected==static_cast<int>(i)&&!preview.hasWorkingPose())) {
            (void)preview.setPlaying(false);
            (void)preview.chooseClip(static_cast<int>(i));
        }
        if (probes.probe) {
            probeStudioWidget(probes,"clip."+std::to_string(i));
            for (char& ch:name) if (!((ch>='a'&&ch<='z')||(ch>='A'&&ch<='Z')||
                (ch>='0'&&ch<='9')||ch=='_'||ch=='-'||ch=='.')) ch='_';
            probeStudioWidget(probes,"clip-name."+name);
        }
        ImGui::PopID();
    }
    ImGui::EndCombo();
}

void seek(CharacterPreview& preview,float time,float duration) {
    if (auto* take=preview.take()) {
        const auto frame=static_cast<int>(std::round(time*PoseTake::fps));
        if (take->seek(std::clamp(frame,0,take->last()))) (void)preview.refreshTake();
        return;
    }
    (void)preview.setPlaying(false);
    if (preview.loop()&&time>=duration) time=std::nextafter(duration,0.0F);
    (void)preview.chooseClip(preview.clip(),time);
}

void timeRuler(CharacterPreview& preview,float duration,float labels,StudioPanelState& probes) {
    const auto origin=ImGui::GetCursorScreenPos();
    ImGui::AlignTextToFramePadding();
    ImGui::TextDisabled("Time (s)");
    ImGui::SameLine();
    ImGui::SetCursorScreenPos({origin.x+labels,origin.y});
    ImGui::SetNextItemWidth(-1);
    float time=preview.time();
    ImGui::BeginDisabled(duration<=0);
    if (ImGui::SliderFloat("##clip-time",&time,0.0F,std::max(duration,0.001F),"%.3f s"))
        seek(preview,time,duration);
    probeStudioWidget(probes,"animation-time");
    ImGui::EndDisabled();
}

template<class Keys>
void drawKeys(ImDrawList& draw,const Keys& keys,float x,float y,float width,float duration,ImU32 color) {
    // At most one diamond per four screen pixels, including dense imported curves.
    for (auto it=keys.begin();it!=keys.end();) {
        const float u=std::clamp(it->time/duration,0.0F,1.0F);
        const float cx=x+u*width;
        draw.AddQuadFilled({cx,y-2.8F},{cx+2.8F,y},{cx,y+2.8F},{cx-2.8F,y},color);
        const float next=it->time+duration*4.0F/width;
        it=std::lower_bound(it+1,keys.end(),next,[](const auto& k,float t){return k.time<t;});
    }
}

void drawTracks(CharacterPreview& preview,const animation::AnimationClip& clip,float labels,StudioPanelState& probes) {
    const auto& joints=preview.animationAsset()->skeleton.joints;
    const auto p=ImGui::GetCursorScreenPos();
    const float w=ImGui::GetContentRegionAvail().x;
    const float trackWidth=w-labels-8;
    if (trackWidth<30||clip.duration<=0) return;
    const float x=p.x+labels;
    auto& draw=*ImGui::GetWindowDrawList();
    const ImU32 muted=ImGui::GetColorU32(ImGuiCol_TextDisabled);
    const ImU32 lines=ImGui::GetColorU32(ImGuiCol_Border);
    const ImU32 head=ImGui::GetColorU32(ImGuiCol_CheckMark);
    const int divisions=std::clamp(static_cast<int>(trackWidth/90),1,10);
    const float rulerHeight=ImGui::GetTextLineHeight()+6;
    draw.AddText(p,muted,"Joint tracks");
    for (int i=0;i<=divisions;++i) {
        const float fraction=static_cast<float>(i)/divisions;
        const float xx=x+fraction*trackWidth;
        char text[24];
        std::snprintf(text,sizeof(text),"%.2f",clip.duration*fraction);
        const float tw=ImGui::CalcTextSize(text).x;
        draw.AddText({std::clamp(xx-tw*0.5F,x,std::max(x,x+trackWidth-tw)),p.y},muted,text);
        draw.AddLine({xx,p.y+rulerHeight-5},{xx,p.y+rulerHeight},lines);
    }
    ImGui::Dummy({w,rulerHeight});
    const float row=ImGui::GetTextLineHeightWithSpacing()+3;
    ImGuiListClipper visible;
    const auto* filter=preview.take() && !preview.showAnchors?&preview.take()->movingTracks():nullptr;
    if (filter && filter->empty()) {
        ImGui::TextWrapped("Choose a joint, move past frame zero and set a key. Show anchors to see the starting pose.");
        return;
    }
    visible.Begin(static_cast<int>(filter?filter->size():clip.tracks.size()),row);
    while (visible.Step()) for (int item=visible.DisplayStart;item<visible.DisplayEnd;++item) {
        const int index=filter?static_cast<int>((*filter)[static_cast<std::size_t>(item)]):item;
        const auto& track=clip.tracks[static_cast<std::size_t>(index)];
        const auto pos=ImGui::GetCursorScreenPos();
        const bool selected=preview.selectedJoint==static_cast<int>(track.joint);
        ImGui::PushID(index);
        if (ImGui::Selectable("##joint-track",selected,0,{w,row-ImGui::GetStyle().ItemSpacing.y}))
            preview.selectedJoint=static_cast<int>(track.joint);
        if (ImGui::IsItemClicked(ImGuiMouseButton_Left)&&ImGui::GetIO().MousePos.x>=x) {
            preview.selectedJoint=static_cast<int>(track.joint);
            seek(preview,std::clamp((ImGui::GetIO().MousePos.x-x)/trackWidth,0.0F,1.0F)*clip.duration,clip.duration);
        }
        if (probes.probe) probeStudioWidget(probes,"animation-track."+std::to_string(index));
        const auto& name=joints[track.joint].name;
        draw.PushClipRect(pos,{x-4,pos.y+row},true);
        draw.AddText(pos,ImGui::GetColorU32(ImGuiCol_Text),name.c_str());
        draw.PopClipRect();
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%zu translation, %zu rotation, %zu scale keys",
            name.c_str(),track.translation.keys.size(),track.rotation.keys.size(),track.scale.keys.size());
        const float middle=pos.y+0.45F*row;
        draw.AddLine({x,middle},{x+trackWidth,middle},lines);
        for (int i=0;i<=divisions;++i) {
            const float xx=x+trackWidth*i/divisions;
            draw.AddLine({xx,pos.y},{xx,pos.y+row},lines);
        }
        drawKeys(draw,track.translation.keys,x,middle,trackWidth,clip.duration,IM_COL32(105,193,201,255));
        drawKeys(draw,track.rotation.keys,x,middle,trackWidth,clip.duration,IM_COL32(197,167,245,255));
        drawKeys(draw,track.scale.keys,x,middle,trackWidth,clip.duration,IM_COL32(229,190,115,255));
        const float xx=x+trackWidth*std::clamp(preview.time()/clip.duration,0.0F,1.0F);
        draw.AddLine({xx,pos.y},{xx,pos.y+row},head,2.0F);
        ImGui::PopID();
    }
}
}

void drawCharacterTimeline(Workspace workspace,CharacterPreview& preview,StudioPanelState& probes) {
    if (ImGui::Begin(workspace==Workspace::Character?"Character Clips":"Animation Timeline",nullptr,ImGuiWindowFlags_NoCollapse)) {
        const auto* asset=preview.animationAsset();
        if (!asset) ImGui::TextDisabled("Load a character to inspect imported clips.");
        else if (auto* take=preview.take()) {
            ImGui::BeginDisabled(preview.draggingJoint());
            const float available=ImGui::GetContentRegionAvail().x;
            if (ImGui::Button(preview.playing()?"Pause":"Play")) (void)preview.setPlaying(!preview.playing());
            probeStudioWidget(probes,"take-play");
            ImGui::SameLine();
            bool loop=preview.loop();
            if (ImGui::Checkbox("Loop",&loop)) (void)preview.setLoop(loop);
            if (available>320) ImGui::SameLine();
            ImGui::TextDisabled("30 fps / %.3f s / %zu keys",take->seconds(),take->keys().size());
            if (workspace==Workspace::Animation) {
                if (available>465) ImGui::SameLine();
                ImGui::Checkbox("Show anchors",&preview.showAnchors);
            }
            int current=take->frame();
            const float arrow=ImGui::GetFrameHeight();
            if (ImGui::ArrowButton("##prev",ImGuiDir_Left) && take->seek(std::max(0,current-1)))
                (void)preview.refreshTake();
            ImGui::SameLine();
            ImGui::SetNextItemWidth(std::max(36.0F,ImGui::GetContentRegionAvail().x-arrow-ImGui::GetStyle().ItemSpacing.x));
            if (ImGui::SliderInt("##take-frame",&current,0,take->last(),"Frame %d",ImGuiSliderFlags_AlwaysClamp) &&
                take->seek(current)) (void)preview.refreshTake();
            probeStudioWidget(probes,"take-time");
            ImGui::SameLine();
            if (ImGui::ArrowButton("##next",ImGuiDir_Right) && take->seek(std::min(take->last(),current+1)))
                (void)preview.refreshTake();
            if (workspace==Workspace::Animation) {
                if (ImGui::BeginChild("##take-tracks"))
                    drawTracks(preview,take->clip(),std::clamp(available*0.23F,65.0F,176.0F),probes);
                ImGui::EndChild();
            }
            ImGui::EndDisabled();
        } else {
            const float available=ImGui::GetContentRegionAvail().x;
            const bool narrow=available<440.0F;
            ImGui::SetNextItemWidth(narrow?-1.0F:std::max(95.0F,available-236.0F));
            chooseClip(preview,probes);
            if (!narrow) ImGui::SameLine();
            ImGui::BeginDisabled(asset->clips.empty());
            if (ImGui::Button(preview.playing()?"Pause":"Play")) (void)preview.setPlaying(!preview.playing());
            probeStudioWidget(probes,"animation-play");
            ImGui::EndDisabled();
            ImGui::SameLine();
            if (ImGui::Button("Bind pose")) (void)preview.bindPose();
            probeStudioWidget(probes,"animation-bind");
            ImGui::SameLine();
            bool loop=preview.loop();
            if (ImGui::Checkbox("Loop",&loop)) (void)preview.setLoop(loop);
            probeStudioWidget(probes,loop?"animation-loop-on":"animation-loop-off");
            const auto* clip=preview.clip()>=0?&asset->clips[static_cast<std::size_t>(preview.clip())]:nullptr;
            const float labels=std::clamp(available*0.23F,65.0F,176.0F);
            timeRuler(preview,clip?clip->duration:0.0F,labels,probes);
            if (clip&&workspace==Workspace::Animation) {
                if (ImGui::BeginChild("##clip-tracks")) drawTracks(preview,*clip,labels,probes);
                ImGui::EndChild();
            } else if (clip) ImGui::TextDisabled("%.3f s   |   %zu joint tracks",clip->duration,clip->tracks.size());
            else ImGui::TextDisabled("%zu imported clips",asset->clips.size());
        }
    }
    ImGui::End();
}
}
