#include "platform/EditorPlatform.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorKeymap.hpp"
#include "project/PlaytestLaunch.hpp"
#include "novacore/platform/Window.hpp"
#if NOVACORE_HAS_SDL3
#include <SDL3/SDL.h>
#endif
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <mutex>
#include <string>
#include <utility>

namespace novacore::editor {
using namespace world;
using math::Vec3;

NativeInput nativeInput(platform::Window& window,platform::InputSnapshot& keys) {
    NativeInput n;
    keys.beginFrame();
#if NOVACORE_HAS_SDL3
    auto* handle=static_cast<SDL_Window*>(window.nativeHandle());
    if (!handle) { keys.clear(); return n; }
    const auto flags=SDL_GetWindowFlags(handle);
    n.focused=(flags&SDL_WINDOW_INPUT_FOCUS)!=0;
    n.minimized=(flags&SDL_WINDOW_MINIMIZED)!=0;
    n.relative=SDL_GetWindowRelativeMouseMode(handle);
    int w=0,h=0,pw=0,ph=0;
    if (!SDL_GetWindowSize(handle,&w,&h) || !SDL_GetWindowSizeInPixels(handle,&pw,&ph)) {
        keys.clear(); return n;
    }
    n.width=static_cast<unsigned>(std::max(w,0)); n.height=static_cast<unsigned>(std::max(h,0));
    n.pixelWidth=static_cast<unsigned>(std::max(pw,0)); n.pixelHeight=static_cast<unsigned>(std::max(ph,0));
    const auto mouse=SDL_GetMouseState(&n.mouseX,&n.mouseY);
    n.left=(mouse&SDL_BUTTON_LMASK)!=0;
    if (!n.focused || n.minimized) { keys.clear(); return n; }

    // Sample actual held keys so a missed key-up during focus loss cannot
    // leave a stuck editor shortcut. Use logical letters (QWERTZ included).
    // The engine snapshot remains the source of per-frame mouse deltas and
    // short non-modifier taps delivered within one event poll.
    int count=0;
    const auto* keyboard=SDL_GetKeyboardState(&count);
    const auto down=[&](SDL_Scancode sc) {
        return keyboard && sc!=SDL_SCANCODE_UNKNOWN && static_cast<int>(sc)<count && keyboard[sc];
    };
    using K=platform::InputControlKind;
    constexpr auto device=platform::InputDeviceKind::KeyboardMouse;
    const auto& events=window.inputSnapshot();
    auto button=[&](unsigned code,bool held,bool shortTap=false) {
        const platform::InputControl control{K::KeyboardKey,static_cast<std::uint16_t>(code)};
        if (!held && shortTap && events.wasPressed(control) && events.wasReleased(control))
            keys.setButton(control,true,device);
        keys.setButton(control,held,device);
    };
    auto logical=[&](unsigned code,SDL_Keycode sdl,bool extra=false) {
        button(code,down(SDL_GetScancodeFromKey(sdl,nullptr))||extra,true);
    };
    for (unsigned i=0;i<26;++i) logical('A'+i,SDLK_A+i);
    for (unsigned i=0;i<10;++i) {
        const auto keypad=i==0?SDL_SCANCODE_KP_0:static_cast<SDL_Scancode>(SDL_SCANCODE_KP_1+i-1);
        logical('0'+i,SDLK_0+i,down(keypad));
    }
    logical(32,SDLK_SPACE); logical(13,SDLK_RETURN,down(SDL_SCANCODE_KP_ENTER));
    logical(8,SDLK_BACKSPACE); logical(keyEscape,SDLK_ESCAPE);
    logical(keyDelete,SDLK_DELETE); logical(keyF1,SDLK_F1);
    logical('.',SDLK_PERIOD,down(SDL_SCANCODE_KP_PERIOD));
    logical('-',SDLK_MINUS,down(SDL_SCANCODE_KP_MINUS));
    button(keyShift,down(SDL_SCANCODE_LSHIFT)||down(SDL_SCANCODE_RSHIFT));
    button(keyCtrl,down(SDL_SCANCODE_LCTRL)||down(SDL_SCANCODE_RCTRL));
    button(keyAlt,down(SDL_SCANCODE_LALT)||down(SDL_SCANCODE_RALT));
    button(keySuper,down(SDL_SCANCODE_LGUI)||down(SDL_SCANCODE_RGUI));
    keys.setButton({K::MouseButton,3},(mouse&SDL_BUTTON_RMASK)!=0,device);
    keys.setAxis({K::MouseAxis,0},events.axisValue({K::MouseAxis,0}),device);
    keys.setAxis({K::MouseAxis,1},events.axisValue({K::MouseAxis,1}),device);
#else
    (void)window; keys.clear();
#endif
    return n;
}

namespace {
#if NOVACORE_HAS_SDL3
// SDL's file dialog callback can run on another thread. Copy the result and
// apply it on the render thread; it must never mutate the document directly.
struct DialogMailbox {
    std::mutex mutex;
    FileRequest kind=FileRequest::None;
    bool complete=false;
    std::string path,error;
};
DialogMailbox& mailbox() {
    // Lifetime extends through SDL shutdown, including cancellation callbacks.
    static DialogMailbox box;
    return box;
}
void SDLCALL fileChosen(void*,const char* const* files,int) {
    auto& box=mailbox();
    std::lock_guard lock(box.mutex);
    if (!files) box.error=SDL_GetError();
    else if (files[0]) box.path=files[0];
    box.complete=true;
}
bool dialogBusy() {
    auto& box=mailbox();
    std::lock_guard lock(box.mutex);
    return box.kind!=FileRequest::None;
}
bool confirm(SDL_Window* window,const char* message,const char* accept) {
    const SDL_MessageBoxButtonData buttons[]={
        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT|SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT,0,"Cancel"},
        {0,1,accept}
    };
    SDL_MessageBoxData data{};
    data.flags=SDL_MESSAGEBOX_WARNING; data.window=window;
    data.title="NovaCore World Editor"; data.message=message;
    data.numbuttons=2; data.buttons=buttons;
    int chosen=0;
    return SDL_ShowMessageBox(&data,&chosen) && chosen==1;
}
void startDialog(FileRequest request,SDL_Window* window,bool projectMap) {
    auto& box=mailbox();
    {
        std::lock_guard lock(box.mutex);
        if (box.kind!=FileRequest::None) return;
        box.kind=request; box.complete=false; box.path.clear(); box.error.clear();
    }
    static const SDL_DialogFileFilter json{"World JSON","json"};
#ifdef NOVACORE_EDITOR_PROJECT_MAP
    static const SDL_DialogFileFilter open{"World and project maps","json;map"};
    static const SDL_DialogFileFilter project{"Project map","map"};
    const auto* save=projectMap?&project:&json;
#else
    (void)projectMap;
    static const auto open=json;
    const auto* save=&json;
#endif
    if (request==FileRequest::Open) SDL_ShowOpenFileDialog(fileChosen,nullptr,window,&open,1,nullptr,false);
    else SDL_ShowSaveFileDialog(fileChosen,nullptr,window,save,1,nullptr);
}
bool pumpDialog(EditorSession& editor,SDL_Window* window) {
    FileRequest kind;
    std::string path,error;
    {
        auto& box=mailbox();
        std::lock_guard lock(box.mutex);
        if (box.kind==FileRequest::None) return false;
        if (!box.complete) return true;
        kind=box.kind; path=std::move(box.path); error=std::move(box.error);
        box.kind=FileRequest::None; box.complete=false;
    }
    if (!error.empty()) { editor.status="FILE DIALOG: "+error; return true; }
    if (path.empty()) { editor.status="FILE DIALOG CANCELLED"; return true; }
    try {
        auto chosen=std::filesystem::path(std::u8string(path.begin(),path.end()));
        if (kind==FileRequest::Open) {
            if (editor.load(chosen)) editor.output=editor.projectMapSource?chosen:std::filesystem::path{};
        } else {
            if (editor.projectMapSource) {
                if (chosen.extension()!=".map") chosen += ".map";
            } else if (chosen.extension()!=".json") chosen += ".world.json";
            std::error_code ec;
            const bool exists=std::filesystem::exists(chosen,ec);
            if (ec) { editor.status="CANNOT INSPECT SAVE DESTINATION"; return true; }
            if (exists && !confirm(window,"Replace the selected existing map file?","Replace")) {
                editor.status="SAVE CANCELLED"; return true;
            }
            const auto previous=editor.output;
            editor.output=std::move(chosen);
            if (!editor.save()) editor.output=previous;
        }
    } catch(const std::filesystem::filesystem_error& e) { editor.status=e.what(); }
    return true;
}
std::string utf8Path(const std::filesystem::path& p) {
    const auto value=p.u8string();
    return {value.begin(),value.end()};
}
void processRequest(EditorSession& editor,SDL_Window* window,SDL_Process*& game) {
    const auto request=std::exchange(editor.request,FileRequest::None);
    if (request==FileRequest::None) return;
    if (request==FileRequest::Open || request==FileRequest::SaveAs) {
        if (request==FileRequest::Open && editor.dirty &&
            !confirm(window,"This map has unsaved edits. Discard them and open another map?","Discard")) {
            editor.status="OPEN CANCELLED"; return;
        }
        startDialog(request,window,editor.projectMapSource.has_value()); return;
    }
    if (game) { editor.status="PLAYTEST ALREADY RUNNING"; return; }
    std::string error;
    const auto launch=preparePlaytest(editor.game,editor.source,editor.dirty,error);
    if (!launch) { editor.status=std::move(error); return; }
    const auto exe=utf8Path(launch->executable), filename=utf8Path(launch->map);
    const char* args[]={exe.c_str(),"--map",filename.c_str(),nullptr};
    const auto properties=SDL_CreateProperties();
    if (properties&&SDL_SetPointerProperty(properties,SDL_PROP_PROCESS_CREATE_ARGS_POINTER,args)&&
        SDL_SetNumberProperty(properties,SDL_PROP_PROCESS_CREATE_STDERR_NUMBER,SDL_PROCESS_STDIO_APP))
        game=SDL_CreateProcessWithProperties(properties);
    editor.status=game?"PLAYTEST STARTED":std::string("PLAYTEST LAUNCH FAILED: ")+SDL_GetError();
    SDL_DestroyProperties(properties);
}
void readPlaytestError(SDL_Process* game,std::string& tail) {
    auto* stream=static_cast<SDL_IOStream*>(SDL_GetPointerProperty(
        SDL_GetProcessProperties(game),SDL_PROP_PROCESS_STDERR_POINTER,nullptr));
    if (!stream) return;
    char bytes[1024];
    for (unsigned i=0;i<16;++i) {
        const auto count=SDL_ReadIO(stream,bytes,sizeof(bytes));
        if (!count) break;
        std::cerr.write(bytes,static_cast<std::streamsize>(count));
        tail.append(bytes,count);
        if (tail.size()>2048) tail.erase(0,tail.size()-2048);
    }
}
#endif
} // namespace

