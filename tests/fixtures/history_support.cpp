// Clang vector swizzles execute the production history paths. The current
// screen-space lighting returns controlled signed residuals. Ray traversal
// and atmospheric rendering are unchanged and belong to the device checks.
#include "render/postprocessing/history/WorldHistory.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <span>

namespace {
namespace detail = novacore::render::detail;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using bvec3 = int __attribute__((ext_vector_type(3)));
using bvec4 = int __attribute__((ext_vector_type(4)));

int failures{};
void check(bool ok, const char* text) {
    if (!ok && failures++ < 15) std::fprintf(stderr, "FAIL: %s\n", text);
}

vec2 make2(float x) { return x; }
vec2 make2(float x, float y) { return {x, y}; }
vec2 make2(ivec2 v) { return {float(v.x), float(v.y)}; }
vec3 make3(float x) { return x; }
vec3 make3(float x, float y, float z) { return {x, y, z}; }
vec3 make3(vec2 p, float z) { return {p.x, p.y, z}; }
vec4 make4(float x) { return x; }
vec4 make4(float x, float y, float z, float w) { return {x, y, z, w}; }
vec4 make4(vec3 p, float w) { return {p.x, p.y, p.z, w}; }
ivec2 integer(int x) { return x; }
ivec2 integer(int x, int y) { return {x, y}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)
#define ivec2(...) integer(__VA_ARGS__)

float dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
float dot(vec4 a, vec4 b) { return dot(a.xyz, b.xyz) + a.w*b.w; }
float length(vec2 p) { return std::sqrt(p.x*p.x + p.y*p.y); }
float abs(float x) { return std::abs(x); }
vec2 abs(vec2 v) { return __builtin_elementwise_abs(v); }
vec3 abs(vec3 v) { return __builtin_elementwise_abs(v); }
vec4 abs(vec4 v) { return __builtin_elementwise_abs(v); }
vec2 floor(vec2 x) { return __builtin_elementwise_floor(x); }
vec2 fract(vec2 x) { return x - floor(x); }
vec3 sqrt(vec3 x) { return {std::sqrt(x.x), std::sqrt(x.y), std::sqrt(x.z)}; }
float max(float x, float y) { return std::max(x, y); }
float min(float x, float y) { return std::min(x, y); }
vec3 min(vec3 x, vec3 y) { return __builtin_elementwise_min(x, y); }
vec3 max(vec3 x, vec3 y) { return __builtin_elementwise_max(x, y); }
ivec2 clamp(ivec2 x, ivec2 a, ivec2 b) { return __builtin_elementwise_min(__builtin_elementwise_max(a, x), b); }
vec3 clamp(vec3 x, vec3 a, vec3 b) { return min(max(x, a), b); }
vec3 clamp(vec3 x, float a, float b) { return clamp(x, vec3(a), vec3(b)); }
float mix(float a, float b, float t) { return (1.f - t) * a + t * b; }
vec3 mix(vec3 a, vec3 b, float t) { return (1.f - t) * a + t * b; }
vec3 mix(vec3 a, vec3 b, bvec3 v) { return v ? b : a; }
vec4 mix(vec4 a, vec4 b, bvec4 v) { return v ? b : a; }
float smoothstep(float a, float b, float x) {
    const float t = std::clamp((x-a)/(b-a), 0.f, 1.f);
    return t*t*(3.f-2.f*t);
}
vec2 step(vec2 edge, vec2 value) { return -__builtin_convertvector(value >= edge, vec2); }
vec2 sign(vec2 x) { return {float((x.x > 0) - (x.x < 0)), float((x.y > 0) - (x.y < 0))}; }
bool all(ivec2 v) { return v.x && v.y; }
bool all(bvec4 v) { return v.x && v.y && v.z && v.w; }
bool any(ivec2 v) { return v.x || v.y; }
bool any(bvec3 v) { return v.x || v.y || v.z; }
ivec2 greaterThanEqual(ivec2 a, ivec2 b) { return a >= b; }
ivec2 greaterThanEqual(vec2 a, vec2 b) { return a >= b; }
bvec3 greaterThanEqual(vec3 a, vec3 b) { return a >= b; }
bvec3 greaterThan(vec3 a, vec3 b) { return a > b; }
bvec4 lessThanEqual(vec4 a, vec4 b) { return a <= b; }
ivec2 lessThan(vec2 a, vec2 b) { return a < b; }
bool isnan(float v) { return std::isnan(v); }
bool isinf(float v) { return std::isinf(v); }
bvec3 isnan(vec3 v) { return v != v; }
bvec3 isinf(vec3 v) { return abs(v) == INFINITY; }

struct Projection {
    bool fixed = true;
    vec4 clip{};
    detail::Mat4 m{};
    vec4 operator*(vec4 v) const {
        if (fixed) return clip;
        vec4 result{};
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j) result[i] += m.at(i, j) * v[j];
        return result;
    }
};

