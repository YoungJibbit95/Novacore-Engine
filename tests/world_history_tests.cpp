#include "../engine/src/render/postprocessing/history/WorldHistory.hpp"
#include "../engine/src/render/postprocessing/history/PoseHistory.hpp"
#include "../engine/src/render/vulkan/diagnostics/HistoryProfile.hpp"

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

void testTemporalDiagnostics() {
    using namespace novacore::render;
    using namespace novacore::render::detail;
    expect(historyOptions("motion", nullptr, nullptr).view == RenderHistoryView::Motion, "camera raster motion view");
    expect(historyOptions("rejection", "0", "stable").view == RenderHistoryView::Rejection, "confidence view");
    expect(historyOptions("disocclusion", nullptr, "legacy").view == RenderHistoryView::Disocclusion, "depth view");
    const auto flags = historyOptions("reactive", "1", "stable");
    expect(flags.view == RenderHistoryView::Reactive && flags.mist && flags.filter, "material mask and local light");
    for (auto invalid : {historyOptions("reactive ", "1", nullptr), historyOptions("motion", "01", nullptr),
                         historyOptions(nullptr, "1", "none")}) {
        expect(!invalid.valid && !invalid.mist && invalid.view == RenderHistoryView::Off, "fail closed on malformed options");
    }
    const auto defaults = historyOptions(nullptr, nullptr, nullptr);
    expect(defaults.filter && !defaults.mist && defaults.view == RenderHistoryView::Off, "normal rendering by default");
    expect(!defaults.contactOverride && !contactQuality(nullptr) && contactQuality("off") == 0 &&
           contactQuality("0") == 0 && !contactQuality("3") &&
           contactQuality("low") == 1 && contactQuality("1") == 1 &&
           contactQuality("high") == 2 && contactQuality("2") == 2, "contact comparison switches");
    {
        RenderFrameInfo sample{};
        sample.camera3D.enabled = true;
        sample.lighting.sunDirection.y = .3F;
        auto on = defaults;
        on.contactOverride = 2;
        expect(requestedContacts(sample, on, true) == 2 && !requestedContacts(sample, on, false) &&
               !requestedContacts(sample, defaults, true), "only use contacts with a matching shadow map");
        auto off = defaults;
        off.contactOverride = contactQuality("0");
        for (auto quality : {1U, 2U, 1U, 0U, 2U, 0U}) {
            sample.sunContactQuality = quality;
            expect(requestedContacts(sample, defaults, true) == quality && !requestedContacts(sample, off, true),
                   "menu quality switch and forced control");
        }
        sample.sunContactQuality = 3;
        expect(!requestedContacts(sample, defaults, true), "unknown tier disabled");
        expect(contactProgram(1, false) == 0 && contactProgram(1, true) == 1 &&
               contactProgram(2, false) == 2 && contactProgram(2, true) == 3, "unique contact pipelines");
        sample.lighting.sunDirection.y = -.1F;
        expect(!requestedContacts(sample, on, true), "sun below horizon");
        sample.lighting.sunDirection.y = .3F;
        on.view = RenderHistoryView::Motion;
        expect(!requestedContacts(sample, on, true), "motion diagnostic remains uncontaminated");
        on.view = RenderHistoryView::Off;
        on.filter = false;
        expect(!requestedContacts(sample, on, true), "legacy shadow receiver cannot bind compute descriptors");
    }
    RenderFrameInfo frame{};
    frame.temporalResolve = frame.camera3D.enabled = frame.directionalShadows.enabled = true;
    frame.lighting.heightFog.density = 0.02F;
    frame.lighting.heightFog.solarScattering = true;
    expect(localMistDensity(frame, flags, true) == .004F, "bounded extinction");
    expect(!localMistDensity(frame, defaults, true) && !localMistDensity(frame, flags, false), "opt-in and shadow required");
    frame.temporalResolve = false;
    expect(!localMistDensity(frame, flags, true), "no mist without temporal resolve");
    frame.temporalResolve = true;
    frame.lighting.keyRadiance.x = std::numeric_limits<float>::quiet_NaN();
    expect(!localMistDensity(frame, flags, true), "invalid solar input");
    MistBudget budget;
    RenderGpuTimings timings{};
    timings.submittedFrame = 1;
    timings.worldMs = 6.1;
    for (int i = 0; i < 7; ++i) budget.observe(timings);
    expect(!budget.blocked, "isolated GPU spikes do not disable local scattering");
    timings.worldMs = 6.0;
    timings.historyMs = 1.0; // Part of worldMs, not an additional interval.
    budget.observe(timings);
    expect(!budget.consecutive, "a good frame clears pressure");
    for (int i = 0; i < 8; ++i) budget.observe({});
    budget.observe(timings);
    expect(budget.blocked, "missing GPU evidence latches off");
    budget = {};
    timings.uiMs = 0.1;
    for (int i = 0; i < 8; ++i) budget.observe(timings);
    expect(budget.blocked, "whole GPU interval counts");

    WorldHistoryCamera previous{frame.camera3D, {}, true};
    previous.camera.rollDegrees = 90;
    expect(historyParams(frame, previous, width, height, 1).sampling[2] == 0, "roll cut invalidates previous image");
    previous.camera = frame.camera3D;
    previous.camera.farPlane *= 2;
    expect(historyParams(frame, previous, width, height, 1).sampling[2] == 0, "depth range reset");
    frame.camera3D.position = {2,3,7};
    frame.camera3D.yawDegrees = 39;
    frame.camera3D.pitchDegrees = -16;
    previous.camera = frame.camera3D;
    previous.camera.position.x += .0625F;
    const auto a = historyParams(frame, previous, width, height, 1);
    const Vec3 origin{400000.F, -600000.F, 325000.F};
    previous.camera.position = previous.camera.position + origin;
    frame.camera3D.position = frame.camera3D.position + origin;
    const auto b = historyParams(frame, previous, width, height, 1);
    expect(a.previousClipFromView.value == b.previousClipFromView.value, "world origin cannot shift motion vectors");
}

