#include "workspaces/character/CharacterWorkspace.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include <algorithm>

namespace novacore::editor {
namespace {
void drawAssets(const AssetBrowser* browser,CharacterPreview& preview,CharacterWorkspaceState& state,StudioPanelState& probes) {
    if (ImGui::Begin("Character Assets",nullptr,ImGuiWindowFlags_NoCollapse)) {
        if (!browser) ImGui::TextWrapped("Open Studio with a project asset catalog.");
        else {
            ImGui::SetNextItemWidth(-1);
            ImGui::InputTextWithHint("##character-search","Search characters...",state.search.data(),state.search.size());
            probeStudioWidget(probes,"character-search");
            const auto matches=browser->filter(state.search.data(),assets::AssetKind::Mesh,"character");
            ImGui::TextDisabled("%zu tagged character assets",matches.size());
            ImGui::BeginDisabled(state.selectedAsset.empty());
            if (ImGui::Button("Load character")) (void)preview.open(*browser,state.selectedAsset);
            probeStudioWidget(probes,"character-load");
            ImGui::EndDisabled();
            if (ImGui::BeginChild("##characters",{0,0})) {
                ImGuiListClipper clip; clip.Begin(static_cast<int>(matches.size()));
                while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                    const auto& record=browser->records()[matches[static_cast<std::size_t>(i)]];
                    ImGui::PushID(record.id.c_str());
                    auto label=record.id; std::replace(label.begin(),label.end(),'#','?');
                    if (ImGui::Selectable(label.c_str(),record.id==state.selectedAsset)) state.selectedAsset=record.id;
                    if (probes.probe) probeStudioWidget(probes,"character.asset."+record.id);
                    ImGui::PopID();
                }
            }
            ImGui::EndChild();
        }
    }
    ImGui::End();
}
void drawHierarchy(CharacterPreview& preview,StudioPanelState& probes) {
    if (ImGui::Begin("Skeleton Hierarchy",nullptr,ImGuiWindowFlags_NoCollapse)) {
        const auto* asset=preview.animationAsset();
        if (!asset) ImGui::TextWrapped("Load a character in the Character tab first.");
        else {
            ImGui::Text("%zu pose joints",asset->skeleton.joints.size());
            if (ImGui::BeginChild("##joints",{0,0})) {
                ImGuiListClipper clip; clip.Begin(static_cast<int>(asset->skeleton.joints.size()));
                while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                    const auto& j=asset->skeleton.joints[static_cast<std::size_t>(i)];
                    unsigned depth=0;
                    for (int parent=j.parent;parent>=0&&depth<12;parent=asset->skeleton.joints[static_cast<std::size_t>(parent)].parent) ++depth;
                    ImGui::PushID(i);
                    ImGui::Indent(10.0F*depth);
                    auto label=j.name; std::replace(label.begin(),label.end(),'#','?');
                    if (ImGui::Selectable(label.c_str(),preview.selectedJoint==i)) preview.selectedJoint=i;
                    if (probes.probe) probeStudioWidget(probes,"joint."+std::to_string(i));
                    ImGui::Unindent(10.0F*depth);
                    ImGui::PopID();
                }
            }
            ImGui::EndChild();
        }
    }
    ImGui::End();
}
void drawInspector(Workspace workspace,CharacterPreview& preview,StudioPanelState& probes) {
    if (ImGui::Begin(workspace==Workspace::Character?"Character Inspector":"Joint Inspector",nullptr,ImGuiWindowFlags_NoCollapse)) {
        const auto* asset=preview.animationAsset();
        const auto* source=preview.source();
        const auto* runtime=preview.runtime();
        if (!preview.error().empty()) ImGui::TextWrapped("Preview error: %s",preview.error().c_str());
        if (asset&&source&&runtime&&runtime->localPose().joints.size()==asset->skeleton.joints.size()&&
            runtime->globalPose().joints.size()==asset->skeleton.joints.size()) {
            ImGui::TextWrapped("%.*s",static_cast<int>(preview.id().size()),preview.id().data());
            ImGui::TextDisabled("Imported GLB - read only");
            if (workspace==Workspace::Character) {
                const auto size=preview.bounds().halfExtents*2;
                ImGui::Text("Bind bounds %.3f x %.3f x %.3f m",size.x,size.y,size.z);
                ImGui::Text("Vertices %zu | Triangles %zu",source->vertexCount(),source->indexCount()/3);
                ImGui::Text("Materials %zu | Images %zu",source->materials.size(),source->images.size());
                ImGui::Text("Joints %zu | Clips %zu",asset->skeleton.joints.size(),asset->clips.size());
                if (ImGui::CollapsingHeader("Imported materials")) for (const auto& material:source->materials) {
                    ImGui::TextWrapped("%s",material.name.c_str());
                    ImGui::TextDisabled("Metal %.2f / Rough %.2f",material.metallicFactor,material.roughnessFactor);
                }
                if (ImGui::CollapsingHeader("Sockets")) {
                    if (asset->skeleton.sockets.empty()) ImGui::TextDisabled("No imported sockets");
                    for (const auto& socket:asset->skeleton.sockets) {
                        animation::Mat4 transform;
                        if (runtime->socketTransform(socket.name,transform)) {
                            const auto p=animation::matrixTranslation(transform);
                            ImGui::TextWrapped("%s: %.3f %.3f %.3f",socket.name.c_str(),p.x,p.y,p.z);
                        }
                    }
                }
            } else if (preview.selectedJoint>=0&&static_cast<std::size_t>(preview.selectedJoint)<asset->skeleton.joints.size()) {
                const auto i=static_cast<std::size_t>(preview.selectedJoint);
                const auto& j=asset->skeleton.joints[i];
                const auto& local=runtime->localPose().joints[i];
                const auto global=animation::matrixTranslation(runtime->globalPose().joints[i]);
                ImGui::TextWrapped("%s",j.name.c_str());
                ImGui::Text("Joint index: %zu",i);
                ImGui::TextWrapped("Parent: %s",j.parent>=0?asset->skeleton.joints[static_cast<std::size_t>(j.parent)].name.c_str():"Root");
                ImGui::Text("Local T: %.3f %.3f %.3f",local.translation.x,local.translation.y,local.translation.z);
                ImGui::Text("Local Q: %.3f %.3f %.3f %.3f",local.rotation.x,local.rotation.y,local.rotation.z,local.rotation.w);
                ImGui::Text("Local S: %.3f %.3f %.3f",local.scale.x,local.scale.y,local.scale.z);
                ImGui::Text("Global position: %.3f %.3f %.3f",global.x,global.y,global.z);
                probeStudioWidget(probes,"joint-inspection");
            } else ImGui::TextDisabled("Select a joint to inspect its evaluated transforms.");
            ImGui::Separator();
            ImGui::Checkbox("Skeleton overlay",&preview.skeletonOverlay);
            ImGui::SliderFloat("Orbit yaw",&preview.yaw,-180,180,"%.0f deg");
            ImGui::SliderFloat("Orbit pitch",&preview.pitch,-80,80,"%.0f deg");
            ImGui::SliderFloat("Zoom",&preview.zoom,0.6F,3,"%.2fx");
        } else ImGui::TextWrapped("No character loaded.");
    }
    ImGui::End();
}
void drawPlayback(Workspace workspace,CharacterPreview& preview,StudioPanelState& probes) {
    if (ImGui::Begin(workspace==Workspace::Character?"Character Clips":"Animation Timeline",nullptr,ImGuiWindowFlags_NoCollapse)) {
        const auto* asset=preview.animationAsset();
        if (!asset) ImGui::TextDisabled("No imported clip available.");
        else {
            const auto current=preview.clip();
            const auto* label=current>=0?asset->clips[static_cast<std::size_t>(current)].name.c_str():"Bind pose";
            ImGui::SetNextItemWidth(std::max(120.0F,ImGui::GetContentRegionAvail().x*0.62F));
            if (ImGui::BeginCombo("##clip",label)) {
                if (ImGui::Selectable("Bind pose",current<0)) (void)preview.bindPose();
                for (std::size_t i=0;i<asset->clips.size();++i) {
                    ImGui::PushID(static_cast<int>(i));
                    auto name=asset->clips[i].name; std::replace(name.begin(),name.end(),'#','?');
                    if (ImGui::Selectable(name.c_str(),current==static_cast<int>(i))) {
                        (void)preview.setPlaying(false); (void)preview.chooseClip(static_cast<int>(i));
                    }
                    if (probes.probe) {
                        probeStudioWidget(probes,"clip."+std::to_string(i));
                        std::string token=asset->clips[i].name;
                        for (char& ch:token) if (!((ch>='a'&&ch<='z')||(ch>='A'&&ch<='Z')||
                            (ch>='0'&&ch<='9')||ch=='_'||ch=='-'||ch=='.')) ch='_';
                        probeStudioWidget(probes,"clip-name."+token);
                    }
                    ImGui::PopID();
                }
                ImGui::EndCombo();
            } else probeStudioWidget(probes,"animation-clip");
            ImGui::SameLine();
            ImGui::BeginDisabled(asset->clips.empty());
            if (ImGui::Button(preview.playing()?"Pause":"Play")) (void)preview.setPlaying(!preview.playing());
            probeStudioWidget(probes,"animation-play");
            ImGui::EndDisabled();
            ImGui::SameLine();
            if (ImGui::Button("Bind pose")) (void)preview.bindPose();
            probeStudioWidget(probes,"animation-bind");
            const auto selected=preview.clip();
            const float duration=selected>=0?asset->clips[static_cast<std::size_t>(selected)].duration:0;
            float time=preview.time();
            ImGui::BeginDisabled(selected<0||duration<=0);
            ImGui::SetNextItemWidth(std::max(100.0F,ImGui::GetContentRegionAvail().x*0.74F));
            if (ImGui::SliderFloat("Time (s)",&time,0,std::max(duration,0.001F),"%.3f")) {
                (void)preview.setPlaying(false); (void)preview.chooseClip(selected,time);
            }
            probeStudioWidget(probes,"animation-time");
            ImGui::EndDisabled();
            bool loop=preview.loop();
            if (ImGui::Checkbox("Loop",&loop)) (void)preview.setLoop(loop);
            ImGui::SameLine(); ImGui::TextDisabled("%.3f / %.3f s",preview.time(),duration);
            ImGui::TextDisabled("Real imported clip playback; source is unchanged.");
        }
    }
    ImGui::End();
}
}
void drawCharacterWorkspace(Workspace workspace,const AssetBrowser* browser,CharacterPreview& preview,
    CharacterWorkspaceState& state,StudioPanelState& probes) {
    if (workspace==Workspace::Character) drawAssets(browser,preview,state,probes);
    else drawHierarchy(preview,probes);
    drawInspector(workspace,preview,probes);
    drawPlayback(workspace,preview,probes);
}
}
