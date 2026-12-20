// CPU fixture for check_gtao.py. Clang vector swizzles let the tests run the
// production GLSL arithmetic with deterministic projected depth samples.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using ivec3 = int __attribute__((ext_vector_type(3)));

int failures = 0;
void check(bool valid, const char* message) {
    if (!valid && failures++ < 10) std::fprintf(stderr, "FAIL: %s\n", message);
}

vec2 make2(float x, float y) { return {x, y}; }
vec2 make2(float v) { return v; }
vec2 make2(ivec2 v) { return __builtin_convertvector(v, vec2); }
ivec2 makeInt2(int v) { return v; }
ivec2 makeInt2(vec2 v) { return __builtin_convertvector(v, ivec2); }
vec3 make3(vec2 xy, float z) { return {xy.x, xy.y, z}; }
vec3 make3(float v) { return v; }
vec4 make4(vec3 rgb, float a) { return {rgb.x, rgb.y, rgb.z, a}; }
vec4 make4(float v) { return v; }
#define vec2(...) make2(__VA_ARGS__)
#define ivec2(...) makeInt2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)

float min(float x, float y) { return std::min(x, y); }
float max(float x, float y) { return std::max(x, y); }
vec2 max(vec2 x, vec2 y) { return __builtin_elementwise_max(x, y); }
float clamp(float x, float lo, float hi) { return std::clamp(x, lo, hi); }
float dot(vec2 a, vec2 b) { return a.x * b.x + a.y * b.y; }
float dot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float length(vec2 a) { return std::sqrt(dot(a, a)); }
float inversesqrt(float x) { return 1.0f / std::sqrt(x); }
vec3 normalize(vec3 a) { return a * inversesqrt(dot(a, a)); }
float abs(float x) { return std::abs(x); }
vec2 abs(vec2 v) { return {abs(v.x), abs(v.y)}; }
vec2 sign(vec2 v) { return {float((v.x > 0) - (v.x < 0)), float((v.y > 0) - (v.y < 0))}; }
float atan(float y, float x) { return std::atan2(y, x); }
vec2 acos(vec2 v) { return {std::acos(v.x), std::acos(v.y)}; }
float sqrt(float x) { return std::sqrt(x); }
vec2 sqrt(vec2 v) { return {sqrt(v.x), sqrt(v.y)}; }
ivec2 lessThan(vec2 x, vec2 y) { return x < y; }
ivec2 lessThan(ivec2 x, ivec2 y) { return x < y; }
ivec2 greaterThanEqual(ivec2 x, ivec2 y) { return x >= y; }
ivec3 isnan(vec3 v) { return v != v; }
ivec3 isinf(vec3 v) { return __builtin_elementwise_abs(v) == INFINITY; }
bool any(ivec2 v) { return v.x || v.y; }
bool any(ivec3 v) { return v.x || v.y || v.z; }
float mix(float a, float b, float t) { return a * (1 - t) + b * t; }
vec2 mix(vec2 a, vec2 b, ivec2 mask) { return mask ? b : a; }
vec3 mix(vec3 a, vec3 b, float t) { return a * (1 - t) + b * t; }
float smoothstep(float a, float b, float x) {
    float t = clamp((x - a) / (b - a), 0, 1);
    return t * t * (3 - 2 * t);
}

struct Settings {
    vec2 rayScale;
    float nearPlane = 0.05f, farPlane = 200.0f, strength = 1.0f, encoded = 0.0f;
} settings;
vec2 uv;
vec4 factor;
ivec2 extent;
ivec2 receiver;
vec2 jitter;
vec2 slope;
float distanceZ, stepHeight, stepStart, stepWidth;
float cornerStart = INFINITY;
int fetches, gathers;
constexpr int worldDepth = 0;
ivec2 textureSize(int, int) { return extent; }

float depthAt(ivec2 pixel) {
    check(!any(pixel < 0) && !any(pixel >= extent), "depth read outside extent");
    // Intersect a jittered pinhole-camera ray with a sloping plane anchored
    // at the receiver. An optional parallel foreground strip covers a fixed
    // interval on the unjittered image plane.
    vec2 offset = vec2(pixel - receiver) - jitter;
    vec2 rayOffset = offset * 2.0f * settings.rayScale / vec2(extent);
    float z = distanceZ / (1.0f - dot(slope, rayOffset));
    if ((offset.x >= stepStart && offset.x < stepStart + stepWidth) || offset.y >= cornerStart) z -= stepHeight;
    if (z >= settings.farPlane) return 1.0f;
    return (1.0f - settings.nearPlane / z) / (1.0f - settings.nearPlane / settings.farPlane);
}

vec4 texelFetch(int, ivec2 p, int) {
    ++fetches;
    return {depthAt(p), 0, 0, 0};
}

vec4 textureGather(int, vec2 at, int) {
    ++gathers;
    vec2 p = at * vec2(extent) - 0.5f;
    ivec2 base = {int(std::floor(p.x)), int(std::floor(p.y))};
    return {depthAt(base + ivec2{0, 1}), depthAt(base + 1),
            depthAt(base + ivec2{1, 0}), depthAt(base)};
}

