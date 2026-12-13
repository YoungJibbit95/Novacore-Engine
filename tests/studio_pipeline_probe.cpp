#include "novacore/render/Renderer.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <memory>
#include <vector>

using namespace novacore;

int main() {
    platform::Window window;
    render::Renderer renderer;
    render::RendererCreateInfo settings{.preferVulkan = true, .requireVulkan = true};
    // The pixel replay also compiles this probe against the previous engine.
#if defined(NOVACORE_RENDER_HAS_MATERIAL_ANISOTROPY)
    settings.materialAnisotropy = 16;
#endif
    if (!window.create({"Studio pipeline fixture", 640, 360, true}) || window.isHeadless() ||
        !renderer.create(window, settings) ||
        renderer.backendName() != "vulkan-world" || !renderer.supportsGpuSkinning()) return 1;

    assets::GltfMeshData source;
    auto& triangle = source.primitives.emplace_back();
    triangle.materialIndex = 0;
    triangle.positions = {{0.20F, -0.65F, 3.0F}, {1.65F, -0.65F, 3.0F}, {0.92F, 0.75F, 3.0F}};
    triangle.normals.assign(3, {0, 1, 0});
    triangle.texcoords = {{0, 0}, {1, 0}, {0.5F, 1}};
    triangle.indices = {0, 1, 2};
    triangle.skinIndex = 0;
    triangle.joints.assign(3, {0, 0, 0, 0});
    triangle.weights.assign(3, {1, 0, 0, 0});
    auto& material = source.materials.emplace_back();
    material.baseColorTextureIndex = 0;
    material.emissiveFactor = {1.0F, 0.10F, 0.15F};
    source.textures.emplace_back().imageIndex = 0;
    auto& png = source.images.emplace_back();
    png.mimeType = "image/png";
    // Repeat the original opaque sRGB texel (64,128,224) over a 2x2 image to exercise mip filtering.
    png.encodedBytes = std::make_shared<const std::vector<std::uint8_t>>(std::initializer_list<std::uint8_t>{
        137,80,78,71,13,10,26,10,0,0,0,13,73,72,68,82,0,0,0,2,0,0,0,2,8,6,0,0,0,114,182,13,36,
        0,0,0,17,73,68,65,84,120,156,99,112,104,120,240,31,132,25,96,12,0,89,52,10,125,155,17,159,
        193,0,0,0,0,73,69,78,68,174,66,96,130});

    const auto mesh = renderer.registerMeshResource("inspection-triangle", source, render::MeshResourceUsage::DynamicVertices);
    if (!mesh.isValid()) return 2;
    render::RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.sky.enabled = true;
    frame.lighting.contactShadowsEnabled = true;
    frame.contactShadows.push_back({{0.0F, -0.45F, 3.0F}, -0.65F, {0.4F, 0.3F}, 0.2F, 0.65F, 0.7F});
    frame.lightImpulses.push_back({{0.0F, 0.15F, 2.5F}, {0.15F, 0.10F}, {1.0F, 0.4F, 0.1F, 0.5F}, render::RenderMeshLayer::World});
    frame.lightImpulses.push_back({{0.0F, 0.0F, 0.5F}, {0.02F, 0.02F}, {0.1F, 0.4F, 1.0F, 0.4F}, render::RenderMeshLayer::ViewModel});
    // The wrong layer and zero-sized impulse must remain filtered.
    frame.lightImpulses.push_back({{0.0F, 0.0F, 2.0F}, {0.0F, 0.02F}, {1.0F, 1.0F, 1.0F, 1.0F}, render::RenderMeshLayer::World});
    frame.gpuTimingEnabled = true;
    frame.cpuTimingEnabled = true;
    frame.camera3D.position = {};
    frame.camera3D.verticalFovDegrees = 60;
    frame.worldBoxes.push_back({{-0.95F, 0, 3.0F}, {0.54F, 0.56F, 0.20F}, {0.8F, 0.22F, 0.04F, 1}});
    auto& draw = frame.worldMeshes.emplace_back();
    draw.mesh = mesh;
    draw.color = {1, 1, 1, 1};
    // The same resident geometry is drawn through both layers; viewmodel uses
    // its own projection and depth reset, but never duplicates mesh ownership.
    auto viewModel = draw;
    viewModel.layer = render::RenderMeshLayer::ViewModel;
    viewModel.position = {-0.5F, 0.0F, -1.0F};
    viewModel.castsShadow = false;
    frame.worldMeshes.push_back(viewModel);
    frame.debugRects.push_back({12, 12, 32, 16, {1, 0, 1, 1}});
    frame.debugLines.push_back({12, 36, 96, 36, {0, 1, 1, 1}});
    frame.debugTexts.push_back({12, 44, 2, {1, 1, 1, 1}, "B5 UI 012:+%"});
    // First upload the bind geometry and establish the no-bloom pipeline state.
    renderer.beginFrame(frame);
    renderer.endFrame();
    const auto initial = renderer.backendFrameStats();
    if (initial.submittedFrames == 0 || renderer.meshResourceStats().residentResources == 0) return 4;

    std::array<animation::Mat4, 1> palette{};
    palette[0].values = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    if (!renderer.updateSkinnedMeshResource(mesh, 0, palette)) return 5;
    frame.bloomStrength = 0.15F;
    frame.bloomThreshold = 0.6F;
    bool dispatched = false;
    using enum render::RenderDebugView;
    constexpr std::array phases{Lit, Lit, WorldNormals, BaseColor, Lit, BaseColor, WorldNormals, Lit};
    for (std::size_t index = 0; index < phases.size() * 4; ++index) {
        const auto phase = index / 4;
        frame.debugView = phases[phase];
        frame.materialTexturesEnabled = phase != 5 && phase != 6;
        frame.directionalShadows.enabled = frame.materialTexturesEnabled;
        renderer.beginFrame(frame);
        renderer.endFrame();
        const auto current = renderer.backendFrameStats();
        dispatched = dispatched || (current.lastGpuSkinningDispatchCount > 0 && current.lastGpuSkinnedVertexCount == 3);
        if (index % 4 == 3) {
            const auto stats = renderer.backendFrameStats();
#if defined(NOVACORE_RENDER_HAS_MATERIAL_ANISOTROPY)
            const auto enabled = std::min(stats.materialAnisotropySupported, 16.F);
            const auto expected = frame.materialTexturesEnabled && enabled > 1.F ? stats.lastMaterialTextureDrawCount : 0U;
            if (stats.materialAnisotropySupported < 1.F || stats.materialAnisotropyEnabled != enabled ||
                stats.lastMaterialAnisotropicDrawCount != expected) return 7;
#endif
            std::cout << index << ' ' << static_cast<int>(frame.debugView) << ' '
                      << stats.lastMaterialTextureDrawCount << ' ' << stats.lastWorldBoxCount << '\n';
            if (!stats.swapchainReady || !stats.lastWorldBoxCount || stats.lastWorldMeshCount != 2 || stats.worldMeshVisibility.indexedDraws == 0 ||
                stats.lastSkyDrawCount != 1 || stats.lastContactShadowCount != 1 ||
                stats.lastUiRectCount != 1 || stats.lastUiTextCount != 1 || stats.lastUiLineCount != 1 ||
                (frame.materialTexturesEnabled && stats.lastMaterialTextureDrawCount < 2) ||
                (frame.directionalShadows.enabled && !stats.directionalShadowsReady)) return 3;
        }
    }
    const auto end = renderer.backendFrameStats();
    if (!dispatched || end.pipelineCreateFailureCount != 0 || end.gpuSkinningFallbackCount != 0 ||
        end.pipelineCreateSuccessCount <= initial.pipelineCreateSuccessCount || end.submittedFrames < 33) return 6;
    std::cout << "Studio pipeline contracts passed: submitted=" << end.submittedFrames
              << " skinningBytes=" << end.gpuSkinningResidentBytes
              << " materialBytes=" << end.residentMaterialImageBytes
              << " pipelineSuccesses=" << end.pipelineCreateSuccessCount << '\n';
}
