#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioConstruction.hpp"
#include "ui/studio/StudioProjectMaps.hpp"
#include "ui/studio/StudioNumericField.hpp"
#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioMeshAudit.hpp"
#include "ui/studio/StudioCollision.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "document/BuildingSelection.hpp"
#include "document/GroupTransform.hpp"
#include "document/CollisionTransform.hpp"
#include "input/EditorCommands.hpp"
#include "input/EditorKeymap.hpp"
#include "imgui.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::editor {
void probeStudioWidget(StudioPanelState& state,std::string id) {
    if (!state.probe||!ImGui::IsItemVisible()) return;
    const auto p=ImGui::GetItemRectMin(),q=ImGui::GetItemRectMax();
    const auto origin=ImGui::GetMainViewport()->Pos;
    state.probes.push_back({std::move(id),{p.x-origin.x,p.y-origin.y,q.x-p.x,q.y-p.y}});
}
namespace {
using A=EditorAction;
using namespace world;
bool menuCommand(EditorSession& e,const EditorKeymap& keys,A action,const char* label,bool enabled=true) {
    if (!ImGui::MenuItem(label,keys.label(action).c_str(),false,enabled)) return false;
    return executeDocumentCommand(e,action);
}
void labelValue(const char* name,std::string_view value) {
    ImGui::TextDisabled("%s",name);
    ImGui::PushTextWrapPos(0.0F);
    ImGui::TextUnformatted(value.data(),value.data()+value.size());
    ImGui::PopTextWrapPos();
}
std::string pathLabel(const std::filesystem::path& path) {
    if (path.empty()) return "Not yet saved";
    const auto u=path.u8string(); return {u.begin(),u.end()};
}
void hierarchy(EditorSession& e,StudioPanelState& state,bool enabled) {
    bool pressedObject=false;
    if (ImGui::Begin("Scene Hierarchy",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::BeginDisabled(!enabled);
        const auto clear=[&] {
            state.search.fill(0);
            state.sceneKind=SceneKind::All;
            state.selectedOnly=false;
        };
        if (state.revealActiveMesh||state.sceneGeneration!=e.documentGeneration) {
            clear();
            state.sceneGeneration=e.documentGeneration;
        }
        const float gap=ImGui::GetStyle().ItemSpacing.x;
        const float width=ImGui::GetContentRegionAvail().x;
        const float resetWidth=ImGui::CalcTextSize("Clear").x+ImGui::GetStyle().FramePadding.x*2;
        ImGui::SetNextItemWidth(std::max(32.F,width-resetWidth-gap));
        ImGui::InputTextWithHint("##search","Name, ID, asset...",state.search.data(),state.search.size(),
            ImGuiInputTextFlags_EscapeClearsAll);
        probeStudioWidget(state,"hierarchy-search");
        if (ImGui::IsItemHovered()) ImGui::SetTooltip(
            "Match all words. Limit with asset:, tex:, id: or name:.\nExclude with -word. Example: asset:myrtle -market");
        ImGui::SameLine();
        if (ImGui::Button("Clear")) clear();
        probeStudioWidget(state,"hierarchy-clear");
        constexpr const char* kinds[]={"All types","Meshes","Boxes","Textured","Solid boxes","System"};
        const float selectedWidth=ImGui::GetFrameHeight()+ImGui::GetStyle().ItemInnerSpacing.x+
                                  ImGui::CalcTextSize("Selected").x;
        ImGui::SetNextItemWidth(std::max(40.F,width-selectedWidth-gap));
        int kind=static_cast<int>(state.sceneKind);
        if (ImGui::Combo("##object-type",&kind,kinds,IM_ARRAYSIZE(kinds))) state.sceneKind=static_cast<SceneKind>(kind);
        probeStudioWidget(state,"hierarchy-kind");
        ImGui::SameLine();
        ImGui::Checkbox("Selected",&state.selectedOnly);
        probeStudioWidget(state,"hierarchy-selected");
        state.hierarchyFilter.update(e.doc,e.documentGeneration,e.revision,state.search.data(),
            state.sceneKind,state.selectedOnly?&e:nullptr);
        const auto count=state.hierarchyFilter.size(e.doc);
        ImGui::BeginDisabled(count==0||e.projectMapSource.has_value()||e.pendingMesh||e.wall.active);
        if (ImGui::Button("Select hits")) (void)e.selectGeometry(state.hierarchyFilter.rows(),false,state.includeLinked);
        probeStudioWidget(state,"hierarchy-select");
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
            ImGui::SetTooltip("Select matching boxes and meshes in World JSON. Markers and references stay protected.");
        ImGui::SameLine();
        if (ImGui::Button("+ Add")) (void)e.selectGeometry(state.hierarchyFilter.rows(),true,state.includeLinked);
        probeStudioWidget(state,"hierarchy-add");
        ImGui::EndDisabled();
        if (ImGui::GetContentRegionAvail().x>ImGui::GetItemRectSize().x+ImGui::CalcTextSize("None").x+gap*2+
            ImGui::CalcTextSize("Select hits").x+ImGui::GetStyle().FramePadding.x*4) ImGui::SameLine();
        if (ImGui::Button("None")) e.select({});
        probeStudioWidget(state,"hierarchy-none");
        if (!e.projectMapSource) {
            ImGui::Checkbox("Include linked parts",&state.includeLinked);
            probeStudioWidget(state,"hierarchy-linked");
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("Select hits and Add also include linked models, solid cores and doorways outside the filter.");
        }
        ImGui::TextDisabled("%zu hits  /  %zu selected",count,e.selectionOrder().size());
        probeStudioWidget(state,"hierarchy-count");
        if (e.selectionOrder().size()>EditorSession::outlineLimit)
            ImGui::TextDisabled("Outlines: first %zu + active",EditorSession::outlineLimit);
        else ImGui::TextDisabled("Shift adds  /  Ctrl toggles");
        const auto flags=ImGuiTableFlags_ScrollY|ImGuiTableFlags_Resizable|
            ImGuiTableFlags_RowBg|ImGuiTableFlags_BordersInnerV;
        if (ImGui::BeginTable("##objects",2,flags,{0,0})) {
            ImGui::TableSetupColumn("Name",ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Type",ImGuiTableColumnFlags_WidthFixed,ImGui::GetFontSize()*3.7F);
            ImGui::TableSetupScrollFreeze(0,1);
            ImGui::TableHeadersRow();
            ImGuiListClipper clipper;
            clipper.Begin(static_cast<int>(count));
            if (state.revealActiveMesh && !state.search[0]) {
                if (const auto* active=e.object()) {
                    const auto row=static_cast<int>(active-e.doc.objects.data());
                    clipper.IncludeItemByIndex(row);
                }
            }
            while (clipper.Step()) for (int i=clipper.DisplayStart;i<clipper.DisplayEnd;++i) {
                const auto& o=e.doc.objects[state.hierarchyFilter.index(static_cast<std::size_t>(i))];
                const char* type=std::holds_alternative<WorldBox>(o.data)?"Box":
                    std::holds_alternative<WorldMarker>(o.data)?"Marker":
                    std::holds_alternative<WorldMeshInstance>(o.data)?"Mesh":"Asset";
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::PushID(o.id.c_str());
                auto name=o.name.empty()?o.id:o.name;
                std::replace(name.begin(),name.end(),'#','?');
                const auto rank=e.selectionRank(o.id);
                const auto mode=selectionMode(ImGui::GetIO().KeyShift,ImGui::GetIO().KeyCtrl);
                // Keep the ImGui ID independent of both name and rank.
                const auto label=(rank?std::to_string(rank)+(o.id==e.selected?" > ":"   "):std::string{})+name+"###row";
                ImGuiSelectableFlags rowFlags=ImGuiSelectableFlags_SpanAllColumns;
                if (mode==SelectionMode::Replace) rowFlags|=ImGuiSelectableFlags_AllowDoubleClick;
                const bool activated=ImGui::Selectable(label.c_str(),rank!=0,rowFlags);
                if (state.revealActiveMesh && o.id==e.selected) ImGui::SetScrollHereY(0.5F);
                if (enabled && ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
                    if (activated && mode==SelectionMode::Replace && state.pressedMode==mode &&
                        ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) &&
                        state.lastPressedObject==o.id && state.lastPressedGeneration==e.documentGeneration)
                        state.frameSelectionRequested=true;
                    state.lastPressedObject=o.id;
                    state.pressedMode=mode;
                    state.lastPressedGeneration=e.documentGeneration;
                    pressedObject=true;
                }
                if (enabled && activated) {
                    // Modifiers may have been released before the mouse button.
                    const bool releasedHere=ImGui::IsMouseReleased(ImGuiMouseButton_Left) &&
                        state.lastPressedObject==o.id && state.lastPressedGeneration==e.documentGeneration;
                    e.select(o.id,releasedHere?state.pressedMode:mode);
                }
                if (state.probe) probeStudioWidget(state,"object."+o.id);
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s\nDouble-click to frame\n> marks the active object",name.c_str(),o.id.c_str());
                ImGui::PopID();
                ImGui::TableSetColumnIndex(1);
                ImGui::TextDisabled("%s",type);
            }
            ImGui::EndTable();
            state.revealActiveMesh=false;
        }
        ImGui::EndDisabled();
    }
    ImGui::End();
    if (!enabled || (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !pressedObject))
        state.lastPressedObject.clear();
}
void materialPreview(const WorldObject& object,WorldMeshResources& resources) {
    const auto info=resources.surfaceInfo(object);
    if (!info) return;
    auto& preview=resources.surfacePreview();
    using Profile=render::RenderSurfaceProfile;
    const auto label=[](Profile p) {
        return p==Profile::Terrain?"Terrain":p==Profile::ThinFoliage?"Thin foliage":"Standard";
    };
    if (!ImGui::TreeNode("Surface preview")) {
        if (preview.enabled) {
            ImGui::SameLine();
            if (ImGui::SmallButton("Reset")) preview={};
        }
        return;
    }
    ImGui::Text("Project: %s",label(info->profile));
    ImGui::TextWrapped("%zu materials / %zu normal / %zu roughness / %zu occlusion",
        info->materials,info->normalMaps,info->roughnessMaps,info->occlusionMaps);
    ImGui::TextWrapped("Test the active object only. Preview resets on edit or selection change and is never saved.");
    ImGui::Checkbox("Preview override",&preview.enabled);
    ImGui::BeginDisabled(!preview.enabled);
    ImGui::SetNextItemWidth(-1);
    if (ImGui::BeginCombo("##profile",preview.profile?label(*preview.profile):"Project default")) {
        if (ImGui::Selectable("Project default",!preview.profile)) preview.profile.reset();
        for (auto p:{Profile::Standard,Profile::Terrain,Profile::ThinFoliage})
            if (ImGui::Selectable(label(p),preview.profile==p)) preview.profile=p;
        ImGui::EndCombo();
    }
    ImGui::SliderFloat("Rain film",&preview.rain,0,1,"%.2f",ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderFloat("Snow",&preview.snow,0,1,"%.2f",ImGuiSliderFlags_AlwaysClamp);
    ImGui::EndDisabled();
    if (ImGui::Button("Reset preview",{-1,0})) preview={};
    ImGui::TreePop();
}
void surfaceControls(EditorSession& e,const AssetBrowser& browser,WorldMeshResources& resources,StudioPanelState& state) {
    const auto& object=*e.object();
    if (!std::holds_alternative<WorldBox>(object.data)&&!std::holds_alternative<WorldMeshInstance>(object.data)) return;
    materialPreview(object,resources);
    ImGui::SetNextItemWidth(-1);
    if (ImGui::BeginCombo("##base-color-texture",object.textureAssetId.empty()?"Original surface":object.textureAssetId.c_str())) {
        if (ImGui::Selectable("Original surface",object.textureAssetId.empty())) e.setTexture({},1.0F);
        for (const auto& record:browser.records()) {
            if (record.kind!=assets::AssetKind::Texture||record.cookedPath.empty()) continue;
            if (ImGui::Selectable(record.id.c_str(),record.id==object.textureAssetId))
                resources.applyTexture(browser,e,record.id,object.textureTiling);
        }
        ImGui::EndCombo();
    }
    if (!object.textureAssetId.empty()) {
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x*0.46F);
        if (const auto value=studioNumericField("UV tiling",object.textureTiling))
            resources.applyTexture(browser,e,object.textureAssetId,*value);
        probeStudioWidget(state,"texture-tiling");
    }
}
bool buildingControls(EditorSession& e,StudioPanelState& state,const BuildingParts& parts) {
    ImGui::SeparatorText("Building parts");
    ImGui::TextWrapped("%s  +  %s%s",parts.model->id.c_str(),parts.core->id.c_str(),
                       parts.lintel?" + jamb + lintel":"");
    ImGui::BeginDisabled(!buildingEditable(e));
    if (ImGui::Button(parts.lintel?"Select whole building":"Select model + core",{-1,0}))
        selectBuilding(e,parts);
    probeStudioWidget(state,"building-select");
    const float half=(ImGui::GetContentRegionAvail().x-ImGui::GetStyle().ItemSpacing.x)*.5F;
    if (ImGui::Button("Model only",{half,0})) e.select(parts.model->id);
    ImGui::SameLine();
    if (ImGui::Button(parts.lintel?"First jamb":"Core only",{-1,0})) e.select(parts.core->id);
    probeStudioWidget(state,"building-core");
    bool cut=false;
    const bool edit=ImGui::TreeNode("Edit whole building");
    probeStudioWidget(state,"building-transform-menu");
    if (edit) {
        ImGui::TextWrapped("Pivot at model origin. Quarter turns keep collision boxes aligned.");
        if (ImGui::Button("-90 deg")) transformBuilding(e,-1,1);
        ImGui::SameLine();
        if (ImGui::Button("+90 deg")) transformBuilding(e,1,1);
        probeStudioWidget(state,"building-turn");
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x*.5F);
        ImGui::InputFloat("Factor",&state.buildingScale,0,0,"%.3f");
        if (ImGui::Button("Scale all parts",{-1,0}) && transformBuilding(e,0,state.buildingScale))
            state.buildingScale=1;
        ImGui::TreePop();
    }
    const bool passage=!parts.lintel && ImGui::TreeNode("Through passage");
    if (!parts.lintel) probeStudioWidget(state,"building-passage-menu");
    if (passage) {
        auto& p=state.passage;
        ImGui::TextWrapped("Splits the textured core and turns off mesh collision. Use only with a visible opening in the model.");
        if (ImGui::RadioButton("Travel X",!p.alongZ)) p.alongZ=false;
        ImGui::SameLine();
        if (ImGui::RadioButton("Travel Z",p.alongZ)) p.alongZ=true;
        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x*.48F);
        ImGui::InputFloat("Width (m)",&p.width,0,0,"%.2f");
        ImGui::InputFloat("Height (m)",&p.height,0,0,"%.2f");
        ImGui::InputFloat(p.alongZ?"X offset":"Z offset",&p.offset,0,0,"%.2f");
        ImGui::PopItemWidth();
        cut=ImGui::Button("Cut through core",{-1,0});
        probeStudioWidget(state,"building-passage");
        ImGui::TreePop();
    }
    ImGui::EndDisabled();
    return cut;
}
void inspector(EditorSession& e,StudioPanelState& state,bool enabled,const AssetBrowser* browser,WorldMeshResources* resources,AssetBrowserState* browserState) {
    if (ImGui::Begin("Inspector",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::BeginDisabled(!enabled);
        if (e.wall.active && e.wall.run) drawConstructionInspector(e,state);
        else if (const auto* object=e.object()) {
            ImGui::PushID(object->id.c_str());
            const bool body=!e.projectMapSource&&group::colliderModel(e.doc,*object)!=nullptr;
            const bool owner=!e.projectMapSource&&group::hasColliders(e.doc,*object);
            if (!e.projectMapSource&&groupGeometry(*object)&&!body) {
                const bool kits=browser&&browserState&&resources;
                const float space=kits?ImGui::CalcTextSize("Save kit...").x+2*ImGui::GetStyle().FramePadding.x+
                    ImGui::GetStyle().ItemSpacing.x:0;
                if (ImGui::Button("Arrange / copy...",{std::max(64.F,ImGui::GetContentRegionAvail().x-space),0}))
                    state.arrangeRequested=true;
                probeStudioWidget(state,"arrange-open");
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("Move, align or repeat the selection with a live preview.");
                if (kits) {
                    ImGui::SameLine();
                    if (ImGui::Button("Save kit...")) browserState->kits.openRequested=true;
                    probeStudioWidget(state,"kit-open");
                    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Save the selection for reuse in other maps.");
                }
                if (browser&&resources&&!group::linkedModel(e,*object)) {
                    if (ImGui::Button("Material & LOD...",{-1,0})) state.inspectSurface=true;
                    probeStudioWidget(state,"inspect-open");
                    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Compare materials in World and inspect the active object's screen bounds.");
                }
            }
            if (drawCollisionTools(e,state,*object,browser,resources)) {
                ImGui::PopID();
                ImGui::EndDisabled();
                ImGui::End();
                return;
            }
            if (e.selectionOrder().size()>1) {
                ImGui::Text("%zu selected  /  Active object",e.selectionOrder().size());
                probeStudioWidget(state,"inspector-selection");
                if (owner) ImGui::TextWrapped("Quarter turns preserve collision. Use uniform scale on tilted models.");
                else ImGui::TextWrapped("Move or rotate the group with the gizmo. Arrange / copy places it in World. Individual rotation and scale fields affect only the active part.");
                ImGui::Separator();
            }
            ImGui::TextWrapped("%s",object->name.c_str());
            probeStudioWidget(state,"inspector-name");
            labelValue("Persistent ID",object->id);
            probeStudioWidget(state,"inspector-id");
            const auto parts=buildingParts(e.doc,*object,e.projectLinks());
            const bool cut=parts && buildingControls(e,state,*parts);
            // Switching between a box and a mesh changes the inspector row count.
            // Rebuild its fields next frame before reading any active components.
            if (e.selected!=object->id) {
                ImGui::PopID();
                ImGui::EndDisabled();
                ImGui::End();
                return;
            }
            drawMeshAudit(e,state,*object,browser,browserState,resources);
            ImGui::Separator();
            std::string_view assetId;
            if (const auto* mesh=std::get_if<WorldMeshInstance>(&object->data)) assetId=mesh->assetId;
            else if (std::holds_alternative<WorldBox>(object->data)) assetId=object->textureAssetId;
            const bool canReveal=browser && browserState && !assetId.empty() && browser->find(assetId);
            ImGui::BeginDisabled(!canReveal);
            if (ImGui::Button("Find in Assets") && canReveal && revealStudioAsset(*browser,*browserState,assetId))
                ImGui::SetWindowFocus("Asset Browser");
            if (state.probe) probeStudioWidget(state,"inspector-find-asset");
            ImGui::EndDisabled();
            if (!body&&browser&&resources&&(std::holds_alternative<WorldBox>(object->data)||
                std::holds_alternative<WorldMeshInstance>(object->data))) {
                ImGui::TextDisabled("Base color texture");
                surfaceControls(e,*browser,*resources,state);
            }
            if (ImGui::CollapsingHeader("Transform",ImGuiTreeNodeFlags_DefaultOpen)) {
                constexpr std::array<const char*,6> boxLabels{"Position X","Position Y","Position Z","Half size X","Half size Y","Half size Z"};
                constexpr std::array<const char*,9> meshLabels{"Position X","Position Y","Position Z","Pitch X","Yaw Y","Roll Z","Scale X","Scale Y","Scale Z"};
                const bool box=std::holds_alternative<WorldBox>(object->data);
                const bool mesh=std::holds_alternative<WorldMeshInstance>(object->data);
                for (unsigned i=0;i<(mesh?9U:box?6U:3U);++i) {
                    const float committed=*EditorSession::component(*e.object(),i);
                    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x*0.46F);
                    if (const auto value=studioNumericField(mesh?meshLabels[i]:boxLabels[i],committed);
                        value&&(i>=3||!group::protectedSelection(e))) e.setValue(i,*value);
                    if (state.probe) probeStudioWidget(state,"transform."+std::to_string(i)+"."+object->id);
                }
                ImGui::TextWrapped("Enter to apply. Esc to cancel.");
            }
            if (const auto* b=std::get_if<WorldBox>(&object->data)) {
                if (!body&&ImGui::CollapsingHeader("Collision",ImGuiTreeNodeFlags_DefaultOpen)) {
                    bool blocking=b->blocksMovement;
                    if (ImGui::Checkbox("Blocks movement",&blocking)) e.toggleCollision();
                    if (state.probe) probeStudioWidget(state,"collision."+object->id);
                    ImGui::TextDisabled("Axis-aligned box");
                }
            } else if (const auto* mesh=std::get_if<WorldMeshInstance>(&object->data)) {
                if (!owner&&ImGui::CollapsingHeader("Collision",ImGuiTreeNodeFlags_DefaultOpen)) {
                    const auto* record=browser?browser->find(mesh->assetId):nullptr;
                    const bool assetBlocks=record&&assets::hasWorldCollisionBox(*record);
                    const auto setting=mesh->blocksMovement;
                    const auto* inherited=assetBlocks?"Asset default (box)":"Asset default (off)";
                    ImGui::TextDisabled("Upright box around mesh bounds");
                    if (ImGui::BeginCombo("Movement",setting?(*setting?"Box collider":"Off"):inherited)) {
                        if (ImGui::Selectable(inherited,!setting)) e.setMeshCollision({});
                        if (ImGui::Selectable("Box collider",setting==true)) e.setMeshCollision(true);
                        if (ImGui::Selectable("Off",setting==false)) e.setMeshCollision(false);
                        ImGui::EndCombo();
                    }
                }
            } else if (const auto* asset=std::get_if<WorldAssetReference>(&object->data)) {
                labelValue("Asset reference",asset->assetId);
                ImGui::TextWrapped("Mesh placement is not supported yet.");
            } else if (const auto* marker=std::get_if<WorldMarker>(&object->data)) {
                labelValue("Marker type",marker->type);
            }
            ImGui::PopID();
            // Appending jambs can reallocate the object vector.
            if (cut) openPassage(e,state.passage);
        } else {
            ImGui::TextWrapped("Select an object in the hierarchy or viewport to edit its properties.");
        }
        ImGui::EndDisabled();
    }
    ImGui::End();
}
void project(EditorSession& e,const EditorKeymap& keys,StudioPanelState& state,bool enabled,bool navigating) {
    if (ImGui::Begin("Project",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::Text("World: %s%s",e.doc.id.c_str(),e.dirty?" *":"");
        ImGui::TextDisabled("%s",e.dirty?"Unsaved changes":"No unsaved changes");
        ImGui::SameLine(); ImGui::TextDisabled("| %zu objects",e.doc.objects.size());
        if (!e.projectMapSource) {
            if (e.doc.objects.size()>e.objectLimit())
                ImGui::TextColored({1,0.65F,0.34F,1},"Over by %zu objects",e.doc.objects.size()-e.objectLimit());
            else ImGui::TextDisabled("%zu free of %zu",e.room(),e.objectLimit());
        }
        ImGui::TextWrapped("%s",pathLabel(e.source).c_str());
        ImGui::BeginDisabled(!enabled);
        if (ImGui::Button("Project Maps...")) state.maps.requested=true;
        probeStudioWidget(state,"project-maps");
        if (ImGui::Button("Add Box")) (void)executeDocumentCommand(e,A::AddBox);
        probeStudioWidget(state,"add-box");
        ImGui::SameLine();
        ImGui::BeginDisabled(!e.object());
        if (ImGui::Button("Duplicate")) {
            if (!e.projectMapSource&&e.selectionOrder().size()>1) state.arrangeRequested=true;
            else (void)executeDocumentCommand(e,A::Duplicate);
        }
        probeStudioWidget(state,"project-duplicate");
        ImGui::SameLine();
        if (ImGui::Button("Delete")) (void)executeDocumentCommand(e,A::Delete);
        ImGui::EndDisabled();
        ImGui::EndDisabled();
        ImGui::Separator();
        ImGui::TextColored({0.58F,0.80F,0.68F,1},"%s",e.status.c_str());
        if (e.wall.run) {
            ImGui::TextWrapped("Draft only. Click endpoints on the workplane. Place in Inspector to save the geometry. Esc cancels.");
        } else if (e.wall.active) {
            ImGui::TextWrapped("%s",e.wall.room?
                "Click opposite exterior corners on grid. Room has a floor and actual wall segments. Door on min-Z side. Esc exits.":
                "Click start and end on grid. Dominant axis locks the wall. Esc exits. Height/thickness in Construction menu.");
            ImGui::TextDisabled("%.2f m high | %.2f m thick",e.wall.height,e.wall.thickness);
        }
        const auto hold=keys.label(A::Camera)+" / "+keys.label(A::CameraAlternate);
        if (navigating) {
            ImGui::TextWrapped("Release %s to edit. Hold %s for speed, %s for precision or %s to fly level.",
                hold.c_str(),keys.label(A::Boost).c_str(),keys.label(A::Precision).c_str(),keys.label(A::LevelFlight).c_str());
        } else ImGui::TextWrapped("Hold %s to fly. %s frames selection. %s shows the map. %s returns to the previous view.",
            hold.c_str(),keys.label(A::Focus).c_str(),keys.label(A::Overview).c_str(),keys.label(A::PreviousView).c_str());
    }
    ImGui::End();
}
void shortcuts(const EditorKeymap& keys,StudioPanelState& state) {
    if (!state.help) return;
    ImGui::SetNextWindowSize({440,460},ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Keyboard Shortcuts",&state.help,ImGuiWindowFlags_NoDocking)) {
        ImGui::TextWrapped("Camera and editing modes are separate. Escape cancels the current edit.");
        ImGui::SeparatorText("Viewport navigation");
        ImGui::TextWrapped("Hold %s or %s and move the mouse to look. %s slows flight and aiming. %s keeps travel level.",
            keys.label(A::Camera).c_str(),keys.label(A::CameraAlternate).c_str(),
            keys.label(A::Precision).c_str(),keys.label(A::LevelFlight).c_str());
        ImGui::TextWrapped("Release camera over the view. %s frames the selection, %s the map and %s the player start.",
            keys.label(A::Focus).c_str(),keys.label(A::Overview).c_str(),keys.label(A::PlayerView).c_str());
        ImGui::TextWrapped("%s stores one view until the document changes. %s recalls it. %s swaps the last two views.",
            keys.label(A::SaveView).c_str(),keys.label(A::RecallView).c_str(),keys.label(A::PreviousView).c_str());
        ImGui::Separator();
        if (ImGui::BeginTable("##bindings",2,ImGuiTableFlags_BordersInnerH|ImGuiTableFlags_RowBg)) {
            for (std::size_t i=0;i<static_cast<std::size_t>(A::Count);++i) {
                auto action=static_cast<A>(i);
                const auto name=EditorKeymap::name(action);
                ImGui::TableNextRow(); ImGui::TableNextColumn();
                ImGui::TextUnformatted(name.data(),name.data()+name.size());
                ImGui::TableNextColumn(); ImGui::TextUnformatted(keys.label(action).c_str());
            }
            ImGui::EndTable();
        }
        if (ImGui::Button("Close")) state.help=false;
    }
    ImGui::End();
}
} // namespace

