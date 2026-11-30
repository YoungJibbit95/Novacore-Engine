#pragma once

struct SDL_Process;
namespace novacore::platform { class Window; }
namespace novacore::editor {
struct EditorSession;

struct NativeInput {
    bool focused=false, minimized=false, left=false, right=false;
    unsigned width=0,height=0,pixelWidth=0,pixelHeight=0;
    float mouseX=0,mouseY=0,forward=0,strafe=0,vertical=0;
};

NativeInput nativeInput(platform::Window& window);

// Native file dialogs and game subprocess are owned here. Destroy before
// destroying the window; only the render thread applies document changes.
class NativeServices final {
public:
    explicit NativeServices(platform::Window& window);
    ~NativeServices();
    NativeServices(const NativeServices&)=delete;
    NativeServices& operator=(const NativeServices&)=delete;
    bool mayClose(EditorSession& editor);
    bool poll(EditorSession& editor);
    void dispatch(EditorSession& editor);
private:
    platform::Window& window_;
    SDL_Process* game_=nullptr;
};
} // namespace novacore::editor