void testLiveMist() {
    using namespace novacore::render;
    using namespace novacore::render::detail;
    RenderFrameInfo frame{};
    auto options = historyOptions(nullptr, nullptr, nullptr);
    auto& fog = frame.lighting.heightFog;
    fog.density = .00115F;
    expect(!options.wantsMist(frame), "height fog is the default");
    fog.localMist = true;
    expect(options.wantsMist(frame) && !wantsWorldHistory(frame), "opt-in alone cannot start a dispatch");
    expect(!historyOptions(nullptr, "0", nullptr).wantsMist(frame), "forced control disables local scattering");
    expect(!historyOptions(nullptr, nullptr, "legacy").wantsMist(frame), "legacy capture remains a control");
    expect(!historyOptions(nullptr, "?", nullptr).wantsMist(frame), "invalid QA flags fail closed");
    frame.camera3D.enabled = frame.directionalShadows.enabled = frame.temporalResolve = true;
    options.mist = options.wantsMist(frame);
    expect(near(localMistDensity(frame, options, true), .0023F), "live world fog drives local density");
    frame.directionalShadows.distance = 2;
    expect(!localMistDensity(frame, options, true), "empty receiver interval");
    frame.directionalShadows.distance = 35;
    frame.lighting.sunDirection.y = -1;
    expect(!localMistDensity(frame, options, true), "sun below horizon");
    frame.lighting.sunDirection.y = 1;
    fog.density = 0;
    expect(!localMistDensity(frame, options, true), "disabled scene fog");
    fog.localMist = false;
    expect(!options.wantsMist(frame), "live off ignores the last frame's resolved flag");
    expect(historyOptions(nullptr, "1", nullptr).wantsMist(frame), "forced QA mist");

    MistBudget budget;
    budget.request(true, 21);
    RenderGpuTimings cost{};
    cost.worldMs = 6.07;
    for (unsigned id = 21; id < 29; ++id) {
        cost.submittedFrame = id;
        expect(budget.retire(id, cost) == (id == 28), "disable once on eighth expensive mist submission");
    }
    budget.request(true, 30);
    expect(budget.blocked, "stays on height fog during sustained load");
    budget.request(false, 31);
    budget.request(true, 32);
    expect(!budget.retire(30, cost) && !budget.consecutive && !budget.blocked,
           "late sample from before a toggle cannot disable the next attempt");
    expect(!budget.retire(0, {}) && !budget.consecutive, "height-only slot is not a missing mist sample");

    for (unsigned id = 32; id < 122; ++id) {
        cost.submittedFrame = id;
        cost.worldMs = id < 67 ? 18. : 4.5;
        expect(!budget.retire(id, cost, id < 54), "streaming and cold draws settle before gameplay");
    }
    expect(!budget.consecutive, "steady play after upload preserves the mist choice");
    for (unsigned id = 122; id < 130; ++id) {
        cost.submittedFrame = id;
        cost.worldMs = 7.;
        expect(budget.retire(id, cost, true) == (id == 129), "late uploads cannot exempt gameplay");
    }
    for (int missing = 0; missing < 3; ++missing) {
        budget = {};
        budget.request(true, 1);
        for (unsigned i = 0; i < 500; ++i) budget.retire(0, {});
        const unsigned end = (missing ? 0 : MistBudget::startupLimit) + MistBudget::pressureWindow;
        for (unsigned id = 1; id <= end; ++id) {
            cost.submittedFrame = 500 + id + (missing == 1);
            cost.worldMs = missing == 2 ? 0. : 20.;
            expect(budget.retire(500 + id, cost, true) == (id == end), "bounded loading and missing timestamp guard");
        }
    }

    HistoryProfile capture;
    using Mode = HistoryProfile::Mode;
    capture.start(true);
    fog.density = .00115F;
    auto time = HistoryProfile::Clock::time_point{} + std::chrono::seconds(1);
    capture.prepare(frame, false, false, false);
    capture.presented(41, width, height, true, time);
    capture.prepare(frame, true, true, false, true);
    capture.capturePose({200, 4096, 7864320, 4});
    capture.captureContact(2, 32100000);
    capture.presented(42, width, height, true, time + std::chrono::milliseconds(6));
    capture.prepare(frame, true, false, true);
    capture.capturePose({});
    capture.captureContact(0, 32100000);
    capture.presented(43, width, height, true, time + std::chrono::milliseconds(13));
    cost.submittedFrame = 42;
    cost.worldMs = 6.07;
    cost.historyMs = .41;
    capture.retire(cost);
    cost.submittedFrame = 41;
    cost.historyMs = .11;
    capture.retire(cost);
    const auto rows = capture.samples();
    expect(rows.size() == 3 && !rows[0].contacts && rows[1].contacts == 2 &&
           rows[1].pose.indices == 200 && rows[1].pose.copiedBytes == 4096 &&
           rows[1].pose.residentBytes == 7864320 && rows[1].pose.draws == 4 &&
           !rows[2].pose.draws && !rows[2].contacts && rows[1].historyBytes == rows[2].historyBytes,
           "contact and pose telemetry follows submission, constant allocation in control");
    expect(rows.size() == 3 && !rows[0].uploadBacklog && rows[1].uploadBacklog && !rows[2].uploadBacklog,
           "upload backlog follows the submitted frame, independent of delayed timestamps");
    expect(rows.size() == 3 && rows[0].mode == Mode::Height && rows[0].historyMs == .11 &&
           rows[1].mode == Mode::Mist && rows[1].historyMs == .41 && rows[1].gpuMs == 6.07 &&
           rows[1].presentIntervalMs == 6.0 && rows[2].mode == Mode::Budget && rows[2].gpuMs == 0,
           "profiling joins late GPU results to the correct mode without double counting");
    capture.start(false, true);
    frame.meshWaterDepthEnabled = true;
    capture.prepare(frame, false, false, false);
    capture.capture(true, 12, 456);
    capture.presented(51, width, height, true, time);
    frame.meshWaterDepthEnabled = false;
    capture.prepare(frame, false, false, false);
    capture.capture(false, 10, 123);
    capture.presented(52, width, height, true, time + std::chrono::milliseconds(6));
    cost.submittedFrame = 51;
    cost.opaqueMs = 2.4;
    cost.reflectionMs = .23;
    capture.retire(cost);
    const auto water = capture.samples();
    expect(water.size() == 2 && water[0].depthRequested && water[0].depthCaptured &&
           water[0].indices == 456 && water[0].draws == 12 && water[0].reflectionMs == .23 &&
           water[0].opaqueMs == 2.4 && water[0].gpuMs == 6.07 &&
           !water[1].depthRequested && !water[1].depthCaptured && water[1].gpuMs == 0,
           "captured water and opaque subintervals stay on the original submission");
    capture.start(false, false, true);
    frame.terrain.enabled = true;
    frame.terrain.pathCount = 7;
    capture.prepare(frame, false, false, false);
    capture.presented(51, width, height, true, time);
    frame.terrain = {};
    capture.prepare(frame, false, false, false);
    capture.presented(52, width, height, true, time + std::chrono::milliseconds(6));
    capture.retire(cost);
    const auto park = capture.samples();
    expect(park.size() == 2 && park[0].terrainLayers && park[0].paths == 7 &&
           park[0].opaqueMs == 2.4 && park[0].gpuMs == 6.07 && !park[1].terrainLayers &&
           !park[1].paths && park[1].gpuMs == 0, "terrain profile follows the measured submission");
    capture.start(false, false, false, false, false, true);
    WorldMeshVisibilityStats stats{};
    stats.submittedIndices = 600;
    stats.lodReducedIndices = 60;
    capture.geometry(frame.camera3D, stats, 8, true, true);
    capture.presented(80, width, height, true, time);
    stats.submittedIndices = 900;
    capture.geometry(frame.camera3D, stats, 0, false, false);
    capture.presented(81, width, height, true, time + std::chrono::milliseconds(6));
    capture.retireGeometry(79, 300, 3, 1, 0);
    capture.retireGeometry(80, 999, 3, 1, 0);
    expect(!capture.geometryRows()[0].ready && capture.geometryRows()[1].ready, "missing or stale cull evidence");
    capture.retireGeometry(80, 90, 2, 1, 3);
    const auto geo = capture.geometryRows();
    expect(geo[0].ready && geo[0].indices - geo[0].rejectedIndices == 510 && geo[0].joined == 3 &&
           geo[0].occluded == 1 && geo[1].indices == 900 && !geo[1].rejectedIndices,
           "only rejections reduce GPU geometry, joining instances preserves their work");
    capture.start(false, false, false, true);
    capture.hdr(true, 12, 5670000, 1920, 1080);
    capture.presented(51, 1536, 864, true, time);
    capture.hdr(false, 0, 0, 1920, 1080);
    capture.presented(52, width, height, true, time + std::chrono::milliseconds(6));
    cost.hdrResolveMs = .32;
    capture.retire(cost);
    cost.submittedFrame = 52;
    capture.retire(cost);
    const auto hdr = capture.samples();
    expect(hdr.size() == 2 && hdr[0].hdr.flags == 12 && hdr[0].hdr.bytes == 5670000 &&
           hdr[0].hdr.displayWidth == 1920 && hdr[0].width == 1536 &&
           hdr[0].hdr.resolveMs == .32 && hdr[0].gpuMs == 6.07 &&
           !hdr[1].hdr.linear && !hdr[1].hdr.resolveMs, "HDR query stays with its frame, SDR has no resolve");
    capture.start(false, false, false, false, true);
    frame.lighting.duskBlend = .95F;
    frame.lighting.pointLightCount = 1;
    frame.lighting.pointLights[0] = {{0,2,0}, 6, {1,1,1}, 10, true, .18F};
    capture.prepare(frame, false, false, false);
    capture.presented(51, width, height, true, time);
    frame.lighting = {};
    capture.prepare(frame, false, false, false);
    capture.presented(52, width, height, true, time + std::chrono::milliseconds(6));
    cost.submittedFrame = 51;
    capture.retire(cost);
    const auto light = capture.samples();
    expect(light.size() == 2 && light[0].lighting.dusk == .95F && light[0].lighting.downlights == 1 &&
           light[0].opaqueMs == 2.4 && !light[1].lighting.downlights && !light[1].lighting.dusk,
           "camera, light selection and late timings share the same submission");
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

void testPoseIdentity() {
    using namespace novacore::render;
    using detail::PoseOwnership;
    RenderMesh3D rifle, body;
    rifle.mesh = {91,4};
    body.mesh = {92,4};
    PoseOwnership last{}, next{};
    const auto slot = last.admit(rifle);
    last.admit(body);
    next.admit(body);
    const auto now = next.admit(rifle);
    expect(next.admit(rifle) == now && last.match(next.slots[now]) == slot, "order-dependent pose key");
    auto other = rifle;
    other.layer = RenderMeshLayer::ViewModel;
    const auto firstPerson = next.admit(other);
    expect(last.match(next.slots[firstPerson]) == PoseOwnership::capacity, "mixed weapon and world history");
    auto replacement = rifle;
    ++replacement.mesh.generation;
    const auto reloaded = next.admit(replacement);
    expect(last.match(next.slots[reloaded]) == PoseOwnership::capacity, "reused a retired resource");
    auto duplicate = rifle;
    next.admit(duplicate);
    expect(last.match(next.slots[now]) == PoseOwnership::capacity &&
           next.match(last.slots[slot]) == PoseOwnership::capacity, "ambiguous placements must fail closed");
    PoseOwnership full;
    std::array<RenderMesh3D, PoseOwnership::capacity + 1> crowd{};
    for (unsigned i = 0; i < crowd.size(); ++i) {
        crowd[i].mesh = {i,1};
        const auto key = PoseOwnership::tag(full.admit(crowd[i]));
        expect(i == PoseOwnership::capacity ? key == 0 : key > 0 && key != 15 && key < 31,
               "invalid or sky-reserved exponent");
    }
}

void testCascadeProfile() {
    using namespace novacore::render;
    using detail::HistoryProfile;
    HistoryProfile capture;
    capture.start(false, false, false, false, false, false, true);
    expect(capture.enabled() && capture.shadowsEnabled(), "independent shadow timing capture");
    RenderFrameInfo frame;
    frame.directionalShadows.enabled = true;
    frame.directionalShadows.distance = 60;
    frame.camera3D.enabled = true;
    auto t = HistoryProfile::Clock::time_point{} + std::chrono::seconds(1);
    for (unsigned i = 0; i < 3; ++i) {
        frame.directionalShadows.cascades = i == 0 ? 1 : 2;
        const unsigned actual = i == 1 ? 2 : 1;
        frame.camera3D.position.x = static_cast<float>(i);
        capture.prepare(frame, false, false, false, i == 2);
        capture.captureShadows(frame, actual, 4194304ULL * actual, 12+i, 2, 3300+i);
        capture.presented(51+i, 1920, 1080, true, t + std::chrono::milliseconds(6*i));
    }
    RenderGpuTimings cost{};
    cost.submittedFrame = 52;
    cost.shadowMs = .87;
    cost.worldMs = 3.8;
    capture.retire(cost);
    cost.submittedFrame = 51;
    cost.shadowMs = .57;
    capture.retire(cost);
    auto rows = capture.shadowRows();
    expect(rows.size() == 3 && rows[0].requested == 1 && rows[0].depthMs == .57 &&
           rows[1].active == 2 && rows[1].depthMs == .87 && rows[1].worldMs == 3.8 &&
           rows[1].camera.position.x == 1 && rows[1].depthBytes == 8388608 &&
           rows[1].dynamicDraws == 2 && rows[1].indices == 3301 &&
           rows[2].requested == 2 && rows[2].active == 1 && rows[2].depthMs == 0,
           "distinguish completed comparisons from fallback and unmatched timings");
    capture.start(true);
    expect(!capture.shadowsEnabled() && capture.shadowRows().empty(), "normal trace has no cascade allocation");
    capture.start(false, false, false, false, false, false, false, true);
    expect(capture.irradianceEnabled() && capture.shadowsEnabled(), "irradiance trace includes camera and sun");
    for (unsigned i = 0; i < 3; ++i) {
        capture.prepare(frame, false, false, false, false);
        capture.captureShadows(frame, 2, 0, 0, 0, 0);
        capture.captureIrradiance(true, i != 0, 6291968, i == 1 ? 3024048 : 0, i == 1 ? 25.0 : 1.0);
        capture.presented(80+i, 1920, 1080, true, t + std::chrono::milliseconds(6*i));
    }
    cost.submittedFrame = 81;
    capture.retire(cost);
    auto probes = capture.shadowRows();
    expect(probes.size() == 3 && probes[0].irradianceRequested && !probes[0].irradianceActive &&
           probes[1].irradianceBytes == 6291968 && probes[1].irradianceUpload == 3024048 &&
           probes[1].materialCpuUs == 25.0 && probes[1].worldMs == 3.8 && probes[2].irradianceActive &&
           !probes[2].irradianceUpload, "distinguish pending bake, slot upload and steady frames");
}

int main() {
    testCascadeProfile();
    testPoseIdentity();
    testJitter();
    testTemporalDiagnostics();
    testLiveMist();
    testMovingCamera();
    testFlagsAndHistoryRejection();
    if (failures != 0) return EXIT_FAILURE;
    std::cout << "World history projection, jitter, and frame rejection passed\n";
    return EXIT_SUCCESS;
}