struct Frame {
    Projection previousClipFromView{};
    vec4 projection{1, 1, .03f, 1000}, sampling{0, 0, .9f, 0}, lighting{};
} frame;
struct Scene {
    ivec2 extent{1024, 1024}, pixel{512, 512}, cell{512, 512};
    vec4 center{.4f, .4f, .4f, .55f}, saved{};
    vec4 prior[4]{}, cross[4]{};
    float raw{}, crossDepth[4]{};
    vec3 bounce{}, reflection{};
} scene;
struct Reads {
    int gathers{}, linear{}, stationary{}, neighbors{}, crossDepth{}, stores{};
} reads;
constexpr int hdrScene = 0, worldDepth = 1, previousScene = 2, nextScene = 3;

ivec2 textureSize(int, int) { return scene.extent; }
vec4 texelFetch(int image, ivec2 at, int) {
    check(!any(at < 0) && !any(at >= scene.extent), "texture fetch outside extent");
    if (image == previousScene) {
        ++reads.stationary;
        return scene.prior[3];
    }
    const ivec2 d = at - scene.pixel;
    if (d.x == 0 && d.y == 0) return image == worldDepth ? vec4(scene.raw) : scene.center;
    const int i = d.x < 0 ? 0 : d.x > 0 ? 1 : d.y < 0 ? 2 : 3;
    if (image == worldDepth) {
        ++reads.crossDepth;
        return vec4(scene.crossDepth[i]);
    }
    ++reads.neighbors;
    return scene.cross[i];
}

std::span<const vec4> previousScanline;
vec4 old(int x, int y) {
    if (!previousScanline.empty()) return previousScanline[std::clamp(x, 0, scene.extent.x - 1)];
    const ivec2 p = clamp(ivec2(x, y), ivec2(0), scene.extent-1) - scene.cell;
    if (any(p < 0) || any(p > 1)) return vec4(0.f);
    return scene.prior[p.y ? p.x : 3-p.x];
}
vec4 textureGather(int image, vec2 uv, int component) {
    ++reads.gathers;
    check(image == previousScene && component == 3, "depth gather binding");
    const auto p = floor(uv * vec2(scene.extent) - .5f);
    const int x = int(p.x), y = int(p.y);
    return {old(x,y+1).a, old(x+1,y+1).a, old(x+1,y).a, old(x,y).a};
}
vec4 textureLod(int image, vec2 uv, float level) {
    ++reads.linear;
    check(image == previousScene && level == 0, "linear history binding");
    const vec2 p = uv * vec2(scene.extent) - .5f, f = fract(p);
    const int x = int(std::floor(p.x)), y = int(std::floor(p.y));
    return (old(x,y)*(1.f-f.x) + old(x+1,y)*f.x) * (1.f-f.y)
         + (old(x,y+1)*(1.f-f.x) + old(x+1,y+1)*f.x) * f.y;
}
void imageStore(int image, ivec2 pixel, vec4 value) {
    check(image == nextScene && !any(pixel != scene.pixel), "history output binding");
    ++reads.stores;
    scene.saved = value;
}
vec3 normalFromDepth(vec2, vec2, vec3) { return vec3(0,0,-1); }
vec3 diffuseBounce(vec2, vec2, vec3, vec3, vec3) { return scene.bounce; }
vec3 localReflection(vec2, vec2, vec3, vec3, float, vec3) { return scene.reflection; }

