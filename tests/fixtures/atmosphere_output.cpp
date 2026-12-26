// Execute production GLSL, substituting only the texture, shadow, and frame inputs.
#include "engine/src/render/postprocessing/resolve/HdrResolvePlan.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>

namespace {
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using uvec4 = unsigned __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using ivec3 = int __attribute__((ext_vector_type(3)));
vec2 make2(vec2 xy) { return xy; }
vec2 make2(float x, float y) { return {x, y}; }
vec3 make3(float x) { return x; }
vec3 make3(float x, float y, float z) { return {x, y, z}; }
vec4 make4(vec3 rgb, float a) { return {rgb.x, rgb.y, rgb.z, a}; }
vec4 make4(float x, float y, float z, float w) { return {x, y, z, w}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)
using std::abs;
using std::clamp;
using std::exp;
using std::max;
using std::min;
using std::sqrt;
float max(float x, float y) { return std::max(x, y); }
float clamp(float x, float lo, float hi) { return std::clamp(x, lo, hi); }
float dot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float inversesqrt(float x) { return 1.0F / sqrt(x); }
float smoothstep(float a, float b, float x) {
    float t = clamp((x - a) / (b - a), 0.0F, 1.0F);
    return t * t * (3.0F - 2.0F * t);
}
template<class T> T mix(T a, T b, float t) { return a + (b - a) * t; }
float mix(float a, float b, float t) { return a + (b - a) * t; }
void check(bool valid, const char* message) {
    if (!valid) { std::fprintf(stderr, "FAIL: %s\n", message); std::exit(1); }
}

#include "environment/atmosphere/fog_transport.glsl"

struct {
    vec4 eye{}, fog_color_density{1, 1, 1, .017F}, fog_height_start_phase{1.2F, .11F, 18, .14F};
    vec4 key_radiance{1, 1, 1, 0}, sky_zenith{}, sky_ground{}, solar_atmosphere{};
    uvec4 inspection{0, 1, 0, 0};
} material_frame;
struct { vec4 camera_position_distance{0, 0, 0, 35}; } shadow;
bool daylight = false;
bool dynamicDaylight() { return daylight; }
float driftingFog(vec3, vec3, float) { return 1.0F; }
#include "environment/atmosphere/daylight_transport.glsl"
int shaftCalls = 0;
float shadowLength, shadowDepth;
float fogShaftVisibility(vec3, float, float length, float, float depth) {
    ++shaftCalls;
    shadowLength = length;
    shadowDepth = depth;
    return .1F;
}
#define DIRECTIONAL_SHADOW_RECEIVER
#define NOVACORE_REFERENCE_LOOK 0
#include "height.inc"

constexpr int imageSize = 11;
std::array<vec3, imageSize * imageSize> pixels{};
constexpr int world = 0;
vec2 textureSize(int, int) { return {imageSize, imageSize}; }
int reads = 0;
vec4 textureLod(int, vec2 uv, float) {
    ++reads;
    vec2 p = uv * imageSize - .5F;
    vec2 base = __builtin_elementwise_floor(p);
    vec2 f = p - base;
    auto sample = [&](int x, int y) {
        return pixels[clamp(int(base.x) + x, 0, imageSize - 1) +
                      clamp(int(base.y) + y, 0, imageSize - 1) * imageSize];
    };
    return vec4(mix(mix(sample(0, 0), sample(1, 0), f.x), mix(sample(0, 1), sample(1, 1), f.x), f.y), 1);
}
vec2 floor(vec2 x) { return __builtin_elementwise_floor(x); }
vec2 fract(vec2 x) { return x - floor(x); }
vec3 max(vec3 a, vec3 b) { return __builtin_elementwise_max(a, b); }
vec3 min(vec3 a, vec3 b) { return __builtin_elementwise_min(a, b); }
vec3 clamp(vec3 x, vec3 lo, vec3 hi) { return min(max(x, lo), hi); }
vec3 pow(vec3 x, vec3 y) { return {std::pow(x.r,y.r), std::pow(x.g,y.g), std::pow(x.b,y.b)}; }
ivec3 lessThanEqual(vec3 x, vec3 y) { return x <= y; }
vec3 mix(vec3 a, vec3 b, ivec3 mask) { return mask ? b : a; }
vec4 texelFetch(int, ivec2 xy, int) { ++reads; return vec4(pixels[xy.y * imageSize + xy.x], 1); }
vec2 uv;
vec4 gl_FragCoord, outColor;
novacore::render::detail::HdrResolveSettings settings{};
#define ivec2(x) __builtin_convertvector(x, ivec2)
#define main resolvePixel
#include "output.inc"
#undef main

void checkDensity() {
    // Independent midpoint quadrature of the clipped density, including a
    // diagonal free-camera ray that traverses both clipping planes.
    constexpr int steps = 32768;
    int cases = 0;
    double worst = 0;
    for (float a : {-125.F, -16.F, -4.F, -.004F, 0.F, 2.F, 3.F, 18.F})
    for (float b : {-102.F, -21.F, -16.F, -1.F, 0.F, .004F, 3.F, 12.F}) {
        double sum = 0;
        for (int i = 0; i < steps; ++i) {
            double x = a + (double(b) - a) * ((i + .5) / steps);
            sum += std::exp(std::clamp(x, -16.0, 3.0));
        }
        double reference = sum / steps;
        float actual = fogMeanDensity(a, b);
        worst = max(worst, abs(actual - reference) / reference);
        check(actual == fogMeanDensity(b, a), "view reversal preserves column mass");
        ++cases;
    }
    check(worst < 2e-6, "clipped-height mass agrees with numerical integration");
    std::printf("%d height pairs, max relative mass error %.7g\n", cases, worst);
}

void checkShaft() {
    vec3 sun = {0, 1, 0};
    material_frame.eye.y = 1.2F;
    vec3 surface = {200, 1.2F, 0};
    auto run = [&] { shaftCalls = 0; return heightFog(surface, sun); };
    vec4 fog = run();
    float depth = .017F * (200 - 18);
    float covered = .017F * (35 - 18);
    float fraction = (1 - exp(-covered)) / (1 - exp(-depth));
    check(shaftCalls == 1 && shadowLength == 17 && abs(shadowDepth - covered) < 1e-6F, "cropped shadow ray");
    check(abs(fog.w - exp(-depth)) < 1e-6F && fraction > .25F, "dense foreground scattering");
    float phase = (1 - .14F*.14F) * std::pow(1 + .14F*.14F, -1.5F);
    check(abs(fog.x - (.72F + .28F * phase * (1 - .9F * fraction))) < 1e-5F, "radiance uses optical coverage");
    surface.x = 18.005F;
    fog = run();
    check(shaftCalls == 0 && fog.w < 1, "thin atmosphere retains extinction without shadow reads");
    surface.x = 10;
    check(run().w == 1 && shaftCalls == 0, "clear near field");
    surface.x = 200;
    daylight = true;
    sun.y = -1;
    check(run().w < 1 && shaftCalls == 0, "sun below horizon");
    daylight = false;
    material_frame.fog_color_density.w = 0;
    check(run().w == 1 && shaftCalls == 0, "disabled fog");
    std::printf("Aurelia fog at 200 m: shadowed fraction %.6f; geometric fraction %.6f\n", fraction, 17.F/182.F);
}

void checkOutput() {
    using novacore::render::detail::hdrBloomFlags;
    float nan = std::numeric_limits<float>::quiet_NaN();
    check(!hdrBloomFlags(0, .8F) && !hdrBloomFlags(nan, .8F) && !hdrBloomFlags(.3F, nan), "neutral bloom inputs");
    for (int n = 0; n <= 99; ++n) {
        float t = n * .01F;
        auto flags = hdrBloomFlags(1, t);
        float linear = float(flags >> 16U) / 1024.F;
        check(((flags >> 4U) & 4095U) == 4095U && (flags & 15U) == 0, "flags and full gain are independent");
        check(abs(filmicDisplay(vec3(linear)).x - t) < .0005F, "packed threshold round-trips through neutral shoulder");
    }
    constexpr int middle = imageSize / 2;
    vec2 centerUv = {.5F, .5F};
    auto flags = hdrBloomFlags(.13F, .81F);
    float threshold = float(flags >> 16U) / 1024.F;
    check(abs(float((flags >> 4U) & 4095U) / 4095.F - .13F) < .00013F, "Aurelia gain");
    vec3 emissive = {16.F, 4.F, .25F};
    auto mapped = filmicDisplay(emissive);
    check(mapped.x < 1 && mapped.y / mapped.x < .67F && mapped.z < .15F, "colored highlights retain chroma");
    const auto hue = [](vec3 c) { return (c.y - c.z) / (c.x - c.z); };
    check(abs(hue(mapped) - hue(emissive)) < .00001F, "fire retains hue across the shoulder");
    auto neon = filmicDisplay(emissive.zyx);
    check(abs(neon.x - mapped.z) + abs(neon.y - mapped.y) + abs(neon.z - mapped.x) < .00001F,
          "blue and amber signs receive identical channel treatment");
    float previous = -1;
    for (float t : {0.F, .001F, .018F, .18F, 1.F, 2.F, 4.F, 16.F, 65504.F, 131008.F}) {
        vec3 neutral = filmicDisplay(vec3(t));
        check(neutral.r == neutral.g && neutral.g == neutral.b && neutral.r >= previous && neutral.r <= 1,
              "finite monotone neutral response through maximum HDR plus bloom");
        previous = neutral.r;
    }
    pixels.fill(vec3(.18F));
    check(peakRadiance(worldBloom(centerUv, vec3(.18F), threshold)) == 0, "diffuse mid-gray stays below knee");
    pixels.fill(emissive);
    reads = 0;
    auto constant = worldBloom(centerUv, emissive, threshold);
    check(reads == 8 && abs(constant.r - bloomHighlight(emissive, threshold).r) < .00001F,
          "bounded filter reads and unit gain on uniform highlights");
    pixels.fill(vec3(0));
    pixels[middle + imageSize * middle] = emissive;
    float left  = worldBloom(centerUv - vec2(1.F/imageSize, 0), vec3(0), threshold).r;
    float right = worldBloom(centerUv + vec2(1.F/imageSize, 0), vec3(0), threshold).r;
    check(left > .4F && abs(left - right) < .0001F, "isolated HDR emitter spreads symmetrically onto dark neighbors");
    float outer = worldBloom(centerUv + vec2(2.F/imageSize, 0), vec3(0), threshold).r;
    check(outer > .35F && outer < right, "soft outer halo with a brighter inner core");
    uv = centerUv + vec2(1.F/imageSize, 0);
    gl_FragCoord = vec4(middle + 1.5F, middle + .5F, 0, 1);
    for (bool scaled : {false, true}) {
        int baseReads = scaled ? 9 : 1;
        auto resolve = [&](bool inspection, unsigned bloomFlags) {
            settings = novacore::render::detail::hdrResolveSettings(false, inspection, scaled);
            settings.flags |= bloomFlags;
            reads = 0;
            resolvePixel();
            return outColor.r;
        };
        check(resolve(false, 0) < .00001F && reads == baseReads, "disabled bloom skips every extraction tap");
        check(resolve(false, flags) > .05F && reads == baseReads + 8, "visible halo in actual native/scaled resolve");
        check(resolve(true, flags) < .00001F && reads == baseReads, "inspection bypasses bloom and shoulder");
    }
    std::printf("Aurelia bloom threshold %.6f linear; 16:4:0.25 display %.6f %.6f %.6f; adjacent red glow %.6f\n",
                threshold, mapped.r, mapped.g, mapped.b, right * .13F);
}
} // namespace

int main() { checkDensity(); checkShaft(); checkOutput(); }
