#include "platform/StudioEventQueue.hpp"
#include "imgui_impl_sdl3.h"
#include <algorithm>
#include <cstring>

namespace novacore::editor {
namespace {
constexpr std::size_t limit=2048;
SDL_WindowID owner(const SDL_Event& e) {
    switch(e.type) {
    case SDL_EVENT_KEY_DOWN: case SDL_EVENT_KEY_UP: return e.key.windowID;
    case SDL_EVENT_MOUSE_MOTION: return e.motion.windowID;
    case SDL_EVENT_MOUSE_BUTTON_DOWN: case SDL_EVENT_MOUSE_BUTTON_UP: return e.button.windowID;
    case SDL_EVENT_MOUSE_WHEEL: return e.wheel.windowID;
    case SDL_EVENT_TEXT_INPUT: return e.text.windowID;
    case SDL_EVENT_WINDOW_FOCUS_GAINED: case SDL_EVENT_WINDOW_FOCUS_LOST:
    case SDL_EVENT_WINDOW_MOUSE_ENTER: case SDL_EVENT_WINDOW_MOUSE_LEAVE:
    case SDL_EVENT_WINDOW_MOVED: case SDL_EVENT_WINDOW_RESIZED: return e.window.windowID;
    default: return 0;
    }
}
}
StudioEventQueue::StudioEventQueue(SDL_Window* window):windowId_(SDL_GetWindowID(window)) {
    pending_.reserve(limit); draining_.reserve(limit);
    installed_=windowId_!=0&&SDL_AddEventWatch(observe,this);
}
StudioEventQueue::~StudioEventQueue() {
    if (installed_) SDL_RemoveEventWatch(observe,this);
}
bool SDLCALL StudioEventQueue::observe(void* user,SDL_Event* event) {
    // Never filter events from the engine queue, even on overflow.
    if (event) (void)static_cast<StudioEventQueue*>(user)->enqueue(*event);
    return true;
}
bool StudioEventQueue::enqueue(const SDL_Event& e) {
    if (owner(e)!=windowId_) return true;
    std::lock_guard lock(mutex_);
    if (overflow_) return false;
    if (e.type==SDL_EVENT_MOUSE_MOTION&&!pending_.empty()&&
        pending_.back().event.type==SDL_EVENT_MOUSE_MOTION) {
        pending_.back().event=e;
        return true; // ImGui uses absolute mouse position, not relative delta.
    }
    if (pending_.size()>=limit) { overflow_=true; return false; }
    Entry entry;
    entry.event=e;
    if (e.type==SDL_EVENT_TEXT_INPUT) {
        if (!e.text.text) return true;
        const auto n=SDL_strnlen(e.text.text,entry.text.size());
        if (n>=entry.text.size()) { overflow_=true; return false; }
        std::memcpy(entry.text.data(),e.text.text,n+1);
        entry.event.text.text=nullptr;
    }
    pending_.push_back(entry);
    return true;
}
bool StudioEventQueue::drain(bool acceptInput,std::vector<SDL_MouseButtonEvent>* leftButtons) {
    {
        std::lock_guard lock(mutex_);
        if (overflow_) { pending_.clear(); overflow_=false; return false; }
        pending_.swap(draining_);
    }
    for (auto& e:draining_) {
        if (acceptInput&&leftButtons&&
            (e.event.type==SDL_EVENT_MOUSE_BUTTON_DOWN||e.event.type==SDL_EVENT_MOUSE_BUTTON_UP)&&
            e.event.button.button==SDL_BUTTON_LEFT)
            leftButtons->push_back(e.event.button);
        if (e.event.type==SDL_EVENT_TEXT_INPUT) e.event.text.text=e.text.data();
        // Backend tracks button/focus state even when ImGui is not accepting
        // editor gestures. Do not forward stale characters to a text widget.
        if (acceptInput||e.event.type!=SDL_EVENT_TEXT_INPUT)
            (void)ImGui_ImplSDL3_ProcessEvent(&e.event);
    }
    draining_.clear();
    return true;
}
void StudioEventQueue::discard() {
    std::lock_guard lock(mutex_);
    pending_.clear(); overflow_=false;
}
} // namespace novacore::editor