#define NOVACORE_HISTORY_LAYER_SUPPORT 0
#define NOVACORE_HISTORY_LIGHT_BOUNDS 0
namespace control {
#include "resolve.inc"
}
#undef NOVACORE_HISTORY_LAYER_SUPPORT
#define NOVACORE_HISTORY_LAYER_SUPPORT 1
namespace layer {
#include "resolve.inc"
}
#undef NOVACORE_HISTORY_LIGHT_BOUNDS
#define NOVACORE_HISTORY_LIGHT_BOUNDS 1
namespace both {
#include "resolve.inc"
}
#define NOVACORE_HISTORY_POSE 1
namespace pose {
#include "resolve.inc"
}
#undef NOVACORE_HISTORY_POSE
#undef NOVACORE_HISTORY_LAYER_SUPPORT
#define NOVACORE_HISTORY_LAYER_SUPPORT 0
namespace light {
#include "resolve.inc"
}
#undef NOVACORE_HISTORY_LAYER_SUPPORT
#undef NOVACORE_HISTORY_LIGHT_BOUNDS

using Shader = void(*)(ivec2);
constexpr std::array<Shader,4> variants{control::shade, layer::shade, light::shade, both::shade};
vec4 run(Shader shade) {
    reads = {};
    shade(scene.pixel);
    check(reads.stores == 1 && reads.gathers <= 1 && reads.linear <= 1 && reads.stationary <= 1 &&
          reads.neighbors <= 4 && reads.crossDepth <= 4 && reads.stationary + reads.linear <= 1,
          "sample budget");
    check(!any(isnan(scene.saved.rgb)) && !any(isinf(scene.saved.rgb)), "nonfinite result");
    return scene.saved;
}
float rawDepth(float z) {
    return (1.f - frame.projection.z / z) / (1.f - frame.projection.z / frame.projection.w);
}
void setClip(float z, vec2 f) {
    vec2 uv = (vec2(scene.cell) + .5f + f) / vec2(scene.extent);
    frame.previousClipFromView.clip = vec4((2.f*uv.x-1.f)*z, (2.f*uv.y-1.f)*z, .9f*z, z);
}
void reset(float depth = 40, vec2 fraction = vec2{.125f,.25f}) {
    frame = {};
    scene = {};
    setClip(depth, fraction);
    scene.raw = rawDepth(depth);
    for (int i = 0; i < 4; ++i) {
        scene.cross[i] = vec4(vec3(i % 2 ? .7f : .1f), .5f);
        scene.crossDepth[i] = scene.raw;
        scene.prior[i] = vec4(vec3(.6f), depth);
    }
}

void checkCases() {
    struct Case {
        const char* name;
        float z, fx, fy;
        int mask;
        float matched, other, otherDepth, a, b;
    };
    constexpr Case cases[] = {
#include "cases.inc"
    };
    for (const auto& c : cases) {
        reset(c.z, vec2(c.fx, c.fy));
        for (int i = 0; i < 4; ++i)
            scene.prior[i] = c.mask & (1<<i) ? vec4(vec3(c.matched), c.z)
                                            : vec4(vec3(c.other), c.otherDepth);
        for (auto shader : variants) {
            const bool corrected = shader == layer::shade || shader == both::shade;
            const float target = corrected ? c.b : c.a;
            const vec4 result = run(shader);
            check(!any(abs(result.rgb - target) > 3e-5f) && result.a == control::viewDepth(scene.raw), c.name);
        }
        std::printf("%s: %.6f -> %.6f\n", c.name, run(control::shade).r, run(both::shade).r);
    }
}

vec4 weights(vec2 f) {
    return {(1.f-f.x)*f.y, f.x*f.y, f.x*(1.f-f.y), (1.f-f.x)*(1.f-f.y)};
}

