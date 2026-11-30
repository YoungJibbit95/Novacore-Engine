#pragma once
#include <filesystem>
namespace novacore::editor {
struct EditorSession;
class EditorKeymap;
struct StudioOptions {
    bool enabled=false;
    bool probe=false;
    std::filesystem::path layoutFile;
};
int run(EditorSession& editor,const EditorKeymap& bindings,bool vulkanSmoke=false,const StudioOptions& studio={});
int selfTest();
int inputTest();
#if NOVACORE_EDITOR_IMGUI
int studioUiTest();
#endif
} // namespace novacore::editor
