#pragma once
#include "ui/EditorPanels.hpp"

namespace novacore::editor {
class AssetBrowser;
class WorldMeshResources;
struct StudioPanelState;

// True consumes the closing click/Escape before normal viewport routing.
bool drawMeshOperation(EditorSession& editor,const AssetBrowser& browser,WorldMeshResources& resources,
                       StudioPanelState& panels,Rect viewport,bool enabled);
} // namespace novacore::editor
