#pragma once

#include "input/InputRouting.hpp"
#include "viewport/EditorCamera.hpp"

namespace novacore::platform { class Window; }
namespace novacore::render { struct RenderCamera3D; }
namespace novacore::editor {
struct EditorSession;
struct NativeInput;
struct Layout;
class WorldMeshResources;

struct EditorUiCapture {
    bool legacyPanels=true;
    bool pointerBlocked=false;
    bool keyboardBlocked=false;
    bool keyboardNavigation=false;
};

// Per-window controller: translates input intents into existing editor
// commands, viewport operations and native pointer capture.
class EditorControls final {
public:
    explicit EditorControls(const EditorKeymap& bindings):bindings_(bindings) {}
    void update(platform::Window& window,EditorSession& editor,render::RenderCamera3D& camera,
        const render::RenderCamera3D& shownCamera,const NativeInput& native,
        const platform::InputSnapshot& keys,const Layout& layout,
        bool available,unsigned shownWidth,unsigned shownHeight,float dt,EditorUiCapture ui={},
        const WorldMeshResources* meshes=nullptr);
    void suspend(platform::Window& window,EditorSession& editor,const render::RenderCamera3D& camera);
    [[nodiscard]] bool navigating() const { return captured_; }
    [[nodiscard]] bool helpVisible() const { return help_; }
    [[nodiscard]] bool groupCopyRequested() const { return groupCopyRequested_; }
    void setHelpVisible(bool visible) { help_=visible; }
private:
    void release(platform::Window& window,const render::RenderCamera3D& camera);
    const EditorKeymap& bindings_;
    InputRouting routing_;
    CameraMemory views_;
    bool groupCopyRequested_=false;
    bool rememberFlight_=false;
    bool captured_=false,help_=false;
};

} // namespace novacore::editor
