#include "novacore/render/Renderer.hpp"

#include <iostream>
#include <string_view>

namespace {
void addTriangle(novacore::assets::GltfMeshData& mesh, float x) {
    auto& primitive = mesh.primitives.emplace_back();
    primitive.primitiveIndex = mesh.primitives.size() - 1;
    primitive.positions = {{x - 0.6F, -0.5F, 0}, {x + 0.6F, -0.5F, 0}, {x, 0.5F, 0}};
    primitive.indices = {0, 1, 2};
    primitive.normals.assign(3, {0, 0, -1});
}
} // namespace

// Compare all frames on one Vulkan device with --reference and --gpu.
// The asset as a whole intersects the frustum, only the second primitive is outside.
int main(int argc, char** argv) {
    using namespace novacore;
    if (argc != 2) return 1;
    const auto mode = std::string_view(argv[1]);
    const bool gpu = mode == "--gpu";
    if (!gpu && mode != "--reference") return 1;
    platform::Window window;
    render::Renderer renderer;
    if (!window.create({"Mesh visibility", 640, 360, true}) || window.isHeadless() ||
        !renderer.create(window, {.preferVulkan = true, .requireVulkan = true}) ||
        renderer.backendName() != "vulkan-world") return 2;

    assets::GltfMeshData split, moving;
    addTriangle(split, 0);
    addTriangle(split, 1000);
    addTriangle(moving, 0);
    const auto scene = renderer.registerMeshResource("split", split);
    const auto actor = renderer.registerMeshResource("moving", moving, render::MeshResourceUsage::DynamicVertices);
    if (!scene.isValid() || !actor.isValid()) return 3;
    render::RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.camera3D.position = {};
    frame.camera3D.verticalFovDegrees = 60.0F;
    frame.gpuTimingEnabled = true;
    frame.gpuDrivenMeshes = gpu;
    frame.worldMeshes.resize(3);
    auto& world = frame.worldMeshes[0];
    world.mesh = scene;
    world.position = {-1, 0, 3};
    world.color = {1, 0.25F, 0.1F, 1};
    auto& dynamic = frame.worldMeshes[1];
    dynamic.mesh = actor;
    dynamic.position = {0.4F, 0.25F, 3};
    dynamic.color = {0.2F, 0.6F, 1, 1};
    auto& overlay = frame.worldMeshes[2];
    overlay.mesh = actor;
    overlay.position = {0.25F, -0.35F, 1.5F};
    overlay.scale = {0.45F, 0.45F, 0.45F};
    overlay.layer = render::RenderMeshLayer::ViewModel;
    overlay.castsShadow = false;
    overlay.color = {0.15F, 1, 0.2F, 1};

    unsigned unculledFrames = 0;
    unsigned culledFrames = 0;
    for (unsigned index = 0; index < 12; ++index) {
        frame.worldMeshFrustumCulling = index >= 2;
        frame.directionalShadows.enabled = index >= 4;
        moving.primitives[0].positions[2].x = 0.04F * static_cast<float>(index);
        if (!renderer.updateMeshResourceVertices(actor, moving)) return 4;
        renderer.beginFrame(frame);
        renderer.endFrame();
        const auto stats = renderer.backendFrameStats();
        std::cout << "frame=" << stats.submittedFrames << " color=" << stats.lastGpuDrivenMeshDrawCount
                  << " shadow=" << stats.lastGpuDrivenShadowMeshDrawCount
                  << " completed=" << stats.completedGpuMeshFrame
                  << " rejected=" << stats.completedGpuMeshRejectedDraws
                  << " indices=" << stats.completedGpuMeshRejectedIndices << '\n';
        if (stats.pipelineCreateFailureCount || stats.submittedFrames != index + 1) return 5;
        if (index >= 6) {
            if (!stats.directionalShadowsReady || !stats.lastDirectionalShadowCasterDrawCount) return 6;
            if (gpu && (stats.lastGpuDrivenMeshDrawCount < 4 || !stats.lastGpuDrivenShadowMeshDrawCount)) return 7;
            if (!gpu && (stats.lastGpuDrivenMeshDrawCount || stats.lastGpuDrivenShadowMeshDrawCount)) return 8;
        }
        if (stats.completedGpuMeshFrame) {
            if (!gpu || stats.completedGpuMeshFrame >= stats.submittedFrames) return 9;
            // Before shadows are enabled, only the static world layer can reject anything.
            if (stats.completedGpuMeshFrame <= 2) {
                if (stats.completedGpuMeshRejectedIndices || stats.completedGpuMeshRejectedDraws) return 10;
                ++unculledFrames;
            } else if (stats.completedGpuMeshFrame <= 4) {
                if (stats.completedGpuMeshRejectedIndices != 3 || stats.completedGpuMeshRejectedDraws != 1) return 11;
                ++culledFrames;
            }
        }
    }
    if (gpu && (unculledFrames != 2 || culledFrames != 2)) return 12;
    frame.gpuDrivenMeshes = false;
    for (unsigned i = 0; i < 4; ++i) {
        renderer.beginFrame(frame);
        renderer.endFrame();
    }
    const auto retired = renderer.backendFrameStats();
    return retired.completedGpuMeshFrame || retired.completedGpuMeshRejectedIndices ||
        retired.completedGpuMeshRejectedDraws || retired.lastGpuDrivenMeshDrawCount ? 13 : 0;
}
