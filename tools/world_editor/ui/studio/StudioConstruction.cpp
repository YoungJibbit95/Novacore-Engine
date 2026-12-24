#include "ui/studio/StudioConstruction.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "document/EditorSession.hpp"
#include "imgui.h"
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>

namespace novacore::editor {
namespace {
constexpr ImVec4 mint{0.33F,0.93F,0.66F,1},ice{0.44F,0.80F,1,1},amber{1,0.78F,0.34F,1};
void note(const char* message,ImVec4 color) {
    ImGui::PushStyleColor(ImGuiCol_Text,color);
    ImGui::TextWrapped("%s",message);
    ImGui::PopStyleColor();
}
bool button(const char* title) { return ImGui::Button(title,{-FLT_MIN,0}); }
bool measure(const char* name,float& value,float lo,float hi,float speed=0.01F) {
    ImGui::PushID(name);
    ImGui::TextUnformatted(name);
    ImGui::SetNextItemWidth(-FLT_MIN);
    const bool changed=ImGui::DragFloat("##value",&value,speed,lo,hi,"%.3f m",ImGuiSliderFlags_AlwaysClamp);
    ImGui::PopID();
    return changed;
}
const char* direction(const RunSpan& span) {
    if (span.alongX) return span.distance>0?"+X":"-X";
    return span.distance>0?"+Z":"-Z";
}

// A side elevation from the emitted boxes, viewed from the start toward
// the end. Use physical proportions even for short walls and long flights.
void elevation(const PartitionRun& run,const RunGeometry& geometry) {
    const auto index=run.editing<0?run.count-1:static_cast<std::size_t>(run.editing);
    const auto& span=run.spans[index];
    const auto length=std::abs(span.distance);
    const auto height=run.stairs?run.rise*static_cast<float>(run.steps):run.height;
    const auto pos=ImGui::GetCursorScreenPos();
    const float w=std::max(32.0F,ImGui::GetContentRegionAvail().x),h=ImGui::GetFontSize()*5;
    ImGui::Dummy({w,h});
    auto* list=ImGui::GetWindowDrawList();
    list->AddRectFilled(pos,{pos.x+w,pos.y+h},IM_COL32(18,26,34,255),4);
    float minimum=FLT_MAX,maximum=-FLT_MAX;
    for (std::size_t i=0;i<geometry.count;++i) {
        const auto& part=geometry.boxes[i];
        if (part.span!=index) continue;
        const float c=span.alongX?part.center.x:part.center.z;
        const float half=span.alongX?part.half.x:part.half.z;
        minimum=std::min(minimum,c-half);
        maximum=std::max(maximum,c+half);
    }
    const float scale=std::min((w-16)/(maximum-minimum),(h-16)/height);
    const float left=pos.x+(w-(maximum-minimum)*scale)*0.5F;
    const float floor=pos.y+(h+height*scale)*0.5F;
    const auto color=run.blocking?IM_COL32(68,184,143,255):IM_COL32(81,160,218,255);
    for (std::size_t i=0;i<geometry.count;++i) {
        const auto& part=geometry.boxes[i];
        if (part.span!=index) continue;
        const float c=span.alongX?part.center.x:part.center.z;
        const float half=span.alongX?part.half.x:part.half.z;
        const float x=left+(span.distance<0?maximum-c:c-minimum)*scale;
        const float y=floor-(part.center.y-run.baseY)*scale;
        const ImVec2 a{x-half*scale,y-part.half.y*scale},b{x+half*scale,y+part.half.y*scale};
        list->AddRectFilled(a,b,color);
        list->AddRect(a,b,IM_COL32(23,64,76,255));
    }
    list->AddLine({pos.x+4,floor},{pos.x+w-4,floor},IM_COL32(184,198,215,255));
    ImGui::TextWrapped("Span %zu  %s  /  %.3f m x %.3f m",index+1,direction(span),length,height);
    if (run.stairs)
        ImGui::TextWrapped("Tread %.3f m  /  Top Y %.3f m",length/static_cast<float>(run.steps),run.baseY+height);
    else if (span.opening.kind!=OpeningKind::Solid)
        ImGui::TextWrapped("Clear %.3f x %.3f m",span.opening.width,span.opening.height);
}

void workplane(EditorSession& e,StudioPanelState& state,PartitionRun& run) {
    if (!ImGui::CollapsingHeader("Workplane",run.origin?0:ImGuiTreeNodeFlags_DefaultOpen)) return;
    measure("Elevation Y",run.baseY,-9999,9999,0.05F);
    if (button("Use selected box top")) {
        const auto* obj=e.object();
        const auto* box=obj?std::get_if<world::WorldBox>(&obj->data):nullptr;
        if (box) run.baseY=obj->position.y+box->halfExtents.y;
        else e.status="Select a box in the hierarchy first.";
    }
    ImGui::BeginDisabled(run.origin.has_value());
    measure("Grid step",run.grid,0.01F,10);
    ImGui::EndDisabled();
    if (run.origin) {
        ImGui::TextWrapped("Start X %.3f  Z %.3f. Back to start to change grid.",run.origin->x,run.origin->z);
    } else {
        measure("Start X",run.startX,-10000,10000,0.05F);
        measure("Start Z",run.startZ,-10000,10000,0.05F);
        if (button("Set snapped start")) (void)addRunPoint(e,{run.startX,run.baseY,run.startZ});
        probeStudioWidget(state,"run-origin");
    }
}
void openingFields(Opening& cut,StudioPanelState& state) {
    int selected=static_cast<int>(cut.kind);
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::Combo("##opening",&selected,"Solid wall\0Doorway\0Window\0")) {
        cut.kind=static_cast<OpeningKind>(selected);
        cut.height=cut.kind==OpeningKind::Window?1.2F:2.2F;
    }
    probeStudioWidget(state,"run-opening");
    if (cut.kind==OpeningKind::Solid) return;
    const bool window=cut.kind==OpeningKind::Window;
    measure("Clear width",cut.width,window?0.1F:0.9F,32);
    measure("Clear height",cut.height,window?0.1F:1.9F,32);
    if (window) measure("Sill height",cut.sill,0.05F,32);
    measure("Offset from centre",cut.offset,-10000,10000,0.05F);
    ImGui::TextWrapped("Positive shifts toward the end. Openings contain no collision box.");
}

void editSpans(PartitionRun& run,StudioPanelState& state) {
    ImGui::SeparatorText(run.stairs?"Flight":"Spans & openings");
    if (run.count) {
        char current[64]="Next span";
        if (run.editing>=0) std::snprintf(current,sizeof current,"Span %d",run.editing+1);
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (ImGui::BeginCombo("##span",current)) {
            if (run.extendible() && ImGui::Selectable("Next span",run.editing<0)) run.editing=-1;
            for (std::size_t i=0;i<run.count;++i) {
                char title[80];
                const auto& s=run.spans[i];
                std::snprintf(title,sizeof title,"%zu  %s  %.3f m",i+1,direction(s),std::abs(s.distance));
                if (ImGui::Selectable(title,run.editing==static_cast<int>(i))) run.editing=static_cast<int>(i);
            }
            ImGui::EndCombo();
        }
    }
    if (run.editing>=0) {
        auto& span=run.spans[static_cast<std::size_t>(run.editing)];
        const float steps=std::round(std::abs(span.distance)/run.grid);
        int units=steps>=1 && steps<=2000000?static_cast<int>(steps):1;
        ImGui::TextUnformatted("Length in grid steps");
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (ImGui::DragInt("##units",&units,0.25F,1,2000000,"%d",ImGuiSliderFlags_AlwaysClamp))
            span.distance=std::copysign(static_cast<float>(units)*run.grid,span.distance);
        if (button("Reverse direction")) span.distance=-span.distance;
        if (!run.stairs) openingFields(span.opening,state);
        if (run.extendible() && button("Continue drawing")) run.editing=-1;
    } else if (!run.stairs) openingFields(run.next,state);
}
void extension(EditorSession& e,StudioPanelState& state,PartitionRun& run) {
    if (!run.drawing()) return;
    ImGui::SeparatorText("Extend");
    int axis=static_cast<int>(run.axis);
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::Combo("##axis",&axis,"Auto axis\0Lock X\0Lock Z\0")) run.axis=static_cast<RunAxis>(axis);
    ImGui::TextWrapped("Click the end in the view or add a snapped length.");
    measure("Length",run.extension,0.05F,20000,0.05F);
    const float distance=std::round(run.extension/run.grid)*run.grid;
    ImGui::TextDisabled("Snapped %.3f m",distance);
    ImGui::BeginDisabled(!run.origin || distance<0.05F);
    const float width=std::max(1.0F,(ImGui::GetContentRegionAvail().x-ImGui::GetStyle().ItemSpacing.x)*0.5F);
    for (bool x:{true,false}) {
        ImGui::BeginDisabled(run.axis==(x?RunAxis::Z:RunAxis::X));
        if (ImGui::Button(x?"+ X":"+ Z",{width,0})) (void)extendRun(e,x,distance);
        probeStudioWidget(state,x?"run-plus-x":"run-plus-z");
        ImGui::SameLine();
        if (ImGui::Button(x?"- X":"- Z",{width,0})) (void)extendRun(e,x,-distance);
        ImGui::EndDisabled();
    }
    ImGui::EndDisabled();
}
void profile(EditorSession& e,PartitionRun& run) {
    if (ImGui::CollapsingHeader(run.stairs?"Step dimensions":"Panel dimensions",ImGuiTreeNodeFlags_DefaultOpen)) {
        if (run.stairs) {
            ImGui::TextUnformatted("Steps");
            ImGui::SetNextItemWidth(-FLT_MIN);
            ImGui::SliderInt("##steps",&run.steps,1,64,"%d",ImGuiSliderFlags_AlwaysClamp);
            measure("Rise per step",run.rise,0.05F,0.30F,0.005F);
            measure("Flight width",run.stairWidth,0.5F,32);
            ImGui::TextWrapped("Rise %.3f m in total. Minimum length %.2f m.",
                run.rise*static_cast<float>(run.steps),0.25F*static_cast<float>(run.steps));
        } else {
            measure("Wall height",run.height,0.1F,32);
            measure("Thickness",run.thickness,0.05F,2);
            measure("Max panel length",run.maxPanel,0.25F,64,0.05F);
        }
    }
    if (ImGui::CollapsingHeader("Surface")) {
        if (button("Copy selected texture")) {
            const auto* obj=e.object();
            if (obj && !obj->textureAssetId.empty()) {
                e.wall.runTexture=obj->textureAssetId;
                e.wall.runTiling=obj->textureTiling;
            } else e.status="Select a textured object in the hierarchy first.";
        }
        if (!e.wall.runTexture.empty()) {
            ImGui::TextWrapped("%s",e.wall.runTexture.c_str());
            measure("Tiling",e.wall.runTiling,world::kWorldTextureTilingMin,world::kWorldTextureTilingMax);
            if (button("Clear texture")) { e.wall.runTexture.clear(); e.wall.runTiling=1; }
        }
        ImGui::TextWrapped("Texture applies on placement. The preview shows collision geometry.");
    }
}
} // namespace