NativeServices::NativeServices(platform::Window& window):window_(window) {
#if NOVACORE_HAS_SDL3
    (void)SDL_SetWindowMinimumSize(static_cast<SDL_Window*>(window_.nativeHandle()),960,540);
#endif
}
NativeServices::~NativeServices() {
#if NOVACORE_HAS_SDL3
    if (game_) SDL_DestroyProcess(game_);
#endif
}
bool NativeServices::mayClose(EditorSession& editor,bool unsavedTake) {
#if NOVACORE_HAS_SDL3
    if (dialogBusy()) return false;
    if (!editor.dirty && !unsavedTake) return true;
    const char* message=unsavedTake?
        (editor.dirty?"Discard unsaved map and animation take edits and close?":
                      "Discard the unsaved animation take and close?"):
        "This map has unsaved edits. Discard them and close?";
    if (confirm(static_cast<SDL_Window*>(window_.nativeHandle()),message,"Discard")) return true;
    editor.status="CLOSE CANCELLED";
#else
    (void)unsavedTake;
    (void)editor;
    return true;
#endif
    return false;
}
bool NativeServices::poll(EditorSession& editor) {
#if NOVACORE_HAS_SDL3
    const bool blocked=pumpDialog(editor,static_cast<SDL_Window*>(window_.nativeHandle()));
    if (game_) {
        readPlaytestError(game_,gameError_);
        int exitCode=0;
        if (SDL_WaitProcess(game_,false,&exitCode)) {
            readPlaytestError(game_,gameError_);
            SDL_DestroyProcess(game_); game_=nullptr;
            editor.status="PLAYTEST EXIT CODE "+std::to_string(exitCode);
            if (exitCode!=0) {
                const auto end=gameError_.find_last_not_of("\r\n");
                if (end!=std::string::npos) {
                    gameError_.resize(end+1);
                    editor.status+=" | "+gameError_.substr(gameError_.find_last_of("\r\n")+1);
                }
            }
            gameError_.clear();
            std::cout<<"NOVACORE_PLAYTEST_EXIT code="<<exitCode<<'\n'<<std::flush;
        }
    }
    return blocked;
#else
    (void)editor;
    return false;
#endif
}
void NativeServices::dispatch(EditorSession& editor) {
#if NOVACORE_HAS_SDL3
    if (editor.request!=FileRequest::None)
        processRequest(editor,static_cast<SDL_Window*>(window_.nativeHandle()),game_);
#else
    (void)editor;
#endif
}

} // namespace novacore::editor
