#include "novacore/render/DaylightWeather.hpp"
#include "DaylightOptics.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace novacore::render {
namespace {
using math::Vec3;
constexpr double radians = std::numbers::pi / 180.0;

[[nodiscard]] float bounded(float x, float fallback = 0.F, float low = 0.F, float high = 1.F) noexcept {
    return std::isfinite(x) ? std::clamp(x, low, high) : fallback;
}

[[nodiscard]] double clockSeconds(double x) noexcept {
    return std::isfinite(x) ? std::clamp(x, -1.0e12, 1.0e12) : 0.0;
}

[[nodiscard]] double wrap(double x, double period) noexcept {
    const double r = std::fmod(x, period);
    return r < 0 ? r + period : r;
}

[[nodiscard]] float smooth(float low, float high, float value) noexcept {
    const float t = std::clamp((value - low) / (high - low), 0.F, 1.F);
    return t * t * (3.F - 2.F * t);
}

[[nodiscard]] Vec3 blend(Vec3 from, Vec3 to, float t) noexcept {
    return from * (1.F - t) + to * t;
}

[[nodiscard]] std::array<float, 4> color(Vec3 rgb) noexcept {
    return {rgb.x, rgb.y, rgb.z, 1.F};
}

[[nodiscard]] WeatherState sanitize(WeatherState s) noexcept {
    return {bounded(s.cloudCover, .25F), bounded(s.haze, .15F), bounded(s.precipitation),
            bounded(s.wetness), bounded(s.snow), bounded(s.windSpeed, 1.F, 0.F, 8.F)};
}

void sampleWeather(DaylightSample& result, const WeatherTransition& transition, double time) noexcept {
    const auto a = sanitize(transition.from);
    const auto b = sanitize(transition.to);
    const double dt = time - clockSeconds(transition.startSeconds);
    const double duration = std::max(clockSeconds(transition.durationSeconds), 0.0);
    const double u = dt < 0 ? 0.0 : dt >= duration ? 1.0 : dt / duration;
    const auto t = static_cast<float>(u * u * (3.0 - 2.0 * u));
    result.weather = {std::lerp(a.cloudCover, b.cloudCover, t), std::lerp(a.haze, b.haze, t),
                      std::lerp(a.precipitation, b.precipitation, t), std::lerp(a.wetness, b.wetness, t),
                      std::lerp(a.snow, b.snow, t), std::lerp(a.windSpeed, b.windSpeed, t)};

    // Integral of smoothstep, then linear continuation. Multiplying the
    // current speed by elapsed time instead would make the cloud deck jump.
    const double ramp = duration * u * u * u * (1.0 - 0.5 * u) + std::max(0.0, dt - duration);
    const double phase = clockSeconds(transition.cloudPhaseSeconds) + dt * a.windSpeed +
                         (static_cast<double>(b.windSpeed) - a.windSpeed) * ramp;
    result.sky.cloudSeconds = static_cast<float>(wrap(phase, 2048.0));
    if (result.sky.cloudSeconds >= 2048.F) result.sky.cloudSeconds = 0.F;
}

void sampleOrbit(DaylightSample& result, const DaylightCycle& cycle, double time) noexcept {
    const double period = clockSeconds(cycle.dayDurationSeconds);
    const double advance = period > 0 ? 24.0 * (std::fmod(time, period) / period) : 0.0;
    const double initial = std::isfinite(cycle.startHour) ? wrap(cycle.startHour, 24.0) : 12.0;
    result.solarHour = wrap(initial + advance, 24.0);
    const double angle = (result.solarHour - 12.0) * (15.0 * radians);
    const double latitude = radians * bounded(cycle.latitudeDegrees, 45, -90, 90);
    const double declination = radians * bounded(cycle.solarDeclinationDegrees, 12, -90, 90);
    const double yaw = radians * (std::isfinite(cycle.northYawDegrees)
                                   ? std::remainder(static_cast<double>(cycle.northYawDegrees), 360.0) : 0.0);
    const double equator = std::cos(declination) * std::cos(angle);
    const double east = -std::cos(declination) * std::sin(angle);
    const double north = std::cos(latitude) * std::sin(declination) - std::sin(latitude) * equator;
    const double up = std::sin(latitude) * std::sin(declination) + std::cos(latitude) * equator;
    result.lighting.sunDirection = {static_cast<float>(east * std::cos(yaw) + north * std::sin(yaw)),
                                    static_cast<float>(up),
                                    static_cast<float>(north * std::cos(yaw) - east * std::sin(yaw))};
    result.elevationDegrees = static_cast<float>(std::asin(std::clamp(up, -1.0, 1.0)) / radians);
    result.daylight = smooth(-6.F, 7.F, result.elevationDegrees);
}

void illuminate(DaylightSample& s, float seaLevel) noexcept {
    using detail::daylight::airMass;
    using detail::daylight::skyColumn;
    using detail::daylight::transport;
    auto& l = s.lighting;
    auto& sky = s.sky;
    const auto w = s.weather;
    const float y = l.sunDirection.y;
    const float rise = smooth(0.F, .27F, s.elevationDegrees);
    const float high = smooth(0.0F, .65F, y);
    const float twilight = smooth(-10.F, -1.F, s.elevationDegrees) * (1.F - smooth(.02F, .32F, y));
    const float cloud = std::lerp(w.cloudCover, 1.F, .85F * w.precipitation);
    const float haze = std::lerp(w.haze, 1.F, .62F * w.precipitation);
    const float deck = cloud * cloud;
    const auto beam = transport(airMass(y), haze).beam;
    const float direct = rise * std::exp(-2.2F * deck - 1.4F * w.precipitation);
    l.keyRadiance = beam * (3.8F * direct);

    // Low-order sky view. Sunlight reaches upper layers after ground sunset.
    // Use a shorter slant path there. A diffuse return from the cloud deck
    // shifts the zenith toward the horizon and reduces directional contrast.
    // At 6 km the blue column is shorter and most aerosols are below us.
    // When the sun dips, the ray first descends to its tangent altitude.
    // Subtract the outward segment from two tangent half-columns. Keep
    // the stratospheric ozone column above this low scattering layer.
    const auto upperBeam = [&] {
        constexpr float altitude = 6.F;
        const auto outward = airMass(std::abs(y));
        const float depression = std::min(y, 0.F);
        const float tangent = altitude - 6377.F * depression * depression /
            (1.F + std::sqrt(std::max(0.F, 1.F - depression * depression)));
        const auto grazing = airMass(0.F);
        const auto column = [&](float mass, float horizontal, float scale) {
            const float up = mass * std::exp(-altitude / scale);
            return y >= 0.F ? up : 2.F * horizontal * std::exp(-std::max(tangent, 0.F) / scale) - up;
        };
        const auto path = detail::daylight::AirMass{
            column(outward.molecular, grazing.molecular, 8.F),
            column(outward.aerosol, grazing.aerosol, 1.2F), outward.ozone};
        return transport(path, haze).beam * smooth(0.F, 1.5F, tangent);
    }();
    const Vec3 night{.012F, .023F, .052F};
    const Vec3 sunset = upperBeam * (twilight * (1.F - .48F * deck));
    const float daylightEnergy = s.daylight * (.29F + .71F * high);
    // Sample the zenith and the bottom five degrees of visible sky. The
    // horizon anchor represents a band, not an infinitely long flat ray.
    const Vec3 incident = blend({1.F, 1.F, 1.F}, upperBeam, .46F);
    const Vec3 scattered = skyColumn(1.F, haze, incident) * 3.2F;
    const Vec3 veil = skyColumn(.087F, haze, incident) * .99F;
    const float rainLoss = 1.F - .46F * w.precipitation;
    const Vec3 zenith = (night * (1.F - s.daylight) +
                         blend(scattered, {.46F, .54F, .62F}, deck) * daylightEnergy +
                         sunset * .045F + Vec3{.012F, .041F, .095F} * twilight) * rainLoss;
    const Vec3 horizon = (night * (1.65F * (1.F - s.daylight)) +
                          blend(veil, {.68F, .73F, .77F}, deck) * daylightEnergy +
                          sunset * .78F) * rainLoss;
    const Vec3 ground = (horizon + zenith) * (.064F + .21F * w.snow - .018F * w.wetness);

    sky.enabled = true;
    sky.solarAtmosphere = true;
    sky.dynamicDaylight = true;
    sky.zenithColor = color(zenith);
    sky.horizonColor = color(horizon);
    sky.groundColor = color(ground);
    sky.horizonHeight = .5F;
    sky.gradientPower = 1.15F;
    sky.exposure = 1.F;
    sky.sunAngularRadiusDegrees = .27F;
    sky.sunIntensity = 6.F * std::min(1.F, std::max({l.keyRadiance.x, l.keyRadiance.y, l.keyRadiance.z}));
    sky.hazeStrength = haze;
    sky.cloudStrength = cloud;

    const Vec3 fill{-l.sunDirection.x, .85F, -l.sunDirection.z};
    l.fillDirection = fill * (1.F / std::sqrt(fill.lengthSquared()));
    l.ambientIntensity = .36F + .16F * deck;
    l.fillIntensity = .16F * (1.F - .6F * deck);
    // Low sunlight lights a narrow horizon band. Keep the opposite fill
    // and diffuse hemisphere cooler than the sun-facing air.
    l.ambientRadiance = zenith * (.77F + .29F * twilight) +
                        horizon * (.76F - .29F * twilight) + ground * .48F;
    l.fillRadiance = blend(zenith, horizon, .45F - .28F * twilight);
    l.contactShadowOpacity = .42F * direct;
    auto& fog = l.heightFog;
    fog.radiance = horizon;
    fog.density = .00055F + .0026F * haze + .004F * w.precipitation;
    fog.referenceHeight = bounded(seaLevel, 0.F, -100000.F, 100000.F);
    fog.heightFalloff = .033F - .021F * w.precipitation;
    fog.startDistance = 1.25F;
    fog.anisotropy = .27F + .24F * haze;
    fog.solarScattering = true;
}
} // namespace

