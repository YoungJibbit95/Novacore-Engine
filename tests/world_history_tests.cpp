#include "../engine/src/render/postprocessing/history/WorldHistory.hpp"

#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string_view>

namespace {
using novacore::math::Vec3;
using novacore::render::RenderDebugView;
using novacore::render::RenderFrameInfo;
using novacore::render::detail::Mat4;
using novacore::render::detail::WorldHistoryCamera;
using novacore::render::detail::WorldHistoryParams;
using novacore::render::detail::cameraViewProjection;
using novacore::render::detail::historyParams;
using novacore::render::detail::jitterProjection;
using novacore::render::detail::wantsWorldHistory;

constexpr std::uint32_t width = 1920;
constexpr std::uint32_t height = 1080;
using Clip = std::array<float, 4>;
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}

bool near(float a, float b, float tolerance = 0.00005F) {
    return std::abs(a - b) <= tolerance;
}

Clip transform(const Mat4& matrix, Vec3 point) {
    const Clip input{point.x, point.y, point.z, 1.0F};
    Clip result{};
    for (std::size_t row = 0; row < result.size(); ++row) {
        for (std::size_t column = 0; column < input.size(); ++column)
            result[row] += matrix.at(row, column) * input[column];
    }
    return result;
}

std::array<float, 2> screenUv(Clip clip) {
    return {0.5F + 0.5F * clip[0] / clip[3], 0.5F + 0.5F * clip[1] / clip[3]};
}

Vec3 reconstructViewPosition(Clip clip, const WorldHistoryParams& params) {
    const auto uv = screenUv(clip);
    const float raw = clip[2] / clip[3];
    const float nearPlane = params.projection[2];
    const float farPlane = params.projection[3];
    const float z = nearPlane / (1.0F - raw * (1.0F - nearPlane / farPlane));
    return {((uv[0] - params.sampling[0]) * 2.0F - 1.0F) * params.projection[0] * z,
            ((uv[1] - params.sampling[1]) * 2.0F - 1.0F) * params.projection[1] * z, z};
}

void testJitter() {
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.temporalResolve = true;
    const Vec3 point{1, 2, 4};
    const auto stableMatrix = cameraViewProjection(frame.camera3D, width, height);
    const auto stable = transform(stableMatrix, point);
    const auto stableUv = screenUv(stable);
    std::array<float, 2> sum{};
    WorldHistoryCamera previous{frame.camera3D, {}, true};

    for (std::uint32_t sequence = 0; sequence < 8; ++sequence) {
        const auto params = historyParams(frame, previous, width, height, sequence);
        const std::array jitter{params.sampling[0], params.sampling[1]};
        expect(params.sampling[3] == static_cast<float>(sequence), "phase indexes each jitter sample");
        expect(params.lighting[2] == 1, "stationary projection accumulates at the pixel center");
        sum[0] += jitter[0];
        sum[1] += jitter[1];
        expect(std::abs(jitter[0]) * width < 0.5F && std::abs(jitter[1]) * height < 0.5F,
               "both jitter offsets stay within half a pixel");
        const auto clip = transform(jitterProjection(stableMatrix, jitter), point);
        const auto uv = screenUv(clip);
        expect(near(uv[0] - stableUv[0], jitter[0], 1e-7F) &&
               near(uv[1] - stableUv[1], jitter[1], 1e-7F), "jitter shifts the projection in screen UV");
        expect(clip[2] == stable[2] && clip[3] == stable[3], "jitter preserves hardware depth");

        const auto oldUv = screenUv(transform(params.previousClipFromView, reconstructViewPosition(clip, params)));
        expect(near(oldUv[0] - uv[0], previous.jitter[0] - jitter[0], 2e-7F) &&
               near(oldUv[1] - uv[1], previous.jitter[1] - jitter[1], 2e-7F),
               "stationary camera motion accounts for the complete jitter difference");
        previous.jitter = jitter;
    }

    expect(near(sum[0], 0.0F, 1e-8F) && near(sum[1], 0.0F, 1e-8F), "jitter cycle has zero mean");
    const auto wrapped = historyParams(frame, previous, width, height, 8);
    const auto first = historyParams(frame, previous, width, height, 0);
    expect(wrapped.sampling == first.sampling, "jitter phase repeats every eight frames");
}

