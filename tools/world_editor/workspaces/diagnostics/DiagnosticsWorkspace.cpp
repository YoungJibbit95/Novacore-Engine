#include "workspaces/diagnostics/DiagnosticsWorkspace.hpp"
#include "app/EditorApplication.hpp"
#include "assets/AssetBrowser.hpp"
#include "document/EditorSession.hpp"
#include "novacore/render/Renderer.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"

namespace novacore::editor {
void drawDiagnosticsWorkspace(const render::Renderer& renderer,const EditorSession& editor,
    const StudioOptions& options,const AssetBrowser* browser,StudioPanelState& probes) {
    if (ImGui::Begin("Engine Diagnostics",nullptr,ImGuiWindowFlags_NoCollapse)) {
        const auto frame=renderer.backendFrameStats();
        const auto mesh=renderer.meshResourceStats();
        ImGui::TextUnformatted("Live renderer diagnostics");
        probeStudioWidget(probes,"diagnostics-live");
        ImGui::Separator();
        ImGui::Text("Project map: %s%s",editor.doc.id.c_str(),editor.dirty?" (unsaved)":"");
        ImGui::Text("Catalog records: %zu",browser?browser->records().size():0U);
        ImGui::TextWrapped("Engine revision: %s",options.engineRevision.empty()?"not provided":options.engineRevision.c_str());
        ImGui::TextWrapped("Game revision: %s",options.gameRevision.empty()?"not provided":options.gameRevision.c_str());
        ImGui::Text("Build: %s",options.buildConfiguration.empty()?"not provided":options.buildConfiguration.c_str());
        ImGui::Separator();
        ImGui::Text("Backend: %.*s",static_cast<int>(renderer.backendName().size()),renderer.backendName().data());
        ImGui::TextWrapped("%.*s",static_cast<int>(renderer.vulkanSummary().size()),renderer.vulkanSummary().data());
        ImGui::Text("Framebuffer: %u x %u",frame.swapchainWidth,frame.swapchainHeight);
        ImGui::Text("Submitted frames: %llu | Skipped: %llu",static_cast<unsigned long long>(frame.submittedFrames),
            static_cast<unsigned long long>(frame.skippedFrames));
        ImGui::Text("Pipelines ready/failed: %llu / %llu",static_cast<unsigned long long>(frame.pipelineCreateSuccessCount),
            static_cast<unsigned long long>(frame.pipelineCreateFailureCount));
        ImGui::Separator();
        ImGui::Text("Mesh resources: %zu registered / %zu resident / %zu pending / %zu failed",
            mesh.registeredResources,mesh.residentResources,mesh.pendingUploadResources,mesh.failedResources);
        ImGui::Text("Geometry: %zu vertices / %zu indices",mesh.totalVertices,mesh.totalIndices);
        ImGui::Text("Material images: %zu (%llu bytes)",frame.residentMaterialImageCount,
            static_cast<unsigned long long>(frame.residentMaterialImageBytes));
        ImGui::Text("Skinning resident bytes: %llu",static_cast<unsigned long long>(frame.gpuSkinningResidentBytes));
        ImGui::Separator();
        if (frame.cpuTimings.measured) {
            ImGui::Text("CPU backend: %.3f ms | record %.3f ms | fence %.3f ms",
                frame.cpuTimings.backendMs,frame.cpuTimings.recordMs,frame.cpuTimings.fenceWaitMs);
        } else ImGui::TextDisabled("CPU timing: no measured frame yet");
        if (frame.gpuTimings.submittedFrame) {
            ImGui::Text("GPU frame %llu: world %.3f ms | UI %.3f ms | post %.3f ms",
                static_cast<unsigned long long>(frame.gpuTimings.submittedFrame),
                frame.gpuTimings.worldMs,frame.gpuTimings.uiMs,frame.gpuTimings.postMs);
        } else ImGui::TextDisabled("GPU timing: no completed timestamp sample");
        ImGui::TextDisabled("Timings describe the active diagnostic workspace, not a game benchmark.");
        ImGui::TextDisabled("Physics, animation and network instrumentation: not connected.");
        ImGui::TextDisabled("Return to Map & World to edit or save the map.");
    }
    ImGui::End();
}
}
