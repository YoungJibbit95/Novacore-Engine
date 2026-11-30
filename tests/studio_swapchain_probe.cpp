#include "novacore/render/Renderer.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include <SDL3/SDL.h>
#include <array>
#include <cstdint>
#include <iostream>
#include <utility>

namespace {
using namespace novacore;

template<class Predicate>
bool pollUntil(platform::Window& window, platform::InputSystem& input, Predicate predicate) {
    for (int i = 0; i < 200; ++i) {
        window.pollEvents(input);
        if (predicate()) return true;
        SDL_Delay(10);
    }
    return false;
}

bool submitAtExtent(platform::Window& window, platform::InputSystem& input, render::Renderer& renderer,
                    const render::RenderFrameInfo& frame, int width, int height, bool requireRecreate) {
    auto* native = static_cast<SDL_Window*>(window.nativeHandle());
    const auto before = renderer.backendFrameStats();
    if (!SDL_SetWindowSize(native, width, height) || !SDL_SyncWindow(native)) return false;
    if (!pollUntil(window, input, [&] {
        int pixelsWide = 0, pixelsHigh = 0;
        return SDL_GetWindowSizeInPixels(native, &pixelsWide, &pixelsHigh) &&
            pixelsWide == width && pixelsHigh == height &&
            window.width() == width && window.height() == height;
    })) return false;

    for (int attempt = 0; attempt < 24; ++attempt) {
        window.pollEvents(input);
        renderer.beginFrame(frame);
        renderer.endFrame();
        const auto now = renderer.backendFrameStats();
        if (!renderer.isReady()) return false;
        if (now.swapchainReady && now.swapchainWidth == static_cast<std::uint32_t>(width) &&
            now.swapchainHeight == static_cast<std::uint32_t>(height) &&
            now.submittedFrames >= before.submittedFrames + 3 &&
            (!requireRecreate || now.swapchainRecreateCount > before.swapchainRecreateCount)) {
            std::cout << "Extent accepted " << width << 'x' << height
                      << " recreations=" << now.swapchainRecreateCount
                      << " frames=" << now.submittedFrames << '\n';
            return now.pipelineCreateFailureCount == 0;
        }
        SDL_Delay(10);
    }
    return false;
}
} // namespace

int main() {
    using namespace novacore;
    platform::Window window;
    platform::InputSystem input;
    render::Renderer renderer;
    if (!window.create({"Studio swapchain fixture", 640, 360, true}) || window.isHeadless() ||
        !renderer.create(window, {.preferVulkan = true, .requireVulkan = true}) ||
        renderer.backendName() != "vulkan-world") return 1;
    auto* native = static_cast<SDL_Window*>(window.nativeHandle());
    render::RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.sky.enabled = true;
    frame.bloomStrength = 0.15F;
    frame.worldBoxes.push_back({{0, 0, 3}, {0.5F, 0.5F, 0.5F}, {1, 1, 1, 1}});
    frame.debugRects.push_back({10, 10, 40, 20, {1, 0, 1, 1}});
    if (!submitAtExtent(window, input, renderer, frame, 640, 360, false)) return 2;
    for (const auto [width, height] : std::array{std::pair{800, 450}, std::pair{400, 300},
                                                 std::pair{960, 540}, std::pair{640, 360}}) {
        if (!submitAtExtent(window, input, renderer, frame, width, height, true)) return 3;
    }

    // Observe the actual window-manager minimize and restore states. Do not
    // acquire from the minimized surface: applications suspend their render loop.
    if (!SDL_MinimizeWindow(native) ||
        !pollUntil(window, input, [&] { return (SDL_GetWindowFlags(native) & SDL_WINDOW_MINIMIZED) != 0; })) return 4;
    if (!SDL_RestoreWindow(native) ||
        !pollUntil(window, input, [&] { return (SDL_GetWindowFlags(native) & SDL_WINDOW_MINIMIZED) == 0; })) return 5;
    if (!submitAtExtent(window, input, renderer, frame, 768, 432, true)) return 6;

    const auto end = renderer.backendFrameStats();
    renderer.shutdown();
    renderer.shutdown();
    if (renderer.isReady()) return 7;
    std::cout << "Studio swapchain contracts passed: recreations=" << end.swapchainRecreateCount
              << " frames=" << end.submittedFrames << '\n';
    return 0;
}
#else
int main() { return 77; }
#endif
