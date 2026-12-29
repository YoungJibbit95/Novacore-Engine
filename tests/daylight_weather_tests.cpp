#include "novacore/render/DaylightWeather.hpp"
#include "../engine/src/render/environment/DaylightOptics.hpp"
#include "../engine/src/render/environment/SkyEnvironment.hpp"
#include "../engine/src/render/lighting/DirectionalShadowMath.hpp"
#include "../engine/src/render/lighting/MeshLighting.hpp"
#include "../engine/src/render/vulkan/materials/MaterialFrame.hpp"
#include "../engine/src/render/vulkan/passes/environment/SkyParameters.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {
namespace render = novacore::render;
namespace detail = novacore::render::detail;
using novacore::math::Vec3;
using novacore::math::length;
using render::sampleDaylightWeather;

void require(bool ok, const char* message) {
    if (!ok) {
        std::cerr << "FAIL daylight: " << message << '\n';
        std::exit(1);
    }
}

bool close(float a, float b, float tolerance = 1.e-5F) {
    return std::abs(a - b) <= tolerance;
}

Vec3 rgb(const std::array<float, 4>& c) { return {c[0], c[1], c[2]}; }

namespace transport {
using std::abs;
using std::clamp;
using std::exp;
using std::max;
using vec3 = Vec3;
vec3 operator*(vec3 a, vec3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
vec3 mix(vec3 a, vec3 b, float t) { return a * (1.F - t) + b * t; }
#include "../shaders/vulkan/environment/atmosphere/daylight_transport.glsl"
} // namespace transport

Vec3 unpackDirection(std::uint32_t word) {
    float x = static_cast<float>(word & 65535U) / 65535.F * 2.F - 1.F;
    float y = static_cast<float>(word >> 16U) / 65535.F * 2.F - 1.F;
    const float z = 1.F - std::abs(x) - std::abs(y);
    x += std::copysign(1.F, x) * std::min(z, 0.F);
    y += std::copysign(1.F, y) * std::min(z, 0.F);
    const Vec3 v{x, y, z};
    return v * (1.F / length(v));
}

void twilight() {
    using namespace transport;
    require(twilightWeight(-.2F) == 0 && twilightWeight(.5F) == 0 &&
            twilightWeight(0) == 1, "twilight bounded at night and noon");
    render::DaylightCycle cycle{.startHour = 0, .dayDurationSeconds = 86400,
                                .latitudeDegrees = 0, .solarDeclinationDegrees = 0};
    for (float cover : {0.F, .45F, 1.F}) {
        render::WeatherTransition weather;
        weather.to.cloudCover = cover;
        const auto at = [&](double hour) { return sampleDaylightWeather(cycle, weather, hour * 3600); };
        auto prior = at(5);
        for (int step = 1; step <= 7200; ++step) {
            const auto s = at(5.0 + step / 3600.0);
            const auto horizon = rgb(s.sky.horizonColor);
            require(length(horizon - rgb(prior.sky.horizonColor)) < .003F &&
                    length(s.lighting.ambientRadiance - prior.lighting.ambientRadiance) < .003F,
                    "continuous upper atmosphere and diffuse fill");
            require(length(horizon - s.lighting.heightFog.radiance) == 0, "fog and sky share the horizon");
            prior = s;
        }
        const auto dawn = at(6), dusk = at(18), after = at(18.05);
        require(length(rgb(dawn.sky.horizonColor) - rgb(dusk.sky.horizonColor)) < .0001F &&
                dawn.lighting.sunDirection.x * dusk.lighting.sunDirection.x < -.99F,
                "east and west follow solar azimuth");
        const auto horizon = rgb(after.sky.horizonColor);
        const float arc = twilightWeight(after.lighting.sunDirection.y) * (1.F - .52F * cover);
        const auto sunward = twilightAir(horizon, 1, 0, arc);
        const auto away = twilightAir(horizon, -1, 0, arc);
        require(after.lighting.keyRadiance.lengthSquared() == 0 && sunward.x > away.x && sunward.z < away.z &&
                horizon.x > horizon.z, "warm sunset persists without a subterranean direct beam");
    }
    for (float ray : {.02F, .25F, .5F, 1.F}) {
        require(cloudOpacity(0, 1, ray) == 0 && cloudOpacity(1, 0, ray) == 0, "clear sky");
        float previous = 0;
        for (int i = 1; i <= 100; ++i) {
            const float opacity = cloudOpacity(i * .01F, .8F, ray);
            require(previous < opacity && opacity <= 1, "cloud extinction");
            previous = opacity;
        }
    }
    require(cloudOpacity(.5F, .8F, .15F) > cloudOpacity(.5F, .8F, .9F), "longer low cloud path");
    std::cout << "21600 twilight samples and 400 cloud depths passed\n";
}

void orbit() {
    render::DaylightCycle c{.startHour = 0, .dayDurationSeconds = 86400,
                            .latitudeDegrees = 0, .solarDeclinationDegrees = 0};
    const auto at = [&](double hour) { return sampleDaylightWeather(c, {}, hour * 3600); };
    const auto night = at(0);
    const auto noon = at(12);
    const auto sunset = at(17.7);
    require(close(noon.lighting.sunDirection.y, 1) && close(night.lighting.sunDirection.y, -1) &&
            close(at(6).lighting.sunDirection.x, 1) && close(at(18).lighting.sunDirection.x, -1),
            "equatorial cardinal directions");
    require(night.lighting.keyRadiance.lengthSquared() == 0 && night.sky.sunIntensity == 0 &&
            night.daylight == 0 && length(rgb(night.sky.zenithColor)) > .01F, "night floor and no subterranean sun");
    require(noon.lighting.keyRadiance.x > 1 && noon.sky.sunIntensity > 1 &&
            close(noon.sky.sunAngularRadiusDegrees, .27F), "linear HDR and angular radius");
    require(sunset.lighting.keyRadiance.x > 3.F * sunset.lighting.keyRadiance.z &&
            sunset.sky.horizonColor[0] > sunset.sky.horizonColor[2], "sunset chromaticity");
    require(length(at(-1).lighting.sunDirection - at(23).lighting.sunDirection) < 1.e-6F &&
            length(at(24).lighting.sunDirection - night.lighting.sunDirection) < 1.e-6F, "cycle wrap");
    c.northYawDegrees = 90;
    require(close(at(6).lighting.sunDirection.z, -1), "north offset");
    c.dayDurationSeconds = 0;
    require(at(15).solarHour == 0 && at(15).sky.cloudSeconds != 0, "independent sun and wind clocks");

    float peakError = 0;
    for (float latitude : {-90.F, -62.F, 0.F, 45.F, 90.F}) {
        for (float season : {-23.44F, 0.F, 23.44F}) {
            c = {.startHour = 0, .dayDurationSeconds = 1440, .latitudeDegrees = latitude,
                 .solarDeclinationDegrees = season, .northYawDegrees = 17};
            auto previous = sampleDaylightWeather(c, {}, -1).lighting.sunDirection;
            for (int i = 0; i < 1440; ++i) {
                const auto s = sampleDaylightWeather(c, {}, i);
                const auto direction = s.lighting.sunDirection;
                require(close(length(direction), 1) && length(direction - previous) < .0045F, "sun continuity");
                previous = direction;
                const auto shadow = detail::directionalShadowCamera({1, 3, 5}, direction, 80, 2048);
                const auto push = detail::pushConstantsForSky(s.sky, {}, s.lighting, 1920, 1080);
                const auto mesh = unpackDirection(detail::packMeshLayerLighting(s.lighting).sunDirection);
                require(shadow && length(shadow->towardSun - rgb(push.sunDirectionSize)) < 1.e-6F,
                        "sky and shadow orientation");
                peakError = std::max(peakError, length(direction - mesh));
                require(s.sky.cloudSeconds >= 0 && s.sky.cloudSeconds < 2048 &&
                        length(s.lighting.ambientRadiance) > .01F &&
                        (direction.y > 0 || s.lighting.keyRadiance.lengthSquared() == 0), "finite solar inputs");
            }
        }
    }
    require(peakError < .00007F, "packed direction error");
    std::cout << "21600 solar positions, peak packed direction distance " << peakError << '\n';
}

void weather() {
    const render::DaylightCycle c{.dayDurationSeconds = 0};
    render::WeatherTransition w{};
    w.from = {.cloudCover = .05F, .haze = .1F, .windSpeed = .5F};
    w.to = {.cloudCover = 1, .haze = .8F, .precipitation = 1, .wetness = .9F, .snow = .2F, .windSpeed = 2.5F};
    w.startSeconds = 100;
    w.durationSeconds = 40;
    w.cloudPhaseSeconds = 2040;
    const auto sample = [&](double t) { return sampleDaylightWeather(c, w, t); };
    const auto a = sample(100), b = sample(120), d = sample(140);
    require(close(sample(90).sky.cloudSeconds, 2035) && close(a.sky.cloudSeconds, 2040) &&
            close(b.sky.cloudSeconds, 9.5F) && close(d.sky.cloudSeconds, 52) &&
            close(sample(142).sky.cloudSeconds, 57), "analytic cloud phase integral and wrap");
    require(close(b.weather.precipitation, .5F) && close(b.weather.wetness, .45F) &&
            close(b.weather.windSpeed, 1.5F) && close(d.weather.windSpeed, 2.5F), "weather easing");
    require(d.lighting.keyRadiance.x < .1F * a.lighting.keyRadiance.x &&
            d.lighting.heightFog.density > a.lighting.heightFog.density &&
            transport::cloudDeckShift(d.sky.cloudStrength) > transport::cloudDeckShift(a.sky.cloudStrength) &&
            d.sky.cloudStrength > a.sky.cloudStrength, "overcast attenuation");
    require(sample(120).sky.cloudSeconds == b.sky.cloudSeconds, "seek invariance");
    auto restart = w;
    restart.startSeconds = 120;
    restart.from = b.weather;
    restart.cloudPhaseSeconds = b.sky.cloudSeconds;
    const auto retarget = sampleDaylightWeather(c, restart, 120);
    require(retarget.sky.cloudSeconds == b.sky.cloudSeconds && retarget.sky.zenithColor == b.sky.zenithColor,
            "mid-transition retarget");
    w.durationSeconds = 0;
    require(sample(99).weather.precipitation == 0 && sample(100).weather.precipitation == 1 &&
            close(sample(101).sky.cloudSeconds, 2042.5F), "instant transition");

    render::RenderMesh3D mesh;
    render::applySurfaceWeather(mesh, d, .5F);
    const auto word = detail::packMeshSurfaceResponse(mesh, true, 0, 0);
    require(close(mesh.surfaceWetness, .45F) && close(mesh.surfaceSnow, .1F) &&
            word == detail::packUnitPair(.1125F, .1F), "material packing");
    render::applySurfaceWeather(mesh, d, 0);
    require(mesh.surfaceWetness == 0 && mesh.surfaceSnow == 0, "shelter mask");
    for (int mode = 0; mode < 3; ++mode) {
        mesh = {};
        if (mode == 0) mesh.surfaceRippleSeconds = 0;
        if (mode == 1) mesh.skyPanorama = true;
        if (mode == 2) mesh.layer = render::RenderMeshLayer::ViewModel;
        render::applySurfaceWeather(mesh, d);
        require(mesh.surfaceWetness == 0 && mesh.surfaceSnow == 0, "water, panorama and weapon exclusion");
    }
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    w.to = {nan, inf, -1, 2, nan, inf};
    w.startSeconds = nan;
    w.durationSeconds = -1;
    const auto safe = sampleDaylightWeather({nan, inf, nan, -inf, nan, inf}, w, nan);
    require(close(length(safe.lighting.sunDirection), 1) && safe.weather.precipitation == 0 &&
            safe.weather.wetness == 1 && safe.weather.snow == 0 && safe.weather.windSpeed == 1 &&
            detail::skyReflectionSnapshot(safe.sky).has_value(), "non-finite and out-of-range controls");
}


void frameContract() {
    render::RenderFrameInfo frame{};
    frame.directionalShadows = {true, 2048, 92.F};
    frame.camera3D.position = {-184.4F, 126.F, 325.F};
    frame.camera3D.pitchDegrees = -34.F;
    frame.camera3D.yawDegrees = 11.F;
    frame.camera3D.rollDegrees = 29.F;
    frame.lighting.pointLightCount = 1;
    frame.lighting.pointLights[0] = {{8, 4, 1}, 9, {1, .2F, .4F}, 2.F};
    frame.lighting.contactShadowsEnabled = false;
    frame.materialTexturesEnabled = true;
    frame.skyEnvironmentReflectionsEnabled = true;
    frame.sky.enabled = true;
    const auto legacy = detail::pushConstantsForSky(frame.sky, frame.camera3D, frame.lighting, 1920, 1080);
    require(!frame.sky.dynamicDaylight && legacy.parameters[0] < 1.F && legacy.rayDown[3] < 0.F &&
            detail::skyReflectionSnapshot(frame.sky) == detail::skyRadianceSnapshot(frame.sky), "default sky path");
    frame.sky.solarAtmosphere = true;
    require(detail::skyReflectionSnapshot(frame.sky) == detail::skyRadianceSnapshot(frame.sky), "static solar path");

    const auto state = sampleDaylightWeather({.seaLevelMeters = 26}, {}, 103.5);
    render::applyDaylightWeather(frame, state);
    require(frame.lighting.pointLightCount == 1 && frame.lighting.pointLights[0].intensity == 2 &&
            !frame.lighting.contactShadowsEnabled && !frame.resetTemporalHistory && !frame.waitForSkyEnvironment &&
            frame.directionalShadows.enabled && frame.directionalShadows.resolution == 2048 &&
            frame.materialTexturesEnabled && frame.skyEnvironmentReflectionsEnabled, "preserve caller settings");
    const auto sky = detail::pushConstantsForSky(frame.sky, frame.camera3D, frame.lighting, 1920, 1080);
    require(close(sky.zenithColor[3], state.lighting.keyRadiance.x) &&
            close(sky.horizonColor[3], state.lighting.keyRadiance.y) &&
            close(sky.groundColor[3], state.lighting.keyRadiance.z) &&
            close(sky.rayDown[3], state.sky.cloudSeconds), "key chromaticity and clock");
    require(close(sky.parameters[0] - 2.F, 64.F - 184.4F * .00265F) &&
            close(sky.parameters[1], 325.F * .00265F) && close(sky.parameters[2], .9F),
            "free camera cloud offset and reference altitude");
    frame.camera3D.yawDegrees += 80.F;
    const auto turned = detail::pushConstantsForSky(frame.sky, frame.camera3D, frame.lighting, 1920, 1080);
    require(turned.parameters == sky.parameters && turned.rayForwardHaze != sky.rayForwardHaze &&
            turned.sunDirectionSize == sky.sunDirectionSize, "camera rotation leaves wind and sun fixed");
    frame.camera3D.position.y = 1200;
    require(detail::pushConstantsForSky(frame.sky, frame.camera3D, frame.lighting, 1920, 1080).parameters[2] == 0,
            "camera above cloud deck");
    std::array<detail::MaterialFrameUniforms, 3> layers{};
    detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), frame,
                               1920, 1080, false, true, true);
    for (const auto& layer : layers) {
        require(layer.inspection[2] == 1 && layer.parameters[1] == 1 && layer.parameters[3] == 1 &&
                rgb(layer.skyZenith).x == state.sky.zenithColor[0] &&
                rgb(layer.skyHorizon).y == state.sky.horizonColor[1] &&
                rgb(layer.skyGround).z == state.sky.groundColor[2] && layer.skyGround[3] == 26 &&
                layer.solarAtmosphere[0] == sky.rayDown[3] && layer.solarAtmosphere[1] == sky.rayRightCloud[3] &&
                layer.solarAtmosphere[2] == sky.rayForwardHaze[3], "per-layer material payload");
    }
    require(layers[0].fogColorDensity[3] > 0 && layers[1].fogColorDensity[3] == 0 &&
            layers[2].fogColorDensity[3] == 0, "fog excludes view model and panorama");
}

