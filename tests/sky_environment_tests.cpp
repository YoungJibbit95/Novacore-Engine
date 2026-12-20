#include "../engine/src/render/vulkan/materials/MaterialFrame.hpp"
#include "../engine/src/render/environment/SkyEnvironment.hpp"
#include "../engine/src/render/lighting/HemisphereAmbient.hpp"
#include "../engine/src/render/lighting/DirectionalShadowMath.hpp"
#include "../engine/src/render/vulkan/passes/environment/SkyParameters.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

namespace {
namespace cloud {
using std::clamp;
#include "../shaders/vulkan/environment/atmosphere/cloud_shadow_math.glsl"
} // namespace cloud
namespace fog {
using std::clamp;
using std::exp;
using std::max;
#include "../shaders/vulkan/environment/atmosphere/fog_transport.glsl"
} // namespace fog
namespace detail = novacore::render::detail;
using novacore::math::Vec3;
int failures = 0;
void expect(bool value, const char* message) {
    if (!value) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}
bool near(float a, float b, float tolerance = .00001F) { return std::abs(a - b) < tolerance; }
bool near(Vec3 a, Vec3 b) { return near(a.x, b.x) && near(a.y, b.y) && near(a.z, b.z); }

void testFogTransport() {
    expect(near(fog::fogDensityScale(.5F, .5F), 1.0F) && near(fog::fogDensityScale(0, 0), .64F) &&
               near(fog::fogDensityScale(1, 1), 1.36F),
           "moving banks perturb the optical depth around the authored density within a bounded range");
    expect(fog::fogShadowSamples == 6, "solar fog uses a fixed budget of six shadow gathers");
    for (float slope : {-19.F, 0.F, 19.F}) {
        for (float depth : {0.F, .3F, 1.e6F}) {
            float total = 0, nearHalf = 0;
            for (int i = 0; i < fog::fogShadowSamples; ++i) {
                const float t = (static_cast<float>(i) + .5F) / fog::fogShadowSamples;
                const float weight = fog::fogSampleWeight(t, slope, depth);
                total += weight;
                if (t < .5F) nearHalf += weight;
            }
            expect(std::isfinite(total) && total > 0 && near(fog::fogSunVisibility(0, total, 1), 1) &&
                       near(fog::fogSunVisibility(total, total, 1), .1F) &&
                       near(fog::fogSunVisibility(total, total, .5F), .55F) &&
                       near(fog::fogSunVisibility(total, total, 0), 1),
                   "occlusion attenuates only the covered segment and remains finite at extreme extinction");
            if (slope == 0 && depth == 0)
                expect(near(fog::fogSunVisibility(nearHalf, total, 1), .55F), "uniform mist weights equal strata equally");
            if (depth > slope) expect(nearHalf > total * .5F, "extinction prioritizes the nearest air");
        }
    }
}

void testHemisphereAmbient() {
    novacore::render::RenderSky sky;
    sky.enabled = true;
    sky.cloudStrength = 0;
    sky.hazeStrength = 0;
    sky.zenithColor = {0.1F, 0.4F, 1.0F, 1};
    sky.horizonColor = {0.3F, 0.3F, 0.3F, 1};
    sky.groundColor = {1.0F, 0.4F, 0.1F, 1};
    sky.horizonHeight = 0.5F;
    sky.gradientPower = 1;
    const auto slope = detail::hemisphereAmbientSlope(sky);
    expect(slope[0] < -0.1F && near(slope[1], 0) && slope[2] > 0.1F,
           "warm ground and cool sky illuminate opposing faces in their own colors");
    for (float channel : slope) {
        expect(std::isfinite(channel) && std::abs(channel) <= 0.5F,
               "the diffuse approximation stays within half of authored ambient");
    }
    const std::array<float, 4> neutral{};
    auto invalidSky = sky;
    invalidSky.zenithColor[1] = std::numeric_limits<float>::quiet_NaN();
    expect(detail::hemisphereAmbientSlope(invalidSky) == neutral,
           "invalid input keeps the entire ambient response neutral");
    sky.exposure = 0;
    expect(detail::hemisphereAmbientSlope(sky) == neutral, "zero exposure has no sky contribution");
    sky.exposure = 1;
    sky.enabled = false;
    expect(detail::hemisphereAmbientSlope(sky) == neutral, "disabled sky keeps flat authored ambient");
    sky.enabled = true;
    sky.zenithColor = sky.groundColor = sky.horizonColor;
    expect(detail::hemisphereAmbientSlope(sky) == neutral, "uniform sky has no directional bias");
}

void testCloudShadow() {
    expect(near(cloud::cloudWindX(2048), 128) && near(cloud::cloudWindY(2048), 64),
           "both cloud wind coordinates wrap by whole 64-cell sky noise periods");
    expect(near(cloud::cloudShadowHeight(0), 1) && near(cloud::cloudShadowHeight(1000), 0),
           "cloud projection is bounded at and above its virtual layer");
    for (float density : {0.F, .5F, 1.F}) {
        for (float cover : {0.F, .5F, 1.F}) {
            for (float sun : {-1.F, .03F, .1F, .2F, 1.F}) {
                const float visibility = cloud::cloudShadowVisibility(density, cover, sun, 1);
                expect(visibility >= .76F && visibility <= 1.F,
                       "cloud visibility remains a subtle bounded sunlight multiplier");
                if (density == 0 || cover == 0 || sun <= .03F)
                    expect(near(visibility, 1), "clear or below-horizon sunlight is unchanged");
            }
        }
    }
    expect(near(cloud::cloudShadowVisibility(1, 1, 1, 1), .76F) &&
           near(cloud::cloudShadowVisibility(1, 1, 1, 0), 1),
           "cloud shadow fades continuously out at the layer");
}

void testSolarAtmosphere() {
    using namespace novacore::render;
    RenderSky sky{true};
    RenderWorldLighting lighting;
    lighting.sunDirection = {-3, 5, 2};
    lighting.keyRadiance = {3, 1.5F, .75F};
    const auto legacy = detail::pushConstantsForSky(sky, {}, lighting, 1280, 720);
    expect(legacy.rayDown[3] < 0 && !sky.solarAtmosphere && sky.cloudSeconds == 0,
           "existing aggregate initialization keeps the legacy sky");
    sky.solarAtmosphere = true;
    sky.cloudSeconds = 12.5F;
    sky.cloudStrength = .8F;
    sky.sunAngularRadiusDegrees = .27F;
    const auto sun = detail::pushConstantsForSky(sky, {}, lighting, 1280, 720);
    const auto shadow = detail::directionalShadowCamera({}, lighting.sunDirection, 80, 2048);
    const Vec3 direction{sun.sunDirectionSize[0], sun.sunDirectionSize[1], sun.sunDirectionSize[2]};
    expect(shadow && near(direction, shadow->towardSun) && near(direction, shadow->forward * -1.0F) &&
               near(sun.sunDirectionSize[3], .004712389F),
           "disc points toward the directional light, opposite the shadow camera's forward axis");
    expect(sun.zenithColor[3] == 3 && sun.horizonColor[3] == 1.5F && sun.groundColor[3] == .75F &&
               sun.rayRightCloud[3] == .8F && sun.rayDown[3] == 12.5F && sizeof(sun) == 128,
           "sky packs the linear key, cloud cover and explicit time within 128 bytes");
    const auto source = detail::skyRadianceSnapshot(sky);
    expect(source && source->clouds == 0, "dynamic clouds do not also bake the legacy cloud pattern");
    sky.cloudSeconds += 2048;
    expect(detail::solarAtmosphereParameters(sky)[0] == sun.rayDown[3], "wind phases repeat after a whole tile cycle");
    sky.cloudSeconds = -1;
    expect(detail::solarAtmosphereParameters(sky)[0] == 2047, "negative replay time wraps into the active range");
    sky.cloudSeconds = std::numeric_limits<float>::quiet_NaN();
    expect(detail::solarAtmosphereParameters(sky)[0] == 0, "invalid cloud clock freezes at time zero");
    sky.cloudStrength = .25F;
    sky.cloudSeconds = 110;
    expect(detail::skyRadianceSnapshot(sky) == source, "cloud motion and cover changes cannot trigger a new IBL bake");
    sky.cloudStrength = std::numeric_limits<float>::quiet_NaN();
    expect(detail::solarAtmosphereParameters(sky)[1] == 0 && detail::skyRadianceSnapshot(sky) == source,
           "invalid dynamic cover clears visible clouds without invalidating the cloud-free reflection bake");
    auto legacySky = sky;
    legacySky.solarAtmosphere = false;
    expect(!detail::skyRadianceSnapshot(legacySky), "legacy baked cloud cover must remain finite");
    sky.hazeStrength = -1;
    sky.cloudStrength = 2;
    sky.sunIntensity = sky.sunAngularRadiusDegrees = std::numeric_limits<float>::quiet_NaN();
    lighting.sunDirection.x = std::numeric_limits<float>::infinity();
    const auto invalid = detail::pushConstantsForSky(sky, {}, lighting, 1280, 720);
    expect(invalid.rayRightCloud[3] == 1 && invalid.rayForwardHaze[3] == 0 &&
               invalid.sunDirectionSize[2] == 1 && std::isfinite(invalid.sunDirectionSize[3]) &&
               invalid.parameters[3] == 0, "invalid sun input suppresses the disc and keeps bounded cloud and haze values");
}
} // namespace
int main() {
    testHemisphereAmbient();
    using namespace novacore::render;
    testSolarAtmosphere();
    testFogTransport();
    testCloudShadow();
    expect(!RenderFrameInfo{}.skyEnvironmentReflectionsEnabled, "specular sky IBL is opt-in");
    expect(!RenderBackendFrameStats{}.skyEnvironmentReflectionsReady &&
               RenderBackendFrameStats{}.lastSkyEnvironmentDrawCount == 0,
           "no requested flag claims an actual draw");
    RenderSky sky{};
    expect(!detail::skyRadianceSnapshot(sky), "disabled sky has no environment source");
    sky.enabled = true;
    sky.zenithColor = {1, 0, 0, 1};
    sky.horizonColor = {0, 1, 0, 1};
    sky.groundColor = {0, 0, 1, 1};
    sky.horizonHeight = .5F;
    sky.gradientPower = 1;
    sky.hazeStrength = 0;
    sky.cloudStrength = 0;
    sky.exposure = 2;
    const auto source = *detail::skyRadianceSnapshot(sky);
    expect(near(detail::skyRadiance(source, {0, 1, 0}), {2, 0, 0}) &&
               near(detail::skyRadiance(source, {0, -1, 0}), {0, 0, 2}) &&
               near(detail::skyRadiance(source, {1, 0, 0}), {0, 2, 0}),
           "actual pre-tone linear sky poles/horizon and exposure are preserved");
    sky.sunIntensity = 8;
    sky.sunAngularRadiusDegrees = 12;
    expect(detail::skyRadianceSnapshot(sky) == source, "direct solar disc/glow do not enter reflected radiance");
    sky.zenithColor[0] = std::numeric_limits<float>::quiet_NaN();
    expect(!detail::skyRadianceSnapshot(sky), "non-finite source falls back explicitly");
    sky.zenithColor[0] = 65;
    expect(!detail::skyRadianceSnapshot(sky), "bounded HDR radiance rejects sources exceeding the slice limit");
    sky.zenithColor[0] = 1;
    sky.exposure = std::numeric_limits<float>::infinity();
    expect(!detail::skyRadianceSnapshot(sky), "non-finite exposure is not silently ignored");
    const std::array<Vec3, 6> directions{{{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}}};
    for (std::uint32_t face = 0; face < 6; ++face) {
        expect(near(detail::skyCubeDirection(face, 0, 0), directions[face]),
               "cube layer centers use Vulkan world axes");
    }
    expect(near(detail::skyCubeDirection(0, -1, .3F), detail::skyCubeDirection(4, 1, .3F)) &&
               near(detail::skyCubeDirection(2, 1, .3F), detail::skyCubeDirection(0, -.3F, -1)),
           "adjacent cube edges share world directions without camera mirroring");
    detail::SkyEnvironmentGenerationGate gate;
    const auto now = detail::SkyEnvironmentGenerationGate::Clock::time_point{};
    expect(!gate.observe(source, now) && gate.observe(source, now),
           "generation requires two consecutive equal snapshots");
    gate.finishAttempt(false);
    expect(!gate.observe(source, now + std::chrono::seconds(1)), "transient failure respects the retry cooldown");
    expect(gate.observe(source, now + std::chrono::seconds(2)), "unchanged failed source gets a bounded retry");
    gate.finishAttempt(true);
    expect(!gate.observe(source, now + std::chrono::milliseconds(2001)), "unchanged source is not regenerated each frame");
    auto changed = source;
    changed.exposure = 1;
    detail::SkyEnvironmentGenerationGate busy;
    expect(!busy.observe(source, now) && busy.observe(source, now), "start one sky worker");
    expect(!busy.observe(changed, now + std::chrono::seconds(3), false) &&
               !busy.observe(changed, now + std::chrono::seconds(4), false) && busy.attempted == source,
           "a stable replacement sky cannot dispatch another worker, consume a retry or change the in-flight key");
    expect(busy.observe(changed, now + std::chrono::seconds(4)) && busy.attempted == changed &&
               busy.attemptCount == 1, "a stale job releases its slot for the new sky's first real attempt");
    expect(!gate.observe(changed, now + std::chrono::milliseconds(2010)) &&
               !gate.observe(changed, now + std::chrono::milliseconds(2020)),
           "rapid source changes cannot generate every other frame");
    expect(gate.observe(changed, now + std::chrono::seconds(4)),
           "stable changed source becomes eligible after bounded cooldown");
    gate.finishAttempt(false);
    expect(!gate.observe(std::nullopt, now + std::chrono::seconds(5)), "inactive source is never generated");
    gate.suspend(); // unconfirmed upload / invalid camera, not a user off
    expect(!gate.observe(changed, now + std::chrono::seconds(6)) &&
               gate.observe(changed, now + std::chrono::seconds(6)) && gate.attemptCount == 2,
           "pending/camera suspension preserves failure count and requires two fresh observations");
    gate.finishAttempt(false);
    gate.suspend();
    expect(!gate.observe(changed, now + std::chrono::seconds(8)) &&
               gate.observe(changed, now + std::chrono::seconds(8)) && gate.attemptCount == 3,
           "last bounded retry survives pending suspension");
    gate.finishAttempt(false);
    gate.suspend();
    expect(!gate.observe(changed, now + std::chrono::seconds(10)) &&
               !gate.observe(changed, now + std::chrono::seconds(10)),
           "persistent failure cannot bypass the three-attempt limit through pending/camera suspension");
    gate.deactivate(); // explicit user feature or source off
    expect(!gate.observe(changed, now + std::chrono::seconds(12)) &&
               gate.observe(changed, now + std::chrono::seconds(12)) && gate.attemptCount == 1,
           "explicit off/on allows recovery after the bounded attempts are exhausted");
    gate.finishAttempt(true);
    gate.deactivate();
    expect(!gate.observe(changed, now + std::chrono::seconds(20)) &&
               !gate.observe(changed, now + std::chrono::seconds(20)),
           "successful matching cache never regenerates after off/on");
    auto constant = source;
    constant.zenith = constant.horizon = constant.ground = {.25F, .5F, 1};
    constant.exposure = 1;
    const auto pixels = detail::generateSkyEnvironment(constant, true);
    expect(pixels.cube.size() == detail::skyCubeFloatCount() &&
               pixels.brdf.size() == detail::skyBrdfSize * detail::skyBrdfSize * 2,
           "generation produces exact fixed mip/layer/LUT extents");
    bool conserved = true;
    for (std::size_t i = 0; i < pixels.cube.size(); i += 4) {
        conserved = conserved && near(pixels.cube[i], .25F, .0001F) && near(pixels.cube[i + 1], .5F, .0001F) &&
                    near(pixels.cube[i + 2], 1, .0001F) && pixels.cube[i + 3] == 1;
    }
    expect(conserved, "GGX convolution conserves a constant radiance field at every face/mip");
    bool finite = true;
    for (const auto value : pixels.brdf) {
        finite = finite && std::isfinite(value) && value >= 0 && value < 2;
    }
    expect(finite, "actual generated LUT remains finite and bounded at grazing/roughness limits");
    const auto smoothNormal = (detail::skyBrdfSize - 1) * 2;
    expect(pixels.brdf[smoothNormal] > .97F && pixels.brdf[smoothNormal + 1] < .0001F,
           "smooth normal-incidence BRDF integrates to nearly unit Fresnel scale with negligible bias");
    const auto roughNormal = ((detail::skyBrdfSize - 1) * detail::skyBrdfSize + detail::skyBrdfSize - 1) * 2;
    expect(pixels.brdf[roughNormal] > .28F && pixels.brdf[roughNormal] < .36F,
           "fully rough GGX has the expected normal-incidence directional albedo");
    const auto varied = detail::generateSkyEnvironment(source, false);
    expect(varied.brdf.empty(), "cached LUT can be reused without regeneration");
    // Source has a strong directional color split; fully rough convolution must
    // reduce, rather than retain, the sharp mirror cube's directional contrast.
    const auto baseFace = static_cast<std::size_t>(detail::skyCubeSize) * detail::skyCubeSize * 4;
    const auto top = (baseFace * 2) + (detail::skyCubeSize / 2 * detail::skyCubeSize + detail::skyCubeSize / 2) * 4;
    const auto bottom = top + baseFace;
    const auto mirrorContrast = std::abs(varied.cube[top] - varied.cube[bottom]);
    const auto last = varied.cube.size() - 24;
    const auto roughContrast = std::abs(varied.cube[last + 8] - varied.cube[last + 12]);
    expect(roughContrast < mirrorContrast * .8F, "roughness broadens the reflected sky lobe across direction changes");
    const auto frame = detail::materialFrameUniforms({}, 1280, 720, false);
    expect(offsetof(detail::MaterialFrameUniforms, keyRadiance) == 80 && frame.parameters[1] == 0 && frame.parameters[2] == 0,
           "existing material frame prefix/offsets and disabled environment controls remain intact");
    auto localFrame = frame;
    RenderWorldLighting lighting;
    lighting.pointLightCount = 99;
    lighting.pointLights[0] = {{1,2,3}, 6.F, {1.F,.5F,.25F}, 32.F};
    lighting.pointLights[1].radius = -1;
    lighting.heightFog = {{.2F,.3F,.4F}, .015F, 1.F, .08F, 7.F, .4F};
    detail::setMaterialFrameLights(localFrame, lighting);
    expect(localFrame.fogColorDensity[3] == .015F && localFrame.fogHeightStartPhase[2] == 7.F &&
           frame.fogColorDensity[3] == 0.F && frame.panorama[3] == 0.F,
           "height fog uses the requested world parameters while default frames have no fog or panorama motion");
    expect(localFrame.inspection[1] == 0, "ordinary height fog has no additional shadow samples");
    lighting.heightFog.solarScattering = true;
    detail::setMaterialFrameLights(localFrame, lighting);
    expect(localFrame.inspection[1] == 1 && localFrame.inspection[0] == 0,
           "solar fog can be enabled without changing material inspection");
    expect(localFrame.parameters[3] == 1 && localFrame.positionRadius[0][3] == 6.F &&
           localFrame.pointRadiance[0][1] == 16.F && frame.parameters[3] == 0,
           "local lights pack only finite active entries and default frames have no local cost");
    std::cout << (failures ? "FAIL" : "PASS")
              << " sky environment CPU generation/contracts; GPU shading not executed\n";
    return failures ? 1 : 0;
}
