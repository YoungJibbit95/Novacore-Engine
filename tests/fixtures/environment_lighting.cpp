// CPU fixture for check_environment_lighting.py. Use Clang swizzles and
// deterministic texture reads to run the fragment arithmetic without a GPU.
#include "../../engine/src/render/environment/SkyEnvironment.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
namespace detail = novacore::render::detail;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec4 = int __attribute__((ext_vector_type(4)));

void check(bool valid, const char* message) {
    if (!valid) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

vec4 make4(float x) { return x; }
vec4 make4(vec3 rgb, float a) { return {rgb.x, rgb.y, rgb.z, a}; }
vec4 make4(float x, float y, float z, float w) { return {x, y, z, w}; }
vec3 make3(float x) { return x; }
#define vec4(...) make4(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define vec2(x,y) (vec2{float(x), float(y)})

using std::abs;
float clamp(float x, float lo, float hi) { return std::clamp(x, lo, hi); }
using std::exp;
using std::min;
using std::sqrt;
float max(float x, float y) { return std::max(x, y); }
vec4 max(vec4 x, vec4 y) { return __builtin_elementwise_max(x, y); }
vec4 min(vec4 x, vec4 y) { return __builtin_elementwise_min(x, y); }
vec2 floor(vec2 x) { return __builtin_elementwise_floor(x); }
vec2 fract(vec2 x) { return x - floor(x); }
vec4 sign(vec4 x) { return __builtin_convertvector(x > 0, vec4) * -1.f; } // nonnegative gaps
bool all(ivec4 x) { return x.x && x.y && x.z && x.w; }
ivec4 greaterThan(vec4 x, vec4 y) { return x > y; }
ivec4 equal(vec4 x, vec4 y) { return x == y; }
float dot(vec2 a, vec2 b) { return a.x*b.x + a.y*b.y; }
float dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
float dot(vec4 a, vec4 b) { return dot(a.xyz, b.xyz) + a.w*b.w; }
vec3 normalize(vec3 a) { return a / sqrt(dot(a, a)); }
vec3 reflect(vec3 i, vec3 n) { return i - 2.f * dot(n, i) * n; }
vec3 mix(vec3 a, vec3 b, float t) { return a * (1.f - t) + b * t; }
float mix(float a, float b, float t) { return a * (1.f - t) + b * t; }
float smoothstep(float a, float b, float x) {
    float t = clamp((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

struct {
    vec4 parameters{0, 1, 7, 0}, solar_atmosphere{-1, 0, 0, 0};
    vec4 ambient_radiance{1, 1, 1, 0}, key_radiance{1, 1, 1, 0}, hemisphere_slope{};
} material_frame;
constexpr int sky_environment = 0, sky_brdf = 1;
vec2 ab;
int reads = 0;
vec4 textureLod(int sampler, vec3 ray, float mip) {
    check(sampler == sky_environment && abs(dot(ray, ray) - 1.f) < 1e-5f && mip >= 0 && mip <= 7,
          "invalid reflected sky lookup");
    ++reads;
    return vec4(1);
}
vec4 textureLod(int sampler, vec2 uv, float mip) {
    check(sampler == sky_brdf && uv.x > 0 && uv.x <= 1 && uv.y >= 0 && uv.y <= 1 && mip == 0,
          "invalid BRDF lookup");
    ++reads;
    return {ab.x, ab.y, 0, 0};
}
vec3 solarTint(vec3 v) { return v; }
vec3 skyScatter(vec3 background, vec3, vec3, vec3, vec4, float) { return background; }

#include "material_filter.glsl"
#include "lighting/diffuse_ambient.glsl"
#include "environment.inc"
#include "environment/atmosphere/fog_transport.glsl"

// The probe fixture executes the spatial lookup. Supply a known response
// here to test which terms the actual material composition modulates.
bool useLocal;
unsigned v_dynamic;
int probeQueries;
bool localIrradianceEnabled() { return useLocal; }
vec3 localIrradianceFactor(vec3 p, vec3 n) {
    ++probeQueries;
    check(p.z == 4.f && n.y == 1.f, "probe world position or geometric normal");
    return {0.f, .25f, .75f};
}

vec3 shade(vec3 albedo, float metallic, float roughness, float nv, float elevation = 1.f) {
    vec3 normal = {0, 1, 0}, surfaceNormal = {0, elevation, 0}, lightDir = normal;
    vec3 v_world_position{2, 3, 4};
    vec3 view = {sqrt(1.f - nv * nv), nv, 0};
    float ambient = 1, normalVariance = 0, alphaSquared = materialGgxAlphaSquared(roughness, normalVariance);
    reads = 0;
    probeQueries = 0;
#define MATERIAL_ENVIRONMENT
#define NOVACORE_DAYLIGHT_FRAME 1
#include "indirect.inc"
#undef NOVACORE_DAYLIGHT_FRAME
#undef MATERIAL_ENVIRONMENT
    check(probeQueries == int(useLocal && !(v_dynamic & 4u)), "disabled material probe access");
    check(reads == ((nv > 0 && material_frame.parameters.y > .5f) ? 2 : 0), "IBL lookup budget");
    return indirect;
}

// Sum the scattering orders explicitly in double precision. This also
// rejects a degenerate model that conserves white but loses material tint.
double referenceSpecular(double f0) {
    double bounce = f0 * ab.x + ab.y;
    double reflected = bounce;
    double escape = std::clamp(double(ab.x) + ab.y, .0001, 1.);
    double mean = f0 + (1. - f0) / 21.;
    for (int i = 0; i < 128 && bounce > 1e-12; ++i) {
        bounce *= (1. - escape) * mean;
        reflected += bounce;
    }
    return min(reflected, 1.);
}

void checkEnergy() {
    const detail::SkyRadianceSnapshot white{{1,1,1}, {1,1,1}, {1,1,1}, .5f, 1, 1, 0, 0};
    const auto pixels = detail::generateSkyEnvironment(white, true);
    constexpr int size = detail::skyBrdfSize;
    check(pixels.brdf.size() == size * size * 2, "split-sum table dimensions");
    float error = 0, previousPeak = 0;
    for (int i = 0; i < size * size; ++i) {
        ab = {pixels.brdf[2*i], pixels.brdf[2*i+1]};
        float nv = (i % size + .5f) / size, roughness = (i / size + .5f) / size;
        // Previous white dielectric had an unattenuated diffuse term.
        float old = (.04f * ab.x + ab.y) * (1 + .04f * (1 / clamp(ab.x + ab.y, .0001f, 1.f) - 1));
        previousPeak = max(previousPeak, 1 + min(old, 1.f));
        vec3 pigment = {.02f, .35f, .92f};
        vec3 stone = shade(pigment, 0, roughness, nv);
        vec3 metal = shade(pigment, 1, roughness, nv);
        double dielectric = referenceSpecular(.04);
        for (int c = 0; c < 3; ++c) {
            double diffuse = pigment[c] * (1. - dielectric);
            check(abs(stone[c] - (diffuse + dielectric)) < 2e-6, "dielectric energy split");
            check(abs(metal[c] - referenceSpecular(pigment[c])) < 2e-6, "conductor scattering orders");
        }
        for (float m : {0.f, .25f, .5f, .75f, 1.f}) {
            vec3 result = shade(vec3(1), m, roughness, nv);
            vec3 tinted = shade(pigment, m, roughness, nv);
            vec3 reference = mix(stone, metal, m);
            for (int c = 0; c < 3; ++c) {
                check(std::isfinite(result[c]) && tinted[c] >= 0 && tinted[c] <= 1.00001f, "energy bounds");
                check(abs(tinted[c] - reference[c]) < 2e-6f, "linear dielectric / metal mixture");
                error = max(error, abs(result[c] - 1.f));
            }
        }
    }
    check(previousPeak > 1.5f && error < 1e-5f, "white furnace energy");
    std::printf("%d GGX texels, five metallic fractions, former white peak %.7f, max white error %.9g\n",
                size * size, previousPeak, error);
    check(shade(vec3(1), 1, 1, 1, -1).x == 0, "reflection below geometric horizon");
    check(shade(vec3(.4f), 0, .4f, 0).x == .4f, "back-facing view");
    const vec3 conductor = shade(vec3(.5f), 1, .4f, 1);
    useLocal = true;
    const vec3 reflected = shade(vec3(.5f), 1, .4f, 1);
    for (int c = 0; c < 3; ++c) check(conductor[c] == reflected[c], "probe tinted sky reflection");
    useLocal = false;
    material_frame.parameters.y = 0;
    material_frame.hemisphere_slope.y = .25f;
    vec3 fallback = shade(vec3(.5f), .5f, .4f, 1);
    check(fallback.x == .25f && fallback.y == .3125f, "unprepared sky preserves diffuse hemisphere");
    useLocal = true;
    material_frame.ambient_radiance = vec4(.5f, .25f, .125f, 0);
    const vec3 dusk = shade(vec3(.5f), .5f, .4f, 1);
    for (unsigned flags = 0; flags < 8; ++flags) {
        v_dynamic = flags;
        const vec3 actual = shade(vec3(.5f), .5f, .4f, 1);
        const vec3 expected = (flags & 4u) ? fallback * vec3{.5f,.25f,.125f} : dusk;
        for (int c = 0; c < 3; ++c) check(actual[c] == expected[c], "camera exclusion or TP illumination");
    }
    v_dynamic = 0;
    check(dusk.x == 0.f && dusk.y == fallback.y * .25f * .25f && dusk.z == fallback.z * .75f * .125f,
          "probe transfer follows ambient daylight and hemisphere");
    material_frame.ambient_radiance = vec4(1);
    useLocal = false;
}

struct { vec4 parameters{0, 0, 1, 0}, toward_sun{0, 1, 0, 8}, cascade{}; } shadow;
constexpr int directional_shadow = 0, directional_shadow_near = 1;
vec4 mix(vec4 a, vec4 b, float t) { return a + (b-a)*t; }
int mask, gathers;
vec4 textureGather(int, vec2, int) {
    check(gathers < 6, "unexpected shadow read");
    vec4 result{};
    for (int i = 0; i < 4; ++i) result[i] = mask & (1 << (4 * gathers + i)) ? .25f : .75f;
    ++gathers;
    return result;
}
#include "shadows.inc"

float visibility;
int clouds, lobes;
float directionalVisibility(vec3, vec3) { return visibility; }
float cloudSunVisibility(vec3, vec3) { ++clouds; return .5f; }
vec3 materialDirectLight(vec3, vec3, vec3, vec3, float, float) { ++lobes; return vec3(1); }

void checkShadows() {
    // At this gap radius both partial and full blockers use the broad kernel.
    // Every nonempty proper subset must still transmit some direct light.
    for (mask = 0; mask <= 0xffff; ++mask) {
        gathers = 0;
        visibility = filteredShadow(vec2(.73f, .87f), .5f, vec2(0, 0));
        check(gathers == 4, "shadow gather budget");
        check(mask == 0 ? visibility == 1 : mask == 0xffff ? visibility == 0 :
              visibility > 0 && visibility < 1, "full or partial blocker classification");
    }
    vec3 normal = {0, 1, 0}, view = normal, lightDir = normal, surfaceNormal = normal;
    vec3 v_world_position{}, albedo = vec3(1), contactSolar{};
    float metallic = 0, alphaSquared = .5f, ambient = .25f;
    for (float v : {0.f, 1e-7f, .2f, .95f, 1.f}) {
        visibility = v;
        clouds = lobes = 0;
#define DIRECTIONAL_SHADOW_RECEIVER
#include "sun.inc"
#undef DIRECTIONAL_SHADOW_RECEIVER
        check(clouds == (v > 0) && lobes == (v > 0), "skip only exact zero");
        check(lit.x == .375f * v, "preserve penumbra");
    }
    std::puts("65536 shadow masks, four gathers each, five sun visibility cases");
}

vec4 step(vec4 edge, vec4 value) { return __builtin_convertvector(value >= edge, vec4) * -1.f; }

float shadeFog(float densityChange, float depth, float coverage, float offset) {
    // Keep Z fixed, supply one 2x2 quadrant per stratum from the mask.
    vec3 first = {0, 0, .5f}, delta = {1, 0, 0};
    float blocked = 0, total = 0, start = 0, covered = 1, radius = 1;
#include "fog.inc"
}

void checkFog() {
    float error = 0;
    int cases = 0;
    for (float coverage : {.01f, .5f, 1.f})
    for (float offset : {.25f, .39f, .5f, .7499f})
    for (float change : {-19.f, -5.f, -.01f, 0.f, 5.f, 19.f})
    for (float depth : {0.f, .04f, 4.f, 1e6f})
    for (int bits = 0; bits < (1 << fogShadowSamples); ++bits) {
        mask = gathers = 0;
        float oldSum = 0, oldBlocked = 0;
        for (int i = 0; i < fogShadowSamples; ++i) {
            float t = (i + offset) / fogShadowSamples;
            float old = fogSampleWeight(t, change * coverage, depth * coverage);
            if (bits & (1 << i)) {
                mask |= 0xf << (4 * i);
                oldBlocked += old * (1.f - smoothstep(.8f, 1.f, t));
            }
            oldSum += old;
        }
        float actual = shadeFog(change, depth, coverage, offset);
        check(gathers == 6 && std::isfinite(actual), "shaft gather budget and finite visibility");
        error = max(error, abs(actual - fogSunVisibility(oldBlocked, oldSum, coverage)));
        ++cases;
    }
    check(error < 2e-6f, "fog ratio vs per-sample exponential");
    std::printf("%d fog paths, max visibility error %.9g\n", cases, error);
}
} // namespace

int main() {
    checkEnergy();
    checkShadows();
    checkFog();
}
