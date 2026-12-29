#pragma once
#include "assets/WorldMeshResources.hpp"
#include "document/CollisionTransform.hpp"
#include "input/EditorCommands.hpp"
#include "ui/studio/StudioCost.hpp"
#include "ui/studio/StudioNumericField.hpp"
#include "ui/studio/StudioPlaytest.hpp"
#include "ui/studio/StudioUi.hpp"
#include "viewport/WorldCostEstimate.hpp"
#include "imgui.h"
#include <algorithm>
#include <array>
#include <format>

namespace novacore::editor {

// Follows the active World object. Material and UV are document edits only
// after Apply. All lighting and debug switches use Studio's viewport state.
struct StudioInspection {
    std::uint64_t ticket{},submitted{};
    std::array<char,96> filter{};
    bool bounds=true;

    // Clip to the World dock behind floating tools. This indicator never
    // participates in picking, so users can still click through the outline.
    static void mark(const cost::Selection& selection,const cost::View& view) {
        if (!selection.visible) return;
        const auto& hit=*selection.visible;
        const auto box=cost::onScreen(view,hit.pixels);
        const auto dock=cost::onScreen(view,view.region);
        const auto level=selection.geometryLevel();
        const auto label=level?std::format("CPU  /  LOD {}  /  {} tris",*level,
            selection.triangles[*level]):std::string{"CPU  /  Box"};
        const auto size=ImGui::CalcTextSize(label.c_str());
        const float w=size.x+14,h=size.y+8;
        if (dock.w<w+4||dock.h<h+4) return;
        const float x=std::clamp(box.x,dock.x+2,dock.x+dock.w-w-2);
        const float y=std::clamp(box.y-h-2,dock.y+2,dock.y+dock.h-h-2);
        constexpr auto accent=IM_COL32(109,224,208,245);
        auto* draw=ImGui::GetBackgroundDrawList();
        draw->PushClipRect({dock.x,dock.y},{dock.x+dock.w,dock.y+dock.h},true);
        draw->AddRect({box.x,box.y},{box.x+box.w,box.y+box.h},accent,2.F,0,1.5F);
        draw->AddRectFilled({x,y},{x+w,y+h},IM_COL32(13,20,33,237),4.F);
        draw->AddText({x+7,y+4},accent,label.c_str());
        draw->PopClipRect();
    }

    static void visibility(const cost::Selection& selection,bool mesh,StudioPanelState& panels) {
        using Projection=cost::detail::Projection;
        const auto& n=selection.triangles;
        ImGui::SeparatorText("Selected object");
        if (!mesh) {
            ImGui::TextDisabled("World box  /  no imported LOD streams");
        } else if (!n.front()) {
            ImGui::TextWrapped("Imported mesh geometry unavailable.");
            probeStudioWidget(panels,"inspect-no-geometry");
        } else {
            ImGui::TextWrapped("Imported mesh  /  Base LOD 0   %llu tris",static_cast<unsigned long long>(n[0]));
            probeStudioWidget(panels,"inspect-geometry");
            std::size_t source=0;
            for (std::size_t level=1;level<n.size();++level) {
                if (n[level]!=n[level-1]) source=level;
                const auto reuse=level==source?std::string{}:std::format("   (reuses LOD {})",source);
                ImGui::TextWrapped("LOD %zu   %llu tris%s",level,static_cast<unsigned long long>(n[level]),reuse.c_str());
                if (panels.probe&&level!=source) probeStudioWidget(panels,"inspect-reused-"+std::to_string(level));
            }
        }
        ImGui::TextDisabled("Object GPU data unavailable");
        probeStudioWidget(panels,"inspect-object-gpu-unavailable");
        ImGui::SeparatorText("World view  /  conservative CPU estimate");
        if (!selection.known) {
            ImGui::TextDisabled("Visibility and LOD unknown. No view or bounds.");
            probeStudioWidget(panels,"inspect-unknown");
        } else if (!selection.visible) {
            ImGui::TextUnformatted("Bounds outside the World viewport");
            probeStudioWidget(panels,"inspect-outside");
        } else {
            const auto& hit=*selection.visible;
            ImGui::Text("Bounds in view   %.0f x %.0f px   /   front %.2f m",
                        hit.pixels.w,hit.pixels.h,hit.nearestDepth);
            probeStudioWidget(panels,"inspect-inside");
            if (const auto level=selection.geometryLevel()) {
                ImGui::Text("Target LOD %zu   /   geometry LOD %zu   /   %llu tris",hit.lod,*level,
                            static_cast<unsigned long long>(n[*level]));
                if (*level!=hit.lod) {
                    ImGui::TextDisabled("Missing target level. Using finer geometry.");
                    probeStudioWidget(panels,"inspect-lod-fallback");
                }
                if (hit.nearestDepth<=Projection::nearDetail)
                    ImGui::TextDisabled("Full detail within %.0f m of the front face.",Projection::nearDetail);
                else ImGui::TextDisabled("Full-frame span %.1f px   /   thresholds %.0f and %.0f px",
                                          hit.span,Projection::fullPixels,Projection::mediumPixels);
                ImGui::TextDisabled("Excludes history and occlusion.");
            }
        }
    }

