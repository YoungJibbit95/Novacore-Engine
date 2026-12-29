#pragma once
#include "assets/WorldMeshResources.hpp"
#include "document/ArrangeSelection.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioPalettes.hpp"
#include "ui/studio/StudioUi.hpp"
#include "platform/EditorPlatform.hpp"
#include "viewport/MeshPlacement.hpp"
#include "imgui.h"
#include <utility>

namespace novacore::editor {

// Only the World workspace owns a draft. The last plan remains available for
// rendering while the inspector is idle. No per-frame rescans of the scene.
struct StudioArrange {
    ArrangeSettings settings;
    std::shared_ptr<const Arrangement> plan;
    std::size_t catalogRevision{};
    bool follow=false,surface=false;
    bool painting=false,repeat=false,verifyKit=false;
    render::RenderCamera3D shownCamera{};
    Rect shownRegion{};
    unsigned shownWidth{},shownHeight{};
    std::weak_ptr<const Arrangement> shown;

    void rebuild(const EditorSession& editor,const WorldMeshResources* resources,bool startKit=false) {
        const auto source=startKit?resources->kit():plan?plan->kit:nullptr;
        plan=std::make_shared<Arrangement>(planArrangement(editor,settings,[&](const WorldObject& o) {
            return resources?(source?resources->kitBounds(o):resources->arrangementBounds(o)):nullptr;
        },source));
    }

    bool commit(EditorSession& editor,const WorldMeshResources* resources) {
        if (plan->kit) {
            if (!resources||resources->kit()!=plan->kit) return false;
            if (auto error=resources->kitAssetsError(verifyKit);!error.empty()) {
                editor.status=std::move(error);
                return false;
            }
        }
        if (!plan->apply(editor)) return false;
        if (painting&&!verifyKit) editor.status="Placed mesh "+plan->kit->id;
        return true;
    }

    // The usual scene input stays locked for the whole transaction. Only the
    // transparent World dock may move the draft. A click accepts exactly the
    // plan submitted to the renderer, never a new result from the click frame.
    bool track(EditorSession& editor,const WorldMeshResources* resources,
               const NativeInput& native,const StudioFrame& frame) {
        const auto& io=ImGui::GetIO();
        const auto& v=frame.viewportPixels;
        if (!follow||!plan||!plan->current(editor)||!plan->sourceBounds.populated||
            !native.focused||native.relative||frame.dropBlocked||frame.pointerBlocked||
            io.WantTextInput||ImGui::IsAnyItemActive()||!native.width||!native.height||
            shownWidth!=native.pixelWidth||shownHeight!=native.pixelHeight||
            v.x!=shownRegion.x||v.y!=shownRegion.y||v.w!=shownRegion.w||v.h!=shownRegion.h) return false;
        const auto origin=ImGui::GetMainViewport()->Pos;
        const auto mouse=io.MousePos;
        const float x=(mouse.x-origin.x)*shownWidth/native.width;
        const float y=(mouse.y-origin.y)*shownHeight/native.height;
        if (!v.contains(x,y)) return false;
        const auto pivot=plan->pivot;
        const float grid=editor.placement.gridStep;
        const auto snap=[&](float value) { return settings.snapPivot?std::round(value/grid)*grid:value; };
        const auto point=surface?placementOnSupport(editor,resources,shownCamera,shownWidth,shownHeight,x,y):
            placementOnPlane(shownCamera,shownWidth,shownHeight,x,y,snap(pivot.y+settings.offset.y));
        if (point) {
            const auto dx=snap(point->x)-pivot.x,dz=snap(point->z)-pivot.z;
            const bool rotate=!frame.keyboardBlocked&&ImGui::IsKeyPressed(ImGuiKey_R,false)&&!io.KeyCtrl&&!io.KeyAlt&&!io.KeySuper;
            if (rotate||dx!=settings.offset.x||dz!=settings.offset.z||(surface&&point->y!=settings.offset.y)) {
                settings.offset.x=dx;
                settings.offset.z=dz;
                if (surface) settings.offset.y=point->y;
                if (rotate) settings.yaw=std::remainder(settings.yaw+(io.KeyShift?-90.F:90.F),360.F);
                rebuild(editor,resources);
            }
        }
        const bool valid=point&&plan->ready();
        const auto color=valid?IM_COL32(97,249,183,255):IM_COL32(255,103,87,255);
        auto* overlay=ImGui::GetForegroundDrawList();
        overlay->AddCircle(mouse,8.F,color,16,2.F);
        if (!point) overlay->AddText({mouse.x+12,mouse.y},color,surface?"Aim at flat ground":"Aim at the pivot plane");
        if (valid&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            if (shown.lock()!=plan) editor.status="Preview changed. Click again to place.";
            else if (commit(editor,resources)) {
                if (painting&&repeat&&editor.room()) rebuild(editor,resources);
                else plan.reset();
                return true;
            }
        }
        return false;
    }