void testMovingCamera() {
    RenderFrameInfo frame;
    frame.temporalResolve = true;
    frame.camera3D.enabled = true;
    frame.camera3D.position = {2, 2, -3};
    frame.camera3D.yawDegrees = 33.0F;
    frame.camera3D.pitchDegrees = -4.0F;
    frame.camera3D.rollDegrees = 7.0F;
    WorldHistoryCamera previous{frame.camera3D, {-0.20F / width, 0.17F / height}, true};
    previous.camera.position = {1.8F, 2.15F, -3.1F};
    previous.camera.yawDegrees = 29.0F;
    previous.camera.pitchDegrees = -7.0F;
    previous.camera.rollDegrees = -8.0F;
    previous.camera.verticalFovDegrees += 2.0F;
    const auto params = historyParams(frame, previous, width, height, 4);
    expect(params.sampling[2] > 0.0F, "ordinary camera motion reuses history");
    const auto currentMatrix = jitterProjection(cameraViewProjection(frame.camera3D, width, height),
                                                {params.sampling[0], params.sampling[1]});
    const auto oldMatrix = jitterProjection(cameraViewProjection(previous.camera, width, height), previous.jitter);
    constexpr std::array<Vec3, 3> points{{{4, 1, 2}, {7, 3, 7}, {4, 0.5F, 3}}};
    for (const Vec3 point : points) {
        const auto currentClip = transform(currentMatrix, point);
        const auto directOldClip = transform(oldMatrix, point);
        const auto reprojected = transform(params.previousClipFromView, reconstructViewPosition(currentClip, params));
        const auto originalUv = screenUv(currentClip);
        const auto expectedUv = screenUv(directOldClip);
        const auto reprojectedUv = screenUv(reprojected);
        expect(near(reprojectedUv[0], expectedUv[0], 2e-6F) && near(reprojectedUv[1], expectedUv[1], 2e-6F),
               "reconstructed view position maps to the prior world projection");
        expect(!near(originalUv[0], expectedUv[0], 0.001F) || !near(originalUv[1], expectedUv[1], 0.001F),
               "a moved camera generates nonzero backward motion");
        expect(near(reprojected[3], directOldClip[3], 0.001F), "previous clip W is the prior view depth");
    }
}

void testFlagsAndHistoryRejection() {
    RenderFrameInfo frame;
    expect(!wantsWorldHistory(frame), "default render frame needs no world history pass");
    frame.camera3D.enabled = true;
    frame.temporalResolve = true;
    expect(wantsWorldHistory(frame), "temporal resolve requests the world history pass");
    const WorldHistoryCamera valid{frame.camera3D, {}, true};
    expect(historyParams(frame, {}, width, height, 1).sampling[2] == 0.0F, "first frame has no reusable history");

    frame.resetTemporalHistory = true;
    expect(historyParams(frame, valid, width, height, 1).lighting[2] == 0, "reset invalidates stationary coverage");
    expect(historyParams(frame, valid, width, height, 1).sampling[2] == 0.0F, "explicit reset discards history");
    frame.resetTemporalHistory = false;
    auto old = valid;
    old.camera.position.x += 0.00001F;
    expect(historyParams(frame, old, width, height, 1).lighting[2] == 0, "small translations require reprojection");
    old = valid;
    old.camera.rollDegrees = 0.001F;
    expect(historyParams(frame, old, width, height, 1).lighting[2] == 0, "roll requires reprojection");
    old = valid;
    old.camera.nearPlane *= 2;
    expect(historyParams(frame, old, width, height, 1).lighting[2] == 0, "projection changes require reprojection");
    old = valid;
    old.camera.position.x += 2.0F;
    expect(historyParams(frame, old, width, height, 1).sampling[2] == 0.0F, "translation cut discards history");
    old = valid;
    old.camera.yawDegrees = 30.0F;
    expect(historyParams(frame, old, width, height, 1).sampling[2] == 0.0F, "turn cut discards history");
    old = valid;
    old.camera.verticalFovDegrees += 5.0F;
    expect(historyParams(frame, old, width, height, 1).sampling[2] == 0.0F, "zoom cut discards history");
    expect(historyParams(frame, valid, width, height, 1).sampling[2] > 0.0F, "ordinary frames resume accumulation");

    frame.temporalResolve = false;
    frame.screenReflectionStrength = 2.0F;
    frame.indirectLightingStrength = 0.25F;
    expect(wantsWorldHistory(frame), "screen lighting can use the pass independently of temporal AA");
    const auto lightingOnly = historyParams(frame, valid, width, height, 1);
    expect(lightingOnly.sampling == std::array<float, 4>{}, "lighting alone uses neither jitter nor accumulation");
    expect(lightingOnly.lighting[0] == 1.0F && lightingOnly.lighting[1] == 0.25F,
           "screen lighting contributions are independent and bounded");
    frame.debugView = RenderDebugView::WorldNormals;
    expect(!wantsWorldHistory(frame), "diagnostic views bypass the world history pass");
    frame.debugView = RenderDebugView::Lit;
    frame.camera3D.enabled = false;
    expect(!wantsWorldHistory(frame), "frames without a world camera bypass the pass");
    frame.camera3D.enabled = true;
    frame.screenReflectionStrength = std::numeric_limits<float>::quiet_NaN();
    frame.indirectLightingStrength = -0.5F;
    expect(!wantsWorldHistory(frame), "invalid or negative lighting contributions cannot enable the pass");
}
} // namespace

int main() {
    testJitter();
    testMovingCamera();
    testFlagsAndHistoryRejection();
    if (failures != 0) return EXIT_FAILURE;
    std::cout << "World history projection, jitter, and frame rejection passed\n";
    return EXIT_SUCCESS;
}
