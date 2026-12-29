#pragma once

#include "novacore/render/UiDrawData.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "viewport/EditorCamera.hpp"
#include "workspaces/StudioWorkspace.hpp"
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>

namespace novacore::platform { class Window; }
namespace novacore::render { class Renderer; struct RenderCamera3D; }
namespace novacore::editor {
class EditorKeymap;
class AssetBrowser;
class AssetPreview;
class WorldMeshResources;
class CharacterPreview;
struct EditorSession;
struct NativeInput;
struct StudioOptions;

struct StudioFrame {
    render::UiDrawData geometry;
    Rect viewportPixels{};
    bool pointerBlocked=true;
    bool keyboardBlocked=true;
    bool keyboardNavigation=false;
    bool help=false;
    bool dropBlocked=true;
    Workspace workspace=Workspace::World;
    bool workspaceChanged=false,firstPerson=false;
    bool framePlayerStartRequested=false;
    bool frameSelectionRequested=false;
    std::optional<ViewExtent> frameRoute;
    Rect routeRegion{};
    StudioShading shading;
    std::optional<std::string> dragAsset;
    std::optional<math::Vec2> assetReleasePixels;
    bool cancelAssetDrag=false;
    std::vector<StudioWidgetProbe> probes;
    std::shared_ptr<const struct Arrangement> arrangement;
    bool frameArrangement=false,arrangementOverview=false;
    bool kitPreview=false;
    // Nonzero when an in-world geometry comparison needs submission proof.
    std::uint64_t costPreview{};
    std::uint64_t surfacePreview{};
    void readKeyboardCapture(bool popup,bool navigating,bool dragging);
};

class StudioUi final {
public:
    StudioUi();
    ~StudioUi();
    StudioUi(const StudioUi&)=delete;
    StudioUi& operator=(const StudioUi&)=delete;
    bool initialize(platform::Window& window,const std::filesystem::path& layoutFile,bool probe,std::string& error,Workspace initial=Workspace::World);
    bool build(EditorSession& editor,const EditorKeymap& keys,const NativeInput& native,
               bool navigating,bool help,StudioFrame& frame,std::string& error,
               const AssetBrowser* browser,AssetPreview* preview,WorldMeshResources* resources,
               bool placingDrag,const render::Renderer& renderer,const StudioOptions& options,CharacterPreview& body,float dt,
               const AssetBrowser* firstPerson=nullptr,CharacterPreview* hands=nullptr);
    void requestGroupCopy();
    void submittedWorld(const StudioFrame& frame,const render::RenderCamera3D& camera,
                        unsigned width,unsigned height,bool previewDrawn);
    void discardInput();
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace novacore::editor