#include "gtao_kernel.inc"

float occlusion() {
    uv = (vec2(receiver) + 0.5f) / vec2(extent);
    fetches = gathers = 0;
    shade();
    check(std::isfinite(factor.r) && factor.r >= 0.2199f && factor.r <= 1.0f, "bounded visibility");
    check(gathers <= 2 && fetches <= 18, "GTAO read budget");
    return 1.0f - factor.r;
}

vec2 phase(int i) {
    // Same centered Halton(2,3) phases as WorldHistory.hpp.
    constexpr float x[] = {0.5f, 0.25f, 0.75f, 0.125f, 0.625f, 0.375f, 0.875f, 0.0625f};
    constexpr int y[] = {3, 6, 1, 4, 7, 2, 5, 8};
    return {x[i] - 0.4453125f, (y[i] - 4.5f) / 9.0f};
}

void checkProjection() {
    float worstPlane = 0;
    for (ivec2 size : {ivec2{1920, 1080}, ivec2{1536, 864}, ivec2{721, 1281}}) {
        extent = size;
        for (float scale : {0.48f, 0.85f, 1.2f}) {
            settings.rayScale = {scale * extent.x / extent.y, scale};
            for (ivec2 at : {extent / 2, extent / 4, extent * 3 / 4}) {
                receiver = at;
                for (float z : {1.0f, 8.0f, 24.0f, 36.0f}) {
                    distanceZ = z;
                    for (vec2 tilt : {vec2{0, 0}, vec2{1.3f, -0.75f}, vec2{-2.2f, 0.3f}}) {
                        slope = tilt;
                        for (int i = 0; i < 8; ++i) {
                            jitter = phase(i);
                            worstPlane = max(worstPlane, occlusion());
                        }
                    }
                }
            }
        }
    }
    std::printf("2592 projected plane samples, peak occlusion %.7f\n", worstPlane);
    check(worstPlane < 0.003f, "flat or sloped plane self-occlusion");
}

void checkJitteredEdges() {
    extent = {1920, 1080};
    settings.rayScale = {1.28f, 0.72f};
    receiver = extent / 2;
    distanceZ = 4;
    slope = 0;
    float low = 1, high = 0, cornerLow = 1, cornerHigh = 0;
    for (int i = 0; i < 8; ++i) {
        jitter = phase(i);
        // A subpixel slat alternately covers and reveals the first horizon
        // sample. Keep its silhouette, but bound the raw AO flicker before TAA.
        stepStart = 1.75f;
        stepWidth = 0.5f;
        stepHeight = 0.30f;
        float slat = occlusion();
        low = min(low, slat);
        high = max(high, slat);

        stepStart = 1.5f;
        stepWidth = 60;
        stepHeight = 0.025f;
        float seam = occlusion();
        cornerStart = 1.5f;
        float corner = occlusion();
        cornerStart = INFINITY;
        check(seam > 0.17f && corner > seam, "corner retains both contact directions");
        cornerLow = min(cornerLow, corner);
        cornerHigh = max(cornerHigh, corner);
    }
    std::printf("8 jitter phases, slat %.6f..%.6f, corner %.6f..%.6f\n", low, high, cornerLow, cornerHigh);
    check(low < 0.001f && high > 0.04f && high - low < 0.10f, "subpixel slat coverage and variation");
    check(cornerHigh < 0.70f && cornerHigh - cornerLow < 0.005f, "stable corner without saturation");
}

void checkContacts() {
    extent = {1920, 1080};
    settings.rayScale = {1.28f, 0.72f};
    receiver = extent / 2;
    distanceZ = 4;
    jitter = slope = 0;
    stepStart = 1.5f;
    stepHeight = 0.30f;
    stepWidth = 1;
    float thin = occlusion();
    stepWidth = 60;
    float wall = occlusion();
    stepHeight = 0.025f;
    stepWidth = 1;
    float contact = occlusion();
    std::printf("thin %.6f, broad %.6f, close %.6f\n", thin, wall, contact);
    check(thin > 0.02f && thin < 0.65f * wall, "isolated blocker must cast less than the wall");
    check(wall > 0.35f && contact > 0.12f, "solid wall and close seam retain contact");
    stepHeight = 0.001f;
    check(occlusion() < 0.001f, "sub-tolerance step");
    stepHeight = -2.0f;
    check(occlusion() < 0.001f, "background silhouette");
    stepStart = -0.5f;
    stepHeight = 1.0f;
    check(occlusion() < 0.001f, "thin receiver between two far layers");
    // At an asymmetric depth extremum the smaller derivative belongs to
    // the receiver. The foreground is beyond the AO radius in both cases.
    stepWidth = 60;
    stepHeight = 2.0f;
    float edgeError = 0;
    for (float direction : {-1.0f, 1.0f}) {
        slope = {1.3f * direction, 0};
        stepStart = direction > 0 ? 0.5f : -60.5f;
        edgeError = max(edgeError, occlusion());
    }
    std::printf("mirrored slope at foreground edge %.7f\n", edgeError);
    check(edgeError < 0.001f, "foreground silhouette must preserve receiver slope");
    slope = 0;
    stepWidth = 0;
    distanceZ = settings.farPlane;
    check(occlusion() == 0 && fetches == 0, "sky");
    distanceZ = 4;
    for (ivec2 at : {ivec2{0, 1}, ivec2{1, 1}, extent - 2, extent - 1}) {
        receiver = at;
        check(occlusion() < 0.001f, "screen border");
    }
}