DaylightSample sampleDaylightWeather(const DaylightCycle& cycle, const WeatherTransition& transition,
                                     double elapsedSeconds) noexcept {
    DaylightSample sample{};
    const auto time = clockSeconds(elapsedSeconds);
    sampleWeather(sample, transition, time);
    sampleOrbit(sample, cycle, time);
    illuminate(sample, cycle.seaLevelMeters);
    return sample;
}

void applyDaylightWeather(RenderFrameInfo& frame, const DaylightSample& sample) noexcept {
    const auto& source = sample.lighting;
    auto& target = frame.lighting;
    target.sunDirection = source.sunDirection;
    target.fillDirection = source.fillDirection;
    target.keyRadiance = source.keyRadiance;
    target.fillRadiance = source.fillRadiance;
    target.ambientRadiance = source.ambientRadiance;
    target.ambientIntensity = source.ambientIntensity;
    target.fillIntensity = source.fillIntensity;
    target.contactShadowOpacity = source.contactShadowOpacity;
    target.heightFog = source.heightFog;
    frame.sky = sample.sky;
}

void applySurfaceWeather(RenderMesh3D& mesh, const DaylightSample& sample, float exposure) noexcept {
    if (mesh.layer != RenderMeshLayer::World || mesh.skyPanorama ||
        (std::isfinite(mesh.surfaceRippleSeconds) && mesh.surfaceRippleSeconds >= 0.F)) return;
    mesh.surfaceWetness = bounded(sample.weather.wetness) * bounded(exposure);
    mesh.surfaceSnow = bounded(sample.weather.snow) * bounded(exposure);
}

} // namespace novacore::render
