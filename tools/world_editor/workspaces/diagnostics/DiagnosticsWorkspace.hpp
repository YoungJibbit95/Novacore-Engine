#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>

namespace novacore::render { class Renderer; }
namespace novacore::editor {
struct EditorSession;
struct StudioOptions;
struct StudioPanelState;
class AssetBrowser;

struct DiagnosticsWorkspaceState {
    std::array<float, 180> frameIntervals{};
    std::chrono::steady_clock::time_point previousObservation{};
    std::uint64_t previousSubmission = 0;
    std::size_t next = 0;
    std::size_t count = 0;
    int page = 0;
    bool paused = false;
    bool showTarget = true;
};

void drawDiagnosticsWorkspace(const render::Renderer& renderer, const EditorSession& editor,
    const StudioOptions& options, const AssetBrowser* browser, StudioPanelState& probes,
    DiagnosticsWorkspaceState& state);
}