void checkMasks() {
    int accepted = 0, tests = 0;
    for (int mask = 0; mask < 15; ++mask) {
        const bvec4 valid{-(mask&1), -((mask>>1)&1), -((mask>>2)&1), -((mask>>3)&1)};
        for (int i = 0; i <= 64; ++i) for (int j = 0; j <= 64; ++j) {
            const vec2 f = vec2(i/64.f, j/64.f);
            const vec4 original = weights(f);
            double best = 0;
            // Independent enumeration of all supported one- and two-pixel
            // rectangles. Opposite corners are not a filterable pair.
            for (int k = 0; k < 4; ++k) {
                if (!(mask & (1<<k))) continue;
                best = std::max(best, double(original[k]));
                if (mask & (1<<((k+1)%4)))
                    best = std::max(best, double(original[k] + original[(k+1)%4]));
            }
            const auto distant = layer::historyLayerSample(f, original, valid, 40);
            const auto near = both::historyLayerSample(f, original, valid, 2);
            const double x = std::clamp(2.*best - 1., 0., 1.);
            check(std::abs(distant.z - x*x*(3.-2.*x)) < 2e-6, "support differs from rectangle oracle");
            check(near.z >= 0.f && near.z <= distant.z + 1e-6f && (best > .98 || near.z == 0.f),
                  "foreground recovery exceeded two percent");
            ++tests;
            if (!(distant.z > 0)) continue;
            const vec4 projected = weights(distant.xy);
            check(!any(distant.xy < 0.f) && !any(distant.xy > 1.f) &&
                  abs(dot(projected, vec4(1)) - 1.f) < 1e-6f, "nonconvex support");
            for (int k = 0; k < 4; ++k)
                if (!(mask & (1<<k))) check(projected[k] == 0.f, "rejected texel retained radiance");
            ++accepted;
        }
    }
    check(accepted > 0 && accepted < tests, "mixed footprint coverage");
    std::printf("%d mixed footprints, %d accepted at distance\n", tests, accepted);
}

void checkGradients() {
    // The projected coordinate matters even when all remaining texels are
    // on one layer. Different colors catch a flipped gather or nearest-only
    // reconstruction. At the L bisector both valid edges meet at 00.
    for (auto shader : {layer::shade, both::shade}) {
        for (int shape = 0; shape < 3; ++shape) {
            reset(40, vec2(.125f,.25f));
            scene.prior[3] = vec4(vec3(.4f),40);
            scene.prior[0] = vec4(vec3(.6f),40);
            scene.prior[2] = vec4(vec3(.2f),40);
            scene.prior[1] = vec4(vec3(16.f),-1);
            if (shape == 0) scene.prior[2] = scene.prior[1];
            if (shape == 1) scene.prior[0] = scene.prior[1];
            const float expected[] = {.43796875f, .38875f, .418984375f};
            check(abs(run(shader).r - expected[shape]) < 3e-6f, "projected gradient incorrect");
            if (shape == 2) {
                for (float dx : {-.0009765625f, 0.f, .0009765625f}) {
                    setClip(40, vec2(.25f+dx,.25f));
                    check(abs(run(shader).r-.4f) < .00012f, "L bisector discontinuity");
                }
            }
        }
        // A newly exposed flat surface must release the previous color
        // immediately, even when the previous cell has a valid majority.
        reset();
        scene.prior[1].a = scene.prior[2].a = -1.f;
        for (auto& sample : scene.cross) sample = scene.center;
        check(run(shader).r == scene.center.r, "flat disocclusion ghost");
        for (auto& sample : scene.prior) sample.a = 0.f;
        check(run(shader).r == scene.center.r && !reads.linear && !reads.crossDepth,
              "empty footprint did not exit early");
    }
}

void checkRejection() {
    for (auto shader : variants) {
        reset();
        frame.sampling.z = 0;
        check(run(shader).r == scene.center.r && !reads.gathers && !reads.linear, "history reset");
        reset();
        frame.previousClipFromView.clip.w = -1;
        check(run(shader).r == scene.center.r && !reads.gathers, "behind camera");
        reset();
        frame.previousClipFromView.clip.x = 120.f;
        check(run(shader).r == scene.center.r && !reads.gathers, "outside previous frame");
        reset();
        scene.cell.x += 24;
        setClip(40, vec2(.125f,.25f));
        check(run(shader).r == scene.center.r && !reads.gathers, "fast camera cut");
        reset(40, vec2(.5f,.5f));
        // The linear depth is exactly 40, yet neither actual surface
        // belongs to the receiver. A filtered-alpha check alone would leak.
        scene.prior[0].a = scene.prior[3].a = 20.f;
        scene.prior[1].a = scene.prior[2].a = 60.f;
        check(run(shader).r == scene.center.r && !reads.linear, "false match between depth layers");
        reset(40);
        for (auto& sample : scene.prior) sample.a = 40.5f;
        check(abs(run(shader).r - .58f) < 2e-6f, "in-tolerance half depth rejected");
        for (auto& sample : scene.prior) sample.a = 40.53125f;
        check(run(shader).r == scene.center.r && !reads.linear, "out-of-tolerance half depth retained");
        reset();
        scene.center.a = -1;
        frame.lighting = vec4(1,1,1,0);
        scene.reflection = vec3(.2f);
        const auto dynamic = run(shader);
        check(dynamic.a == 0.f && dynamic.r == scene.center.r && !reads.stationary && !reads.linear,
              "reactive center reused lighting");
        reset();
        scene.raw = 1.f;
        const auto sky = run(shader);
        check(sky.a == -1.f && sky.r == scene.center.r && !reads.gathers, "moving sky reused geometry");
        reset();
        for (auto& sample : scene.prior) sample.r = std::numeric_limits<float>::quiet_NaN();
        check(run(shader).r == scene.center.r, "nonfinite history");
        reset(3.f);
        frame.lighting.z = 1.f;
        scene.prior[3].a = 30.f;
        check(run(shader).r == scene.center.r, "near stationary disocclusion");
        reset();
        frame.lighting.z = 1.f;
        scene.prior[3].a = -1.f;
        check(abs(run(shader).r - .55f) < 2e-6f, "stationary distant leaf/sky coverage changed");
    }
    for (bool still : {false,true}) {
        reset();
        frame.lighting.z = float(still);
        for (auto& sample : scene.cross) sample = vec4(.8f,.8f,.8f,-1.f);
        const float a = run(control::shade).r, b = run(both::shade).r;
        check(a > .5f && b == scene.center.r, "reactive neighbor widened the bounds");
        for (auto& sample : scene.prior) sample.a = std::numeric_limits<float>::infinity();
        check(run(layer::shade).r == scene.center.r, "nonfinite history depth");
    }
}

