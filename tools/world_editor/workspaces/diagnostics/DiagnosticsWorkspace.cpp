#include "workspaces/diagnostics/DiagnosticsWorkspace.hpp"
#include "app/EditorApplication.hpp"
#include "assets/AssetBrowser.hpp"
#include "document/EditorSession.hpp"
#include "novacore/render/Renderer.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"

#include <algorithm>
#include <cmath>

namespace novacore::editor {
namespace {
constexpr float frameTargetMs = 1000.0F / 60.0F;

void observeSubmission(DiagnosticsWorkspaceState& state, std::uint64_t submission) {
    if (submission == state.previousSubmission) return;
    const auto now = std::chrono::steady_clock::now();
    if (!state.paused && state.previousSubmission != 0 && submission == state.previousSubmission + 1) {
        const auto elapsed = std::chrono::duration<float, std::milli>(now - state.previousObservation);
        state.frameIntervals[state.next] = elapsed.count();
        state.next = (state.next + 1) % state.frameIntervals.size();
        state.count = std::min(state.count + 1, state.frameIntervals.size());
    }
    state.previousObservation = now;
    state.previousSubmission = submission;
}

void frameChart(const DiagnosticsWorkspaceState& state, StudioPanelState& probes) {
    ImGui::SeparatorText("Frame interval");
    const auto& samples = state.frameIntervals;
    const auto start = (state.next + samples.size() - state.count) % samples.size();
    auto sample = [&](std::size_t i) { return samples[(start + i) % samples.size()]; };
    float peak = frameTargetMs;
    for (std::size_t i = 0; i < state.count; ++i) peak = std::max(peak, sample(i));
    const float top = std::ceil(peak / 8.0F) * 8.0F;
    const auto origin = ImGui::GetCursorScreenPos();
    const float width = std::max(ImGui::GetContentRegionAvail().x, 1.0F);
    const float height = std::clamp(ImGui::GetContentRegionAvail().y * 0.32F, 108.0F, 208.0F);
    ImGui::Dummy({width, height});
    auto* draw = ImGui::GetWindowDrawList();
    const ImVec2 end{origin.x + width, origin.y + height};
    draw->AddRectFilled(origin, end, ImGui::GetColorU32(ImGuiCol_FrameBg), 4.0F);
    const float left = origin.x + 7, right = std::max(left, end.x - 7);
    auto y = [&](float value) { return end.y - 7 - (height - 14) * value / top; };
    for (int i = 1; i < 4; ++i) {
        const float guide = y(top * static_cast<float>(i) / 4);
        draw->AddLine({left, guide}, {right, guide}, ImGui::GetColorU32(ImGuiCol_Border));
    }
    if (state.showTarget) {
        for (float x = left; x < right; x += 10)
            draw->AddLine({x, y(frameTargetMs)}, {std::min(x + 5, right), y(frameTargetMs)}, IM_COL32(178,171,197,200));
    }
    const float step = (right - left) / static_cast<float>(samples.size() - 1);
    const float firstX = right - step * static_cast<float>(state.count > 0 ? state.count - 1 : 0);
    for (std::size_t i = 1; i < state.count; ++i)
        draw->AddLine({firstX + step * static_cast<float>(i - 1), y(sample(i - 1))},
                      {firstX + step * static_cast<float>(i), y(sample(i))}, IM_COL32(193,140,251,255), 2.0F);
    if (state.count && ImGui::IsItemHovered() && step > 0 &&
        ImGui::GetMousePos().x >= firstX && ImGui::GetMousePos().x <= right) {
        const auto i = std::clamp(static_cast<int>(std::lround((ImGui::GetMousePos().x - firstX) / step)),
                                  0, static_cast<int>(state.count - 1));
        ImGui::SetTooltip("%.2f ms   |   %zu frames ago", sample(i), state.count - 1 - static_cast<std::size_t>(i));
    }
    if (state.count) ImGui::Text("Latest %.2f ms    Scale 0 - %.0f ms    Samples %zu", sample(state.count - 1), top, state.count);
    else ImGui::TextDisabled("Waiting for consecutive frame submissions");
    probeStudioWidget(probes, state.count ? "diagnostics-sampled" : "diagnostics-empty");
}

void renderOverview(const render::RenderBackendFrameStats& frame, DiagnosticsWorkspaceState& state, StudioPanelState& probes) {
    frameChart(state, probes);
    ImGui::SeparatorText("CPU backend");
    const auto& cpu = frame.cpuTimings;
    if (cpu.measured) {
        ImGui::Text("Backend %.2f ms    Record %.2f ms", cpu.backendMs, cpu.recordMs);
        ImGui::Text("Fence wait %.2f ms    Present %.2f ms", cpu.fenceWaitMs, cpu.presentMs);
    } else ImGui::TextDisabled("CPU timing capture is inactive");
    ImGui::SeparatorText("GPU passes");
    const auto& gpu = frame.gpuTimings;
    if (gpu.submittedFrame) {
        ImGui::Text("World %.2f ms    UI %.2f ms", gpu.worldMs, gpu.uiMs);
        ImGui::Text("Shadow %.2f ms    Post %.2f ms", gpu.shadowMs, gpu.postMs);
    } else ImGui::TextDisabled("Awaiting a completed timestamp query");
    ImGui::SeparatorText("Draw calls");
    ImGui::Text("Indexed world draws %zu    UI batches %zu", frame.worldMeshVisibility.indexedDraws, frame.lastUiGeometryDrawCount);
}

void renderResidency(const render::MeshResourceStats& mesh, const render::RenderBackendFrameStats& frame) {
    ImGui::SeparatorText("Mesh residency");
    ImGui::Text("%zu resident of %zu registered", mesh.residentResources, mesh.registeredResources);
    if (mesh.registeredResources)
        ImGui::ProgressBar(static_cast<float>(mesh.residentResources) / static_cast<float>(mesh.registeredResources),
                           {-1, 0}, "Resident");
    ImGui::Text("Pending %zu    Failed %zu", mesh.pendingUploadResources, mesh.failedResources);
    ImGui::SeparatorText("Geometry");
    ImGui::Text("Vertices %zu    Indices %zu", mesh.totalVertices, mesh.totalIndices);
    ImGui::Text("Visible draws %zu    Culled instances %zu", frame.worldMeshVisibility.indexedDraws, frame.worldMeshVisibility.culledInstances);
    ImGui::SeparatorText("Image and skinning allocations");
    ImGui::Text("Material images %zu    %.2f MiB", frame.residentMaterialImageCount,
                static_cast<double>(frame.residentMaterialImageBytes) / 1048576.0);
    ImGui::Text("Skinning %.2f MiB", static_cast<double>(frame.gpuSkinningResidentBytes) / 1048576.0);
}

void renderSurface(const render::RenderBackendFrameStats& frame) {
    ImGui::SeparatorText("Render surface");
    ImGui::Text("%u x %u px", frame.swapchainWidth, frame.swapchainHeight);
    ImGui::Text("Submitted  %llu", static_cast<unsigned long long>(frame.submittedFrames));
    ImGui::Text("Skipped  %llu", static_cast<unsigned long long>(frame.skippedFrames));
    ImGui::SeparatorText("Pipelines");
    ImGui::Text("Created  %llu", static_cast<unsigned long long>(frame.pipelineCreateSuccessCount));
    ImGui::Text("Failed  %llu", static_cast<unsigned long long>(frame.pipelineCreateFailureCount));
}

void captureControls(DiagnosticsWorkspaceState& state, StudioPanelState& probes) {
    ImGui::SeparatorText("Capture");
    ImGui::Checkbox("Pause history", &state.paused);
    probeStudioWidget(probes, state.paused ? "diagnostics-paused" : "diagnostics-recording");
    ImGui::Checkbox("60 Hz guide", &state.showTarget);
    probeStudioWidget(probes, state.showTarget ? "diagnostics-guide-on" : "diagnostics-guide-off");
    if (ImGui::Button("Clear history")) {
        state.count = 0;
        state.next = 0;
        state.previousSubmission = 0;
    }
    probeStudioWidget(probes, "diagnostics-clear");
    ImGui::TextWrapped("The chart measures consecutive submissions in the Diagnostics workspace. GPU timestamps arrive after completion.");
}
}

void drawDiagnosticsWorkspace(const render::Renderer& renderer, const EditorSession& editor,
    const StudioOptions& options, const AssetBrowser* browser, StudioPanelState& probes,
    DiagnosticsWorkspaceState& state) {
    if (ImGui::Begin("Engine Diagnostics", nullptr, ImGuiWindowFlags_NoCollapse)) {
        const auto frame = renderer.backendFrameStats();
        observeSubmission(state, frame.submittedFrames);
        ImGui::TextUnformatted("Engine Diagnostics");
        probeStudioWidget(probes, "diagnostics-live");
        ImGui::SameLine();
        const auto backend = renderer.backendName();
        ImGui::TextDisabled("%.*s   /   Runtime", static_cast<int>(backend.size()), backend.data());
        ImGui::Separator();

        const float width = ImGui::GetContentRegionAvail().x;
        const bool wide = width >= 820.0F;
        constexpr const char* pageProbes[] = {"diagnostics-frame", "diagnostics-resources", "diagnostics-project"};
        const char* pages[] = {"Frame time", "Resource residency", "Project & device"};
        if (wide) {
            ImGui::BeginChild("Metric navigation", {std::clamp(width * 0.19F, 145.0F, 235.0F), 0}, ImGuiChildFlags_Borders);
            ImGui::SeparatorText("Metrics");
            for (int i = 0; i < 3; ++i) {
                if (ImGui::Selectable(pages[i], state.page == i)) state.page = i;
                probeStudioWidget(probes, pageProbes[i]);
            }
            ImGui::EndChild();
            ImGui::SameLine();
        } else {
            ImGui::SetNextItemWidth(-1);
            ImGui::Combo("##Metric", &state.page, pages, 3);
        }
        const float detailsWidth = std::clamp(width * 0.22F, 170.0F, 305.0F);
        const float contentWidth = wide ? ImGui::GetContentRegionAvail().x - detailsWidth - ImGui::GetStyle().ItemSpacing.x : 0.0F;
        if (ImGui::BeginChild("Metric view", {contentWidth, 0}, ImGuiChildFlags_Borders)) {
            if (state.page == 0) renderOverview(frame, state, probes);
            else if (state.page == 1) {
                renderResidency(renderer.meshResourceStats(), frame);
                probeStudioWidget(probes, "diagnostics-allocation-data");
            }
            else {
                ImGui::SeparatorText("Active project");
                ImGui::TextWrapped("Map  %s%s", editor.doc.id.c_str(), editor.dirty ? " (unsaved)" : "");
                probeStudioWidget(probes, "diagnostics-project-map");
                if (browser && browser->loaded()) ImGui::Text("Catalog entries  %zu", browser->records().size());
                else ImGui::TextDisabled("No catalog loaded");
                ImGui::TextWrapped("Build  %s", options.buildConfiguration.empty() ? "Unavailable" : options.buildConfiguration.c_str());
                ImGui::TextWrapped("Engine revision  %s", options.engineRevision.empty() ? "Unavailable" : options.engineRevision.c_str());
                ImGui::TextWrapped("Game revision  %s", options.gameRevision.empty() ? "Unavailable" : options.gameRevision.c_str());
                ImGui::SeparatorText("Device");
                const auto summary = renderer.vulkanSummary();
                ImGui::TextWrapped("%.*s", static_cast<int>(summary.size()), summary.data());
            }
            if (!wide) {
                captureControls(state, probes);
                renderSurface(frame);
            }
        }
        ImGui::EndChild();
        if (wide) {
            ImGui::SameLine();
            if (ImGui::BeginChild("Metric details", {0, 0}, ImGuiChildFlags_Borders)) {
                captureControls(state, probes);
                renderSurface(frame);
            }
            ImGui::EndChild();
        }
    }
    ImGui::End();
}
}
