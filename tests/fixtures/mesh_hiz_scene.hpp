#pragma once

#include "novacore/render/Renderer.hpp"

#include <array>

namespace mesh_hiz_fixture {

// At 640x360 the guarded triangle spans cells [62,65] x [31,32].
// The low wall covers the two middle rows but not rows 30 and 33. A
// level-one max therefore fails on both sides, a level-zero query passes.
// The tall wall is a positive control for both. Revisit slots after cuts.
enum class Scene {
    Empty, Tall, Low, Gap, CameraCut, NearClip, InFront, AlphaWall, AlphaMesh, Disabled, LowNoCount,
    BatchTall, BatchLow, BatchLowNoCount
};
inline constexpr std::array sequence{
    Scene::Empty, Scene::Tall, Scene::Low, Scene::Gap, Scene::CameraCut, Scene::Low,
    Scene::NearClip, Scene::InFront, Scene::AlphaWall, Scene::AlphaMesh, Scene::Tall,
    Scene::LowNoCount, Scene::Disabled, Scene::BatchTall, Scene::BatchLow, Scene::BatchLowNoCount, Scene::Empty};

inline bool batch(Scene scene) {
    return scene == Scene::BatchTall || scene == Scene::BatchLow || scene == Scene::BatchLowNoCount;
}

inline bool lowWall(Scene scene) {
    return scene == Scene::Low || scene == Scene::LowNoCount || scene == Scene::BatchLow ||
           scene == Scene::BatchLowNoCount;
}

inline bool hidden(Scene scene, bool refined) {
    return scene == Scene::Tall || scene == Scene::BatchTall || (refined && lowWall(scene));
}

inline novacore::render::RenderFrameInfo makeFrame(Scene scene, novacore::render::MeshResourceHandle handle) {
    novacore::render::RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.camera3D.position = {0, scene == Scene::CameraCut ? .45F : 0.F, 0};
    frame.camera3D.verticalFovDegrees = 60.F;
    frame.directionalShadows.enabled = false;
    frame.gpuTimingEnabled = frame.gpuDrivenMeshes = frame.gpuMeshMultiDraw = true;
    frame.gpuMeshCompaction = scene != Scene::LowNoCount && scene != Scene::BatchLowNoCount;
    frame.gpuMeshHiZ = scene != Scene::Disabled;
    auto& target = frame.worldMeshes.emplace_back();
    target.mesh = handle;
    target.position = {0, 0, scene == Scene::InFront ? 4.F : 10.F};
    target.scale = {.4F, .2F, 1};
    target.color = {1, .1F, .1F, scene == Scene::AlphaMesh ? .5F : 1.F};
    target.castsShadow = false;
    if (scene == Scene::Empty) return frame;
    if (scene == Scene::Gap) {
        for (const float y : {-.35F, .35F})
            frame.worldBoxes.push_back({{0, y, 5}, {.4F, .28F, .1F}});
        return frame;
    }
    const bool low = lowWall(scene) || scene == Scene::CameraCut;
    frame.worldBoxes.push_back({{0, 0, scene == Scene::NearClip ? .1F : 5.F},
                                {.4F, low ? .14F : .45F, .1F}});
    if (scene == Scene::AlphaWall) frame.worldBoxes.front().color[3] = .5F;
    return frame;
}

} // namespace mesh_hiz_fixture
