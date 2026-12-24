#pragma once

#include "novacore/render/Renderer.hpp"

#define NOVACORE_RENDER_HAS_DAYLIGHT_WEATHER 1

namespace novacore::render {

// A presentation clock in local solar time. At zero yaw +X is east, +Z is north.
// The day repeats continuously. A zero duration holds the sun at startHour.
struct DaylightCycle final {
    double startHour = 12.0;
    double dayDurationSeconds = 1200.0;
    float latitudeDegrees = 45.0F;
    float solarDeclinationDegrees = 12.0F;
    float northYawDegrees = 0.0F;
    float seaLevelMeters = 0.0F;
};

struct WeatherState final {
    float cloudCover = 0.25F; // 0..1
    float haze = 0.15F; // 0..1 aerosol loading
    float precipitation = 0.0F; // 0..1 falling water or snow
    float wetness = 0.0F; // 0..1 retained surface moisture
    float snow = 0.0F; // 0..1 retained surface snow
    float windSpeed = 1.0F; // 0..8 multiples of the atmosphere's default drift
};

struct WeatherTransition final {
    WeatherState from{};
    WeatherState to{};
    double startSeconds = 0.0;
    double durationSeconds = 0.0; // zero gives a cut at startSeconds
    double cloudPhaseSeconds = 0.0; // cloud clock at startSeconds
};

struct DaylightSample final {
    double solarHour = 0;
    float elevationDegrees = 0;
    float daylight = 0; // soft daylight fraction including civil twilight
    WeatherState weather{};
    RenderSky sky{};
    RenderWorldLighting lighting{};
};

// Pure evaluation, suitable for seeking and replay. No wall clock or GPU state.
[[nodiscard]] DaylightSample sampleDaylightWeather(
    const DaylightCycle& cycle, const WeatherTransition& transition, double elapsedSeconds) noexcept;

// Call on an extracted frame after authored settings. Leaves point lights,
// camera, tone mapping, directional shadow settings and quality switches to
// the caller. The sky's linear gradient and exposure belong to the sample.
void applyDaylightWeather(RenderFrameInfo& frame, const DaylightSample& sample) noexcept;

// Apply once to each selected outdoor mesh. Water, panoramas and view models
// are excluded. The caller owns shelter classification and gameplay effects.
void applySurfaceWeather(RenderMesh3D& mesh, const DaylightSample& sample, float exposure = 1.0F) noexcept;

} // namespace novacore::render