    static void diagnostics(const auto& stats,StudioPanelState& panels) {
        const bool open=ImGui::TreeNode("Renderer diagnostics");
        probeStudioWidget(panels,"inspect-diagnostics");
        if (!open) return;
        ImGui::TextWrapped("GPU visibility, final LOD, overdraw, texture residency, motion vectors and ray tracing are unknown for this object.");
        if (stats.swapchainReady&&stats.submittedFrames) {
            const auto& v=stats.worldMeshVisibility;
            ImGui::TextDisabled("Entire frame  /  renderer counters");
            ImGui::Text("Meshes   %zu resident   /   %zu culled",v.residentInstances,v.culledInstances);
            ImGui::Text("LOD   %zu changed   /   %zu held",v.lodChangedInstances,v.lodHeldInstances);
            ImGui::Text("Images   %zu resident   /   %.1f MiB",stats.residentMaterialImageCount,
                        static_cast<double>(stats.residentMaterialImageBytes)/(1024.*1024.));
            ImGui::Text("Material fallback draws   %zu",stats.lastMaterialFallbackDrawCount);
            if (stats.completedGpuMeshFrame)
                ImGui::Text("GPU frame %llu   /   %zu draws rejected",
                    static_cast<unsigned long long>(stats.completedGpuMeshFrame),stats.completedGpuMeshRejectedDraws);
            else ImGui::TextDisabled("GPU draw rejection unknown.");
            ImGui::Text("Motion vector view   %s",stats.historyView==render::RenderHistoryView::Motion?"active":"off");
            // Some project backends expose ray queries and delayed pass
            // timestamps separately. Never attribute either to the selection.
            if constexpr (requires { stats.rayContactMode; stats.rayContactInstances; }) {
                if (stats.rayContactMode) ImGui::Text("Ray contacts   %u instances",stats.rayContactInstances);
                else ImGui::TextDisabled("Ray contacts off.");
            } else ImGui::TextDisabled("Ray contacts unknown.");
            const auto& gpu=stats.gpuTimings;
            if constexpr (requires { gpu.rayTimingValid; gpu.rayTraceMs; }) {
                if (gpu.submittedFrame&&gpu.rayTimingValid)
                    ImGui::Text("Ray trace   %.3f ms   /   GPU frame %llu",gpu.rayTraceMs,
                                static_cast<unsigned long long>(gpu.submittedFrame));
                else ImGui::TextDisabled("Ray tracing time unknown.");
            }
        } else {
            ImGui::TextDisabled("Renderer frame counters unknown.");
            probeStudioWidget(panels,"inspect-counters-unknown");
        }
        ImGui::TreePop();
    }

