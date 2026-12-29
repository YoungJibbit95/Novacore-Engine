#pragma once
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include "workspaces/StudioWorkspace.hpp"
#include "novacore/render/CameraProjection.hpp"
namespace novacore::editor {
struct EditorSession;
class EditorKeymap;
struct StudioOptions {
    bool enabled=false;
    bool probe=false;
    Workspace workspace=Workspace::World;
    std::string engineRevision,gameRevision,buildConfiguration;
    std::filesystem::path layoutFile;
    std::filesystem::path assetManifest,firstPersonManifest;
    std::filesystem::path projectRoot=".";
    std::optional<render::RenderCamera3D> initialView;
};
int run(EditorSession& editor,const EditorKeymap& bindings,bool vulkanSmoke=false,const StudioOptions& studio={});
int selfTest();
int inputTest();
int assetBrowserTest();
#if NOVACORE_EDITOR_IMGUI
int studioUiTest();
int characterPoseTest(const std::filesystem::path& project,const std::filesystem::path& manifest,
                      std::string_view assetId,std::string_view jointName);
#endif
} // namespace novacore::editor
