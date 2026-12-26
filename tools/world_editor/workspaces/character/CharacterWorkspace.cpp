#include "workspaces/character/CharacterWorkspace.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "workspaces/character/JointAnchor.hpp"
#include "workspaces/character/CharacterTimeline.hpp"
#include "workspaces/character/TakeInspector.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include <algorithm>
#include <cstdio>

namespace novacore::editor {
namespace {
void loadInitialCharacter(const AssetBrowser& browser,CharacterPreview& preview,CharacterWorkspaceState& state) {
    if (preview.active()) return;
    if (state.catalogRevision!=browser.catalogRevision()) {
        state.catalogRevision=browser.catalogRevision();
        state.nextCandidate=0;
        state.defaultCandidates=browser.filter({},assets::AssetKind::Mesh,"character");
        const auto rank=[&](std::size_t index) {
            const auto& tags=browser.records()[index].tags;
            // A dedicated first-person catalog also contains the project's body rigs.
            if (std::ranges::find(tags,"studio_fpv")!=tags.end()) return -2;
            if (browser.records()[index].id==preview.grip.preferredCharacter()) return -1;
            if (std::ranges::find(tags,"third_person")==tags.end()) return 2;
            return std::ranges::find(tags,"operator")!=tags.end()?0:1;
        };
        std::stable_sort(state.defaultCandidates.begin(),state.defaultCandidates.end(),
            [&](auto a,auto b){return rank(a)<rank(b);});
    }
    // Validate through the same importer as an explicit selection. A failed
    // candidate is tried once, with at most one import in a display frame.
    if (state.nextCandidate<state.defaultCandidates.size()) {
        const auto& asset=browser.records()[state.defaultCandidates[state.nextCandidate++]];
        state.selectedAsset=asset.id;
        if (preview.open(browser,asset.id)) state.nextCandidate=state.defaultCandidates.size();
    }
}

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
            if (ImGui::Button("Load character") && !preview.open(*browser,state.selectedAsset))
                state.selectedAsset=preview.id();
            probeStudioWidget(probes,"character-load");
            ImGui::EndDisabled();
            if (ImGui::BeginChild("##characters",{0,0})) {
                ImGuiListClipper clip; clip.Begin(static_cast<int>(matches.size()));
                while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                    const auto& record=browser->records()[matches[static_cast<std::size_t>(i)]];
                    ImGui::PushID(record.id.c_str());
                    auto label=record.id; std::replace(label.begin(),label.end(),'#','?');
                    if (ImGui::Selectable(label.c_str(),record.id==state.selectedAsset)) {
                        state.nextCandidate=state.defaultCandidates.size();
                        if (preview.open(*browser,record.id)) state.selectedAsset=record.id;
                    }
                    if (probes.probe) probeStudioWidget(probes,"character.asset."+record.id);
                    ImGui::PopID();
                }
            }
            ImGui::EndChild();
        }
    }
    ImGui::End();
}
void drawHierarchy(CharacterPreview& preview,CharacterWorkspaceState& state,StudioPanelState& probes) {
    if (ImGui::Begin("Skeleton Hierarchy",nullptr,ImGuiWindowFlags_NoCollapse)) {
        const auto* asset=preview.animationAsset();
        if (!asset) ImGui::TextWrapped("Choose a rigged mesh in Character to inspect its skeleton.");
        else {
            ImGui::SetNextItemWidth(-1);
            ImGui::InputTextWithHint("##joint-search","Search skeleton...",state.jointSearch.data(),state.jointSearch.size());
            ImGui::TextDisabled("%zu pose joints",asset->skeleton.joints.size());
            if (ImGui::BeginChild("##joints",{0,0})) {
                const bool reveal=preview.selectedJoint>=0&&preview.selectedJoint!=state.hierarchySelection&&
                    static_cast<std::size_t>(preview.selectedJoint)<asset->skeleton.joints.size();
                if (reveal&&asset->skeleton.joints[preview.selectedJoint].name.find(state.jointSearch.data())==std::string::npos)
                    state.jointSearch[0]='\0';
                std::vector<int> matches;
                const bool filtering=state.jointSearch[0]!='\0';
                if (filtering) for (std::size_t i=0;i<asset->skeleton.joints.size();++i)
                    if (asset->skeleton.joints[i].name.find(state.jointSearch.data())!=std::string::npos)
                        matches.push_back(static_cast<int>(i));
                ImGuiListClipper clip;
                clip.Begin(static_cast<int>(filtering?matches.size():asset->skeleton.joints.size()));
                if (reveal) {
                    const int row=filtering?static_cast<int>(std::ranges::find(matches,preview.selectedJoint)-matches.begin()):preview.selectedJoint;
                    clip.IncludeItemByIndex(row);
                }
                while (clip.Step()) for (int row=clip.DisplayStart;row<clip.DisplayEnd;++row) {
                    const int i=filtering?matches[static_cast<std::size_t>(row)]:row;
                    const auto& j=asset->skeleton.joints[static_cast<std::size_t>(i)];
                    unsigned depth=0;
                    for (int parent=j.parent;parent>=0&&depth<12;parent=asset->skeleton.joints[static_cast<std::size_t>(parent)].parent) ++depth;
                    ImGui::PushID(i);
                    if (depth>0) ImGui::Indent(10.0F*depth);
                    auto label=j.name; std::replace(label.begin(),label.end(),'#','?');
                    if (ImGui::Selectable(label.c_str(),preview.selectedJoint==i)) preview.selectedJoint=i;
                    if (reveal&&preview.selectedJoint==i) ImGui::SetScrollHereY(0.5F);
                    if (probes.probe) probeStudioWidget(probes,"joint."+std::to_string(i));
                    if (depth>0) ImGui::Unindent(10.0F*depth);
                    ImGui::PopID();
                }
            }
            ImGui::EndChild();
            state.hierarchySelection=preview.selectedJoint;
        }
    }
    ImGui::End();
}
void statistic(const char* label,const char* value) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::TextDisabled("%s",label);
    ImGui::TableSetColumnIndex(1);
    ImGui::TextWrapped("%s",value);
}
void count(const char* label,std::size_t n) {
    const auto value=std::to_string(n);
    statistic(label,value.c_str());
}
void vectorValues(const char* label,math::Vec3 value) {
    ImGui::PushStyleColor(ImGuiCol_Text,ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s",label);
    ImGui::PopStyleColor();
    const std::array values{value.x,value.y,value.z};
    constexpr std::array names{"X","Y","Z"};
    const float width=ImGui::GetContentRegionAvail().x;
    float cell=1.0F;
    for (float v:values) {
        char formatted[48];
        std::snprintf(formatted,sizeof(formatted),"X %.3f",v);
        cell=std::max(cell,ImGui::CalcTextSize(formatted).x+2*ImGui::GetStyle().CellPadding.x);
    }
    const int columns=std::clamp(static_cast<int>(width/cell),1,3);
    if (ImGui::BeginTable(label,columns,ImGuiTableFlags_SizingStretchSame)) {
        for (std::size_t axis=0;axis<values.size();++axis) {
            ImGui::TableNextColumn();
            ImGui::Text("%s %.3f",names[axis],values[axis]);
        }
        ImGui::EndTable();
    }
}
void drawJoint(const animation::Skeleton& skeleton,CharacterPreview& preview,StudioPanelState& probes) {
    if (preview.selectedJoint<0||static_cast<std::size_t>(preview.selectedJoint)>=skeleton.joints.size()) return;
    const auto index=static_cast<std::size_t>(preview.selectedJoint);
    const auto& joint=skeleton.joints[index];
    const auto& local=preview.localPose().joints[index];
    ImGui::TextDisabled("Selected joint");
    ImGui::TextWrapped("%s",joint.name.c_str());
    probeStudioWidget(probes,"joint-inspection");
    if (probes.probe) probeStudioWidget(probes,"joint-inspection."+std::to_string(index));
    if (ImGui::CollapsingHeader("Joint transform",ImGuiTreeNodeFlags_DefaultOpen)) {
        vectorValues("Translation (m)",local.translation);
        vectorValues("Global position (m)",animation::matrixTranslation(preview.globalPose().joints[index]));
        vectorValues("Rotation (quaternion)",{local.rotation.x,local.rotation.y,local.rotation.z});
        ImGui::Text("W %.3f",local.rotation.w);
        vectorValues("Scale",local.scale);
    }
    if (ImGui::CollapsingHeader("Selected bone",ImGuiTreeNodeFlags_DefaultOpen)) {
        if (ImGui::BeginTable("bone-data",2)) {
            count("Joint index",index);
            statistic("Parent",joint.parent>=0?skeleton.joints[static_cast<std::size_t>(joint.parent)].name.c_str():"Root");
            ImGui::EndTable();
        }
        for (std::size_t i=0;i<skeleton.sockets.size();++i) if (skeleton.sockets[i].joint==index) {
            animation::Mat4 transform;
            if (animation::evaluateSocket(skeleton,preview.globalPose(),i,transform))
                vectorValues(skeleton.sockets[i].name.c_str(),animation::matrixTranslation(transform));
        }
    }
}
void drawInspector(Workspace workspace,const AssetBrowser* browser,CharacterPreview& preview,
                   CharacterWorkspaceState& state,StudioPanelState& probes) {
    const bool animationView=workspace==Workspace::Animation;
    if (ImGui::Begin(animationView?"Joint Inspector":"Character Inspector",nullptr,ImGuiWindowFlags_NoCollapse)) {
        if (preview.animationAsset()) {
            using Mode=CharacterPreview::AnchorMode;
            ImGui::BeginDisabled(preview.draggingJoint());
            bool move=preview.anchorMode()!=Mode::Rotate;
            if (ImGui::Checkbox("Move anchors",&move))
                preview.setAnchorMode(move?Mode::Model:Mode::Rotate);
            probeStudioWidget(probes,"pose-move");
            if (move) {
                if (ImGui::RadioButton("Model axes",preview.anchorMode()==Mode::Model))
                    preview.setAnchorMode(Mode::Model);
                probeStudioWidget(probes,"pose-model");
                if (ImGui::RadioButton("Parent axes",preview.anchorMode()==Mode::Parent))
                    preview.setAnchorMode(Mode::Parent);
                probeStudioWidget(probes,"pose-parent");
                ImGui::TextWrapped("Drag a point in the view plane or pull an axis. Esc cancels. "
                                   "Limbs bend within joint limits.");
                if (preview.selectedJoint>=0) {
                    const auto& rig=preview.animationAsset()->skeleton;
                    const auto plan=anchor::Move::plan(rig,static_cast<animation::JointIndex>(preview.selectedJoint));
                    if (plan) {
                        ImGui::TextDisabled("Joints keyed on release");
                        for (const auto i:plan->affected()) ImGui::TextWrapped("%s",rig.joints[i].name.c_str());
                    } else ImGui::TextWrapped("Fixed anchor. Pick a wrist, elbow or fingertip.");
                }
                if (!preview.take()) ImGui::TextWrapped("Your first move starts an editable take.");
                if (preview.hasEye)
                    ImGui::TextWrapped("Check both grips in play. A direct wrist key can release the hand from the weapon.");
                if (!preview.skeletonOverlay && ImGui::Button("Show anchors in viewport"))
                    preview.skeletonOverlay=true;
            }
            ImGui::EndDisabled();
            ImGui::Separator();
            drawTakeInspector(preview,browser,state,probes);
        }
        if (browser) preview.grip.inspect(*browser,preview,probes);
        const auto* asset=preview.animationAsset();
        const auto* source=preview.source();
        const auto* runtime=preview.runtime();
        if (!preview.error().empty()) ImGui::TextWrapped("Preview error: %s",preview.error().c_str());
        if (asset&&source&&runtime&&preview.localPose().joints.size()==asset->skeleton.joints.size()&&
            preview.globalPose().joints.size()==asset->skeleton.joints.size()) {
            ImGui::TextWrapped("%.*s",static_cast<int>(preview.id().size()),preview.id().data());
            ImGui::TextDisabled("%s",preview.take()?"Studio take":preview.hasWorkingPose()?"Edited preview pose":"Imported pose");
            ImGui::Checkbox("Skeleton overlay",&preview.skeletonOverlay);
            probeStudioWidget(probes,preview.skeletonOverlay?"skeleton-overlay-on":"skeleton-overlay-off");
            if (preview.skeletonOverlay) ImGui::TextWrapped("Select a joint and press F to focus. Home restores the camera.");
            drawJoint(asset->skeleton,preview,probes);
            ImGui::Spacing();
            constexpr auto opened=ImGuiTreeNodeFlags_DefaultOpen;
            if (!animationView) {
                if (ImGui::CollapsingHeader("Mesh statistics",opened)&&ImGui::BeginTable("mesh-stats",2)) {
                    count("Primitives",source->primitives.size());
                    count("Vertices",source->vertexCount());
                    count("Triangles",source->indexCount()/3);
                    count("Bones",asset->skeleton.joints.size());
                    count("Clips",asset->clips.size());
                    ImGui::EndTable();
                }
                if (ImGui::CollapsingHeader("Dimensions",opened))
                    vectorValues("Bind bounds (m)",preview.bounds().halfExtents*2);
                if (ImGui::CollapsingHeader("Materials")) {
                    for (const auto& material:source->materials) {
                        ImGui::TextWrapped("%s",material.name.c_str());
                        ImGui::Text("Metal %.2f   Rough %.2f",material.metallicFactor,material.roughnessFactor);
                    }
                }
                if (ImGui::CollapsingHeader("Sockets")) {
                    if (asset->skeleton.sockets.empty()) ImGui::TextDisabled("No imported sockets");
                    for (const auto& socket:asset->skeleton.sockets) {
                        animation::Mat4 transform;
                        if (animation::evaluateSocket(asset->skeleton,preview.globalPose(),socket.name,transform))
                            vectorValues(socket.name.c_str(),animation::matrixTranslation(transform));
                    }
                }
            }
            if (ImGui::CollapsingHeader("Preview",opened)) {
                ImGui::Checkbox("Stage floor",&preview.showStage);
                ImGui::Checkbox("Auto orbit",&preview.autoOrbit);
                ImGui::TextDisabled("Orbit yaw");
                ImGui::SetNextItemWidth(-1);
                ImGui::SliderFloat("##yaw",&preview.yaw,-180,180,"%.0f deg");
                ImGui::TextDisabled("Orbit pitch");
                ImGui::SetNextItemWidth(-1);
                ImGui::SliderFloat("##pitch",&preview.pitch,-80,80,"%.0f deg");
                ImGui::TextDisabled("Camera distance");
                ImGui::SetNextItemWidth(-1);
                ImGui::SliderFloat("##zoom",&preview.zoom,0.07F,3,"%.2fx");
            }
        } else ImGui::TextWrapped("No character loaded.");
    }
    ImGui::End();
}
}
void drawCharacterWorkspace(Workspace workspace,const AssetBrowser* browser,CharacterPreview& preview,
    CharacterWorkspaceState& state,StudioPanelState& probes) {
    if (workspace!=state.previousView) {
        if (state.previousView==Workspace::Animation) state.animationOverlay=preview.skeletonOverlay;
        if (state.previousView==Workspace::Character) state.characterOverlay=preview.skeletonOverlay;
        preview.skeletonOverlay=workspace==Workspace::Animation?state.animationOverlay:state.characterOverlay;
        state.previousView=workspace;
    }
    if (browser) {
        preview.grip.discover(*browser);
        loadInitialCharacter(*browser,preview,state);
    }
    if (workspace==Workspace::Character) drawAssets(browser,preview,state,probes);
    else drawHierarchy(preview,state,probes);
    if (browser) preview.grip.prepare(*browser,preview.id());
    drawInspector(workspace,browser,preview,state,probes);
    drawCharacterTimeline(workspace,preview,probes);
}
}