void checkLeafSequence() {
    // Alternate coverage of a distant strand during a slow pan. The
    // displaced background is deliberately unrelated to the strand.
    for (auto shader : variants) {
        reset(40);
        const bool projected = shader == layer::shade || shader == both::shade;
        float prior = .4f, lo = 1.f, hi = 0.f;
        for (int i = 0; i < 96; ++i) {
            scene.center.rgb = vec3(i % 2 ? .5f : .3f);
            scene.prior[0] = scene.prior[3] = vec4(vec3(prior), 40);
            scene.prior[1] = scene.prior[2] = vec4(vec3(i % 2 ? 8.f : .01f), -1);
            prior = run(shader).r;
            if (i >= 64) {
                lo = min(lo, prior);
                hi = max(hi, prior);
            }
        }
        check(abs(.5f*(lo+hi)-.4f) < 2e-5f, "leaf temporal mean drift");
        check(projected ? hi-lo < .03f : hi-lo > .19f, "leaf temporal range");
        std::printf("layer=%d, leaf oscillation %.7f\n", int(projected), hi-lo);
        // The strand is gone. The newly visible sky must be stored now.
        scene.raw = 1.f;
        scene.center.rgb = vec3(5.f);
        const vec4 exposed = run(shader);
        check(exposed.r == 5.f && exposed.a == -1.f && !reads.linear, "leaf trailed onto sky");
    }
}

void checkMovingLayers() {
    // Same view-space depth, different object. Camera-only reprojection is
    // unable to distinguish a newly exposed panel from the weapon on it.
    reset(8);
    frame.lighting = vec4(0,0,1,1);
    scene.prior[3] = vec4(vec3(.58f),8.f);
    const float oldError = abs(run(control::shade).r - scene.center.r);
    scene.prior[3].a = -.99951171875f;
    const float newError = abs(run(pose::shade).r - scene.center.r);
    check(oldError > .1f && newError == 0, "stationary newly exposed surface kept an actor");
    scene.raw = 1.f;
    check(run(pose::shade).r == scene.center.r, "pose stamp touching the sky sentinel leaked");
    std::printf("same-depth exposure residual %.6f -> %.6f\n",oldError,newError);

    for (bool moving : {false,true}) {
        float ranges[2]{};
        for (int which : {0,1}) {
            reset(40);
            frame.lighting = vec4(0,0,moving ? 0.f : 1.f,1);
            const Shader shader = which ? pose::shade : control::shade;
            float previous = .4f, lo = 1, hi = 0;
            for (int i=0; i<96; ++i) {
                const float source = i%2 ? .412f : .388f;
                scene.center = vec4(vec3(source),4.5f);
                for (auto& sample : scene.cross) sample = scene.center;
                for (auto& sample : scene.prior) sample = vec4(vec3(previous),40);
                if (moving) scene.prior[1] = scene.prior[2] = vec4(vec3(6),-1.f);
                previous = run(shader).r;
                if (i>=64) { lo = min(lo,previous); hi = max(hi,previous); }
            }
            ranges[which] = hi-lo;
            scene.center = vec4(vec3(.1f),4.5f);
            for (auto& sample : scene.prior) sample = vec4(vec3(5),40);
            check(run(shader).r == .1f, "vanished shaft left a bright leaf");
        }
        std::printf("foliage moving=%d temporal range %.6f -> %.6f\n",int(moving),ranges[0],ranges[1]);
        check(ranges[1] < ranges[0] * .7f, "no reduction in leaf flicker");
    }
}

