#include "novacore/render/Renderer.hpp"

#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    const bool reference = argc == 2 && std::string_view(argv[1]) == "--reference";
    if (argc != 1 && !reference) return 1;
    using namespace novacore;
    platform::Window window;
    render::Renderer renderer;
    if (!window.create({"World box visibility", 640, 360, true}) || window.isHeadless() ||
        !renderer.create(window, {.preferVulkan = true, .requireVulkan = true}) ||
        renderer.backendName() != "vulkan-world") return 2;

    render::RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.camera3D.position = {};
    frame.camera3D.verticalFovDegrees = 60.0F;
    frame.directionalShadows.enabled = true;
    frame.worldBoxFrustumCulling = !reference;
    frame.worldBoxes = {
        {{0, 0, 3}, {.5F, .5F, .5F}},       // In the view and light volumes.
        {{3.2F, 0, 3}, {.5F, .5F, .5F}},   // Straddles the camera's right edge.
        {{0, 0, -3}, {.5F, .5F, .5F}},      // Behind the eye, inside the light volume.
        {{100, 0, 3}, {.5F, .5F, .5F}},     // Outside both volumes.
    };
    for (int i = 0; i < 6; ++i) {
        renderer.beginFrame(frame);
        renderer.endFrame();
    }
    const auto stats = renderer.backendFrameStats();
    std::cout << "boxes=" << stats.lastWorldBoxCount << " color_draws=" << stats.lastWorldBoxDrawCount
              << " shadow_draws=" << stats.lastDirectionalShadowCasterDrawCount << '\n';
    const std::size_t expectedDraws = reference ? 4 : 2;
    if (stats.submittedFrames != 6 || stats.pipelineCreateFailureCount != 0 ||
        stats.lastWorldBoxCount != 4 || stats.lastWorldBoxDrawCount != expectedDraws ||
        !stats.directionalShadowsReady || stats.lastDirectionalShadowCasterDrawCount != 3) return 3;
    return 0;
}