void drawWorldMenus(EditorSession& e,const EditorKeymap& keys,StudioPanelState& state,bool enabled,AssetPreview* preview) {
    ImGui::BeginDisabled(!enabled||state.help);
    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("Project Maps...")) state.maps.requested=true;
        menuCommand(e,keys,A::Open,"Open...");
        menuCommand(e,keys,A::Save,"Save");
        menuCommand(e,keys,A::SaveAs,"Save As...");
        menuCommand(e,keys,A::Reload,"Reload",!e.dirty&&!e.source.empty());
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Edit")) {
        menuCommand(e,keys,A::Undo,"Undo",e.cursor>0);
        menuCommand(e,keys,A::Redo,"Redo",e.cursor<e.history.size());
        ImGui::Separator();
        if (ImGui::MenuItem("Arrange / copy selection...",nullptr,false,!e.projectMapSource&&e.object()))
            state.arrangeRequested=true;
        menuCommand(e,keys,A::AddBox,"Add Box");
        if (!e.projectMapSource&&e.selectionOrder().size()>1) {
            if (ImGui::MenuItem("Duplicate group...",keys.label(A::Duplicate).c_str())) state.arrangeRequested=true;
        } else menuCommand(e,keys,A::Duplicate,"Duplicate",e.object()!=nullptr);
        menuCommand(e,keys,A::Delete,"Delete",e.object()!=nullptr);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Transform")) {
        auto& g=e.gizmo;
        if (ImGui::MenuItem("Select",keys.label(A::SelectTool).c_str(),g.mode==GizmoMode::Select)) (void)executeDocumentCommand(e,A::SelectTool);
        if (ImGui::MenuItem("Translate",keys.label(A::TranslateTool).c_str(),g.mode==GizmoMode::Translate)) (void)executeDocumentCommand(e,A::TranslateTool);
        const bool group=!e.projectMapSource&&e.selectionOrder().size()>1;
        if (ImGui::MenuItem(group?"Rotate group":"Rotate mesh",keys.label(A::RotateTool).c_str(),g.mode==GizmoMode::Rotate)) (void)executeDocumentCommand(e,A::RotateTool);
        if (ImGui::MenuItem("Scale",keys.label(A::ScaleTool).c_str(),g.mode==GizmoMode::Scale)) (void)executeDocumentCommand(e,A::ScaleTool);
        ImGui::Separator();
        const bool groupYaw=group&&g.mode==GizmoMode::Rotate;
        if (ImGui::MenuItem("World",nullptr,!g.local||groupYaw,g.mode!=GizmoMode::Scale&&!groupYaw)) g.local=false;
        if (ImGui::MenuItem("Local",nullptr,g.local&&!groupYaw,g.mode!=GizmoMode::Scale&&!groupYaw)) g.local=true;
        if (groupYaw) ImGui::TextDisabled("World Y only. Groups with boxes snap to 90 degrees.");
        if (g.mode==GizmoMode::Scale) ImGui::TextDisabled("Scale uses local axes (no shear)");
        if (ImGui::BeginMenu("Translation snap")) {
            for (const float step:{0.0F,0.125F,0.25F,0.5F,1.0F}) {
                const auto label=step==0?std::string("Off"):std::to_string(step)+" m";
                if (ImGui::MenuItem(label.c_str(),nullptr,g.translationStep==step)) g.translationStep=step;
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Angle snap")) {
            for (const float step:{0.0F,5.0F,15.0F,30.0F,45.0F,90.0F}) {
                const auto label=step==0?std::string("Off"):std::to_string(static_cast<int>(step))+" deg";
                if (ImGui::MenuItem(label.c_str(),nullptr,g.angleStep==step)) g.angleStep=step;
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Scale snap")) {
            for (const float step:{0.0F,0.05F,0.1F,0.25F,0.5F}) {
                const auto label=step==0?std::string("Off"):std::to_string(step);
                if (ImGui::MenuItem(label.c_str(),nullptr,g.scaleStep==step)) g.scaleStep=step;
            }
            ImGui::EndMenu();
        }
        ImGui::EndMenu();
    }
    drawStudioShading(state);
    const bool constructionMenu=ImGui::BeginMenu("Construction");
    if (!constructionMenu) probeStudioWidget(state,"construction-menu");
    if (constructionMenu) {
        const bool simple=e.wall.active&&!e.wall.room&&!e.wall.run;
        if (ImGui::MenuItem("Draw wall",nullptr,simple)) {
            if (simple) e.wall.leave();
            else {
                e.pendingMesh.reset(); e.wall.leave(); e.wall.active=true; e.wall.room=false;
                e.status="WALL TOOL / CLICK START ON GRID";
            }
        }
        probeStudioWidget(state,"construction-wall");
        if (ImGui::MenuItem("Draw rectangular room",nullptr,e.wall.active&&e.wall.room)) {
            if (e.wall.active&&e.wall.room) e.wall.leave();
            else {
                e.pendingMesh.reset(); e.wall.leave(); e.wall.active=true; e.wall.room=true;
                e.status="ROOM TOOL / CLICK FIRST EXTERIOR CORNER";
            }
        }
        probeStudioWidget(state,"construction-room");
        drawConstructionMenu(e,state);
        if (!e.wall.run) {
            ImGui::TextDisabled("Axis-aligned, blocking geometry");
            ImGui::SetNextItemWidth(145);
            ImGui::SliderFloat("Height (m)",&e.wall.height,0.5F,12.0F,"%.2f");
            probeStudioWidget(state,"construction-height");
            ImGui::SetNextItemWidth(145);
            ImGui::SliderFloat("Thickness (m)",&e.wall.thickness,0.05F,1.0F,"%.2f");
            probeStudioWidget(state,"construction-thickness");
            if (e.wall.room) {
                auto& room=e.wall.roomOptions;
                ImGui::Checkbox("Doorway on min-Z wall",&room.doorway);
                ImGui::Checkbox("Ceiling",&room.ceiling);
                ImGui::SetNextItemWidth(145);
                ImGui::SliderFloat("Floor thickness (m)",&room.floorThickness,0.05F,1.0F,"%.2f");
                if (room.doorway) {
                    ImGui::SetNextItemWidth(145);
                    ImGui::SliderFloat("Door width (m)",&room.doorWidth,0.9F,3.0F,"%.2f");
                    ImGui::SetNextItemWidth(145);
                    ImGui::SliderFloat("Door height (m)",&room.doorHeight,1.9F,4.0F,"%.2f");
                }
            }
            ImGui::TextDisabled("Grid: %.3f m",e.placement.gridStep);
        }
        if (ImGui::MenuItem("Cancel construction",nullptr,false,e.wall.active)) e.wall.leave();
        ImGui::EndMenu();
    }
    if (e.wall.active) {
        if (e.wall.run) drawConstructionReadout(e);
        else if (e.wall.room) {
            const auto geometry=e.wall.start&&e.wall.hover?roomGeometry(*e.wall.start,*e.wall.hover,e.wall.height,e.wall.thickness,e.wall.roomOptions):std::nullopt;
            if (geometry) ImGui::TextDisabled("Room %.2f x %.2f m / %zu boxes",geometry->width,geometry->depth,geometry->count);
            else ImGui::TextDisabled("%s",e.wall.start?"Room: opposite corner":"Room: start");
        } else {
            const auto segment=e.wall.start&&e.wall.hover?wallSegment(*e.wall.start,*e.wall.hover,e.wall.height,e.wall.thickness):std::nullopt;
            if (segment) ImGui::TextDisabled("Wall %.2f x %.2f x %.2f m",segment->length,e.wall.height,e.wall.thickness);
            else ImGui::TextDisabled("%s",e.wall.start?"Wall: end":"Wall: start");
        }
    }
    const bool placementMenu=preview&&ImGui::BeginMenu("Placement");
    if (preview&&!placementMenu) probeStudioWidget(state,"placement-menu");
    if (placementMenu) {
        auto& p=e.placement;
        if (ImGui::MenuItem("Construction grid",nullptr,!p.surface)) p.surface=false;
        if (ImGui::MenuItem("Visible horizontal surface",nullptr,p.surface)) p.surface=true;
        probeStudioWidget(state,"placement-surface");
        ImGui::Separator();
        if (ImGui::BeginMenu("Grid increment")) {
            for (const float step:{0.125F,0.25F,0.5F,1.0F,2.0F}) {
                const auto label=std::to_string(step)+" m";
                if (ImGui::MenuItem(label.c_str(),nullptr,p.gridStep==step)) p.gridStep=step;
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Angle increment")) {
            for (const float step:{5.0F,15.0F,30.0F,45.0F,90.0F}) {
                const auto label=std::to_string(static_cast<int>(step))+" deg";
                if (ImGui::MenuItem(label.c_str(),nullptr,p.angleStep==step)) p.angleStep=step;
            }
            ImGui::EndMenu();
        }
        ImGui::TextDisabled("Yaw: %.0f deg",p.yawDegrees);
        if (ImGui::MenuItem("Rotate left")) p.yawDegrees=std::remainder(p.yawDegrees-p.angleStep,360.0F);
        if (ImGui::MenuItem("Rotate right")) p.yawDegrees=std::remainder(p.yawDegrees+p.angleStep,360.0F);
        probeStudioWidget(state,"placement-rotate-right");
        if (ImGui::MenuItem("Reset orientation")) p.yawDegrees=0;
        ImGui::TextDisabled("Surface mode: exact hit, upright");
        ImGui::EndMenu();
    }
    ImGui::EndDisabled();
}
void drawStudioPanels(EditorSession& e,const EditorKeymap& keys,StudioPanelState& state,bool enabled,bool navigating,
                      const AssetBrowser* browser,WorldMeshResources* resources,AssetBrowserState* browserState) {
    const bool edit=enabled&&!state.help;
    hierarchy(e,state,edit);
    inspector(e,state,edit,browser,resources,browserState);
    project(e,keys,state,edit,navigating);
    drawProjectMaps(e,state,edit);
    shortcuts(keys,state);
}

} // namespace novacore::editor
