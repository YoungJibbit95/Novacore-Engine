#pragma once
namespace novacore::editor {
struct EditorSession;
int run(EditorSession& editor, bool vulkanSmoke=false);
int selfTest();
} // namespace novacore::editor
