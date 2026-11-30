#pragma once
#include "ui/EditorPanels.hpp"
namespace novacore::editor {
// The initial central node is kept empty and transparent. Its rectangle
// clips editor interactions, not the renderer's full-frame projection.
[[nodiscard]] Rect drawStudioDock(bool reset,bool assetBrowser=false);
} // namespace novacore::editor