void checkLightBounds() {
    for (bool still : {false,true}) for (bool positive : {false,true}) {
        double mean[4]{};
        for (int i = 0; i < 4; ++i) {
            reset();
            const float base = positive ? .4f : .6f;
            scene.center.rgb = vec3(base);
            for (auto& sample : scene.cross) sample.rgb = vec3(base);
            frame.lighting = vec4(1,1,float(still),0);
            scene.bounce = vec3(positive ? .04f : 0.f);
            float prior = .5f;
            for (int k = 0; k < 160; ++k) {
                // Stored HDR history includes the previous signed correction,
                // neighboring source texels still contain base radiance.
                for (auto& sample : scene.prior) sample.rgb = vec3(prior);
                const float desired = k % 2 ? .51f : .49f;
                scene.reflection = vec3(desired - base - scene.bounce.r);
                prior = run(variants[i]).r;
                if (k >= 96) mean[i] += prior / 64.;
            }
            // The input effect disappears. No additional room may survive it.
            scene.reflection = scene.bounce = vec3(0.f);
            for (auto& sample : scene.prior) sample.rgb = vec3(prior);
            check(abs(run(variants[i]).r - base) < 1e-6f, "removed effect lingered");
        }
        check(std::abs(mean[0] - .5) > .006 && mean[0] == mean[1], "reproduce asymmetric reference clip");
        check(std::abs(mean[2] - .5) < .0001 && mean[2] == mean[3], "indirect temporal mean shifted");
        std::printf("stationary=%d positive=%d, mean %.7f -> %.7f\n", int(still), int(positive), mean[0], mean[3]);
    }
    for (float r : {-1.f,-.01f,0.f,.001f,.05f,1.f,100.f}) {
        const auto extra = light::historyLightRoom(vec3(r), vec3(.5f,.125f,.125f));
        check(extra.x <= .02f && extra.y <= .005f && extra.z <= .005f && extra.x <= .25f*abs(r),
              "history light allowance exceeded");
    }
    // A real depth split or rapid reprojection cannot enlarge this envelope.
    for (int kind = 0; kind < 3; ++kind) {
        reset();
        frame.lighting.x = 1;
        scene.reflection = vec3(.1f);
        for (auto& sample : scene.cross) sample.rgb = scene.center.rgb;
        if (kind == 0) scene.crossDepth[0] = 1;
        if (kind == 1) {
            scene.cell.x += 12;
            setClip(40, vec2(.125f,.25f));
        }
        if (kind == 2) scene.prior[1].a = -1;
        check(abs(run(both::shade).r - .5f) < 2e-6f, "lighting room crossed an edge or fast motion");
    }
}

vec4 asVec(std::array<float, 4> a) { return {a[0], a[1], a[2], a[3]}; }

