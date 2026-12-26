// Exercise production water functions with real camera rays. Clang vector
// swizzles model GLSL. The only texture is an explicit coverage test double.
#include "novacore/render/CameraProjection.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using std::exp;
using std::max;
using std::min;
using std::sqrt;

void check(bool ok, const char* message) {
    if (!ok) {
        std::fprintf(stderr, "%s\n", message);
        std::exit(1);
    }
}

vec2 make2(float x) { return x; }
vec2 make2(float x, float y) { return {x, y}; }
vec3 make3(float x) { return x; }
vec3 make3(float x, float y, float z) { return {x, y, z}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
float dot(vec2 a, vec2 b) { return a.x * b.x + a.y * b.y; }
float dot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
vec3 sin(vec3 a) { return {std::sin(a.x), std::sin(a.y), std::sin(a.z)}; }
vec3 exp(vec3 a) { return {std::exp(a.x), std::exp(a.y), std::exp(a.z)}; }
vec3 fract(vec3 a) { return a - __builtin_elementwise_floor(a); }
vec3 abs(vec3 a) { return __builtin_elementwise_abs(a); }
vec2 min(vec2 a, vec2 b) { return __builtin_elementwise_min(a, b); }
vec3 mix(vec3 a, vec3 b, float t) { return a * (1 - t) + b * t; }
float smoothstep(float a, float b, float x) {
    float t = std::clamp((x - a) / (b - a), 0.F, 1.F);
    return t * t * (3 - 2 * t);
}
vec3 smoothstep(vec3 a, vec3 b, vec3 x) {
    return {smoothstep(a.x, b.x, x.x), smoothstep(a.y, b.y, x.y), smoothstep(a.z, b.z, x.z)};
}
using std::abs;
struct {
    vec4 right{1, 0, 0, 0}, down{0, -1, 0, 0}, forward{0, 0, 1, 0};
    vec4 inspection{}, eye{};
} material_frame;
vec3 v_world_position{};
constexpr int planar_capture = 2;
int samples{};
vec4 pixel{};
vec4 textureLod(int sampler, vec2 uv, float level) {
    check(sampler == 2 && level == 0 && std::isfinite(uv.x) && std::isfinite(uv.y), "capture sample");
    ++samples;
    return pixel;
}
#define MATERIAL_ENVIRONMENT
#include "water_light.inc"

vec3 toVector(novacore::math::Vec3 p) { return {p.x, p.y, p.z}; }

void checkCamera() {
    novacore::render::RenderCamera3D camera{};
    vec2 jitter{.00015F, -.0003F};
    float error = 0;
    for (int i = 0; i < 181; ++i) {
        camera.yawDegrees = 131.F + i * 3.F;
        camera.pitchDegrees = i - 90.F;
        camera.rollDegrees = 55.F - i;
        auto basis = novacore::render::skyRayBasis(camera, 1919, 1079);
        auto right = toVector(basis.right), down = toVector(basis.down), forward = toVector(basis.forward);
        for (int j = -10; j <= 10; ++j) {
            vec2 ndc{j * .09F, j * -.07F};
            auto ray = forward + right * ndc.x + down * ndc.y;
            auto mirror = ray * vec3(1, -1, 1);
            vec2 delta = planarUv(-ray, mirror, right, down, forward, jitter) - (0.5F + jitter + ndc * 0.5F);
            error = max(error, sqrt(dot(delta, delta)));
        }
    }
    check(error < .000001F, "flat mirror must coincide with jittered world pixels");
    std::printf("3801 free-camera rays, maximum UV error %.8g\n", error);
}

void checkFocus() {
    const vec3 sun{.6F, .8F, 0};
    int changes = 0;
    float peak = 0;
    for (int i = 0; i < 4096; ++i) {
        vec2 p{i * .012F - 114.F, -29.F};
        auto focus = [&](float footprint, vec3 light, float depth, float phase) {
            return waterFocus(p, vec2(footprint), light, depth, phase);
        };
        float a = focus(.01F, sun, .85F, 0);
        peak = max(peak, a);
        check(a >= 0 && a <= 1 && a == focus(.01F, sun, .85F, 1), "period and bounds");
        check(focus(.01F, sun, 0, .1F) == 0 && focus(.01F, -sun, .85F, .1F) == 0 &&
              focus(1, sun, .85F, .1F) == 0, "dry bed, night and unresolved detail");
        changes += std::abs(focus(.01F, sun, .85F, .17F) - a) > .015F;
    }
    check(changes > 1000 && peak > .2F, "moving focused caustics");
    std::printf("4096 water samples, %d changed, peak %.5f\n", changes, peak);
}

void checkWaterColumn() {
    const vec3 bed{.43F,.43F,.43F};
    auto dry = lakeDiffuse(bed, 0, .4F, .1F);
    check(dry.x == bed.x && dry.y == bed.y && dry.z == bed.z, "zero optical depth is neutral");
    const auto overhead = lakeDiffuse(bed, .85F, 1, 1);
    const auto low = lakeDiffuse(bed, .85F, .1F, .05F);
    check(low.x < overhead.x && low.y < overhead.y && low.z < overhead.z &&
          low.x < low.y && low.y < low.z, "refraction length and selective extinction");
    for (int i = 0; i <= 100; ++i) {
        const float h = float(i) / 100;
        auto value = lakeDiffuse(bed, 3.75F, h, 1-h);
        auto reverse = lakeDiffuse(bed, 3.75F, 1-h, h);
        check(value.x >= .016F && value.y >= .064F && value.z >= .076F && value.z <= bed.z &&
              value.y == reverse.y, "bounded reciprocal transport through the bed");
    }
}

void checkBlend() {
    const vec3 sky{.2F, .4F, .8F}, mirror{0, .25F, 1}, view{0, .25F, -1};
    auto blend = [&] { return planarRadiance(sky, view, mirror, .12F); };
    check(blend().x == sky.x && samples == 0, "inactive capture");
    material_frame.inspection.w = 1;
    check(blend().x == sky.x && samples == 0, "dry receiver");
    waterCoverage = 1;
    v_world_position.y = 1;
    check(blend().x == sky.x && samples == 0, "wrong surface height");
    v_world_position.y = 0;
    check(blend().x == sky.x && samples == 1 && planarHit == 0, "uncovered sky");
    pixel = {.5F, 0, 0, .5F};
    auto edge = blend();
    check(std::abs(edge.x - .6F) < 1e-6F && edge.z == .4F && planarHit == .5F, "premultiplied edge");
    pixel = {1, 0, 0, 1};
    check(blend().x == 1 && planarHit == 1, "full hit");
}
} // namespace

int main() {
    checkCamera();
    checkWaterColumn();
    checkFocus();
    checkBlend();
}
