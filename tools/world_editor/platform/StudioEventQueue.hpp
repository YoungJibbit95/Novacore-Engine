#pragma once

#include <SDL3/SDL.h>
#include <array>
#include <mutex>
#include <vector>

namespace novacore::editor {

// Window still owns SDL_PollEvent. Observe only this window's UI events,
// deep-copy text and deliver to the ImGui backend on the editor thread.
class StudioEventQueue final {
public:
    explicit StudioEventQueue(SDL_Window* window);
    ~StudioEventQueue();
    StudioEventQueue(const StudioEventQueue&)=delete;
    StudioEventQueue& operator=(const StudioEventQueue&)=delete;
    [[nodiscard]] bool installed() const { return installed_; }
    [[nodiscard]] bool drain(bool acceptInput,std::vector<SDL_MouseButtonEvent>* leftButtons=nullptr);
    void discard();
private:
    struct Entry {
        SDL_Event event{};
        std::array<char,1024> text{};
    };
    static bool SDLCALL observe(void* user,SDL_Event* event);
    bool enqueue(const SDL_Event& event);
    SDL_WindowID windowId_{};
    bool installed_=false,overflow_=false;
    std::mutex mutex_;
    std::vector<Entry> pending_,draining_;
};

} // namespace novacore::editor
