#pragma once

#include "novacore/render/Renderer.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <optional>
#include <vector>

namespace novacore::render::detail {

// Shared by the visible sky and specular reflections. Negative time selects
// the legacy atmosphere. The wind advances by exactly two and one noise tiles
// over this period (see solar_atmosphere.glsl).
[[nodiscard]] inline std::array<float, 4> solarAtmosphereParameters(const RenderSky& sky) {
    if (!sky.enabled || !sky.solarAtmosphere) return {-1, 0, 0, 0};
    constexpr float period = 2048.0F;
    float seconds = std::isfinite(sky.cloudSeconds) ? std::fmod(sky.cloudSeconds, period) : 0.0F;
    if (seconds < 0) seconds += period;
    const auto bounded = [](float value, float maximum) {
        return std::isfinite(value) ? std::clamp(value, 0.0F, maximum) : 0.0F;
    };
    return {seconds, bounded(sky.cloudStrength, 1), bounded(sky.hazeStrength, 1), sky.dynamicDaylight ? 1.F : bounded(sky.exposure, 4)};
}

// Immutable, pre-display linear radiance. No camera, direct solar disc/glow,
// or display tone-map inputs. Exposure multiplies radiance exactly once.
struct SkyRadianceSnapshot final {
    std::array<float, 3> zenith{}, horizon{}, ground{};
    float horizonHeight{}, gradientPower{}, exposure{}, haze{}, clouds{};
    bool operator==(const SkyRadianceSnapshot&) const = default;
};
[[nodiscard]] std::optional<SkyRadianceSnapshot> skyRadianceSnapshot(const RenderSky& sky);
// In daylight mode the GPU recombines prefiltered linear gradient weights
// with this frame's radiance. Only the weights belong to the immutable bake.
[[nodiscard]] std::optional<SkyRadianceSnapshot> skyReflectionSnapshot(const RenderSky& sky);
[[nodiscard]] math::Vec3 skyRadiance(const SkyRadianceSnapshot& sky, math::Vec3 unitDirection);
// Vulkan cube layer order +X,-X,+Y,-Y,+Z,-Z, with texel t increasing downward.
[[nodiscard]] math::Vec3 skyCubeDirection(std::uint32_t face, float s, float t);

inline constexpr std::uint32_t skyCubeSize = 128;
inline constexpr std::uint32_t skyCubeMipLevels = 8;
inline constexpr std::uint32_t skyPrefilterSamples = 64;
inline constexpr std::uint32_t skyBrdfSize = 64;
inline constexpr std::uint32_t skyBrdfSamples = 128;
struct SkyEnvironmentPixels final {
    // Mip-major, face-major, row-major RGBA32F. Each face is tightly packed.
    std::vector<float> cube;
    // Row-major RG32F: x=NdotV, y=perceptual roughness; split-sum A,B.
    std::vector<float> brdf;
};
[[nodiscard]] std::size_t skyCubeFloatCount();
[[nodiscard]] SkyEnvironmentPixels generateSkyEnvironment(const SkyRadianceSnapshot& sky, bool includeBrdf);

// Two equal observations and a two-second cooldown; at most three attempts per
// source activation. Suspension (pending upload/invalid camera) does not reset
// attempts. Only explicit feature/source off resets that limit. Successful maps
// are never regenerated while their immutable source still matches.
struct SkyEnvironmentGenerationGate final {
    using Clock = std::chrono::steady_clock;
    std::optional<SkyRadianceSnapshot> observed, attempted, completed;
    std::uint32_t stableCount = 0;
    std::uint32_t attemptCount = 0;
    std::optional<Clock::time_point> lastAttempt;
    void suspend();
    void deactivate();
    void finishAttempt(bool success);
    bool observe(const std::optional<SkyRadianceSnapshot>& source, Clock::time_point now, bool workerAvailable = true);
};

} // namespace novacore::render::detail
