#pragma once
#include <filesystem>
#include <string>
#include "workspaces/StudioWorkspace.hpp"
namespace novacore::editor {
struct EditorSession;
class EditorKeymap;
struct StudioOptions {
    bool enabled=false;
    bool probe=false;
    Workspace workspace=Workspace::World;
    std::string engineRevision,gameRevision,buildConfiguration;
    std::filesystem::path layoutFile;
    std::filesystem::path assetManifest;
    std::filesystem::path projectRoot=".";
};
int run(EditorSession& editor,const EditorKeymap& bindings,bool vulkanSmoke=false,const StudioOptions& studio={});
int selfTest();
int inputTest();
int assetBrowserTest();
#if NOVACORE_EDITOR_IMGUI
int studioUiTest();
#endif
} // namespace novacore::editor
