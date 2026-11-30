#pragma once

#include "novacore/render/UiDrawData.hpp"
#include "ui/EditorPanels.hpp"
#include <filesystem>
#include <memory>
#include <string>

namespace novacore::platform { class Window; }
namespace novacore::editor {
class EditorKeymap;
struct EditorSession;
struct NativeInput;

struct StudioFrame {
    render::UiDrawData geometry;
    Rect viewportPixels{};
    bool pointerBlocked=true;
    bool keyboardBlocked=true;
    bool help=false;
};

class StudioUi final {
public:
    StudioUi();
    ~StudioUi();
    StudioUi(const StudioUi&)=delete;
    StudioUi& operator=(const StudioUi&)=delete;
    bool initialize(platform::Window& window,const std::filesystem::path& layoutFile,std::string& error);
    bool build(EditorSession& editor,const EditorKeymap& keys,const NativeInput& native,
               bool navigating,bool help,StudioFrame& frame,std::string& error);
    void discardInput();
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace novacore::editor
