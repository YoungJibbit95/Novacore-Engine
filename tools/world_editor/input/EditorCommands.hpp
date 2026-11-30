#pragma once

#include "input/EditorKeymap.hpp"

namespace novacore::editor {
struct EditorSession;

// Toolbar and shortcuts share exactly the same document command path.
// Camera and help commands are owned by the input/viewport controller.
bool executeDocumentCommand(EditorSession& editor,EditorAction action);
} // namespace novacore::editor
