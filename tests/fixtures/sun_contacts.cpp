// Clang vector swizzles execute the production receiver. Texel addresses,
// physical test planes and the independent 3x3 oracle are scalar CPU code.
#include "render/lighting/DirectionalShadowMath.hpp"
#include "render/postprocessing/history/WorldHistory.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <random>

namespace {
namespace detail = novacore::render::detail;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using ivec4 = int __attribute__((ext_vector_type(4)));

int failures{};
void check(bool ok, const char* message) {
    if (!ok && failures++ < 10) std::fprintf(stderr, "FAIL: %s\n", message);
}

vec3 toVec(novacore::math::Vec3 p) { return {p.x, p.y, p.z}; }
vec4 toVec(std::array<float, 4> p) { return {p[0], p[1], p[2], p[3]}; }
novacore::math::Vec3 toMath(vec3 p) { return {p.x, p.y, p.z}; }
vec2 make2(float x, float y) { return {x, y}; }
vec2 make2(float x) { return x; }
vec4 make4(float x) { return x; }
vec4 make4(vec3 p, float w) { return {p.x, p.y, p.z, w}; }
vec4 make4(float x, float y, float z, float w) { return {x, y, z, w}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)

float dot(vec2 a, vec2 b) { return a.x * b.x + a.y * b.y; }
float dot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float dot(vec4 a, vec4 b) { return dot(a.xy, b.xy) + dot(a.zw, b.zw); }
float length(vec3 a) { return std::sqrt(dot(a, a)); }
vec3 normalize(vec3 a) { return a / length(a); }
float abs(float x) { return std::abs(x); }
vec2 abs(vec2 v) { return __builtin_elementwise_abs(v); }
float max(float a, float b) { return std::max(a, b); }
float min(float a, float b) { return std::min(a, b); }
vec4 min(vec4 a, vec4 b) { return __builtin_elementwise_min(a, b); }
vec4 max(vec4 a, vec4 b) { return __builtin_elementwise_max(a, b); }
float clamp(float x, float a, float b) { return std::clamp(x, a, b); }
float mix(float a, float b, float t) { return (1.f - t) * a + t * b; }
float smoothstep(float a, float b, float x) {
    const float t = clamp((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}
vec4 smoothstep(vec4 a, vec4 b, vec4 x) {
    const vec4 t = min(max((x - a) / (b - a), vec4(0)), vec4(1));
    return t * t * (3.f - 2.f * t);
}
vec2 floor(vec2 p) { return __builtin_elementwise_floor(p); }
vec2 fract(vec2 p) { return p - floor(p); }
ivec2 greaterThan(vec2 a, vec2 b) { return a > b; }
ivec4 greaterThan(vec4 a, vec4 b) { return a > b; }
ivec4 equal(vec4 a, vec4 b) { return a == b; }
bool all(ivec4 a) { return a.x && a.y && a.z && a.w; }
bool any(ivec2 a) { return a.x || a.y; }
vec4 sign(vec4 a) { return __builtin_convertvector(a > 0, vec4) * -1.f; } // nonnegative gaps

struct Transform {
    detail::Mat4 m;
    vec4 operator*(vec4 v) const {
        vec4 result{};
        for (int i = 0; i != 4; ++i)
            for (int j = 0; j != 4; ++j) result[i] += m.at(i, j) * v[j];
        return result;
    }
    vec3 operator*(vec3 v) const { return ((*this) * vec4(v, 0)).xyz; }
};
const Transform& mat3(const Transform& t) { return t; }
struct {
    Transform light_view_projection;
    vec4 camera_right, camera_position_distance, parameters, toward_sun, cascade;
} shadow;

enum class Pattern { Tile, Plane, Corner, Line, Clear, Solid };
struct DepthMap {
    int side = 2048;
    int lineOffset = 0;
    float lineDepth = .4999f;
    Pattern pattern = Pattern::Tile;
    std::array<float, 16> tile{};
    double x0{}, y0{}, z0{}, dx{}, dy{}, casterBias{}, gap{};
    double foot{}, texel{}, lightRange{}, mu{}, horizontal{};
    bool d16{};

    float sample(int x, int y) const {
        if (x < 0 || y < 0 || x >= side || y >= side) return 1.f;
        if (pattern == Pattern::Clear) return 1.f;
        if (pattern == Pattern::Solid) return .1f;
        if (pattern == Pattern::Line) return x == side / 2 + lineOffset ? lineDepth : 1.f;
        if (pattern == Pattern::Corner) {
            // Orthogonal wall on a horizontal floor. At light-space height q
            // above the foot the ray meets the wall at q / horizontal.
            const double q = (.5 * (side - 1) - y) * texel - foot;
            const double unit = d16 ? 1. / 65535. : 1. / 16777216.;
            const double wallSlope = mu / horizontal;
            const double floorSlope = horizontal / mu;
            double z = .5 + (q + .65 * texel) * floorSlope / lightRange;
            if (q >= 0. && q <= horizontal) {
                const double wall = .5 + (-q + .65 * texel) * wallSlope / lightRange;
                z = std::min(z, wall);
            }
            z += 1.25 * unit;
            return float(d16 ? std::round(z * 65535.) / 65535. : z);
        }
        if (pattern == Pattern::Plane) {
            double z = z0 + (x - x0) * dx + (y - y0) * dy + casterBias - gap;
            if (z < 0. || z > 1.) return 1.f;
            return float(d16 ? std::round(z * 65535.) / 65535. : z);
        }
        x -= side / 2 - 1;
        y -= side / 2 - 1;
        return x >= 0 && x < 4 && y >= 0 && y < 4 ? tile[y * 4 + x] : 1.f;
    }
} depths, nearDepths;
int gathers{}, nearGathers{};
constexpr int directional_shadow = 0, directional_shadow_near = 1;
vec4 textureGather(int sampler, vec2 uv, int) {
    ++gathers;
    if (sampler == directional_shadow_near) ++nearGathers;
    const auto& map = sampler == directional_shadow_near ? nearDepths : depths;
    const int x = int(std::floor(uv.x * map.side - .5f));
    const int y = int(std::floor(uv.y * map.side - .5f));
    return {map.sample(x, y + 1), map.sample(x + 1, y + 1),
            map.sample(x + 1, y), map.sample(x, y)};
}

#define DIRECTIONAL_SHADOW_RECEIVER
#define NOVACORE_SHADOW_RECEIVER_CONTACT 0
#define NOVACORE_SHADOW_LOCAL_PENUMBRA 0
namespace control {
#include "shadow.inc"
}
#undef NOVACORE_SHADOW_RECEIVER_CONTACT
#define NOVACORE_SHADOW_RECEIVER_CONTACT 1
namespace receiver {
#include "shadow.inc"
}
#undef NOVACORE_SHADOW_LOCAL_PENUMBRA
#define NOVACORE_SHADOW_LOCAL_PENUMBRA 1
namespace both {
#include "shadow.inc"
}
#undef NOVACORE_SHADOW_RECEIVER_CONTACT
#define NOVACORE_SHADOW_RECEIVER_CONTACT 0
namespace local {
#include "shadow.inc"
}
#undef NOVACORE_SHADOW_RECEIVER_CONTACT
#undef NOVACORE_SHADOW_LOCAL_PENUMBRA

enum class Mode { Control, Receiver, Local, Both };
constexpr std::array modes{Mode::Control, Mode::Receiver, Mode::Local, Mode::Both};
constexpr vec3 afternoon{-.87f, .54f, -.46f};
constexpr vec3 axial{0, 0, 1};
constexpr vec3 origin{};
constexpr vec3 park{ -96.7f, .31f, -43.1f };
constexpr float width = 1.f / 32768.f; // 1/8 depth texel at 2048
detail::DirectionalShadowCamera light;

void setup(int side = 2048, float distance = 35, vec3 sun = afternoon, vec3 camera = origin, float disk = .52f) {
    const auto projection = detail::directionalShadowCamera(toMath(camera), toMath(sun), distance, side);
    if (!projection) std::abort();
    light = *projection;
    novacore::render::RenderCamera3D eye{};
    eye.position = toMath(camera);
    const auto u = detail::directionalShadowUniforms(light, eye, 1920, 1080, .00006f, .00022f, true, disk);
    shadow.light_view_projection.m.value = u.lightViewProjection;
    shadow.camera_right = toVec(u.cameraRight);
    shadow.camera_position_distance = toVec(u.cameraPositionDistance);
    shadow.parameters = toVec(u.parameters);
    shadow.toward_sun = toVec(u.towardSun);
    shadow.cascade = toVec(u.cascade);
    depths = {};
    depths.side = side;
    check(abs(shadow.parameters.z * side - 1.f) < 2e-7f, "shadow projection scale");
}

float checked(float value, int expected) {
    check(gathers == expected, "gather count changed");
    check(std::isfinite(value) && value >= -2e-6f && value <= 1.000002f, "visibility bounds");
    return value;
}

float shade(Mode mode, vec3 world, vec3 normal, int expected = 4) {
    gathers = 0;
    switch (mode) {
    case Mode::Control: return checked(control::directionalVisibility(world, normal), expected);
    case Mode::Receiver: return checked(receiver::directionalVisibility(world, normal), expected);
    case Mode::Local: return checked(local::directionalVisibility(world, normal), expected);
    case Mode::Both: return checked(both::directionalVisibility(world, normal), expected);
    }
    std::abort();
}

float filter(Mode mode, float x, float y, float ramp = width) {
    gathers = 0;
    const vec2 uv = vec2(.5f) + vec2(x + .5f, y + .5f) / float(depths.side);
    switch (mode) {
    case Mode::Control: return checked(control::filteredShadow(uv, .5f, vec2(0), false), 4);
    case Mode::Receiver: return checked(receiver::filteredShadow(uv, .5f, vec2(0), false, ramp), 4);
    case Mode::Local: return checked(local::filteredShadow(uv, .5f, vec2(0), false), 4);
    case Mode::Both: return checked(both::filteredShadow(uv, .5f, vec2(0), false, ramp), 4);
    }
    std::abort();
}

// Actual plane and interpolated receiver normal are intentionally independent.
// Project the analytical plane via the orthonormal light axes, not the shader
// matrix, and quantize only after the modeled raster slope + constant offset.
double project(vec3 v, vec3 axis) {
    return double(v.x) * axis.x + double(v.y) * axis.y + double(v.z) * axis.z;
}

void plane(vec3 point, vec3 normal, bool d16, bool raster) {
    depths.pattern = Pattern::Plane;
    depths.d16 = d16;
    const vec3 delta = point - toVec(light.center);
    const vec3 right = toVec(light.right), up = toVec(light.up);
    const double texel = light.texelWorldSize;
    const double range = 4. * light.radius;
    const double mu = project(normal, toVec(light.towardSun));
    depths.x0 = .5 * (depths.side - 1) + project(delta, right) / texel;
    depths.y0 = .5 * (depths.side - 1) - project(delta, up) / texel;
    depths.z0 = .5 + project(delta, toVec(light.forward)) / range;
    depths.dx = project(normal, right) / mu * (texel / range);
    depths.dy = -project(normal, up) / mu * (texel / range);
    depths.casterBias = raster ? .65 * std::max(std::abs(depths.dx), std::abs(depths.dy)) +
        1.25 * (d16 ? 1. / 65535. : 1. / 16777216.) : 0.;
    depths.gap = 0.;
}

vec3 tilted(float incidence, float azimuth) {
    const auto tangent = toVec(light.right) * std::cos(azimuth) + toVec(light.up) * std::sin(azimuth);
    return normalize(toVec(light.towardSun) * incidence + tangent * std::sqrt(max(0, 1.f - incidence * incidence)));
}

// Resolve each center independently. The 3x3 sum here enumerates scalar
// neighbors; it does not share the four gather swizzles or side pairs.
double reference(double x, double y, double ramp) {
    double coverage[16]{}, spread[16]{};
    for (int j = 0; j < 16; ++j) {
        const double h = .5 - depths.tile[j];
        coverage[j] = ramp > 0 ? std::clamp(h / ramp, 0., 1.) : double(h > 0);
        const double t = std::clamp((h - ramp) * shadow.toward_sun.w / 1.5, 0., 1.);
        spread[j] = t * t * (3. - 2. * t);
    }
    double v = 0;
    for (int cy : {1, 2}) for (int cx : {1, 2}) {
        const int center = cy * 4 + cx;
        double transmitted = 0;
        for (int j = cy - 1; j <= cy + 1; ++j) for (int i = cx - 1; i <= cx + 1; ++i) {
            const int index = j * 4 + i;
            transmitted += coverage[center] < 1.
                ? (1. - coverage[center]) * (1. - spread[index])
                : spread[center] * (1. - coverage[index]);
        }
        v += (cx == 1 ? 1. - x : x) * (cy == 1 ? 1. - y : y) * transmitted / 9.;
    }
    return v;
}

void checkMasks() {
    setup();
    double error = 0;
    for (int mask = 0; mask <= 65535; ++mask) {
        for (int i = 0; i < 16; ++i) depths.tile[i] = mask & (1 << i) ? .25f : 1.f;
        const double expected = reference(.25, .625, width);
        for (Mode mode : modes) {
            const float v = filter(mode, .25f, .625f);
            error = std::max(error, std::abs(v - expected));
            check(mask == 0 ? v == 1 : mask == 65535 ? v == 0 : v > 0 && v < 1, "partial coverage");
        }
    }
    check(error < 2e-6, "uniform-depth disk disagrees with all 3x3 footprints");
    std::printf("65536 masks x four receivers, max absolute error %.9g\n", error);
}

void checkMixedDepths() {
    setup();
    std::mt19937 bits{0x53484144};
    double error = 0;
    for (int k = 0; k < 16384; ++k) {
        const float x = float(bits() % 1024) / 1024.f, y = float(bits() % 1024) / 1024.f;
        for (float& d : depths.tile) {
            switch (bits() % 4) {
            case 0: d = 1.f; break;
            case 1: d = .5f - width * float(bits() % 65) / 64.f; break;
            case 2: d = .5f - float(bits() % 256) / 4096.f; break;
            default: d = .1f; break;
            }
        }
        for (Mode mode : {Mode::Local, Mode::Both}) {
            const double expected = reference(x, y, mode == Mode::Both ? width : 0.f);
            const float actual = filter(mode, x, y);
            error = std::max(error, std::abs(expected - actual));
            check(actual >= 0.f && actual <= 1.f, "mixed shadow out of bounds");
        }
        // Adding coverage in the transition may not brighten another tap.
        const int probe = int(bits() % 16);
        float previous = 1.f;
        for (int f = 0; f <= 8; ++f) {
            depths.tile[probe] = .5f - float(f) * width / 8.f;
            const float v = filter(Mode::Both, x, y);
            check(v <= previous + 2e-6f, "more contact coverage leaked light");
            previous = v;
        }
    }
    std::printf("16384 mixed masks and insertion sweeps, max absolute error %.9g\n", error);
    check(error < 2e-6, "per-center scalar oracle");
}

void checkSeam() {
    // Two adjacent centers are fully covered. Only the left 3x3 footprint
    // sees sky and its center is at contact. Blending footprints first
    // would leak x*(1-x)/3 of the sun between two dark texel centers.
    setup();
    float oldPeak = 0, peak = 0;
    for (bool mirror : {false, true}) for (bool swap : {false, true}) {
        for (int j = 0; j < 4; ++j) for (int i = 0; i < 4; ++i) {
            int u = swap ? j : i;
            if (mirror) u = 3 - u;
            depths.tile[j * 4 + i] = u == 0 ? 1.f : (u == 1 ? .5f - width : .25f);
        }
        for (int i = 0; i <= 1024; ++i) {
            const float u = float(i) / 1024.f, x = swap ? .375f : u, y = swap ? u : .375f;
            oldPeak = max(oldPeak, filter(Mode::Control, x, y));
            peak = max(peak, filter(Mode::Both, x, y));
            check(filter(Mode::Local, x, y) < 3e-6f, "remote blocker bled through a near edge");
        }
    }
    check(oldPeak > .3f && peak < 1e-6f, "mixed-depth seam reproducer");
    std::printf("near/far contact seam, A peak %.7f combined peak %.7f\n", oldPeak, peak);
}

void checkMotion() {
    setup();
    depths.pattern = Pattern::Line;
    double area = 0;
    float previous = 1.f;
    for (int step = -2048; step <= 2048; ++step) {
        const float x = step / 1024.f;
        const float v = filter(Mode::Both, x, .375f);
        check(abs(v - previous) <= .00101f, "texel boundary jump");
        check(step <= 0 ? v <= previous + 2e-6f : v >= previous - 2e-6f, "thin column reversal");
        check(abs(v - min(abs(x), 1.f)) < 2e-5f, "near column detached from footprint");
        previous = v;
        area += (1. - v) / 1024.;
    }
    check(std::abs(area - 1.) < 2e-5, "isolated one-texel blocker lost mass");

    // Uniform depth sweeps must move monotonically from contact to the
    // broad kernel, for central and off-center blockers, even at disk limits.
    for (float disk : {.05f, .52f, 1.8f, 12.f}) {
        setup(2048, 35, afternoon, origin, disk);
        for (bool central : {false, true}) {
            depths.tile.fill(1.f);
            float prior = central ? 0.f : 1.f;
            for (int k = 0; k <= 256; ++k) {
                const float extra = min(.4f, float(k) / 256.f * 1.8f / shadow.toward_sun.w);
                depths.tile[central ? 5 : 4] = .5f - (width + extra);
                const float v = filter(Mode::Both, 0.f, 0.f);
                check(central ? v >= prior - 2e-6f : v <= prior + 2e-6f, "penumbra widened nonmonotonically");
                prior = v;
            }
        }
    }
    std::printf("thin blocker area %.9f, four solar radii\n", area);
}

void checkBias() {
    constexpr float guard = 1.f / 65535.f + 16.f / 8388608.f;
    for (int size : {256, 512, 1024, 2048}) {
        const float step = .5f / size;
        for (auto bias : {vec2{0, 0}, vec2{.000001f, 0}, vec2{.00006f, .00022f}, vec2{.05f, .05f}}) {
            float last = 1;
            for (int i = -4096; i <= 4096; ++i) {
                const float mu = float(i) / 4096.f;
                const float authored = bias.x + bias.y * (1.f - max(mu, 0.f));
                const float tilt = std::sqrt(max(0.f, 1.f - mu * mu));
                const vec2 gradient = vec2(tilt * step / max(abs(mu), .25f), 0);
                const auto win = both::shadowContactWindow(mu, authored, 1.f / size, gradient);
                const float begin = authored - win.x, end = begin + win.y;
                check(win.x >= 0 && win.x <= step && win.y >= 0 && win.y <= .125f * step &&
                      win.y <= win.x && begin + 1e-8f >= min(guard, authored) && end <= authored + 1e-8f,
                      "bias guard or width");
                check(mu > .25f || (win.x == 0.f && win.y == 0.f), "grazing bias changed");
                const float midpoint = begin + .5f * win.y;
                check(midpoint <= last + 1e-8f, "nonmonotone bias with inclination");
                last = midpoint;
            }
        }
    }
}

void checkContact() {
    for (bool d16 : {false, true}) {
        setup(2048, 35, axial);
        plane(origin, axial, d16, true);
        float oldContact = 99, contact = 99, previous = 1;
        int partial = 0;
        for (int k = 0; k <= 512; ++k) {
            const float gap = k * .00005f;
            depths.gap = gap / (4. * light.radius);
            const float a = shade(Mode::Control, origin, axial);
            const float b = shade(Mode::Both, origin, axial);
            if (a <= .5f) oldContact = min(oldContact, gap);
            if (b <= .5f) contact = min(contact, gap);
            partial += b > 0.f && b < 1.f;
            check(b <= a + 1e-6f && b <= previous + 1e-6f, "contact depth reversal");
            check(abs(b - shade(Mode::Receiver, origin, axial)) <= 2e-6f, "uniform thin blocker split");
            previous = b;
        }
        check(oldContact < .015f && contact > 0.f && oldContact - contact > .002f && partial,
              "front-facing receiver recovery or transition missing");
        std::printf("%s front-facing 50%% depth: A %.2f mm combined %.2f mm, %d partial samples\n",
                    d16 ? "D16" : "D32", 1000.f * oldContact, 1000.f * contact, partial);
    }
}

void checkCorner() {
    // Measure the signed 50% visibility contour on the actual receiver,
    // including the raster slope of the caster. This is a different length
    // from either the light-axis bias or the texel width.
    constexpr int phases = 256;
    constexpr vec3 up{0, 1, 0};
    for (bool d16 : {false, true}) {
        setup();
        depths.pattern = Pattern::Corner;
        depths.d16 = d16;
        depths.texel = light.texelWorldSize;
        depths.lightRange = 4. * light.radius;
        depths.mu = light.towardSun.y;
        depths.horizontal = std::sqrt(1. - depths.mu * depths.mu);
        const vec3 along = normalize(toVec(light.towardSun) - light.towardSun.y * up);
        double before = 0, after = 0, worstRegression = 0;
        for (int i = 0; i < phases; ++i) {
            depths.foot = ((i + .5) / phases - .5) * depths.texel;
            const vec3 foot = toVec(light.up) * float(depths.foot);
            const auto contour = [&](Mode mode) {
                float a = -.15f, b = .22f;
                check(shade(mode, foot - along * a, up) > .99f && shade(mode, foot - along * b, up) < .01f,
                      "wall contour bracket");
                for (int j = 0; j < 17; ++j) {
                    const float x = .5f * (a + b);
                    if (shade(mode, foot - along * x, up) > .5f) a = x;
                    else b = x;
                }
                return .5 * (a + b);
            };
            const double a = contour(Mode::Control), b = contour(Mode::Both);
            before += a / phases;
            after += b / phases;
            worstRegression = std::max(worstRegression, b - a);
        }
        std::printf("%s wall-foot mean across %d phases: A %.2f mm combined %.2f mm worst increase %.3f mm\n",
                    d16 ? "D16" : "D32", phases, before * 1000, after * 1000, worstRegression * 1000);
        check(before > .025 && before < .04 && before - after > .0025 && after > 0 &&
              worstRegression < .00035, "wall-foot separation did not improve");
    }
}

void checkPlanes() {
    int samples = 0;
    for (int n : {256, 512, 1024, 2048})
    for (float distance : {1.f, 35.f, 150.f})
    for (vec3 sun : {axial, afternoon, vec3{0, 1, 0}})
    for (bool d16 : {false, true}) {
        const auto eye = distance == 1 ? origin : park;
        setup(n, distance, sun, eye);
        for (float incidence : {-1.f, -.48f, -.25f, .25f, .251f, .48f, .7f, .75f, .93f, 1.f})
        for (float azimuth : {0.f, .56f, 1.57f, 2.5f, 3.8f, 5.3f})
        for (float offset : {-.499f, -.2f, 0.f, .13f, .499f})
        for (bool raster : {false, true}) {
            const vec3 point = eye + toVec(light.right) * (offset * light.texelWorldSize)
                + toVec(light.up) * (.8f * offset * light.texelWorldSize);
            const vec3 normal = tilted(incidence, azimuth);
            plane(point, normal, d16, raster);
            for (Mode mode : modes) check(shade(mode, point, normal) == 1.f, "self shadow on a plane");
            ++samples;
        }
    }
    std::printf("matched analytical receiver planes: %d x four modes\n", samples);
}

void checkSmoothedNormals() {
    // The true plane slope is three. A smooth normal at cosine 1/8
    // must not extrapolate ~7.94 texels per step over the true plane.
    setup(2048, 35, axial);
    for (bool d16 : {false, true})
    for (float direction : {-1.f, 1.f})
    for (float angle : {0.f, 1.57079633f})
    for (int phase = 0; phase <= 128; ++phase) {
        const float u = phase / 128.f;
        const vec3 point = (toVec(light.right) * u - toVec(light.up) * (1.f - u)) * light.texelWorldSize;
        const vec3 actual = tilted(direction / std::sqrt(10.f), angle);
        const vec3 smoothed = tilted(direction * .125f, angle);
        plane(point, actual, d16, true);
        for (Mode mode : modes) check(shade(mode, point, smoothed) == 1.f, "smooth-normal false contact");
    }

    // Flat caster, slight interpolated-normal deviations on a broad face.
    // Include the limit case of absent raster bias on D16.
    for (bool d16 : {false, true}) for (float tilt : {-.12f, -.025f, 0.f, .025f, .12f})
    for (int i = 0; i <= 128; ++i) {
        const vec3 point = toVec(light.right) * (float(i) / 128.f * light.texelWorldSize);
        plane(point, axial, d16, false);
        check(shade(Mode::Both, point, normalize(vec3{tilt, 0, 1})) > .99999f, "gentle normal drift");
    }
    // A front/back flip used to reverse the entire projected slope.
    // At a fixed, nondegenerate depth the limit on both sides must match.
    depths.pattern = Pattern::Line;
    depths.lineDepth = .4996f;
    const auto left = shade(Mode::Both, origin, tilted(-1e-7f, 0));
    const auto right = shade(Mode::Both, origin, tilted(1e-7f, 0));
    check(abs(left - right) < 1e-5f, "grazing projection discontinuity");
}

struct { vec4 right, down, forward, eye; } material_frame;
#include "position.inc"

void checkSnaps() {
    using namespace novacore::render;
    float worst = 0.f, low = 1.f, high = 0.f;
    setup(2048, 35, axial);
    const vec3 axis = toVec(light.right);
    const float h = light.texelWorldSize;
    const vec3 point = axis * (.75f * h);
    // Keep a world-space line and a receiver fixed across four camera
    // snap boundaries. Move the texture index with the snapped projection.
    RenderFrameInfo frame{};
    frame.temporalResolve = true;
    for (int i = -128; i <= 128; ++i) {
        const auto camera = axis * (h * float(i) / 64.f) - axial * 4.f;
        setup(2048, 35, axial, camera);
        depths.pattern = Pattern::Line;
        depths.lineOffset = -int(std::round(dot(axis, toVec(light.center)) / h));
        depths.lineDepth = .5f - 4.f / (4.f * light.radius) - .0001f;
        frame.camera3D.position = toMath(camera);
        const auto rays = skyRayBasis(frame.camera3D, 1920, 1080);
        const auto vp = detail::cameraViewProjection(frame.camera3D, 1920, 1080);
        for (unsigned phase = 0; phase < 8; ++phase) {
            const auto jitter = detail::historyParams(frame, {}, 1920, 1080, phase).sampling;
            const Transform proj{detail::jitterProjection(vp, {jitter[0], jitter[1]})};
            material_frame.right = vec4(toVec(rays.right), jitter[0]);
            material_frame.down = vec4(toVec(rays.down), jitter[1]);
            material_frame.forward = vec4(toVec(rays.forward), 0);
            material_frame.eye = vec4(camera, 0);
            const vec3 reconstructed = materialWorldPosition(proj * vec4(point, 1));
            worst = max(worst, length(reconstructed - point));
            const float v = shade(Mode::Both, reconstructed, axial);
            check(abs(v - .25f) < .001f, "jitter or snap moved a fixed line");
            low = min(low, v);
            high = max(high, v);
        }
    }
    std::printf("257 camera positions x eight TAA phases: position error %.9g m, visibility range %.9g\n",
                worst, high - low);
    check(worst < 1e-5f && high - low < .0005f, "snap and jitter stability");
}

void checkRange() {
    for (int size : {256, 2048}) {
        setup(size, 35, axial);
        depths.pattern = Pattern::Solid;
        for (Mode mode : modes) {
            shadow.parameters.w = 0;
            check(shade(mode, origin, axial, 0) == 1.f, "disabled map accessed");
            shadow.parameters.w = 1;
            check(shade(mode, axial * 36.f, axial, 0) == 1.f, "outside shadow range");
            float previous = 0;
            for (int k = 0; k <= 128; ++k) {
                const float f = float(k) / 128.f;
                const float v = shade(mode, axial * (28.f + 7.f * f), axial, k == 128 ? 0 : 4);
                check(v >= previous && abs(v - f * f * (3.f - 2.f * f)) < 2e-6f, "receiver distance fade");
                previous = v;
            }
        }
        depths.pattern = Pattern::Clear;
        for (float x : {-.99999f, -.8f, 0.f, .8f, .99999f})
            check(shade(Mode::Both, toVec(light.right) * (x * 35.f), tilted(.25f, .6f)) == 1.f,
                  "clear border produced a shadow");
        // Exercise the clip guards independently from the sphere check.
        const auto original = shadow.light_view_projection;
        for (int axis : {0, 1, 2}) for (float outside : {-1.01f, 1.01f}) {
            shadow.light_view_projection = original;
            shadow.light_view_projection.m.at(axis, 3) = outside;
            check(shade(Mode::Both, origin, axial, 0) == 1.f, "outside light clip accessed");
        }
    }
}
#if TEST_CASCADE_SAMPLING
#include "cascade_sampling.inc"
#endif
} // namespace

int main() {
    checkMasks();
    checkMixedDepths();
    checkSeam();
    checkMotion();
    checkBias();
    checkContact();
    checkCorner();
    checkPlanes();
    checkSmoothedNormals();
    checkSnaps();
    checkRange();
    check(nearGathers == 0, "single map touched near sampler");
#if TEST_CASCADE_SAMPLING
    checkCascades();
#endif
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