void reflectionBasis() {
    const auto sample = sampleDaylightWeather({}, {}, 0.0);
    const auto source = detail::skyReflectionSnapshot(sample.sky);
    require(source.has_value(), "valid reflection basis");
    const auto basis = detail::generateSkyEnvironment(*source, false);
    float peakError = 0;
    for (const auto hour : {0.0, 12.0, 17.7}) {
        const auto day = sampleDaylightWeather({.startHour = hour, .solarDeclinationDegrees = 0}, {}, 0.0);
        const auto gradient = detail::skyRadianceSnapshot(day.sky);
        require(gradient && detail::skyReflectionSnapshot(day.sky) == source, "immutable basis");
        const auto direct = detail::generateSkyEnvironment(*gradient, false);
        require(basis.cube.size() == direct.cube.size() && basis.cube.size() == detail::skyCubeFloatCount(),
                "all GGX mips present");
        for (std::size_t i = 0; i < direct.cube.size(); i += 4) {
            const Vec3 weights{basis.cube[i], basis.cube[i + 1], basis.cube[i + 2]};
            const auto color = transport::daylightRadiance(weights, rgb(day.sky.zenithColor),
                                                        rgb(day.sky.horizonColor), rgb(day.sky.groundColor));
            const Vec3 target{direct.cube[i], direct.cube[i + 1], direct.cube[i + 2]};
            const float error = length(color - target);
            require(error < 3.e-6F && close(weights.x + weights.y + weights.z, 1), "prefilter linearity");
            peakError = std::max(peakError, error);
        }
    }
    render::WeatherTransition storm{};
    storm.to = {1, 1, 1, 1, 1, 5};
    storm.durationSeconds = 1200;
    detail::SkyEnvironmentGenerationGate gate;
    int attempts = 0;
    for (int tick = 0; tick <= 1200; ++tick) {
        const auto s = sampleDaylightWeather({}, storm, tick);
        const auto current = detail::skyReflectionSnapshot(s.sky);
        require(current == source, "stable bake inputs during travel");
        if (gate.observe(current, detail::SkyEnvironmentGenerationGate::Clock::time_point{} +
                                  std::chrono::seconds(tick))) {
            ++attempts;
            gate.finishAttempt(true);
        }
    }
    require(attempts == 1, "per-frame rebake");
    std::cout << "3 complete GGX cubes, " << basis.cube.size() / 4
              << " texels per cube, peak distance " << peakError << ", " << attempts << " scheduled bake\n";
}

