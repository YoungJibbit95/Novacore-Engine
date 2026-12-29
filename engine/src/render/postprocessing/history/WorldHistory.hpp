#pragma once

#include "../../camera/CameraMath.hpp"
#include <optional>
#include <string_view>

namespace novacore::render::detail {

struct HistoryOptions final {
    RenderHistoryView view{};
    bool mist = false;
    bool filter = true;
    bool valid = true;
    bool overrideMist = false;
    bool pose = true;
    std::optional<unsigned> contactOverride{};

    [[nodiscard]] bool wantsMist(const RenderFrameInfo& frame) const {
        return valid && filter && (overrideMist ? mist : frame.lighting.heightFog.localMist);
    }
};

// An explicit zero forces the control even if the live menu enables contacts.
inline std::optional<unsigned> contactQuality(const char* setting) {
    const std::string_view mode = setting ? setting : "";
    if (mode == "low" || mode == "1") return 1;
    if (mode == "high" || mode == "2") return 2;
    if (mode == "off" || mode == "0") return 0;
    return std::nullopt;
}

inline unsigned requestedContacts(const RenderFrameInfo& frame, HistoryOptions options, bool shadowsReady) {
    const unsigned quality = options.contactOverride.value_or(frame.sunContactQuality);
    if (!shadowsReady || !options.valid || !options.filter || options.view != RenderHistoryView::Off ||
        !frame.camera3D.enabled || frame.debugView != RenderDebugView::Lit || quality > 2 ||
        !(frame.lighting.sunDirection.y > 0.02F)) return 0;
    return quality;
}

inline constexpr unsigned contactProgram(unsigned quality, bool mist) {
    return (quality - 1U) * 2U + unsigned(mist);
}

inline HistoryOptions historyOptions(const char* view, const char* mist, const char* filter) {
    HistoryOptions options;
    const std::string_view mode = view ? view : "";
    const std::string_view light = mist ? mist : "";
    const std::string_view resolve = filter ? filter : "";
    constexpr HistoryOptions invalid{RenderHistoryView::Off, false, true, false};
    if (mode == "motion") options.view = RenderHistoryView::Motion;
    else if (mode == "disocclusion") options.view = RenderHistoryView::Disocclusion;
    else if (mode == "rejection") options.view = RenderHistoryView::Rejection;
    else if (mode == "reactive") options.view = RenderHistoryView::Reactive;
    else if (!mode.empty() && mode != "off") return invalid;
    if (light == "1") options.mist = true;
    else if (!light.empty() && light != "0") return invalid;
    options.overrideMist = !light.empty(); // Explicit A/B control, otherwise use the live setting.
    if (resolve == "legacy") options.filter = false;
    else if (!resolve.empty() && resolve != "stable") return invalid;
    return options;
}

// Optional effect only. Use complete GPU submissions, never CPU or
// presentation delays. Latch off instead of oscillating at the threshold.
struct MistBudget final {
    static constexpr unsigned pressureWindow = 8;
    static constexpr unsigned settleFrames = 2 * pressureWindow;
    static constexpr unsigned startupLimit = 64;
    unsigned consecutive{};
    bool blocked{};
    std::uint64_t firstSubmission{};
    unsigned startupRemaining = startupLimit;
    unsigned settling{};

    struct Submission {
        std::uint64_t id{};
        bool uploadBacklog{};
    };

    void request(bool enabled, std::uint64_t nextSubmission) {
        if (!enabled) *this = {};
        else if (!firstSubmission) firstSubmission = nextSubmission;
    }

    [[nodiscard]] bool requested() const { return firstSubmission != 0; }

    // A previous attempt can still be in flight when the player switches
    // off and back on. Its timings belong to the profiler, not this attempt.
    bool retire(std::uint64_t mistSubmission, const RenderGpuTimings& timing, bool uploadBacklog = false) {
        if (blocked || !requested() || mistSubmission < firstSubmission) return false;
        // The global image quota can span many submissions on a cold map.
        // Allow two windows after the last deferred batch for transfers and
        // the first complete scene to settle. Never mask a missing query or
        // extend the grace period indefinitely through continued streaming.
        // A menu or lobby can submit frames for minutes before the first
        // mist draw. Count only actual mist submissions in this attempt.
        const bool loading = startupRemaining && (uploadBacklog || settling);
        if (startupRemaining) {
            --startupRemaining;
            if (uploadBacklog) settling = settleFrames;
            else if (settling) --settling;
        }
        if (timing.submittedFrame == mistSubmission) observe(timing, loading);
        else observe({});
        return blocked;
    }

