#pragma once
#include "ui/EditorPanels.hpp"
#include "workspaces/StudioWorkspace.hpp"
namespace novacore::editor {
// The initial central node is kept empty and transparent. Its rectangle
// clips editor interactions, not the renderer's full-frame projection.
[[nodiscard]] Rect drawStudioDock(bool reset,bool assetBrowser=false,Workspace workspace=Workspace::World);
void keepAliveWorkspaceDocks(Workspace active);
} // namespace novacore::editor