// Pan across a repeated row of opaque subpixel blades in front of a
// brighter, more distant wall. The blades also move independently. Feed
// last frame's resolved row back into the real shader, including all
// eight jitter phases. Compare against analytic pixel coverage, so actual
// movement of a blade does not get counted as temporal noise.
void checkGrassPan(float distance) {
    constexpr int width = 131;
    constexpr float period = 5.F, bladeWidth = .82F;
    constexpr float dark = .14F, bright = .66F;
    novacore::render::RenderFrameInfo input{};
    input.temporalResolve = input.camera3D.enabled = true;
    // R60 RMS values from the same five scanline passes. Require at
    // least 15% lower temporal error without sacrificing edge coverage.
    constexpr float reference[]{.229349F, .224015F, .158321F, .180029F, .187959F};
    int index = 0;
    for (float speed : {0.F, .125F, .5F, 1.25F, 3.125F}) {
        reset();
        scene.extent = ivec2(width, 73);
        std::array<vec4, width> last{}, next{};
        std::array<float, width> error{};
        previousScanline = last;
        double squared = 0, delta = 0, bias = 0;
        int samples = 0;
        for (int tick = 0; tick < 100; ++tick) {
            const auto phase = detail::historyParams(input, {}, width, 73, tick).sampling;
            const auto prior = detail::historyParams(input, {}, width, 73, tick + 7).sampling;
            frame.sampling = asVec(phase);
            frame.sampling.z = tick > 0 ? .9F : 0.F;
            frame.lighting = vec4(0,0,speed == 0.F && tick > 0 ? 1.F : 0.F,1);
            const float pan = speed * tick + .38F * std::sin(.18F * tick);
            auto offset = [&](float x) { return std::remainder(x + pan, period); };
            const auto blade = [&](int x) { return std::abs(offset(x - phase[0] * width)) < .5F * bladeWidth; };
            const auto color = [&](int x) { return blade(x) ? vec4(vec3(dark), 4.7F) : vec4(vec3(bright), .7F); };
            const auto depth = [&](int x) { return blade(x) ? distance : distance * 1.75F; };
            for (int x = 0; x < width; ++x) {
                scene.pixel = scene.cell = ivec2(x, 36);
                scene.prior[3] = last[x];
                scene.center = color(x);
                scene.raw = rawDepth(depth(x));
                for (int i = 0; i < 4; ++i) {
                    int at = x + (i == 0 ? -1 : i == 1 ? 1 : 0);
                    scene.cross[i] = color(at);
                    scene.crossDepth[i] = rawDepth(depth(at));
                }
                setClip(depth(x), vec2(speed + (prior[0] - phase[0]) * width, (prior[1] - phase[1]) * 73));
                next[x] = run(pose::shade);
                const float fill = std::clamp(.5F * (1.F + bladeWidth) - std::abs(offset(float(x))), 0.F, bladeWidth);
                const float e = next[x].r - mix(bright, dark, fill);
                if (x >= 8 && x < width - 8 && tick >= 20) {
                    squared += e * e;
                    delta += (e - error[x]) * (e - error[x]);
                    bias += e;
                    ++samples;
                    if (std::abs(offset(float(x))) > 2.F)
                        check(std::abs(next[x].r - bright) < .0001F, "blade trail on clear background");
                }
                error[x] = e;
            }
            last = next;
        }
        previousScanline = {};
        std::printf("grass pan %.1f m %.3f px/frame, coverage rms %.6f, temporal rms %.6f, bias %.6f\n",
                    distance, speed, std::sqrt(squared / samples), std::sqrt(delta / samples), bias / samples);
        check(std::sqrt(delta / samples) < .85 * reference[index++], "blade motion above temporal error budget");
        check(std::sqrt(squared / samples) < .115 && std::abs(bias / samples) < .015,
              "grass energy or coverage drift");
    }
}

void checkGrassEdges() {
    reset(16);
    frame.lighting = vec4(0,0,1,1);
    scene.center = vec4(vec3(.16F),4.5F);
    scene.prior[3] = vec4(scene.center.rgb,16.F);
    for (auto& sample : scene.cross) sample = vec4(vec3(.65F),.5F);
    check(run(pose::shade).r == scene.center.r, "static blade lost contrast");
    scene.prior[3] = vec4(vec3(16.F),-1.F);
    const auto sky = run(pose::shade).r;
    scene.prior[3].rgb = vec3(.01F);
    check(run(pose::shade).r == sky && sky > scene.center.r && sky < .4F,
          "uncovered blade must use current neighbours only");
    for (float tag : {-1.F, 2.5F, 6.5F}) {
        for (auto& sample : scene.cross) sample.a = tag;
        check(run(pose::shade).r == scene.center.r, "actor, water or emitter bled into exposed grass");
    }
    // A vanished blade leaves no colour, even next to an HDR emissive.
    scene.prior[3] = vec4(scene.center.rgb,16.F);
    scene.center = vec4(vec3(.65F),.5F);
    scene.raw = rawDepth(28.F);
    check(run(pose::shade).r == scene.center.r, "exposed wall retained grass");
}