// For two equal perpendicular steps, the nearest wall along azimuth phi is
// d / max(cos(phi), sin(phi), 0). Integrate its cosine-weighted hidden arc.
float cornerReference(float distance, float height) {
    double sum = 0;
    constexpr int samples = 4096;
    for (int i = 0; i < samples; ++i) {
        double angle = 6.283185307179586 * i / samples;
        double rise = height * std::max({std::cos(angle), std::sin(angle), 0.0});
        sum += rise * rise / (rise * rise + distance * distance);
    }
    return float(sum / samples);
}

void checkCornerError() {
    extent = {1920, 1080};
    settings.rayScale = {1.28f, 0.72f};
    receiver = extent / 2;
    jitter = slope = 0;
    stepWidth = 60;
    float error = 0;
    for (float z : {2.0f, 4.0f, 6.0f, 10.0f, 14.0f, 18.0f}) {
        distanceZ = z;
        for (float height : {0.015f, 0.025f, 0.04f, 0.06f, 0.10f, 0.15f}) {
            stepHeight = height;
            for (float start : {0.5f, 1.5f, 2.5f, 4.5f, 6.5f, 9.5f}) {
                stepStart = cornerStart = start;
                float distance = start * (distanceZ - height) * 2 * settings.rayScale.y / extent.y;
                error += abs(occlusion() - cornerReference(distance, height));
            }
        }
    }
    cornerStart = INFINITY;
    std::printf("216 corners, mean absolute occlusion error %.6f\n", error / 216);
    check(error / 216 < 0.093f, "corner error against geometric reference");
}

void checkIntegration() {
    float error = 0;
    for (int i = -15; i <= 15; ++i) {
        double n = i * 0.1;
        for (int j = 0; j <= 10; ++j) {
            for (int k = 0; k <= 10; ++k) {
                double a = (1.5707963267948966 + n) * j / 10;
                double b = (1.5707963267948966 - n) * k / 10;
                double expected = 0.25 * (2 * std::cos(n) + std::cos(2*a - n) + std::cos(2*b + n)
                                          + 2 * std::sin(n) * (2*n - a + b));
                float actual = integrateSlice(vec2(std::cos(n), std::sin(n)), vec2(std::cos(a), std::cos(b)));
                error = max(error, float(std::abs(actual - expected)));
            }
        }
    }
    std::printf("3751 arc pairs, maximum absolute error %.8f\n", error);
    check(error < 0.00001f, "analytic horizon integral");
}

#include "material_filter.glsl"
#include "material_direct_light.glsl"

int shadows, clouds;
float directionalVisibility(vec3, vec3) { ++shadows; return 0.4f; }
float cloudSunVisibility(vec3, vec3) { ++clouds; return 0.65f; }

void checkSun() {
    vec3 surfaceNormal = {0, 0, 1}, v_world_position = {};
    vec3 albedo = {0.3f, 0.7f, 0.5f};
    struct { vec3 key_radiance; } material_frame{{2, 1, 0.5f}};
    float ambient = 0.15f;
    for (float metal : {0.0f, 1.0f}) {
        float metallic = metal;
        for (float alphaSquared : {0.0025f, 0.5f}) {
            for (float tilt : {0.0f, 0.5f, -0.5f, 2.0f}) {
                vec3 normal = normalize(vec3{tilt, 0, 1});
                for (float a : {-1.0f, 0.0f, 1e-6f, 1.0f}) {
                    for (float b : {-1.0f, 0.0f, 1e-6f, 1.0f}) {
                        vec3 lightDir = normalize(vec3{1, 0, a});
                        vec3 view = normalize(vec3{-1, 0, b});
                        shadows = clouds = 0;
#define DIRECTIONAL_SHADOW_RECEIVER
#include "sun_gate.inc"
#undef DIRECTIONAL_SHADOW_RECEIVER
                        vec3 reference = materialDirectLight(normal, view, lightDir, albedo, metallic, alphaSquared)
                            * (1.0 - ambient) * (0.4f * 0.65f) * material_frame.key_radiance.rgb;
                        check(!any(lit != reference), "gated and unconditional direct sunlight differ");
                        int expected = dot(normal, lightDir) > 0 && dot(normal, view) > 0;
                        check(shadows == expected && clouds == expected, "visibility work outside active sun lobe");
                    }
                }
            }
        }
    }
    std::puts("256 GGX sun cases");
}
} // namespace

int main() {
    checkProjection();
    checkContacts();
    checkJitteredEdges();
    checkCornerError();
    checkIntegration();
    checkSun();
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
