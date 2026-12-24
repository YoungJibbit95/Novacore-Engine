#pragma once

namespace novacore::editor {
struct StudioPanelState;
struct EditorSession;
void drawConstructionMenu(EditorSession& editor,StudioPanelState& state);
void drawConstructionReadout(const EditorSession& editor);
void drawConstructionInspector(EditorSession& editor,StudioPanelState& state);
} // namespace novacore::editor