void checkMovingTexture() {
    // At 1/8 pixel per frame a resolved linear ramp should reconstruct
    // the same gradient in all eight phases, including the Halton wrap.
    novacore::render::RenderFrameInfo input{};
    input.temporalResolve = input.camera3D.enabled = true;
    for (unsigned i = 0; i < 8; ++i) {
        reset(16);
        frame.lighting.w = 1.F;
        auto jitter = [&](unsigned phase) {
            return asVec(detail::historyParams(input, {}, scene.extent.x, scene.extent.y, phase).sampling);
        };
        frame.sampling = jitter(i);
        frame.sampling.z = .9F;
        const vec2 delta = (jitter(i+7).xy - frame.sampling.xy) * vec2(scene.extent);
        setClip(16, delta + vec2(.125F,0.F));
        scene.prior[0] = scene.prior[3] = vec4(vec3(.3F),16.F);
        scene.prior[1] = scene.prior[2] = vec4(vec3(.5F),16.F);
        const float expected = mix(scene.center.r, mix(.3F,.5F,.125F), .9F);
        check(abs(run(pose::shade).r - expected) < .00005F, "jitter re-filtered the resolved texture");
    }
}

void checkJitter() {
    // AUR09 route step at 7.4 m/s, 165 virtual frames per second.
    // These are synthetic foreground masks at native resolution, not captures.
    novacore::render::RenderFrameInfo input{};
    input.temporalResolve = true;
    input.camera3D.enabled = true;
    input.camera3D.position = {-92.53f, .02f, 1.53f};
    input.camera3D.yawDegrees = -25.24f;
    input.camera3D.pitchDegrees = -3.f;
    const auto axes = novacore::render::cameraFrame(input.camera3D);
    int rescued = 0, samples = 0;
    float worst = 0;
    for (float z : {12.f,24.f,40.f,64.f,90.f})
    for (float offset : {-.5f, .25f, .75f, 1.f})
    for (unsigned phase = 0; phase < 8; ++phase) {
        reset(z);
        scene.extent = ivec2(1920,1080);
        scene.pixel = ivec2(1072,581);
        auto previous = input.camera3D;
        previous.position = previous.position - axes.right * (offset * (7.4f / 165.f));
        const auto jitter = detail::historyParams(input, {}, 1920,1080,phase+7).sampling;
        const detail::WorldHistoryCamera last{previous, {jitter[0],jitter[1]}, true};
        const auto params = detail::historyParams(input, last, 1920,1080,phase);
        frame.previousClipFromView = {false, {}, params.previousClipFromView};
        frame.projection = asVec(params.projection);
        frame.sampling = asVec(params.sampling);
        frame.lighting = asVec(params.lighting);
        check(frame.lighting.z == 0 && frame.sampling.z > 0, "test camera not moving");
        scene.raw = rawDepth(z);
        for (auto& d : scene.crossDepth) d = scene.raw;
        const auto texel = 1.f / vec2(scene.extent);
        const auto uv = (vec2(scene.pixel) + .5f) * texel;
        const auto p = control::viewPosition(uv,control::viewDepth(scene.raw));
        const auto clip = frame.previousClipFromView * vec4(p,1.f);
        const auto grid = (.5f + .5f * clip.xy / clip.w) / texel - .5f;
        const auto corner = floor(grid);
        scene.cell = ivec2(int(corner.x), int(corner.y));
        const int mask = grid.x - corner.x < .5f ? 9 : 6;
        for (int i = 0; i < 4; ++i)
            scene.prior[i] = mask & (1<<i) ? vec4(vec3(.6f),clip.w) : vec4(vec3(.1f),-1.f);
        const auto a = run(control::shade);
        const auto b = run(both::shade);
        if (a.r == .4f && b.r > .42f) ++rescued;
        for (auto& sample : scene.prior) if (sample.a < 0) sample.rgb = vec3(8.f);
        const auto c = run(both::shade);
        check(a.a == b.a && b.a == c.a && b.a > 0, "history depth changed");
        worst = max(worst, abs(c.r-b.r));
        ++samples;
    }
    std::printf("native jitter: %d samples, %d recovered, max off-layer sensitivity %.8f\n",
                samples, rescued, worst);
    check(rescued > samples/4 && worst < .002f, "insufficient stable distant reuse");
}
} // namespace

int main() {
    checkCases();
    checkMasks();
    checkGradients();
    checkRejection();
    checkLeafSequence();
    checkMovingLayers();
    checkLightBounds();
    checkJitter();
    checkGrassPan(2.5F);
    checkGrassPan(16.F);
    checkGrassEdges();
    checkMovingTexture();
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
