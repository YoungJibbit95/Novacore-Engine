#pragma once

#include "novacore/render/UiDrawData.hpp"
#include "ui/studio/StudioPanels.hpp"
#include <filesystem>
#include <memory>
#include <optional>
#include <string>

namespace novacore::platform { class Window; }
namespace novacore::editor {
class EditorKeymap;
class AssetBrowser;
class AssetPreview;
class WorldMeshResources;
struct EditorSession;
struct NativeInput;

struct StudioFrame {
    render::UiDrawData geometry;
    Rect viewportPixels{};
    bool pointerBlocked=true;
    bool keyboardBlocked=true;
    bool help=false;
    bool dropBlocked=true;
    std::optional<std::string> dragAsset;
    std::vector<StudioWidgetProbe> probes;
};

class StudioUi final {
public:
    StudioUi();
    ~StudioUi();
    StudioUi(const StudioUi&)=delete;
    StudioUi& operator=(const StudioUi&)=delete;
    bool initialize(platform::Window& window,const std::filesystem::path& layoutFile,bool probe,std::string& error);
    bool build(EditorSession& editor,const EditorKeymap& keys,const NativeInput& native,
               bool navigating,bool help,StudioFrame& frame,std::string& error,
               const AssetBrowser* browser=nullptr,AssetPreview* preview=nullptr,WorldMeshResources* resources=nullptr,
               bool placingDrag=false);
    void discardInput();
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace novacore::editor
