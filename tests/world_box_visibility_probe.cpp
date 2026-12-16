#include "novacore/render/Renderer.hpp"

#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    const auto mode = argc == 2 ? std::string_view(argv[1]) : std::string_view{};
    const bool reference = mode == "--reference";
    const bool indirect = mode == "--gpu";
    const bool batches = indirect || mode == "--gpu-reference";
    if (argc != 1 && !reference && !batches) return 1;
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
    // The box behind the eye can cast onto visible receivers in this direction.
    frame.lighting.sunDirection = {0, 0.2F, -1};
    frame.worldBoxFrustumCulling = !reference;
    frame.gpuDrivenWorldBoxes = indirect;
    frame.worldBoxes = {
        {{0, 0, 3}, {.5F, .5F, .5F}},       // In the view and light volumes.
        {{3.2F, 0, 3}, {.5F, .5F, .5F}},   // Straddles the camera's right edge.
        {{0, 0, -3}, {.5F, .5F, .5F}},      // Behind the eye, inside the light volume.
        {{100, 0, 3}, {.5F, .5F, .5F}},     // Outside both volumes.
    };
    if (batches) {
        // Empty middle workgroup and a one-instance tail. Lanes 31/32
        // overlap exactly, so the first must keep the depth tie.
        auto offscreen = frame.worldBoxes.back();
        offscreen.castsShadow = false;
        frame.worldBoxes.resize(257, offscreen);
        auto& first = frame.worldBoxes[31];
        first.center = {-1.5F, 0, 3};
        first.color = {0.8F, 0.2F, 0.1F, 1.0F};
        first.receivesShadow = false;
        frame.worldBoxes[32] = first;
        frame.worldBoxes[32].color = {0.1F, 0.1F, 1.0F, 1.0F};
        frame.worldBoxes[127].center = {1.5F, 0, 3};
        frame.worldBoxes.back().center = {0, 1.25F, 3};
        frame.worldBoxes.back().color = {0.1F, 0.9F, 0.2F, 1.0F};
    }
    for (int i = 0; i < 6; ++i) {
        if (batches) {
            frame.directionalShadows.enabled = i >= 2;
            frame.worldBoxFrustumCulling = i >= 1;
        }
        renderer.beginFrame(frame);
        renderer.endFrame();
    }
    const auto stats = renderer.backendFrameStats();
    std::cout << "boxes=" << stats.lastWorldBoxCount << " color_draws=" << stats.lastWorldBoxDrawCount
              << " gpu_candidates=" << stats.lastGpuDrivenWorldBoxCount
              << " shadow_draws=" << stats.lastDirectionalShadowCasterDrawCount << '\n';
    const std::size_t expectedDraws = batches ? (indirect ? 3 : 6) : (reference ? 4 : 2);
    if (stats.submittedFrames != 6 || stats.pipelineCreateFailureCount != 0 ||
        stats.lastWorldBoxCount != frame.worldBoxes.size() || stats.lastWorldBoxDrawCount != expectedDraws ||
        stats.lastGpuDrivenWorldBoxCount != (indirect ? frame.worldBoxes.size() : 0) ||
        !stats.directionalShadowsReady || stats.lastDirectionalShadowCasterDrawCount != 3) return 3;
    return 0;
}