    void observe(const RenderGpuTimings& timing, bool loading = false) {
        if (blocked) return;
        const double total = timing.skinningMs + timing.shadowMs + timing.worldMs + timing.postMs + timing.uiMs;
        if (timing.submittedFrame == 0 || !std::isfinite(total) || total <= 0.0 ||
            (!loading && total > 1000.0 / 165.0))
            blocked = ++consecutive >= pressureWindow;
        else consecutive = 0;
    }
};

inline float localMistDensity(const RenderFrameInfo& frame, HistoryOptions options, bool shadows) {
    const auto& light = frame.lighting;
    const auto& fog = light.heightFog;
    const auto key = light.keyRadiance;
    if (!options.mist || !options.filter || !shadows || !frame.temporalResolve ||
        !frame.directionalShadows.enabled || !(frame.directionalShadows.distance > 2.F) ||
        !finiteVec3(light.sunDirection) || !(light.sunDirection.y > 0) ||
        !std::isfinite(fog.density) || !std::isfinite(fog.referenceHeight) ||
        !std::isfinite(key.x) || !std::isfinite(key.y) || !std::isfinite(key.z) ||
        std::max({key.x, key.y, key.z}) <= 0) return 0;
    // Local peaks can exceed the long-range haze. Over the longest (32 m)
    // ray at least exp(-0.128) of the underlying silhouette still transmits.
    return std::clamp(fog.density * 2.F, 0.F, 0.004F);
}

// Inputs to world_history.comp. View-space axes are screen right, down and forward.
// The previous homogeneous clip position includes the previous subpixel sample.
struct WorldHistoryParams final {
    Mat4 previousClipFromView{};
    std::array<float, 4> projection{}; // ray scales and near/far
    std::array<float, 4> sampling{};   // jitter in UV, valid history weight, phase + 8 for native reconstruction
    std::array<float, 4> lighting{};   // reflected, indirect, stationary projection, filter or mist density
};
static_assert(sizeof(WorldHistoryParams) == 112);

struct WorldHistoryCamera final {
    RenderCamera3D camera{};
    std::array<float, 2> jitter{};
    bool valid = false;
    bool nativeReconstruction = false;
};

inline bool supportsNativeHistory(bool poseProgram, bool stableFilter, std::uint32_t width, std::uint32_t height,
                                  std::uint32_t outputWidth, std::uint32_t outputHeight) {
    return poseProgram && stableFilter && width && height && width == outputWidth && height == outputHeight;
}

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
                                        std::uint32_t width, std::uint32_t height, std::uint32_t sequence,
                                        bool supportsNative = true) {
    const auto& camera = frame.camera3D;
    const auto p = cameraProjection(camera, width, height);
    const auto axes = cameraFrame(camera);
    const auto& old = previous.camera;
    const auto priorAxes = cameraFrame(old);
    const bool native = supportsNative && frame.nativeReconstruction;
    const bool reusable = previous.valid && previous.nativeReconstruction == native &&
        frame.temporalResolve && !frame.resetTemporalHistory &&
        (camera.position - old.position).lengthSquared() < 4.0F &&
        dotVec3(axes.forward, priorAxes.forward) > 0.94F &&
        dotVec3(axes.up, priorAxes.up) > 0.94F &&
        camera.nearPlane == old.nearPlane && camera.farPlane == old.farPlane &&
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
                       reusable ? 0.9F : 0.0F, static_cast<float>(phase + (native ? 8U : 0U))};
    if (!reusable) return params;

    // At rest every subpixel sample belongs to the same output pixel.
    // Avoid resampling the accumulated color at a different jitter on every
    // frame. Any change to the view or projection resumes depth reprojection.
    params.lighting[2] = (camera.position - old.position).lengthSquared() == 0 &&
        camera.yawDegrees == old.yawDegrees && camera.pitchDegrees == old.pitchDegrees &&
        camera.rollDegrees == old.rollDegrees && camera.verticalFovDegrees == old.verticalFovDegrees &&
        camera.nearPlane == old.nearPlane && camera.farPlane == old.farPlane ? 1.0F : 0.0F;

    // Form the relative camera transform before projection. Multiplying
    // absolute view and world matrices loses subpixel motion far from zero.
    const std::array columns{axes.right, axes.up * -1.0F, axes.forward, camera.position - old.position};
    const std::array rows{priorAxes.right, priorAxes.up * -1.0F, priorAxes.forward};
    const auto prior = cameraProjection(old, width, height);
    for (std::size_t i = 0; i < columns.size(); ++i) {
        const float z = dotVec3(rows[2], columns[i]);
        params.previousClipFromView.at(0, i) = dotVec3(rows[0], columns[i]) / prior.horizontalRayScale;
        params.previousClipFromView.at(1, i) = dotVec3(rows[1], columns[i]) / prior.verticalRayScale;
        const float depthScale = prior.farPlane / (prior.farPlane - prior.nearPlane);
        params.previousClipFromView.at(2, i) = depthScale * (z - (i == 3 ? prior.nearPlane : 0.F));
        params.previousClipFromView.at(3, i) = z;
    }
    params.previousClipFromView = jitterProjection(params.previousClipFromView, previous.jitter);
    return params;
}

} // namespace novacore::render::detail
