// Clang vector swizzles replay the actual GLSL at single precision.
#include "render/postprocessing/history/WorldHistory.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
namespace detail = novacore::render::detail;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
vec2 make2(ivec2 p) { return __builtin_convertvector(p, vec2); }
vec2 make2(float x) { return x; }
vec2 make2(float x, float y) { return {x, y}; }
vec3 make3(vec2 xy, float z) { return {xy.x, xy.y, z}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
template<class T> T min(T a, T b) { return __builtin_elementwise_min(a, b); }
template<class T> T max(T a, T b) { return __builtin_elementwise_max(a, b); }
float length(vec2 p) { return std::sqrt(p.x * p.x + p.y * p.y); }
vec3 unit(vec3 p) { return p / std::sqrt(p.x * p.x + p.y * p.y + p.z * p.z); }
float smoothstep(float a, float b, float x) {
    float t = std::clamp((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}
struct { vec4 projection, sampling; } frame;
#include "contact_work.inc"

void check(bool pass, const char* message) {
    if (!pass) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

void project(novacore::render::RenderCamera3D camera, ivec2 extent, unsigned phase) {
    novacore::render::RenderFrameInfo input{};
    input.camera3D = camera;
    input.temporalResolve = true;
    auto params = detail::historyParams(input, {}, extent.x, extent.y, phase);
    const auto& p = params.projection;
    const auto& s = params.sampling;
    frame = {{p[0], p[1], p[2], p[3]}, {s[0], s[1], s[2], s[3]}};
}

vec2 evaluate(ivec2 pixel, ivec2 extent, float depth, vec3 sun, float share, int quality, float height = .54f) {
    vec2 center = vec2(pixel) + .5f;
    vec3 origin = viewPosition(center / vec2(extent), depth);
    vec2 work = contactWork(pixel, extent, origin, sun, share, quality, height);
    check(work.x >= 0 && work.x <= (height >= .42f ? .28f : .65f) && work.y >= 0 && work.y <= 1, "invalid work");
    if (work.x == 0) {
        check(work.y == 0, "weight for skipped ray");
        return work;
    }
    // Independent check using the production perspective divide and jitter.
    vec3 end = origin + sun * work.x;
    vec2 sample = sceneUv(end) * vec2(extent);
    check(end.z > frame.projection.z && sample.x > 0 && sample.y > 0 &&
          sample.x < extent.x && sample.y < extent.y, "trace leaves the scene");
    check(length(sample - center) <= (quality == 1 ? 24 : 40), "projected length cap");
    return work;
}

void boundaries() {
    for (ivec2 size : {ivec2{1920,1080}, ivec2{1536,864}, ivec2{1281,721}, ivec2{3440,1440}}) {
        for (int q : {1, 2}) for (unsigned phase = 0; phase < 8; ++phase) {
            novacore::render::RenderCamera3D camera{};
            camera.verticalFovDegrees = phase % 2 ? 55.f : 90.f;
            project(camera, size, phase);
            ivec2 p = size / 2;
            vec3 side{1, 0, 0};
            check(evaluate(p, size, 4, side, 1, 0).x == 0, "disabled");
            check(evaluate(p, size, 4, side, 0, q).x == 0, "no direct light");
            check(evaluate(p, size, 4, side, .01f, q).x == 0, "negligible direct light");
            check(evaluate(p, size, .2f, side, 1, q).x == 0, "near plane");
            check(evaluate(p, size, 40, side, 1, q).x == 0, "far distance");
            check(evaluate(p, size, q == 1 ? 42.f : 64.f, side, 1, q, .09f).y > .15f,
                  "lost distant detail with low sun");
            check(evaluate(p, size, q == 1 ? 52.f : 80.f, side, 1, q, .09f).y == 0,
                  "unbounded low-sun work");
            auto along = unit(viewPosition((vec2(p) + .5f) / vec2(size), 1));
            check(evaluate(p, size, 2, along, 1, q).x == 0, "subpixel ray");
            for (int i = -8; i < 8; ++i) for (int j = -8; j < 8; ++j)
                check(evaluate(p + ivec2{i,j}, size, 4, side, .5f, q).y == 1, "hole in lit tile");
            float previous = 1;
            for (int d = 100; d <= 3700; ++d) {
                auto w = evaluate(p, size, d * .01f, side, .5f, q);
                check(w.y <= previous && previous - w.y < .01f, "discontinuous distance fade");
                previous = w.y;
            }
            for (int i : {0, 1, 2, 3, 5, 23, 45, 196})
                for (ivec2 corner : {ivec2{i,i}, ivec2{size.x-1-i,i},
                                     ivec2{i,size.y-1-i}, size-1-i})
                    for (float d : {.4f, .8f, 4.f, 20.f, 33.f})
                        for (float z : {-1.f, 0.f, 1.f}) {
                            auto sun = unit(vec3{corner.x < p.x ? -.3f : .3f, corner.y < p.y ? -.5f : .5f, z});
                            auto w = evaluate(corner, size, d, sun, .5f, q);
                            if (i <= 1) check(w.x == 0, "outermost pixel");
                            if (i == 2) check(w.y < .2f, "edge fade");
                        }
        }
    }
}

struct Box { vec3 lo, hi; };

// CPU proxy for primary visibility and binary direct sunlight. It excludes
// meshes, materials and filtered shadow maps, so only report tap budgets.
float nearest(const std::vector<Box>& boxes, vec3 eye, vec3 ray, float limit) {
    vec3 inv = 1.f / ray;
    for (const auto& box : boxes) {
        vec3 a = (box.lo - eye) * inv, b = (box.hi - eye) * inv;
        vec3 lo = min(a, b), hi = max(a, b);
        float entry = std::max({lo.x, lo.y, lo.z, 0.f});
        if (entry < limit && entry < std::min({hi.x, hi.y, hi.z})) limit = entry;
    }
    return limit;
}

void replay() {
    int count, shots, grazing;
    check(std::cin >> count >> shots >> grazing && count > 0 && shots > 0, "scene");
    std::vector<Box> boxes;
    for (int i = 0; i < count; ++i) {
        float x, y, z, a, b, c;
        check(bool(std::cin >> x >> y >> z >> a >> b >> c), "box");
        vec3 center{x, y, z}, radius{a, b, c};
        boxes.push_back({center - radius, center + radius});
    }
    struct Stats { int samples{}, lit{}, active[2]{}, distant[2]{}; } stats[2];
    vec3 sun = unit(vec3{-.87f, grazing ? .09f : .54f, -.46f});
    for (int i = 0; i < shots; ++i) {
        float tick;
        novacore::render::RenderCamera3D cam{};
        auto& p = cam.position;
        check(bool(std::cin >> tick >> p.x >> p.y >> p.z >> cam.yawDegrees >>
                   cam.pitchDegrees >> cam.verticalFovDegrees), "camera");
        vec3 eye{p.x, p.y, p.z};
        auto axes = detail::cameraFrame(cam);
        auto xyz = [](auto a) -> vec3 { return {a.x, a.y, a.z}; };
        auto dot = [&](novacore::math::Vec3 a) { return a.x * sun.x + a.y * sun.y + a.z * sun.z; };
        vec3 light{dot(axes.right), -dot(axes.up), dot(axes.forward)};
        for (int scale = 0; scale < 2; ++scale) {
            auto& counters = stats[scale];
            ivec2 size = scale ? ivec2{1536,864} : ivec2{1920,1080};
            project(cam, size, unsigned(tick));
            for (int y = 12; y < size.y; y += 24) for (int x = 12; x < size.x; x += 24) {
                ivec2 pixel{x, y};
                vec3 v = viewPosition((vec2(pixel) + .5f) / vec2(size), 1);
                vec3 ray = xyz(axes.forward) + xyz(axes.right) * v.x - xyz(axes.up) * v.y;
                float depth = nearest(boxes, eye, ray, frame.projection.w);
                bool lit = depth < frame.projection.w &&
                    nearest(boxes, eye + depth * ray + sun * .002f, sun, 35.f) >= 35.f;
                ++counters.samples;
                counters.lit += lit;
                for (int q : {1, 2}) {
                    auto work = evaluate(pixel, size, depth, light, lit ? .5f : 0.f, q, sun.y);
                    counters.active[q - 1] += work.x > 0;
                    counters.distant[q - 1] += work.x > 0 && depth > 36.f;
                }
            }
        }
    }
    std::printf("PASS projection, edge, jitter and distance checks. %d boxes, %d cameras\n", count, shots);
    for (auto& s : stats) for (int q : {1, 2}) {
        int taps = q == 1 ? 5 : 9;
        int n = s.active[q - 1];
        std::printf("%s q%d samples=%d sunlit=%d active=%d distant=%d taps<=%d blind=%d saved=%.2f%%\n",
                    &s == stats ? "1080p" : "80%", q, s.samples, s.lit, n, s.distant[q - 1], taps*n, taps*s.samples,
                    100. * (s.samples - n) / s.samples);
        check(n > 0 && n <= s.lit && n < s.samples * .85, "expected useful trace savings");
    }
}
} // namespace

int main() {
    boundaries();
    replay();
}
