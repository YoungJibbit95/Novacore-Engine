// Clang vector swizzles execute the mesh shader expressions on the CPU.
// The lighting include is split only to observe direct and indirect separately.
#include "render/lighting/HemisphereAmbient.hpp"
#include "render/lighting/MeshLighting.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <random>

namespace {
namespace render = novacore::render;
namespace detail = novacore::render::detail;
using uint = std::uint32_t;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using ivec3 = int __attribute__((ext_vector_type(3)));

int failures = 0;
void check(bool valid, const char* message) {
    if (!valid && failures++ < 12) std::fprintf(stderr, "FAIL: %s\n", message);
}

struct Work {
    int dots{}, roots{}, crosses{}, shadows{}, clouds{}, cubes{}, lookups{};
    float mip{};
    vec2 brdfUv{};
    vec3 shadowPosition{}, geometricNormal{}, cloudPosition{}, cloudSun{}, cubeDirection{};
};

struct Surface {
    vec3 position{}, normal{0, 1, 0}, geometricNormal{0, 1, 0};
    vec3 albedo{.61f, .43f, .24f}, sun{0, 1, 0}, fillDirection{0, 1, 0};
    float roughness = .68f, metallic = 0, variance = 0, ambient = .26f, fill = .23f, occlusion = 1;
    uint reactive = 0;
    bool hdr = true;
};

struct Result {
    vec3 direct, indirect, lit;
    float hint;
    Work work;
};

struct Frame {
    vec4 eye{0, 1, 0, 0}, parameters{0, 1, 7, 0}, panorama{}, solar_atmosphere{-1, 0, 0, 0};
    vec4 key_radiance{7.90f, 6.23f, 4.52f, 0}, fill_radiance{.83f, 1.03f, 1.22f, 0};
    vec4 ambient_radiance{.88f, .96f, 1.12f, 0}, hemisphere_slope{};
    vec4 position_radius[8]{}, point_radiance[8]{};
} material_frame;

Work counts;
float shadow = 1.f, cloud = 1.f;
vec2 brdf{.8f, .04f};
constexpr int sky_environment = 0, sky_brdf = 1;

vec2 make2(float a, float b) { return {a, b}; }
vec2 make2(float a) { return a; }
vec3 make3(float a) { return a; }
vec3 make3(vec2 a, float b) { return {a.x, a.y, b}; }
vec4 make4(float a) { return a; }
vec4 make4(float a, float b, float c, float d) { return {a, b, c, d}; }
vec4 make4(vec3 a, float b) { return {a.x, a.y, a.z, b}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)

float min(float a, float b) { return std::min(a, b); }
vec4 min(vec4 a, vec4 b) { return __builtin_elementwise_min(a, b); }
float max(float a, float b) { return std::max(a, b); }
float clamp(float a, float lo, float hi) { return std::clamp(a, lo, hi); }
float abs(float x) { return std::abs(x); }
float sqrt(float x) { ++counts.roots; return std::sqrt(x); }
float inversesqrt(float x) { return 1.f / std::sqrt(x); }
float product(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float dot(vec3 a, vec3 b) { ++counts.dots; return product(a, b); }
vec3 normalize(vec3 a) { return a * inversesqrt(product(a, a)); }
vec3 reflect(vec3 i, vec3 n) { return i - 2.f * product(n, i) * n; }
vec3 cross(vec3 a, vec3 b) {
    ++counts.crosses;
    return a.yzx * b.zxy - a.zxy * b.yzx;
}
vec2 sign(vec2 a) {
    return {float((a.x > 0) - (a.x < 0)), float((a.y > 0) - (a.y < 0))};
}
vec2 unpackUnorm2x16(uint word) { return {float(word & 65535u) / 65535.f, float(word >> 16) / 65535.f}; }
ivec2 greaterThanEqual(vec2 a, vec2 b) { return a >= b; }
vec2 mix(vec2 a, vec2 b, ivec2 mask) { return mask ? b : a; }
vec3 mix(vec3 a, vec3 b, float t) { return a * (1.f - t) + b * t; }
ivec3 isnan(vec3 a) { return a != a; }
ivec3 isinf(vec3 a) { return __builtin_elementwise_abs(a) == INFINITY; }
bool any(ivec3 a) { return a.x || a.y || a.z; }
bool finite(vec3 v) { return !(any(isnan(v)) || any(isinf(v))); }
bool same(vec3 a, vec3 b) { return !any(a != b); }

float directionalVisibility(vec3 position, vec3 normal) {
    ++counts.shadows;
    counts.shadowPosition = position;
    counts.geometricNormal = normal;
    return shadow;
}
float cloudSunVisibility(vec3 position, vec3 sun) {
    ++counts.clouds;
    counts.cloudPosition = position;
    counts.cloudSun = sun;
    return cloud;
}
vec3 solarTint(vec3 v) { return v; }
vec3 skyScatter(vec3 background, vec3, vec3, vec3, vec4, float) { return background; }
// Controlled unit radiance and a specified texel of the production BRDF table.
// Atmospheric scattering, rasterization and texture filtering are GPU gates.
vec4 textureLod(int sampler, vec3 ray, float mip) {
    check(sampler == sky_environment && abs(product(ray, ray) - 1.f) < 2e-5f && mip >= 0 && mip <= 7,
          "invalid environment sample");
    ++counts.cubes;
    counts.cubeDirection = ray;
    counts.mip = mip;
    return vec4(1.f);
}
vec4 textureLod(int sampler, vec2 uv, float mip) {
    check(sampler == sky_brdf && uv.x > 0 && uv.x <= 1 && uv.y >= 0 && uv.y <= 1 && mip == 0,
          "invalid environment BRDF sample");
    ++counts.lookups;
    counts.brdfUv = uv;
    return {brdf.x, brdf.y, 0, 0};
}

#include "material_filter.glsl"
#include "environment.inc"

#define MATERIAL_TEXTURES
#define MATERIAL_ENVIRONMENT
#define DIRECTIONAL_SHADOW_RECEIVER
namespace control {
#define NOVACORE_MESH_VERTEX_LIGHTING 0
#define NOVACORE_MESH_SHARED_GGX 0
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#include "world_lighting_variant.inc"
}
namespace cost {
#define NOVACORE_MESH_VERTEX_LIGHTING 1
#define NOVACORE_MESH_SHARED_GGX 1
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#include "world_lighting_variant.inc"
}
namespace rough {
#define NOVACORE_MESH_VERTEX_LIGHTING 0
#define NOVACORE_MESH_SHARED_GGX 0
#define NOVACORE_MESH_ROUGH_DIFFUSE 1
#include "world_lighting_variant.inc"
}
namespace both {
#define NOVACORE_MESH_VERTEX_LIGHTING 1
#define NOVACORE_MESH_SHARED_GGX 1
#define NOVACORE_MESH_ROUGH_DIFFUSE 1
#include "world_lighting_variant.inc"
}
#undef DIRECTIONAL_SHADOW_RECEIVER
namespace skyOnly {
#define NOVACORE_MESH_VERTEX_LIGHTING 0
#define NOVACORE_MESH_SHARED_GGX 0
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#include "world_lighting_variant.inc"
}
namespace skyOnlyCost {
#define NOVACORE_MESH_VERTEX_LIGHTING 1
#define NOVACORE_MESH_SHARED_GGX 1
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#include "world_lighting_variant.inc"
}
#undef MATERIAL_ENVIRONMENT
#define DIRECTIONAL_SHADOW_RECEIVER
namespace shadowOnly {
#define NOVACORE_MESH_VERTEX_LIGHTING 0
#define NOVACORE_MESH_SHARED_GGX 0
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#include "world_lighting_variant.inc"
}
namespace shadowOnlyCost {
#define NOVACORE_MESH_VERTEX_LIGHTING 1
#define NOVACORE_MESH_SHARED_GGX 1
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#include "world_lighting_variant.inc"
}
#undef DIRECTIONAL_SHADOW_RECEIVER
namespace simple {
#define NOVACORE_MESH_VERTEX_LIGHTING 0
#define NOVACORE_MESH_SHARED_GGX 0
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#include "world_lighting_variant.inc"
}
namespace simpleCost {
#define NOVACORE_MESH_VERTEX_LIGHTING 1
#define NOVACORE_MESH_SHARED_GGX 1
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#include "world_lighting_variant.inc"
}
#undef MATERIAL_TEXTURES

void reset() {
    material_frame = {};
    shadow = cloud = 1.f;
    brdf = vec2{.8f, .04f};
    counts = {};
}

void compare(const Result& a, const Result& b) {
    check(finite(a.lit) && finite(b.lit) && same(a.direct, b.direct) && same(a.indirect, b.indirect) &&
          same(a.lit, b.lit), "optimized path changed linear lighting");
    check(a.hint == b.hint, "roughness or temporal rejection hint changed");
    const Work& x = a.work;
    const Work& y = b.work;
    check(x.shadows == y.shadows && x.clouds == y.clouds && x.cubes == y.cubes && x.lookups == y.lookups,
          "shadow, cloud, environment or BRDF access count changed");
    check(same(x.shadowPosition, y.shadowPosition) && same(x.geometricNormal, y.geometricNormal) &&
          same(x.cloudPosition, y.cloudPosition) && same(x.cloudSun, y.cloudSun) &&
          same(x.cubeDirection, y.cubeDirection) && x.mip == y.mip &&
          x.brdfUv.x == y.brdfUv.x && x.brdfUv.y == y.brdfUv.y, "light sample coordinates changed");
}

std::mt19937 randomWords{20261220u};
float randomUnit() { return float(randomWords() >> 8u) * (1.f / 16777216.f); }
vec3 randomDirection() {
    vec3 v{2 * randomUnit() - 1, 2 * randomUnit() - 1, 2 * randomUnit() - 1};
    return product(v, v) > 1e-8f ? normalize(v) : vec3{0, 1, 0};
}

void checkVertices() {
    // All values on each encoding edge and both diagonals, plus random words.
    int directions = 0;
    const auto decode = [&](uint word) {
        const vec3 a = control::unpackDirection(word);
        const vec3 b = cost::unpackDirection(word);
        check(same(a, b) && finite(b) && abs(product(b, b) - 1.f) < 1e-6f,
              "octahedral direction reconstruction");
        ++directions;
    };
    for (uint i = 0; i < 65536; ++i) {
        decode(i);
        decode(i | 0xffff0000u);
        decode(i << 16);
        decode((i << 16) | 65535u);
        decode((i << 16) | i);
        decode((i << 16) | (65535u - i));
        decode(randomWords());
    }
    for (auto v : {novacore::math::Vec3{-.87f, .54f, -.46f}, novacore::math::Vec3{.44f, .57f, .75f},
                   novacore::math::Vec3{0, 0, -1}, novacore::math::Vec3{}}) {
        decode(detail::packLightDirection(v));
    }

    int yawCount = 0, generalCount = 0;
    render::RenderMesh3D mesh;
    for (float yaw : {-360.f, -179.f, -90.f, -0.f, 0.f, 12.75f, 90.f, 180.f, 271.f}) {
        for (auto tilt : {vec2{0, 0}, vec2{.00001f, 0}, vec2{0, -.00001f}, vec2{-44.f, 72.f}}) {
            for (float sx : {-2.f, .001f, 1.f, 9.f}) {
                mesh.scale = {sx, 1.4f, .33f};
                mesh.yawDegrees = yaw;
                mesh.pitchDegrees = tilt.x;
                mesh.rollDegrees = tilt.y;
                const auto transform = detail::meshNormalTransform(mesh);
                check(bool(transform), "valid normal transform");
                if (!transform) continue;
                const auto& q = transform->rotation;
                const auto& scale = transform->inverseScale;
                const vec4 rotation{q[0], q[1], q[2], q[3]};
                for (int j = 0; j < 256; ++j) {
                    vec3 value = randomDirection() * vec3{scale[0], scale[1], scale[2]};
                    value /= max(abs(value.x), max(abs(value.y), abs(value.z)));
                    const vec3 a = control::rotateNormal(rotation, value);
                    counts = {};
                    const vec3 b = cost::rotateNormal(rotation, value);
                    check(same(a, b) && finite(normalize(b)), "normal rotation changed");
                    if (q[0] == 0 && q[2] == 0) {
                        ++yawCount;
                        check(counts.crosses == 0, "yaw used the full cross products");
                    } else {
                        ++generalCount;
                        check(counts.crosses == 2, "pitch/roll did not use the general transform");
                    }
                }
            }
        }
    }
    check(yawCount && generalCount, "both rotation paths exercised");
    std::printf("vertex parity: %d packed directions, %d yaw and %d general normals\n",
                directions, yawCount, generalCount);
}

void setLights(int count) {
    material_frame.parameters.w = float(count);
    for (int i = 0; i < count; ++i) {
        material_frame.position_radius[i] = vec4{0, 1.f + .2f * i, 0, 4.3f};
        material_frame.point_radiance[i] = vec4{5.2f, 1.508f, .234f, 0};
    }
}

void checkWork() {
    // Count explicit shader calls for front-facing surfaces. Counts do
    // not predict compiler common subexpressions, wave occupancy or time.
    reset();
    Surface s;
    s.variance = .015f;
    for (int count : {0, 1, 8}) {
        setLights(count);
        const auto a = control::shade(s), b = cost::shade(s);
        compare(a, b);
        check(a.work.roots - b.work.roots == count + 3, "one Smith root per extra light, two HDR roots");
        check(a.work.dots - b.work.dots == count + 3, "shared view dot and sun gate");
        check(a.work.cubes == 1 && a.work.lookups == 1 && a.work.clouds == 1 && a.work.shadows == 1,
              "lit work probe took an unexpected branch");
        std::printf("sun + fill + %d points, explicit dot %d -> %d, sqrt %d -> %d\n",
                    count, a.work.dots, b.work.dots, a.work.roots, b.work.roots);
    }
    setLights(0);
    shadow = 0;
    s.fill = 0;
    auto b = cost::shade(s);
    compare(control::shade(s), b);
    check(same(b.direct, vec3(0.f)) && b.work.clouds == 0 && b.work.shadows == 1 && b.indirect.g > 0,
          "opaque shadow keeps indirect and omits cloud");
    shadow = 1e-7f;
    b = cost::shade(s);
    compare(control::shade(s), b);
    check(b.direct.g > 0 && b.work.clouds == 1, "tiny positive penumbra discarded");
    shadow = 0;
    s.fill = .23f;
    b = cost::shade(s);
    check(b.direct.g > 0 && b.work.clouds == 0, "shadow removed fill light");
    s.fill = 0;
    setLights(1);
    for (float y : {0.f, .0009f, .0011f, -.7f, 1.f, 4.299f, 4.3f, 4.301f}) {
        material_frame.position_radius[0].y = y;
        const auto point = cost::shade(s);
        compare(control::shade(s), point);
        check((point.direct.r > 0) == (y > .001f && y < 4.3f), "local light radius or hemisphere");
    }
    setLights(8);
    material_frame.eye.y = -1;
    b = cost::shade(s);
    compare(control::shade(s), b);
    check(b.work.shadows == 0 && b.work.clouds == 0 && b.work.cubes == 0 && same(b.direct, vec3(0.f)),
          "back-facing view executed direct lighting");
    material_frame.eye.y = 0;
    compare(control::shade(s), cost::shade(s));
    material_frame.eye.y = std::numeric_limits<float>::infinity();
    compare(control::shade(s), cost::shade(s));
}

void checkSceneParity() {
    reset();
    const auto fillDirection = cost::unpackDirection(detail::packLightDirection({.44f, .57f, .75f}));
    int total = 0, glossy = 0;
    for (int i = 0; i < 16384; ++i) {
        Surface s;
        const vec3 v = randomDirection();
        // Include large translated receivers and varying light distances.
        // Subtracting the world-space eye is part of the production path.
        if (i % 3) s.position = vec3{-96.7f, .31f, -43.1f} + 8.f * randomDirection();
        material_frame.eye = vec4(s.position + v, 0.f);
        const vec3 actualView = control::materialSafeDirection(material_frame.eye.xyz - s.position);
        s.sun = randomDirection();
        if (i % 7 == 0) s.sun = -v;
        if (i % 7 == 1) s.sun = normalize(-v + 1e-6f * randomDirection());
        if (i % 7 == 2) s.sun = cost::unpackDirection(detail::packLightDirection({-.87f, .54f, -.46f}));
        s.fillDirection = fillDirection;
        // Put the shading normal on the GGX highlight, including narrow
        // peaks where an unscaled replacement half vector loses precision.
        s.normal = i % 2 ? control::materialSafeDirection(actualView + s.sun) : randomDirection();
        if (product(s.normal, s.normal) < .5f) s.normal = vec3{0, 1, 0};
        s.geometricNormal = randomDirection();
        s.variance = i % 4 ? 0.f : .25f * randomUnit();
        s.metallic = i % 3 == 0 ? 1.f : (i % 3 == 1 ? 0.f : randomUnit());
        s.occlusion = i % 9 == 0 ? 0.f : randomUnit();
        s.hdr = (i % 5) != 0;
        s.reactive = i % 17 == 0;
        s.fill = i % 13 ? .23f : 0.f;
        material_frame.panorama.w = i % 19 == 0 ? 1.f : 0.f;
        material_frame.parameters.y = i % 6 ? 1.f : 0.f;
        material_frame.hemisphere_slope = vec4{-.14f, .06f, .27f, 0};
        shadow = i % 4 == 0 ? 0.f : randomUnit();
        cloud = randomUnit();
        setLights(i % 9);
        for (int j = 0; j < i % 9; ++j) {
            const float distance = 6.f * randomUnit();
            material_frame.position_radius[j].xyz = s.position + distance * randomDirection();
        }
        for (float roughness : {.04f, .1f, .2f, .45f, .8f, 1.f}) {
            s.roughness = roughness;
            const auto a = control::shade(s), b = cost::shade(s);
            const auto c = rough::shade(s), d = both::shade(s);
            compare(a, b);
            compare(c, d);
            check(same(a.direct, c.direct) && a.hint == c.hint && a.work.mip == c.work.mip &&
                  a.work.lookups == c.work.lookups && a.work.cubes == c.work.cubes,
                  "diffuse response affected direct light, sky lookup or temporal input");
            if (s.metallic == 1 || s.occlusion == 0 || product(s.normal, actualView) <= 0.f)
                check(same(a.lit, d.lit), "diffuse response changed a neutral case");
            const auto noShadow = skyOnlyCost::shade(s);
            const auto noSky = shadowOnlyCost::shade(s);
            compare(skyOnly::shade(s), noShadow);
            compare(shadowOnly::shade(s), noSky);
            compare(simple::shade(s), simpleCost::shade(s));
            check(same(noShadow.indirect, b.indirect) && same(noSky.direct, b.direct) &&
                  noShadow.work.shadows == 0 && noSky.work.cubes == 0 && noSky.work.lookups == 0 &&
                  noSky.hint == b.hint && noShadow.hint == b.hint,
                  "environment and shadow dependencies crossed");
            if (roughness == .04f && (i % 2) && a.direct.r > 0) ++glossy;
            ++total;
        }
    }
    check(glossy > 1000, "insufficient active glossy cases");
    std::printf("scene parity: %d inputs per combination including %d active low-roughness samples\n", total, glossy);
}

// Integrate the BRDF itself, independently of the shader's closed form.
// After azimuthal integration only polynomials of degree <= 4 remain.
double skyIntegral(double ny, double nv, double azimuth, double roughness) {
    constexpr double nodes[] = {.0694318442029737, .330009478207572, .669990521792428, .930568155797026};
    constexpr double weights[] = {.173927422568727, .326072577431273, .326072577431273, .173927422568727};
    constexpr int steps = 12;
    const double tangentView = std::sqrt(1. - nv * nv);
    const double tangentUp = std::sqrt(1. - ny * ny);
    double mass = 0, moment = 0;
    for (int i = 0; i < 4; ++i) {
        const double nl = nodes[i], tangentLight = std::sqrt(1. - nl * nl);
        for (int j = 0; j < steps; ++j) {
            const double angle = 6.283185307179586 * j / steps;
            const double lightY = nl * ny + tangentUp * tangentLight * std::cos(angle);
            const double tangentDot = tangentView * tangentLight * std::cos(azimuth - angle);
            const double kernel = 1. + roughness * roughness * nv * nl *
                (3. * tangentDot + (4. * nv - 3.) * (4. * nl - 3.));
            check(kernel >= 0. && kernel <= 2., "rough diffuse lobe bound");
            const double weight = weights[i] * (2. * nl / steps) * kernel;
            mass += weight;
            moment += weight * lightY;
        }
    }
    check(std::abs(mass - 1.) < 1e-12, "rough diffuse constant-radiance normalization");
    return 1.5 * moment;
}

void checkSkyMoment() {
    double worst = 0;
    int total = 0;
    for (double ny : {-1., -.8, -.2, 0., .3, .7, 1.}) {
        for (double nv : {0., 1e-6, .05, .25, .6, .9, 1.}) {
            for (double azimuth : {0., .32, 1.1, 1.57, 2.7, 3.14}) {
                const double vy = ny * nv + std::sqrt((1. - ny * ny) * (1. - nv * nv)) * std::cos(azimuth);
                for (double r : {0., .04, .2, .5, .82, 1.}) {
                    const double expected = skyIntegral(ny, nv, azimuth, r);
                    const float actual = rough::materialSkyMoment(float(ny), float(vy), float(nv), float(r));
                    check(std::isfinite(actual) && abs(actual) <= 1.150001f, "directional ambient bound");
                    worst = std::max(worst, std::abs(actual - expected));
                    ++total;
                }
            }
        }
    }
    std::printf("rough diffuse sky convolution: %d hemispheres, max absolute error %.9g\n", total, worst);
    check(worst < 3e-7, "rough diffuse response differs from the hemisphere integral");
}

void checkWhite(const detail::SkyEnvironmentPixels& sky) {
    reset();
    shadow = 0;
    Surface s;
    s.albedo = vec3(1.f);
    // Unit excitation of each indirect input, with no sun, fill or point light.
    s.ambient = 1;
    s.fill = 0;
    material_frame.ambient_radiance = vec4(1.f);
    constexpr int size = detail::skyBrdfSize;
    if (sky.brdf.size() != size * size * 2) {
        check(false, "split-sum table size");
        return;
    }
    float worst = 0;
    for (int i = 0; i < size * size; ++i) {
        brdf = vec2{sky.brdf[2 * i], sky.brdf[2 * i + 1]};
        const float nv = (i % size + .5f) / size;
        s.roughness = max(.04f, (i / size + .5f) / size);
        material_frame.eye = vec4{std::sqrt(1.f - nv * nv), nv, 0, 0};
        for (float metal : {0.f, .25f, .5f, .75f, 1.f}) {
            s.metallic = metal;
            for (float ao : {0.f, .37f, 1.f}) {
                s.occlusion = ao;
                const auto a = control::shade(s), b = both::shade(s);
                compare(a, b);
                check(same(b.direct, vec3(0.f)), "white test leaked direct illumination");
                for (int channel = 0; channel < 3; ++channel)
                    worst = max(worst, abs(b.lit[channel] - ao));
            }
        }
    }
    std::printf("white indirect + AO, %d BRDF texels, five metal fractions, max error %.9g\n", size * size, worst);
    check(worst < 2e-6f, "white energy or single AO application");
}

void checkMovingView() {
    // Follow one fixed receiver through both grazing directions. With
    // |dV/dt| = 1, |d(nv)/dt| <= 1, the moment changes at most 1.65*r^2
    // per radian. This detects a discontinuous front/back handoff.
    reset();
    shadow = 0;
    material_frame.parameters.y = 0;
    material_frame.hemisphere_slope = vec4{-.45f, .125f, .45f, 0};
    Surface s;
    s.fill = 0;
    s.occlusion = .83f;
    constexpr float step = 6.28318530718f / 1024.f;
    int samples = 0;
    for (float ny : {-1.f, -.5f, 0.f, .75f, 1.f}) {
        const float nz = std::sqrt(1.f - ny * ny);
        s.normal = s.geometricNormal = vec3{0, ny, nz};
        const vec3 tangent{0, nz, -ny};
        for (float r : {.04f, .5f, 1.f}) {
            s.roughness = r;
            vec3 previous{};
            for (int i = 0; i <= 1024; ++i) {
                const float t = i * step;
                material_frame.eye = vec4(std::cos(t) * s.normal + std::sin(t) * tangent, 0.f);
                const auto a = control::shade(s), b = both::shade(s);
                const vec3 change = b.lit - a.lit;
                if (std::cos(t) < -.00001f)
                    check(same(a.lit, b.lit), "back-facing diffuse changed in motion");
                if (i) {
                    for (int c = 0; c < 3; ++c) {
                        const float gain = s.albedo[c] * s.ambient * s.occlusion * material_frame.ambient_radiance[c] *
                                           abs(material_frame.hemisphere_slope[c]);
                        check(abs(change[c] - previous[c]) <= 1.65f * r * r * step * gain + 3e-7f,
                              "indirect response jumped during camera rotation");
                    }
                }
                previous = change;
                ++samples;
            }
        }
    }
    std::printf("moving view: %d receiver samples across both grazing directions\n", samples);
}

void checkDirectionalSky() {
    render::RenderSky sky;
    sky.enabled = true;
    sky.zenithColor = {.016f, .16f, .51f, 1};
    sky.horizonColor = {.66f, .60f, .49f, 1};
    sky.groundColor = {.13f, .085f, .055f, 1};
    sky.gradientPower = .31f;
    sky.horizonHeight = .46f;
    sky.hazeStrength = .09f;
    sky.cloudStrength = .4f;
    sky.exposure = 1.1f;
    sky.solarAtmosphere = true;
    const auto source = detail::skyRadianceSnapshot(sky);
    check(bool(source), "sky radiance snapshot");
    if (!source) return;
    checkWhite(detail::generateSkyEnvironment(*source, true));

    reset();
    const auto slope = detail::hemisphereAmbientSlope(sky);
    material_frame.hemisphere_slope = vec4{slope[0], slope[1], slope[2], 0};
    check(slope[0] < 0 && slope[2] > 0, "afternoon sky/ground contrast");
    // Isolate the existing directional coefficient on a wall looking
    // alternately above and below its normal, with and without available IBL.
    shadow = 0;
    Surface s;
    s.fill = 0;
    s.roughness = .75f;
    s.normal = s.geometricNormal = vec3{0, 0, 1};
    s.sun = normalize(vec3{.1f, .5f, 1});
    float worst = 0;
    for (int ibl : {0, 1}) {
        material_frame.parameters.y = float(ibl);
        for (float viewY : {-.6f, 0.f, .6f}) {
            material_frame.eye = vec4{0, viewY, .8f, 0};
            for (float metal : {0.f, .5f, 1.f}) {
                s.metallic = metal;
                for (float ao : {0.f, .45f, 1.f}) {
                    s.occlusion = ao;
                    const auto a = control::shade(s), b = both::shade(s);
                    compare(rough::shade(s), b);
                    const float nv = viewY == 0 ? 1.f : .8f;
                    const float moment = float(skyIntegral(0, nv, viewY > 0 ? 0. : 3.141592653589793, s.roughness));
                    const float remaining = ibl ? 1.f - environmentReflectance(s.albedo, brdf).a : 1.f;
                    const vec3 observed = b.lit - a.lit;
                    for (int ch = 0; ch < 3; ++ch) {
                        const float delta = s.albedo[ch] * (1 - metal) * s.ambient *
                            material_frame.ambient_radiance[ch] * slope[ch] * moment * ao * remaining;
                        worst = max(worst, abs(observed[ch] - delta));
                    }
                    if (metal == 0 && ao == 1 && viewY != 0) {
                        check(observed.r * viewY < 0 && observed.b * viewY > 0, "wall sky/ground tint reversed");
                        std::printf("wall ibl=%d viewY=%+.1f indirect delta RGB %+.6f %+.6f %+.6f\n",
                                    ibl, viewY, observed.r, observed.g, observed.b);
                    }
                    if (metal == 1 || ao == 0 || viewY == 0)
                        check(same(a.lit, b.lit), "metal, full occlusion or wall-normal view gained light");
                }
            }
        }
    }
    check(worst < 3e-7f, "directional diffuse must pass through AO and dielectric split exactly once");
    // Zero slope is the authored fallback for the panorama and viewmodel.
    material_frame.hemisphere_slope = vec4(0.f);
    s.metallic = 0;
    s.occlusion = 1;
    compare(control::shade(s), both::shade(s));
    std::printf("directional diffuse after IBL and AO, max absolute error %.9g\n", worst);
}
} // namespace

int main() {
    checkVertices();
    checkWork();
    checkSceneParity();
    checkSkyMoment();
    checkMovingView();
    checkDirectionalSky();
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
