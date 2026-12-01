#pragma once
namespace novacore::render { class Renderer; }
namespace novacore::editor {
struct EditorSession;
struct StudioOptions;
struct StudioPanelState;
class AssetBrowser;
void drawDiagnosticsWorkspace(const render::Renderer& renderer,const EditorSession& editor,
    const StudioOptions& options,const AssetBrowser* browser,StudioPanelState& probes);
}
