#include "../engine/src/render/vulkan/passes/mesh/MeshLodHistory.hpp"
#include "../engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp"

#include <cmath>
#include <iostream>
#include <limits>

namespace {
using namespace novacore::render;
using namespace novacore::render::detail;
using enum GeometryLod;

int failures = 0;
void check(bool ok, const char* message) {
    if (!ok) {
        std::cerr << message << '\n';
        ++failures;
    }
}

constexpr CameraBounds sign{{}, {1, 0.3F, 0}, true};

// 1,000 display pixels wide with a unit focal length. Move a flat sign
// along the optical axis, with the same clip translation as TAA.
ScreenLodChoice project(float pixels, float jitter = 0) {
    auto clip = identity();
    clip.at(3, 2) = 1;
    clip.at(3, 3) = 1000 / pixels;
    for (int i = 0; i < 4; ++i) {
        clip.at(0, i) += jitter * clip.at(3, i);
        clip.at(1, i) -= jitter * clip.at(3, i);
    }
    return screenLodChoice(sign, clip, 1000, 1000);
}

void testTravel() {
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    RenderMesh3D mesh;
    mesh.mesh = {1, 1};
    MeshLodHistory history;
    std::uint64_t serial = 0;
    int flips = 0, stable = 0;
    auto previous = Full;
    auto step = [&](float pixels, GeometryLod expected) {
        history.beginWorld(frame, ++serial, 1000, 1000);
        const auto choice = project(pixels, serial % 2 ? 0.0007F : -0.0007F);
        const auto tier = history.select(mesh, choice);
        flips += previous != choice.target;
        previous = choice.target;
        stable += static_cast<int>(history.changed);
        check(tier == expected && tier <= choice.target, "wrong tier or delayed promotion");
        check(history.held == (tier != choice.target), "held instance counter");
    };
    for (int i = 0; i < 40; ++i) step(i % 2 ? 104.8F : 105.2F, Full);
    step(99.1F, Full);
    step(98.9F, Medium);
    for (int i = 0; i < 40; ++i) step(i % 2 ? 51.8F : 52.2F, Medium);
    step(49.1F, Medium);
    step(48.9F, Far);
    step(51.9F, Far);
    step(52.1F, Medium);
    step(104.9F, Medium);
    step(105.1F, Full);
    check(stable == 4 && flips == 80, "threshold oscillation was not eliminated");
    step(15, Far);
    step(140, Full);
    std::cout << "Threshold changes " << flips - 2 << " -> " << stable - 2 << '\n';
}

void testIdentityAndCuts() {
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    MeshLodHistory history;
    RenderMesh3D first;
    first.mesh = {19, 2};
    auto second = first;
    second.position.x = 2;
    history.beginWorld(frame, 0, 1000, 1000);
    check(history.select(first, project(110)) == Full && history.select(second, project(80)) == Medium,
          "shared handle must keep distinct placements");
    history.beginWorld(frame, 1, 1000, 1000);
    check(history.select(second, project(103)) == Medium && history.select(first, project(103)) == Full &&
          history.matches == 2 && history.held == 1, "submission reorder changed identity");
    auto different = first;
    different.scale.x = -1;
    check(history.select(different, project(103)) == Medium, "mirrored scale borrowed a tier");
    different = first;
    different.mesh.generation++;
    check(history.select(different, project(103)) == Medium, "recycled handle borrowed a tier");
    different = first;
    different.rollDegrees = 1;
    check(history.select(different, project(103)) == Medium, "rotation borrowed a tier");
    for (int i = 0; i < 100; ++i) {
        different.rollDegrees = static_cast<float>(i + 2);
        check(history.select(different, project(103)) == Medium, "collision borrowed a tier");
    }
    history.beginWorld(frame, 2, 1000, 1000);
    check(history.select(first, project(103)) == Full, "collision displaced a live entry");
    history.beginWorld(frame, 3, 1000, 1000);
    history.beginWorld(frame, 4, 1000, 1000);
    check(history.select(first, project(103)) == Medium && !history.matches, "invisible placement retained a tier");
    std::uint64_t serial = 4;
    const auto cut = [&](auto change) {
        history.beginWorld(frame, ++serial, 1000, 1000);
        check(history.select(first, project(110)) == Full, "cut preparation");
        auto altered = frame;
        std::uint32_t width = 1000;
        change(altered, width);
        history.beginWorld(altered, ++serial, width, 1000);
        check(history.select(first, project(103)) == Medium && !history.matches, "stale tier after cut");
    };
    cut([](auto& f, auto&) { f.camera3D.position.x += 3; });
    cut([](auto& f, auto&) { f.camera3D.yawDegrees += 90; });
    cut([](auto& f, auto&) { f.camera3D.rollDegrees += 45; });
    cut([](auto& f, auto&) { f.camera3D.verticalFovDegrees += 20; });
    cut([](auto& f, auto&) { f.resetTemporalHistory = true; });
    cut([](auto&, auto& width) { width = 1024; });
    cut([&](auto&, auto&) { ++serial; });
}

void testGuard() {
    auto clip = identity();
    const CameraBounds tiny{{}, {0.1F, 0.1F, 0.1F}, true};
    clip.at(3, 3) = 5.2F;
    auto choice = screenLodChoice(tiny, clip, 1000, 1000);
    check(choice.target == Far && choice.withPrevious(Full) == Full, "close approach jitter");
    clip.at(3, 3) = 5.4F;
    check(screenLodChoice(tiny, clip, 1000, 1000).withPrevious(Full) == Far, "guard did not release");
    clip.at(3, 3) = 4.9F;
    check(screenLodChoice(tiny, clip, 1000, 1000).withPrevious(Far) == Full, "late close approach");
    clip.at(3, 3) = 20;
    check(!screenLodChoice(tiny, clip, 0, 1000).valid && !screenLodChoice({}, clip, 1000, 1000).valid,
          "bad extent or missing bounds");
    clip.at(0, 0) = std::numeric_limits<float>::quiet_NaN();
    choice = screenLodChoice(tiny, clip, 1000, 1000);
    check(!choice.valid && choice.target == Full, "invalid projection must preserve detail and bypass history");
}

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
void testMeshDispatch() {
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.camera3D.position = {};
    RenderMesh3D mesh;
    mesh.mesh = {7, 1};
    mesh.geometryLodFromBounds = true;
    mesh.position.z = 100;
    const auto model = mesh_draw::modelMatrixForMesh(mesh);
    GpuMeshAsset asset;
    asset.cameraBounds[0] = sign;
    MeshLodHistory history;
    auto clip = identity();
    float focal = 0;
    const auto draw = [&](const Mat4* projection) {
        return mesh_draw::geometryLodForMesh(mesh, frame.camera3D, asset, model, 0,
            {500, 500}, projection, focal, {1000, 1000}, &history);
    };
    clip.at(3, 3) = 9;
    history.beginWorld(frame, 0, 1000, 1000);
    check(draw(&clip) == Full, "missing LOD buffers");
    asset.hasIndexLods = true;
    check(draw(&clip) == Full, "near static");
    history.beginWorld(frame, 1, 1000, 1000);
    clip.at(3, 3) = 9.8F;
    check(draw(nullptr) == Far && history.matches == 0, "shadow polluted world history");
    check(draw(&clip) == Full && history.held == 1, "world dispatch skipped history");
    history.beginWorld(frame, 2, 1000, 1000);
    clip.at(3, 3) = 40;
    asset.usage = MeshResourceUsage::DynamicVertices;
    check(draw(&clip) == Full && !history.matches, "animated mesh used static bounds");
    asset.usage = MeshResourceUsage::Static;
    asset.skinning = std::make_unique<GpuSkinningAsset>();
    asset.skinning->computedSlots[0] = true;
    check(draw(&clip) == Full && !history.matches, "GPU pose used bind bounds");
    mesh.geometryLodHeightMeters = 1.8F;
    check(draw(&clip) == Far && !history.matches, "explicit actor height lost its isolated policy");
}
#endif
} // namespace

int main() {
    testTravel();
    testIdentityAndCuts();
    testGuard();
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    testMeshDispatch();
#endif
    return failures ? 1 : 0;
}
