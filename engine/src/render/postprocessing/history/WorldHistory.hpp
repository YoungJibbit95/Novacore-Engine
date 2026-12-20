#pragma once

#include "../../camera/CameraMath.hpp"

namespace novacore::render::detail {

// Inputs to world_history.comp. View-space axes are screen right, down and forward.
// The previous homogeneous clip position includes the previous subpixel sample.
struct WorldHistoryParams final {
    Mat4 previousClipFromView{};
    std::array<float, 4> projection{}; // ray scales and near/far
    std::array<float, 4> sampling{};   // jitter in UV, valid history weight, frame sequence
    std::array<float, 4> lighting{};   // reflected, indirect, stationary projection
};
static_assert(sizeof(WorldHistoryParams) == 112);

struct WorldHistoryCamera final {
    RenderCamera3D camera{};
    std::array<float, 2> jitter{};
    bool valid = false;
};

inline float boundedContribution(float value) {
    return std::isfinite(value) ? std::clamp(value, 0.0F, 1.0F) : 0.0F;
}

inline bool wantsWorldHistory(const RenderFrameInfo& frame) {
    return frame.debugView == RenderDebugView::Lit && frame.camera3D.enabled &&
        (frame.temporalResolve || boundedContribution(frame.indirectLightingStrength) > 0 ||
         boundedContribution(frame.screenReflectionStrength) > 0);
}

inline Mat4 jitterProjection(Mat4 matrix, std::array<float, 2> jitter) {
    for (std::size_t column = 0; column < 4; ++column) {
        matrix.at(0, column) += 2.0F * jitter[0] * matrix.at(3, column);
        matrix.at(1, column) += 2.0F * jitter[1] * matrix.at(3, column);
    }
    return matrix;
}

inline WorldHistoryParams historyParams(const RenderFrameInfo& frame, const WorldHistoryCamera& previous,
                                        std::uint32_t width, std::uint32_t height, std::uint32_t sequence) {
    const auto& camera = frame.camera3D;
    const auto p = cameraProjection(camera, width, height);
    const auto axes = cameraFrame(camera);
    const auto& old = previous.camera;
    const bool reusable = previous.valid && frame.temporalResolve && !frame.resetTemporalHistory &&
        (camera.position - old.position).lengthSquared() < 4.0F &&
        dotVec3(axes.forward, cameraFrame(old).forward) > 0.94F &&
        std::abs(camera.verticalFovDegrees - old.verticalFovDegrees) < 5.0F;
    // Halton (2,3) cycle centered at zero to avoid a persistent half-pixel bias.
    constexpr std::array<float, 8> x{0.5F,0.25F,0.75F,0.125F,0.625F,0.375F,0.875F,0.0625F};
    constexpr std::array<float, 8> y{3,6,1,4,7,2,5,8};
    const std::uint32_t phase = sequence % 8;
    WorldHistoryParams params;
    params.projection = {p.horizontalRayScale, p.verticalRayScale, p.nearPlane, p.farPlane};
    params.lighting = {boundedContribution(frame.screenReflectionStrength),
                       boundedContribution(frame.indirectLightingStrength), 0, 0};
    if (!frame.temporalResolve) return params;
    params.sampling = {(x[phase] - 0.4453125F) / static_cast<float>(std::max(1U, width)),
                       (y[phase] - 4.5F) / (9.0F * static_cast<float>(std::max(1U, height))),
                       reusable ? 0.9F : 0.0F, static_cast<float>(phase)};
    if (!reusable) return params;

    // At rest every subpixel sample belongs to the same output pixel.
    // Avoid resampling the accumulated color at a different jitter on every
    // frame. Any change to the view or projection resumes depth reprojection.
    params.lighting[2] = (camera.position - old.position).lengthSquared() == 0 &&
        camera.yawDegrees == old.yawDegrees && camera.pitchDegrees == old.pitchDegrees &&
        camera.rollDegrees == old.rollDegrees && camera.verticalFovDegrees == old.verticalFovDegrees &&
        camera.nearPlane == old.nearPlane && camera.farPlane == old.farPlane ? 1.0F : 0.0F;

    Mat4 world = identity();
    const std::array columns{axes.right, axes.up * -1.0F, axes.forward, camera.position};
    for (std::size_t i = 0; i < columns.size(); ++i) {
        world.at(0, i) = columns[i].x;
        world.at(1, i) = columns[i].y;
        world.at(2, i) = columns[i].z;
    }
    const auto oldClip = jitterProjection(cameraViewProjection(old, width, height), previous.jitter);
    params.previousClipFromView = multiply(oldClip, world);
    return params;
}

} // namespace novacore::render::detail
