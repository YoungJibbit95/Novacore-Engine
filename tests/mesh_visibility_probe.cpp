#include "novacore/render/Renderer.hpp"
#include "fixtures/mesh_hiz_scene.hpp"

#include <array>
#include <cstddef>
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

// The mode selects the fixture and expectations. The caller must independently
// select the matching module via the shader directory and NOVACORE_DENSE_CULL.
int checkHiZ(novacore::render::Renderer& renderer, std::string_view mode) {
    using namespace mesh_hiz_fixture;
    const bool dense = mode == "--hiz-dense";
    const bool refined = dense || mode == "--hiz-refined";
    novacore::assets::GltfMeshData data;
    addTriangle(data, 0);
    const auto mesh = renderer.registerMeshResource("hiz-coverage", data);
    const auto actor = renderer.registerMeshResource("hiz-actor", data, novacore::render::MeshResourceUsage::DynamicVertices);
    data.primitives.front().materialIndex = 0;
    data.materials.emplace_back().alphaMode = "MASK";
    const auto mask = renderer.registerMeshResource("hiz-mask", data);
    data.materials.front().alphaMode = "BLEND";
    const auto blend = renderer.registerMeshResource("hiz-blend", data);
    if (!mesh.isValid() || !actor.isValid() || !mask.isValid() || !blend.isValid()) return 20;
    std::array<bool, sequence.size()> seen{};
    for (std::size_t i = 0; i < sequence.size() + 4; ++i) {
        const auto submitted = i < sequence.size() ? sequence[i] : Scene::Empty;
        auto frame = makeFrame(submitted, mesh);
        if (batch(submitted)) {
            // Of 131 opaque meshes, 33 lie in front of the wall. Keep the
            // alternating control. For dense, place all 33 in workgroup two
            // as a single run spanning the two 32-bit visibility masks.
            // The final three draws behind it must never use Hi-Z.
            const auto target = frame.worldMeshes.front();
            frame.worldMeshes.assign(131, target);
            for (std::size_t j = 0; j < 33; ++j)
                frame.worldMeshes[dense ? 64 + j : 65 + 2 * j].position.z = 4.F;
            for (const auto excluded : {actor, mask, blend}) {
                frame.worldMeshes.push_back(target);
                frame.worldMeshes.back().mesh = excluded;
            }
        }
        renderer.beginFrame(frame);
        renderer.endFrame();
        const auto stats = renderer.backendFrameStats();
        if (stats.pipelineCreateFailureCount || stats.submittedFrames != i + 1 ||
            stats.lastGpuDrivenMeshDrawCount != frame.worldMeshes.size() || stats.lastGpuDrivenShadowMeshDrawCount) return 21;
        const auto completed = stats.completedGpuMeshFrame;
        if (!completed || completed > sequence.size()) continue;
        if (completed >= stats.submittedFrames || seen[completed - 1]) return 22;
        seen[completed - 1] = true;
        const auto scene = sequence[completed - 1];
        const unsigned expected = hidden(scene, refined) ? (batch(scene) ? 98U : 1U) : 0U;
        const bool noCount = scene == Scene::LowNoCount || scene == Scene::BatchLowNoCount;
        // The dense shader drops 98 hidden commands and joins 33 visible
        // instances into one. Falling back to either normal module must fail.
        const auto joined = dense && batch(scene) ? 32U : 0U;
        const auto expectedCompacted = noCount ? 0U : expected + joined;
        std::cout << "completed=" << completed << " expected=" << expected
                  << " hidden=" << stats.completedGpuMeshOcclusionRejects
                  << " compacted=" << stats.completedGpuMeshCompactedDraws
                  << " indices=" << stats.completedGpuMeshRejectedIndices << '\n';
        if (!stats.completedGpuMeshCalls || stats.completedGpuMeshCalls > (batch(scene) ? 134U : 1U) ||
            stats.completedGpuMeshOcclusionRejects != expected ||
            stats.completedGpuMeshRejectedDraws != expected || stats.completedGpuMeshRejectedIndices != 3 * expected ||
            ((dense || stats.completedGpuMeshCompactedDraws) && stats.completedGpuMeshCompactedDraws != expectedCompacted))
            return 23;
    }
    for (const bool retired : seen) if (!retired) return 24;
    if (dense) std::cout << "Dense Hi-Z and instance compaction passed\n";
    return 0;
}
} // namespace

