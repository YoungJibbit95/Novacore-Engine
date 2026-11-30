#pragma once
namespace novacore::editor {
struct EditorSession;
class EditorKeymap;
int run(EditorSession& editor,const EditorKeymap& bindings,bool vulkanSmoke=false);
int selfTest();
int inputTest();
} // namespace novacore::editor