void drawConstructionMenu(EditorSession& e,StudioPanelState& state) {
    ImGui::Separator();
    const bool enabled=!e.projectMapSource && !e.drag && !e.numericRow;
    for (bool stairs:{false,true}) {
        const bool current=e.wall.run && e.wall.run->stairs==stairs;
        if (ImGui::MenuItem(stairs?"Stair flight":"Partition run",nullptr,current,enabled)) {
            if (current) e.wall.leave();
            else if (beginRun(e,stairs)) ImGui::SetWindowFocus("Inspector");
        }
        probeStudioWidget(state,stairs?"construction-stairs":"construction-run");
    }
    if (e.projectMapSource) ImGui::TextDisabled("Runs require World JSON.");
    else if (e.wall.run) ImGui::TextDisabled("Edit and place in Inspector.");
    ImGui::Separator();
}
void drawConstructionReadout(const EditorSession& e) {
    const auto& run=*e.wall.run;
    const auto result=e.wall.hover && run.drawing()?hoverGeometry(run,*e.wall.hover,e.doc.objects.size()):
        runGeometry(run,e.doc.objects.size());
    if (result.error) ImGui::TextColored(amber,"Check Inspector");
    else if (!result.count) ImGui::TextDisabled("Pick a start");
    else ImGui::TextDisabled("%.2f m / %zu boxes",result.length,result.count);
}
void drawConstructionInspector(EditorSession& e,StudioPanelState& state) {
    if (!e.wall.run) return;
    auto& run=*e.wall.run;
    if (run.revealInspector) { ImGui::SetScrollY(0); run.revealInspector=false; }
    ImGui::TextColored(run.blocking?mint:ice,"%s",run.stairs?"STAIR FLIGHT":"PARTITION RUN");
    const auto fixed=runGeometry(run,e.doc.objects.size());
    if (fixed.error) note(fixed.error,amber);
    else if (fixed.ready()) {
        ImGui::TextWrapped("%zu %s  /  %.3f m  /  %zu boxes",run.count,run.count==1?"span":"spans",fixed.length,fixed.count);
        elevation(run,fixed);
    } else ImGui::TextWrapped("%s",run.origin?"Click the first end or extend below.":"Click a start in the view or enter coordinates below.");
    ImGui::BeginDisabled(!fixed.ready() || e.drag || e.projectMapSource);
    const bool place=button(run.stairs?"Place flight":"Place partition");
    probeStudioWidget(state,"run-place");
    ImGui::EndDisabled();
    if (place && placeRun(e)) return;
    ImGui::BeginDisabled(!run.origin);
    const bool back=button(run.count?"Remove last span":"Clear start");
    probeStudioWidget(state,"run-back");
    ImGui::EndDisabled();
    if (back) backRun(e);
    const bool cancel=button("Cancel draft");
    probeStudioWidget(state,"run-cancel");
    if (cancel) { e.wall.leave(); e.status="CONSTRUCTION CANCELLED"; return; }
    ImGui::Checkbox("Block movement",&run.blocking);
    probeStudioWidget(state,"run-collision");
    note(run.blocking?"Green: solid boxes":"Blue: non-blocking",run.blocking?mint:ice);
    if (e.wall.hover && run.drawing()) {
        const auto trial=hoverGeometry(run,*e.wall.hover,e.doc.objects.size());
        if (trial.error) note(trial.error,amber);
        else if (trial.count) ImGui::TextColored(amber,"+ %.3f m",trial.length-fixed.length);
    }
    ImGui::TextWrapped("Gold marks the active span. Only fixed spans are placed. Esc discards the draft.");
    if (!run.extendible() && run.editing<0) run.editing=static_cast<int>(run.count)-1;
    workplane(e,state,run);
    editSpans(run,state);
    extension(e,state,run);
    note(e.status.c_str(),ice);
    profile(e,run);
}
} // namespace novacore::editor