// Compare all frames on one Vulkan device with --reference and --gpu.
// The asset as a whole intersects the frustum, only the second primitive is outside.
int main(int argc, char** argv) {
    using namespace novacore;
    if (argc != 2) return 1;
    const auto mode = std::string_view(argv[1]);
    const bool gpu = mode == "--gpu";
    const bool hiZ = mode == "--hiz-control" || mode == "--hiz-refined" || mode == "--hiz-dense";
    if (!gpu && mode != "--reference" && !hiZ) return 1;
    platform::Window window;
    render::Renderer renderer;
    if (!window.create({"Mesh visibility", 640, 360, true}) || window.isHeadless() ||
        !renderer.create(window, {.preferVulkan = true, .requireVulkan = true}) ||
        renderer.backendName() != "vulkan-world") return 2;
    if (hiZ) return checkHiZ(renderer, mode);

    assets::GltfMeshData split, moving, repeated;
    addTriangle(split, 0);
    addTriangle(split, 1000);
    addTriangle(moving, 0);
    addTriangle(repeated, 0);
    const auto scene = renderer.registerMeshResource("split", split);
    const auto actor = renderer.registerMeshResource("moving", moving, render::MeshResourceUsage::DynamicVertices);
    const auto triangle = renderer.registerMeshResource("repeated", repeated);
    if (!scene.isValid() || !actor.isValid() || !triangle.isValid()) return 3;
    render::RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.camera3D.position = {};
    frame.camera3D.verticalFovDegrees = 60.0F;
    frame.gpuTimingEnabled = true;
    frame.gpuDrivenMeshes = gpu;
    frame.gpuMeshMultiDraw = frame.gpuMeshCompaction = frame.gpuMeshHiZ = gpu;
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

    // Cross multiple compute workgroups with a partial tail. Alternating
    // visible and hidden transforms expose a bad remap of firstInstance.
    for (unsigned i = 0; i < 131; ++i) {
        auto& copy = frame.worldMeshes.emplace_back();
        copy.mesh = triangle;
        const auto row = static_cast<float>(i / 3) / 44.0F;
        copy.position = {(static_cast<float>(i % 3) - 1) * 5, (row - 0.5F) * 3, 10};
        copy.scale = {0.4F, 0.16F, 1};
        copy.color = {row, 0.8F, 1 - row, 1};
        copy.castsShadow = false;
    }

    unsigned unculledFrames = 0;
    unsigned culledFrames = 0;
    bool occluded = false;
    bool revealed = false;
    for (unsigned index = 0; index < 12; ++index) {
        frame.worldMeshFrustumCulling = index >= 2;
        frame.directionalShadows.enabled = index >= 4;
        frame.worldBoxes.clear();
        if (index >= 4 && index < 8) {
            frame.worldBoxes.push_back({{0, 0, 5}, {1.5F, 1.5F, 0.1F}});
        }
        moving.primitives[0].positions[2].x = 0.04F * static_cast<float>(index);
        if (!renderer.updateMeshResourceVertices(actor, moving)) return 4;
        renderer.beginFrame(frame);
        renderer.endFrame();
        const auto stats = renderer.backendFrameStats();
        std::cout << "frame=" << stats.submittedFrames << " color=" << stats.lastGpuDrivenMeshDrawCount
                  << " shadow=" << stats.lastGpuDrivenShadowMeshDrawCount
                  << " completed=" << stats.completedGpuMeshFrame
                  << " calls=" << stats.completedGpuMeshCalls
                  << " compacted=" << stats.completedGpuMeshCompactedDraws
                  << " hidden=" << stats.completedGpuMeshOcclusionRejects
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
            if (!stats.completedGpuMeshCalls ||
                stats.completedGpuMeshCompactedDraws > stats.completedGpuMeshRejectedDraws ||
                stats.completedGpuMeshOcclusionRejects > stats.completedGpuMeshRejectedDraws) return 14;
            if (stats.completedGpuMeshFrame >= 5 && stats.completedGpuMeshFrame <= 8) {
                occluded |= stats.completedGpuMeshOcclusionRejects > 0;
            } else {
                if (stats.completedGpuMeshOcclusionRejects) return 15;
                revealed |= stats.completedGpuMeshFrame > 8;
            }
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
    if (gpu && (unculledFrames != 2 || culledFrames != 2 || !occluded || !revealed)) return 12;
    frame.gpuDrivenMeshes = false;
    for (unsigned i = 0; i < 4; ++i) {
        renderer.beginFrame(frame);
        renderer.endFrame();
    }
    const auto retired = renderer.backendFrameStats();
    return retired.completedGpuMeshFrame || retired.completedGpuMeshRejectedIndices ||
        retired.completedGpuMeshRejectedDraws || retired.lastGpuDrivenMeshDrawCount ||
        retired.completedGpuMeshCalls || retired.completedGpuMeshOcclusionRejects ||
        retired.completedGpuMeshCompactedDraws ? 13 : 0;
}
