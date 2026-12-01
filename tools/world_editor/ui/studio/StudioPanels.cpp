#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioNumericField.hpp"
#include "assets/AssetPreview.hpp"
#include "document/EditorSession.hpp"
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
    ImGui::TextUnformatted(value.data(),value.data()+value.size());
}
std::string pathLabel(const std::filesystem::path& path) {
    if (path.empty()) return "Not yet saved";
    const auto u=path.u8string(); return {u.begin(),u.end()};
}
std::string folded(std::string_view s) {
    std::string out(s);
    for (char& c:out) if (c>='A'&&c<='Z') c=static_cast<char>(c-'A'+'a');
    return out;
}
void hierarchy(EditorSession& e,StudioPanelState& state,bool enabled) {
    if (ImGui::Begin("Scene Hierarchy",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::BeginDisabled(!enabled);
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##search","Search names or IDs...",state.search.data(),state.search.size());
        probeStudioWidget(state,"hierarchy-search");
        const auto query=folded(state.search.data());
        std::vector<std::size_t> matches;
        if (!query.empty()) {
            for (std::size_t i=0;i<e.doc.objects.size();++i) {
                const auto& o=e.doc.objects[i];
                if (folded(o.name).find(query)!=std::string::npos||
                    folded(o.id).find(query)!=std::string::npos) matches.push_back(i);
            }
        }
        const auto count=query.empty()?e.doc.objects.size():matches.size();
        ImGui::TextDisabled("%zu / %zu objects",count,e.doc.objects.size());
        ImGui::Separator();
        if (ImGui::BeginChild("##objects",{0,0},ImGuiChildFlags_None)) {
            ImGuiListClipper clipper;
            clipper.Begin(static_cast<int>(count));
            while (clipper.Step()) for (int i=clipper.DisplayStart;i<clipper.DisplayEnd;++i) {
                const auto& o=e.doc.objects[query.empty()?static_cast<std::size_t>(i):matches[static_cast<std::size_t>(i)]];
                ImGui::PushID(o.id.c_str());
                std::string name=std::holds_alternative<WorldBox>(o.data)?"[Box] ":
                    (std::holds_alternative<WorldMarker>(o.data)?"[Marker] ":"[Asset] ");
                name+=o.name.empty()?o.id:o.name;
                std::replace(name.begin(),name.end(),'#','?');
                if (ImGui::Selectable(name.c_str(),o.id==e.selected)) e.select(o.id);
                if (state.probe) probeStudioWidget(state,"object."+o.id);
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s",o.id.c_str());
                ImGui::PopID();
            }
        }
        ImGui::EndChild();
        ImGui::EndDisabled();
    }
    ImGui::End();
}
void inspector(EditorSession& e,StudioPanelState& state,bool enabled) {
    if (ImGui::Begin("Inspector",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::BeginDisabled(!enabled);
        if (const auto* object=e.object()) {
            ImGui::PushID(object->id.c_str());
            ImGui::TextWrapped("%s",object->name.c_str());
            labelValue("Persistent ID",object->id);
            ImGui::Separator();
            if (ImGui::CollapsingHeader("Transform",ImGuiTreeNodeFlags_DefaultOpen)) {
                constexpr std::array<const char*,6> boxLabels{"Position X","Position Y","Position Z","Half size X","Half size Y","Half size Z"};
                constexpr std::array<const char*,9> meshLabels{"Position X","Position Y","Position Z","Pitch X","Yaw Y","Roll Z","Scale X","Scale Y","Scale Z"};
                const bool box=std::holds_alternative<WorldBox>(object->data);
                const bool mesh=std::holds_alternative<WorldMeshInstance>(object->data);
                for (unsigned i=0;i<(mesh?9U:box?6U:3U);++i) {
                    const float committed=*EditorSession::component(*e.object(),i);
                    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x*0.46F);
                    if (const auto value=studioNumericField(mesh?meshLabels[i]:boxLabels[i],committed)) e.setValue(i,*value);
                    if (state.probe) probeStudioWidget(state,"transform."+std::to_string(i)+"."+object->id);
                }
                ImGui::TextDisabled("Enter to apply; Esc to cancel.");
            }
            if (const auto* b=std::get_if<WorldBox>(&object->data)) {
                if (ImGui::CollapsingHeader("Collision",ImGuiTreeNodeFlags_DefaultOpen)) {
                    bool blocking=b->blocksMovement;
                    if (ImGui::Checkbox("Blocks movement",&blocking)) e.toggleCollision();
                    if (state.probe) probeStudioWidget(state,"collision."+object->id);
                    ImGui::TextDisabled("Axis-aligned box");
                }
            } else if (const auto* mesh=std::get_if<WorldMeshInstance>(&object->data)) {
                labelValue("Mesh asset",mesh->assetId);
                ImGui::TextWrapped("Render only / nonblocking. Use explicit world boxes for collision.");
            } else if (const auto* asset=std::get_if<WorldAssetReference>(&object->data)) {
                labelValue("Asset reference",asset->assetId);
                ImGui::TextWrapped("Mesh placement is not supported yet.");
            } else if (const auto* marker=std::get_if<WorldMarker>(&object->data)) {
                labelValue("Marker type",marker->type);
            }
            ImGui::PopID();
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
        ImGui::TextWrapped("%s",pathLabel(e.source).c_str());
        ImGui::BeginDisabled(!enabled);
        if (ImGui::Button("Add Box")) (void)executeDocumentCommand(e,A::AddBox);
        probeStudioWidget(state,"add-box");
        ImGui::SameLine();
        ImGui::BeginDisabled(!e.object());
        if (ImGui::Button("Duplicate")) (void)executeDocumentCommand(e,A::Duplicate);
        ImGui::SameLine();
        if (ImGui::Button("Delete")) (void)executeDocumentCommand(e,A::Delete);
        ImGui::EndDisabled();
        ImGui::EndDisabled();
        ImGui::Separator();
        ImGui::TextColored({0.58F,0.80F,0.68F,1},"%s",e.status.c_str());
        if (e.wall.active) {
            ImGui::TextWrapped("%s",e.wall.room?
                "Click opposite exterior corners on grid. Room has a floor and actual wall segments. Door on min-Z side. Esc exits.":
                "Click start and end on grid. Dominant axis locks the wall. Esc exits. Height/thickness in Construction menu.");
            ImGui::TextDisabled("%.2f m high | %.2f m thick",e.wall.height,e.wall.thickness);
        }
        const auto hold=keys.label(A::Camera)+" / "+keys.label(A::CameraAlternate);
        ImGui::TextWrapped("%s",navigating?("Camera mode - release "+hold+" to edit").c_str():
            ("Hold "+hold+" in viewport to fly. "+keys.label(A::Focus)+" focuses selection.").c_str());
    }
    ImGui::End();
}
void shortcuts(const EditorKeymap& keys,StudioPanelState& state) {
    if (!state.help) return;
    ImGui::SetNextWindowSize({440,460},ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Keyboard Shortcuts",&state.help,ImGuiWindowFlags_NoDocking)) {
        ImGui::TextWrapped("Camera and editing modes are separate. Escape cancels the current edit.");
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

void drawStudioMenu(EditorSession& e,const EditorKeymap& keys,StudioPanelState& state,bool enabled,AssetPreview* preview) {
    if (!ImGui::BeginMainMenuBar()) return;
    ImGui::TextColored({0.75F,0.65F,0.98F,1},"NOVACORE STUDIO");
    ImGui::Separator();
    ImGui::TextDisabled("Map Design"); ImGui::Separator();
    ImGui::BeginDisabled(!enabled||state.help);
    if (ImGui::BeginMenu("File")) {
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
        menuCommand(e,keys,A::AddBox,"Add Box");
        menuCommand(e,keys,A::Duplicate,"Duplicate",e.object()!=nullptr);
        menuCommand(e,keys,A::Delete,"Delete",e.object()!=nullptr);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Transform")) {
        auto& g=e.gizmo;
        if (ImGui::MenuItem("Select",keys.label(A::SelectTool).c_str(),g.mode==GizmoMode::Select)) (void)executeDocumentCommand(e,A::SelectTool);
        if (ImGui::MenuItem("Translate",keys.label(A::TranslateTool).c_str(),g.mode==GizmoMode::Translate)) (void)executeDocumentCommand(e,A::TranslateTool);
        if (ImGui::MenuItem("Rotate mesh",keys.label(A::RotateTool).c_str(),g.mode==GizmoMode::Rotate)) (void)executeDocumentCommand(e,A::RotateTool);
        if (ImGui::MenuItem("Scale",keys.label(A::ScaleTool).c_str(),g.mode==GizmoMode::Scale)) (void)executeDocumentCommand(e,A::ScaleTool);
        ImGui::Separator();
        if (ImGui::MenuItem("World",nullptr,!g.local,g.mode!=GizmoMode::Scale)) g.local=false;
        if (ImGui::MenuItem("Local",nullptr,g.local,g.mode!=GizmoMode::Scale)) g.local=true;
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
    const bool constructionMenu=ImGui::BeginMenu("Construction");
    if (!constructionMenu) probeStudioWidget(state,"construction-menu");
    if (constructionMenu) {
        if (ImGui::MenuItem("Draw wall",nullptr,e.wall.active&&!e.wall.room)) {
            if (e.wall.active&&!e.wall.room) e.wall.leave();
            else {
                e.pendingMesh.reset(); e.wall.cancel(); e.wall.active=true; e.wall.room=false;
                e.status="WALL TOOL / CLICK START ON GRID";
            }
        }
        probeStudioWidget(state,"construction-wall");
        if (ImGui::MenuItem("Draw rectangular room",nullptr,e.wall.active&&e.wall.room)) {
            if (e.wall.active&&e.wall.room) e.wall.leave();
            else {
                e.pendingMesh.reset(); e.wall.cancel(); e.wall.active=true; e.wall.room=true;
                e.status="ROOM TOOL / CLICK FIRST EXTERIOR CORNER";
            }
        }
        probeStudioWidget(state,"construction-room");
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
        if (ImGui::MenuItem("Cancel construction",nullptr,false,e.wall.active)) e.wall.leave();
        ImGui::TextDisabled("Grid: %.3f m",e.placement.gridStep);
        ImGui::EndMenu();
    }
    if (e.wall.active) {
        if (e.wall.room) {
            const auto geometry=e.wall.start&&e.wall.hover?roomGeometry(*e.wall.start,*e.wall.hover,e.wall.height,e.wall.thickness,e.wall.roomOptions):std::nullopt;
            if (geometry) ImGui::TextDisabled("Room %.2f x %.2f m / %zu boxes",geometry->width,geometry->depth,geometry->count);
            else ImGui::TextDisabled("%s",e.wall.start?"Room: opposite corner":"Room: start");
        } else {
            const auto segment=e.wall.start&&e.wall.hover?wallSegment(*e.wall.start,*e.wall.hover,e.wall.height,e.wall.thickness):std::nullopt;
            if (segment) ImGui::TextDisabled("Wall %.2f x %.2f x %.2f m",segment->length,e.wall.height,e.wall.thickness);
            else ImGui::TextDisabled("%s",e.wall.start?"Wall: end":"Wall: start");
        }
    } else ImGui::TextDisabled("%s",e.gizmo.mode==GizmoMode::Select?"Select":e.gizmo.mode==GizmoMode::Translate?"Translate":
        e.gizmo.mode==GizmoMode::Rotate?"Rotate":"Scale");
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
    if (ImGui::BeginMenu("View")) {
        if (ImGui::MenuItem("Reset dock layout")) state.resetLayout=true;
        if (ImGui::MenuItem("Keyboard shortcuts",keys.label(A::Help).c_str())) state.help=true;
        ImGui::EndMenu();
    }
    ImGui::Separator();
    ImGui::BeginDisabled(e.game.empty()||e.source.empty()||e.dirty);
    ImGui::PushStyleColor(ImGuiCol_Button,{0.16F,0.39F,0.30F,1});
    if (ImGui::Button("Play Map")) e.request=FileRequest::Play;
    probeStudioWidget(state,"play-map");
    ImGui::PopStyleColor();
    ImGui::EndDisabled();
    ImGui::EndDisabled();
    if (preview) {
        ImGui::SameLine();
        if (ImGui::Button("Assets")) ImGui::SetWindowFocus("Asset Browser");
        probeStudioWidget(state,"asset-browser");
    }
    if (preview&&preview->active()) {
        ImGui::SameLine();
        if (ImGui::Button("Return to Map")) preview->close();
        probeStudioWidget(state,"asset-return");
    }
    ImGui::EndMainMenuBar();
}
void drawStudioPanels(EditorSession& e,const EditorKeymap& keys,StudioPanelState& state,bool enabled,bool navigating) {
    const bool edit=enabled&&!state.help;
    hierarchy(e,state,edit);
    inspector(e,state,edit);
    project(e,keys,state,edit,navigating);
    shortcuts(keys,state);
}

} // namespace novacore::editor