void air() {
    namespace optics = detail::daylight;
    float peakError = 0;
    auto previous = optics::airMass(0);
    require(previous.molecular > 30 && previous.aerosol > previous.molecular && previous.ozone > 8,
            "spherical horizon paths");
    for (int i = 1; i <= 4096; ++i) {
        const float elevation = static_cast<float>(i) / 4096;
        const auto a = optics::airMass(elevation);
        require(a.molecular <= previous.molecular && a.ozone <= previous.ozone &&
                a.aerosol <= previous.aerosol && a.ozone >= 1, "column monotonicity");
        previous = a;
        const auto transfer = optics::transport(a, 0);
        const auto clear = transfer.beam, hazy = optics::transport(a, 1).beam;
        const auto energy = clear + transfer.scatter;
        require(energy.x <= 1.F && energy.y <= 1.F && energy.z <= 1.F, "column energy bound");
        require(clear.x >= clear.y && clear.y >= clear.z && clear.x >= hazy.x &&
                clear.z >= hazy.z && hazy.z >= 0, "spectral transmittance");
        const float start = 1000.F * elevation;
        const float end = 23000.F * elevation * elevation;
        const float path = std::hypot(120.F, end - start);
        const float depth = transport::molecularDepth(start, end, path);
        const double slope = static_cast<double>(end - start) / 8000.0;
        const double reference = .000018 * path * std::exp(-start / 8000.0) *
                                 (slope == 0 ? 1.0 : -std::expm1(-slope) / slope);
        const float error = static_cast<float>(std::abs(depth / reference - 1));
        require(error < 1.e-5F && depth == transport::molecularDepth(end, start, path), "altitude integral");
        peakError = std::max(peakError, error);
    }
    require(close(previous.aerosol, 1) && close(previous.molecular, 1) && close(previous.ozone, 1),
            "overhead normalization");
    const auto s = sampleDaylightWeather({}, {}, 0);
    const auto sky = rgb(s.sky.horizonColor);
    const auto scatter = [&](float visibility) {
        return transport::daylightInscatter(sky, rgb(s.sky.zenithColor), rgb(s.sky.groundColor),
                                            s.lighting.keyRadiance, 0, 1, 2, .5F, visibility);
    };
    require(length(scatter(0) - sky) == 0 && length(scatter(1)) > length(sky), "solar occlusion leaves diffuse air");
    require(transport::molecularDepth(5000, 5000, 500) < transport::molecularDepth(0, 0, 500) &&
            transport::molecularDepth(0, 0, 200) > transport::molecularDepth(0, 0, 100),
            "height and depth ordering");
    std::cout << "4096 air paths, peak relative error " << peakError << '\n';
}
} // namespace

int main() {
    twilight();
    orbit();
    weather();
    frameContract();
    reflectionBasis();
    air();
    std::cout << "PASS daylight and weather CPU contracts\n";
}

