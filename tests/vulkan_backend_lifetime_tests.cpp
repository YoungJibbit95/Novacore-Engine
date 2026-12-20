#include "../engine/src/render/vulkan/backend/VulkanBackend.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <string_view>
#include <utility>

using novacore::render::VulkanBackend;

namespace {
constexpr std::array<float, 4> clearColor{0.03F, 0.04F, 0.06F, 1.0F};

bool testEmptyMoves() {
    VulkanBackend first;
    VulkanBackend second(std::move(first));
    first.shutdown();
    second.shutdown();
    VulkanBackend third;
    third = std::move(second);
    second.shutdown();
    third.shutdown();
    third.shutdown();
    return !third.ready();
}

bool submitFrame(VulkanBackend& backend, novacore::platform::Window& window) {
    novacore::platform::InputSystem input;
    novacore::render::RenderFrameInfo frame;
    frame.clearColor = clearColor;
    frame.camera3D.enabled = true;
    frame.antiAliasing = novacore::render::RenderAntiAliasing::Fxaa;
    frame.bloomStrength = 0.1F;
    frame.gtaoStrength = 0.6F;
    frame.worldBoxes.push_back({{0, 0, 3}, {0.5F, 0.5F, 0.5F}, {1, 1, 1, 1}});
    const auto before = backend.frameStats().submittedFrames;
    window.pollEvents(input);
    backend.beginFrame(frame);
    backend.endFrame();
    const auto after = backend.frameStats();
    if (after.submittedFrames <= before || !after.fxaaRequested ||
        (after.fxaaActive && !after.fxaaSupported)) return false;
    if (std::getenv("NOVACORE_TEST_REQUIRE_GTAO") && !after.gtaoActive) return false;
    frame.menuBackdropBlur = 0.8F;
    frame.debugRects = {{35, 40, 100, 25, {0.4F, 0.8F, 0.1F, 0.9F}, novacore::render::UiSurface::Glow},
        {35, 45, 80, 14, {0, 0.1F, 0, 1}, novacore::render::UiSurface::HorizontalGradient, {0.3F, 0.8F, 0.1F, 1}}};
    window.pollEvents(input);
    backend.beginFrame(frame);
    backend.endFrame();
    const auto menu = backend.frameStats();
    if (menu.submittedFrames <= after.submittedFrames || menu.fxaaActive ||
        (after.fxaaActive && !menu.menuBackdropBlurActive)) return false;
    frame.menuBackdropBlur = 0;
    frame.gtaoStrength = 0;
    frame.antiAliasing = novacore::render::RenderAntiAliasing::Off;
    window.pollEvents(input);
    backend.beginFrame(frame);
    backend.endFrame();
    const auto disabled = backend.frameStats();
    return disabled.submittedFrames > menu.submittedFrames && !disabled.menuBackdropBlurActive &&
        !disabled.fxaaRequested && !disabled.fxaaActive && !disabled.gtaoActive;
}

bool testNativeLifetime() {
    novacore::platform::Window window;
    if (!window.create({"Vulkan device lifecycle fixture", 640, 360, true}) || window.isHeadless()) {
        std::cerr << "Native window creation failed\n";
        return false;
    }
    for (int cycle = 0; cycle < 3; ++cycle) {
        VulkanBackend original;
        if (!original.create(window, {.clearColor = clearColor, .materialAnisotropy = 1}) || !submitFrame(original, window) ||
            original.frameStats().materialAnisotropyEnabled != 1.F) return false;
        VulkanBackend active(std::move(original));
        original.shutdown();
        if (!active.ready() || !submitFrame(active, window)) return false;

        // Replacing a live backend must retire its GPU children before destroying
        // its device. The empty source leaves a reusable, initialized CPU object.
        VulkanBackend empty;
        active = std::move(empty);
        empty.shutdown();
        if (active.ready()) return false;
        if (!active.create(window, {.clearColor = clearColor}) || !submitFrame(active, window)) return false;
        const auto stats = active.frameStats();
        if (stats.materialAnisotropyEnabled != std::min(stats.materialAnisotropySupported, 4.F)) return false;
        active.shutdown();
        active.shutdown();
        if (active.ready()) return false;
    }
    return true;
}
} // namespace

int main(int argc, char** argv) {
    if (!testEmptyMoves()) return EXIT_FAILURE;
    if (argc == 2 && std::string_view(argv[1]) == "--native") {
        if (!testNativeLifetime()) return EXIT_FAILURE;
        std::cout << "Vulkan native lifecycle contracts passed\n";
    } else if (argc != 1) {
        return EXIT_FAILURE;
    }
    std::cout << "Vulkan backend move/shutdown contracts passed\n";
    return EXIT_SUCCESS;
}
