#pragma once
#include <string>
#include <memory>
#include <filesystem>

struct SDL_Process;
namespace novacore::platform { class Window; class InputSnapshot; }
namespace novacore::editor {
struct EditorSession;

struct NativeInput {
    bool focused=false, minimized=false, left=false, relative=false;
    unsigned width=0,height=0,pixelWidth=0,pixelHeight=0;
    float mouseX=0,mouseY=0;
};

NativeInput nativeInput(platform::Window& window,platform::InputSnapshot& keys);

// Native file dialogs and game subprocess are owned here. Destroy before
// destroying the window; only the render thread applies document changes.
class NativeServices final {
public:
    explicit NativeServices(platform::Window& window);
    ~NativeServices();
    NativeServices(const NativeServices&)=delete;
    NativeServices& operator=(const NativeServices&)=delete;
    bool mayClose(EditorSession& editor,bool unsavedTake=false);
    bool poll(EditorSession& editor);
    void dispatch(EditorSession& editor);
    // The Studio catalog actually opened for World. Omit for a catalog-free editor.
    void bindPlaytestCatalog(std::filesystem::path path,std::string bytes);
private:
    platform::Window& window_;
    SDL_Process* game_=nullptr;
    std::string gameError_;
    std::filesystem::path manifest_;
    std::string manifestBytes_;
    std::unique_ptr<struct PlaytestCheck> check_;
};
} // namespace novacore::editor