    bool draw(EditorSession& e,StudioPanelState& panels,const AssetBrowser& browser,WorldMeshResources& resources,
              const cost::View& view,const render::RenderBackendFrameStats& stats,StudioFrame& frame,
              bool enabled,bool& costsOpen) {
        resources.refresh(browser,e);
        const auto* object=e.object();
        if (!object||!groupGeometry(*object)||group::linkedModel(e,*object)||group::colliderModel(e.doc,*object))
            panels.inspectSurface=false;
        if (!panels.inspectSurface) {
            resources.cancelTexture();
            return false;
        }
        costsOpen=false;
        const auto* screen=ImGui::GetMainViewport();
        ImGui::SetNextWindowSize({std::min(425.F,screen->WorkSize.x-16.F),
                                 std::min(600.F,screen->WorkSize.y-32.F)},ImGuiCond_Appearing);
        ImGui::SetNextWindowPos({screen->WorkPos.x+screen->WorkSize.x-12.F,screen->GetCenter().y},
                                ImGuiCond_Appearing,{1,.5F});
        bool consumed=false;
        if (ImGui::Begin("Material & LOD",&panels.inspectSurface,
                         ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoCollapse)) {
            ImGui::BeginDisabled(!enabled);
            ImGui::PushID(object->id.c_str());
            const auto* mesh=std::get_if<world::WorldMeshInstance>(&object->data);
            ImGui::TextWrapped("%s  /  %s",object->id.c_str(),mesh?mesh->assetId.c_str():"World box");
            if (panels.probe) probeStudioWidget(panels,"inspect-instance-"+object->id);
            if (ImGui::Button("Frame selection")) panels.frameSelectionRequested=true;
            probeStudioWidget(panels,"inspect-focus");
            ImGui::SameLine();
            ImGui::BeginDisabled(resources.textureTrial()!=nullptr);
            if (ImGui::Button("View costs")) { costsOpen=true; panels.inspectSurface=false; consumed=true; }
            probeStudioWidget(panels,"inspect-costs");
            ImGui::EndDisabled();
            ImGui::SameLine();
            if (ImGui::Button("Light & view...")) panels.openRenderSettings=true;
            ImGui::TextDisabled("%s light  /  viewport only",studioLightingPresetLabel(panels.shading.lightingPreset));
            const auto selection=cost::inspect(*object,browser,resources,view);
            visibility(selection,mesh!=nullptr,panels);
            ImGui::Checkbox("Screen bounds",&bounds);
            probeStudioWidget(panels,"inspect-bounds");
            if (bounds) mark(selection,view);
            ImGui::SameLine();
            diagnostics(stats,panels);
            ImGui::SeparatorText("Surface  /  active object only");
            ImGui::TextWrapped("Map   %s",object->textureAssetId.empty()?"Original":object->textureAssetId.c_str());
            ImGui::TextDisabled("%s",mesh?"Overrides base color. Keeps imported material maps.":"Uses catalog material maps when available.");
            if (!panels.shading.materialMaps||panels.shading.view!=render::RenderDebugView::Lit) {
                if (ImGui::Button("Use lit view with textures")) {
                    panels.shading.view=render::RenderDebugView::Lit;
                    panels.shading.materialMaps=true;
                }
            }
            const auto preview=[&](std::string_view id,float tiling) {
                submitted=0;
                if (resources.previewTexture(browser,e,id,tiling)) ++ticket;
                consumed=true;
            };
            const auto current=[&]() {return resources.textureTrial()?resources.textureTrial():object;};
            ImGui::SetNextItemWidth(-1);
            if (ImGui::BeginCombo("##catalog",current()->textureAssetId.empty()?"Original":current()->textureAssetId.c_str(),
                                  ImGuiComboFlags_HeightLarge)) {
                ImGui::SetNextItemWidth(-1);
                ImGui::InputTextWithHint("##search","Filter catalog textures",filter.data(),filter.size());
                probeStudioWidget(panels,"inspect-filter");
                if (ImGui::Selectable("Original",current()->textureAssetId.empty())) preview({},1.F);
                probeStudioWidget(panels,"inspect-original");
                for (const auto& record:browser.records()) {
                    if (record.kind!=assets::AssetKind::Texture||record.cookedPath.empty()||
                        record.id.find(filter.data())==std::string::npos) continue;
                    if (ImGui::Selectable(record.id.c_str(),record.id==current()->textureAssetId))
                        preview(record.id,current()->textureTiling);
                    if (panels.probe) probeStudioWidget(panels,"inspect-texture."+record.id);
                }
                ImGui::EndCombo();
            }
            probeStudioWidget(panels,"inspect-catalog");
            if (!current()->textureAssetId.empty()) {
                ImGui::SetNextItemWidth(100);
                if (const auto value=studioNumericField("UV tiling",current()->textureTiling))
                    preview(current()->textureAssetId,*value);
                probeStudioWidget(panels,"inspect-uv");
            }
            if (const auto info=resources.surfaceInfo(*object)) {
                ImGui::TextWrapped("Draw   %zu materials   /   %zu normal   /   %zu roughness   /   %zu occlusion",
                    info->materials,info->normalMaps,info->roughnessMaps,info->occlusionMaps);
            } else ImGui::TextDisabled("No registered material for this draw.");
            if (resources.textureTrial()) {
                const bool after=resources.showingTexture();
                if (ImGui::RadioButton("Before",!after)&&after) {
                    resources.showTexture(false);
                    submitted=0;
                }
                probeStudioWidget(panels,"inspect-before");
                ImGui::SameLine();
                if (ImGui::RadioButton("Preview",after)&&!after) {
                    resources.showTexture(true);
                    ++ticket;
                }
                probeStudioWidget(panels,"inspect-after");
                ImGui::SameLine();
                const bool mapsReady=panels.shading.materialMaps||resources.textureTrial()->textureAssetId.empty();
                const bool ready=mapsReady&&resources.showingTexture()&&ticket&&submitted==ticket;
                ImGui::BeginDisabled(!ready);
                if (ImGui::Button("Apply")) {
                    (void)resources.commitTexture(browser,e);
                    consumed=true;
                }
                probeStudioWidget(panels,"inspect-apply");
                ImGui::EndDisabled();
                ImGui::SameLine();
                if (ImGui::Button("Cancel")||(enabled&&!ImGui::GetIO().WantTextInput&&
                    !ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopup)&&ImGui::IsKeyPressed(ImGuiKey_Escape,false))) {
                    resources.cancelTexture();
                    e.status="Surface preview cancelled";
                    consumed=true;
                }
                probeStudioWidget(panels,"inspect-cancel");
                if (resources.showingTexture()&&!ready)
                    ImGui::TextDisabled("%s",mapsReady?"Waiting for the preview frame.":"Enable material maps to review the surface.");
            }
            ImGui::SeparatorText("Playtest");
            ImGui::BeginDisabled(resources.textureTrial()||e.playtest.checking);
            if (ImGui::Button("Save")) (void)executeDocumentCommand(e,EditorAction::Save);
            probeStudioWidget(panels,"inspect-save");
            ImGui::SameLine();
            if (ImGui::Button("Save as...")) (void)executeDocumentCommand(e,EditorAction::SaveAs);
            ImGui::SameLine();
            const auto* blocked=playMapUnavailable(e);
            ImGui::BeginDisabled(blocked!=nullptr||e.request!=FileRequest::None);
            if (ImGui::Button("Play Map")) e.request=FileRequest::Play;
            probeStudioWidget(panels,"inspect-play");
            ImGui::EndDisabled();
            ImGui::EndDisabled();
            if (resources.textureTrial()) ImGui::TextDisabled("Apply or cancel the preview first.");
            else if (blocked) ImGui::TextDisabled("%s",blocked);
            if (!e.source.empty()) {
                const auto path=e.source.u8string();
                ImGui::TextWrapped("%s",reinterpret_cast<const char*>(path.c_str()));
            }
            ImGui::PopID();
            ImGui::EndDisabled();
        }
        ImGui::End();
        if (!panels.inspectSurface&&resources.textureTrial()) {
            resources.cancelTexture();
            e.status="Surface preview cancelled";
            consumed=true;
        }
        if (resources.showingTexture()&&(panels.shading.materialMaps||resources.textureTrial()->textureAssetId.empty()))
            frame.surfacePreview=ticket;
        return consumed;
    }
};
} // namespace novacore::editor