    bool draw(EditorSession& editor,StudioPanelState& panels,const WorldMeshResources* resources,
              std::size_t catalog,bool enabled,StudioFrame& frame,bool startKit=false,
              AssetBrowserState::Palettes* palette=nullptr) {
        if (startKit&&resources&&resources->kit()) {
            settings={};
            settings.pivot=ArrangePivot::Base;
            follow=true;
            painting=palette&&palette->entry();
            verifyKit=painting&&palette->entry()->kit;
            repeat=surface=painting;
            catalogRevision=catalog;
            rebuild(editor,resources,true);
        } else if (std::exchange(panels.arrangeRequested,false)&&enabled) {
            if (!buildingEditable(editor)||editor.selected.empty()||(resources&&resources->replacement())) {
                editor.status="Select geometry and finish the current operation first."; return true;
            }
            settings={};
            painting=repeat=verifyKit=false;
            follow=surface=false;
            catalogRevision=catalog;
            settings.startAtWidth=true;
            rebuild(editor,resources);
            settings.startAtWidth=false;
            if (plan->sourceBounds.populated) settings.offset.x=plan->sourceBounds.high.x-plan->sourceBounds.low.x;
        }
        if (!plan) return false;
        if (!plan->current(editor)||catalogRevision!=catalog||(plan->kit&&(!resources||plan->kit!=resources->kit()))) {
            editor.status="Selection or catalog changed. Preview cancelled.";
            plan.reset();
            return true;
        }

        const auto* main=ImGui::GetMainViewport();
        const float width=std::min(main->WorkSize.x-16.F,ImGui::GetFontSize()*24.F);
        const float height=std::min(main->WorkSize.y-32.F,ImGui::GetFrameHeightWithSpacing()*23.F);
        ImGui::SetNextWindowSize({width,height},ImGuiCond_Appearing);
        ImGui::SetNextWindowPos({main->WorkPos.x+main->WorkSize.x-width-8.F,main->WorkPos.y+16.F},ImGuiCond_Appearing);
        bool open=true,committed=false;
        const bool placingKit=bool(plan->kit);
        if (ImGui::Begin(painting?"Place from palette":placingKit?"Place kit":"Arrange selection",&open,ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoCollapse|
                        ImGuiWindowFlags_NoSavedSettings)) {
            ImGui::BeginDisabled(!enabled);
            const auto button=[&](const char* label,const char* id) {
                const bool pressed=ImGui::Button(label);
                probeStudioWidget(panels,id);
                return pressed;
            };
            if (placingKit) {
                if (painting&&palette) {
                    palettes::switcher(*palette,panels,editor.room());
                    ImGui::Checkbox("Repeat placement",&repeat);
                    probeStudioWidget(panels,"palette-repeat");
                } else ImGui::TextWrapped("%s",plan->kit->id.c_str());
                ImGui::Text("%zu objects  /  %zu free",plan->requested,editor.room());
            } else {
                ImGui::Text("%zu selected  /  %zu free",editor.selectionOrder().size(),editor.room());
                ImGui::TextDisabled("Active: %s",editor.selected.c_str());
            }
            ImGui::Separator();
            bool changed=false;
            const auto mode=[&](const char* label,const char* id,ArrangeMode value) {
                if (ImGui::RadioButton(label,settings.mode==value)) { settings.mode=value; changed=true; }
                probeStudioWidget(panels,id);
            };
            if (!placingKit) {
                mode("Move","arrange-move",ArrangeMode::Move);
                ImGui::SameLine(); mode("Copy","arrange-copy",ArrangeMode::Copy);
                ImGui::SameLine(); mode("Align","arrange-align",ArrangeMode::Align);
            }
            if (settings.mode==ArrangeMode::Align) follow=false;
            else {
                ImGui::Checkbox("Place in view",&follow);
                if (!follow) surface=false;
                probeStudioWidget(panels,"arrange-place");
                ImGui::SameLine();
                if (button("Frame","arrange-frame")) frame.frameArrangement=true;
                ImGui::SameLine();
                if (button("Map","arrange-map")) frame.arrangementOverview=true;
                if (follow) ImGui::TextWrapped("Move on X/Z, R turns 90, Shift+R reverses. Click to place. Esc cancels.");
                if (placingKit&&follow) {
                    if (ImGui::Checkbox("Rest base on flat surface",&surface)&&surface) {
                        settings.pivot=ArrangePivot::Base;
                        settings.snapPivot=false;
                        changed=true;
                    }
                    probeStudioWidget(panels,"kit-surface");
                }
            }
            if (settings.mode==ArrangeMode::Align) {
                ImGui::TextWrapped("Match the active object's world bounds.");
                const char* axes[]{"X","Y","Z"};
                const char* edges[]{"Minimum","Center","Maximum"};
                changed|=ImGui::Combo("Axis",&settings.axis,axes,3);
                changed|=ImGui::Combo("Edge",&settings.edge,edges,3);
            } else {
                if (!placingKit&&settings.mode==ArrangeMode::Copy) {
                    changed|=ImGui::SliderInt("Copies",&settings.copies,1,Arrangement::repeatLimit);
                    probeStudioWidget(panels,"arrange-count");
                }
                ImGui::BeginDisabled(surface);
                constexpr const char* pivots[]{"Active origin","Group center","Base center"};
                int pivot=static_cast<int>(settings.pivot);
                if (ImGui::Combo("Pivot",&pivot,pivots,3)) {
                    settings.pivot=static_cast<ArrangePivot>(pivot); changed=true;
                }
                auto& shift=settings.offset;
                const float grid=editor.placement.gridStep;
                ImGui::TextDisabled("%s",placingKit?"World X / Y / Z (m)":"Offset per step (m)");
                float values[]{shift.x,shift.y,shift.z};
                ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat3("##offset",values,"%.3f")) { shift={values[0],values[1],values[2]}; changed=true; }
                probeStudioWidget(panels,"arrange-offset");
                const auto adjust=[&](const char* label,const char* id,float& value,float delta) {
                    if (button(label,id)) { value+=delta; changed=true; }
                };
                adjust("-X","arrange-x-less",shift.x,-grid);
                ImGui::SameLine(); adjust("+X","arrange-x-more",shift.x,grid);
                ImGui::SameLine(); adjust("-Y","arrange-y-less",shift.y,-grid);
                ImGui::SameLine(); adjust("+Y","arrange-y-more",shift.y,grid);
                ImGui::SameLine(); adjust("-Z","arrange-z-less",shift.z,-grid);
                ImGui::SameLine(); adjust("+Z","arrange-z-more",shift.z,grid);
                changed|=ImGui::Checkbox("Snap pivot to grid",&settings.snapPivot);
                probeStudioWidget(panels,"arrange-snap");
                ImGui::SameLine(); ImGui::TextDisabled("%.3g m",grid);
                if (placingKit) {
                    if (button("Ground at Y = 0","kit-ground")) {
                        settings.pivot=ArrangePivot::Base; shift.y=0; changed=true;
                    }
                } else {
                    const auto size=plan->sourceBounds.high-plan->sourceBounds.low;
                    ImGui::TextDisabled("Step by selection bounds");
                    ImGui::BeginDisabled(!plan->sourceBounds.populated);
                    if (button("Width","arrange-width")) { shift={size.x,0,0}; changed=true; }
                    ImGui::SameLine();
                    if (button("Height","arrange-height")) { shift={0,size.y,0}; changed=true; }
                    ImGui::SameLine();
                    if (button("Depth","arrange-depth")) { shift={0,0,size.z}; changed=true; }
                    ImGui::EndDisabled();
                }
                ImGui::SameLine();
                if (button("Zero","arrange-zero")) { shift={}; changed=true; }
                ImGui::EndDisabled();
                changed|=ImGui::InputFloat("Yaw",&settings.yaw,editor.placement.angleStep,90.F,"%.2f");
                if (button("-90","arrange-left")) { settings.yaw=std::remainder(settings.yaw-90.F,360.F); changed=true; }
                ImGui::SameLine();
                if (button("+90","arrange-right")) { settings.yaw=std::remainder(settings.yaw+90.F,360.F); changed=true; }
                ImGui::SameLine();
                if (button("Reset yaw","arrange-flat")) { settings.yaw=0; changed=true; }
            }
            if (changed) rebuild(editor,resources);
            ImGui::Separator();
            const bool submitted=shown.lock()==plan;
            if (plan->ready()) {
                const auto count=plan->objects.size();
                ImGui::TextColored({0.46F,0.90F,0.72F,1},"Preview: %zu objects",count);
                if (settings.mode==ArrangeMode::Copy)
                    ImGui::TextDisabled("Add %zu  /  %zu after copy",count,editor.doc.objects.size()+count);
                ImGui::TextDisabled("%s",!submitted?"Waiting for viewport...":surface?
                    "Click a flat surface in World.":"Check clearance in World.");
            } else ImGui::TextWrapped("%s",plan->error.c_str());
            if (ImGui::IsKeyPressed(ImGuiKey_Escape,false)) open=false;
            ImGui::BeginDisabled(!open||!plan->ready()||!submitted||surface);
            if (button("Apply","arrange-apply")) committed=commit(editor,resources);
            ImGui::EndDisabled();
            ImGui::SameLine();
            if (button("Cancel","arrange-cancel")) open=false;
            ImGui::EndDisabled();
        }
        ImGui::End();
        if (open&&!committed) return false;
        if (!committed) editor.status="Arrangement cancelled";
        plan.reset();
        return true;
    }
};
} // namespace novacore::editor
