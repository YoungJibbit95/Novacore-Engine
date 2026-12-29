// Clang vector harness for check_receiver_lighting.py. All receiver texels
// and sky directions are deterministic. No graphics device is involved.
#include "lighting/HemisphereAmbient.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <numbers>

namespace {
namespace detail = novacore::render::detail;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using mask3 = int __attribute__((ext_vector_type(3)));
using mask4 = int __attribute__((ext_vector_type(4)));
using std::abs;
using std::max;
using std::min;
using std::sqrt;

void check(bool ok, const char* message) {
    if (!ok) {
        std::fprintf(stderr, "FAIL %s\n", message);
        std::exit(1);
    }
}

vec2 make2(float x) { return x; }
vec2 make2(float x, float y) { return {x, y}; }
vec4 make4(float x) { return x; }
vec4 make4(float a, float b, float c, float d) { return {a, b, c, d}; }
vec4 make4(vec3 v, float w) { return {v.x, v.y, v.z, w}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)
vec4 max(vec4 a, vec4 b) { return __builtin_elementwise_max(a, b); }
vec4 min(vec4 a, vec4 b) { return __builtin_elementwise_min(a, b); }
vec2 abs(vec2 v) { return __builtin_elementwise_abs(v); }
vec2 floor(vec2 v) { return __builtin_elementwise_floor(v); }
vec2 fract(vec2 v) { return v - floor(v); }
vec4 sign(vec4 v) { return -__builtin_convertvector(v > 0, vec4); }
bool all(mask4 v) { return v.x && v.y && v.z && v.w; }
bool any(mask3 v) { return v.x || v.y || v.z; }
mask3 isnan(vec3 v) { return v != v; }
mask3 isinf(vec3 v) { return __builtin_elementwise_abs(v) == INFINITY; }
mask4 equal(vec4 a, vec4 b) { return a == b; }
mask4 greaterThan(vec4 a, vec4 b) { return a > b; }
bool greaterThan(vec2 a, vec2 b) { return a.x > b.x || a.y > b.y; }
bool any(bool v) { return v; }
float dot(vec2 a, vec2 b) { return a.x*b.x + a.y*b.y; }
float dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
float dot(vec4 a, vec4 b) { return dot(a.xyz, b.xyz) + a.w*b.w; }
float length(vec3 a) { return sqrt(dot(a, a)); }
vec3 normalize(vec3 a) { return a / length(a); }
float mix(float a, float b, float t) { return a*(1-t) + b*t; }
vec3 mix(vec3 a, vec3 b, float t) { return a*(1-t) + b*t; }
float clamp(float x, float a, float b) { return std::clamp(x, a, b); }
float smoothstep(float a, float b, float x) {
    float t = clamp((x-a)/(b-a), 0.f, 1.f);
    return t*t*(3-2*t);
}

// Identity projection isolates plane correction, volume checks and range fade.
struct Projection {};
vec4 operator*(Projection, vec4 v) { return v; }
vec3 operator*(Projection, vec3 v) { return v; }
Projection mat3(Projection v) { return v; }
struct {
    Projection light_view_projection;
    vec4 camera_position_distance{0,0,0,35}, camera_right{1,0,0,70.f/2048};
    vec4 parameters{0,0,1.f/2048,1}, toward_sun{0,0,1,16}, cascade{};
} shadow;
constexpr int directional_shadow = 0, directional_shadow_near = 1;
vec4 depths[4];
int gathers;
vec4 textureGather(int, vec2, int) {
    check(gathers < 4, "gather budget exceeded");
    return depths[gathers++];
}
struct {
    vec4 ambient_radiance{1,1,1,0}, hemisphere_slope{};
} material_frame;
float surfaceDielectricF0 = .04f;
#include "material_filter.glsl"
#define NOVACORE_REFERENCE_LOOK 1
#define NOVACORE_MESH_LIGHT_REUSE 1
namespace control {
#include "receiver.inc"
#include "ambient.inc"
#include "direct.inc"
}
namespace active {
#define MESH_RECEIVER_COVER 1
#define NOVACORE_MESH_DIFFUSE_AZIMUTH 1
#define NOVACORE_MESH_SKY_GRADIENT 1
#include "receiver.inc"
#include "ambient.inc"
#include "direct.inc"
}

void contact() {
    // At a fractional texel, each central quadrant has a distinct weight.
    const vec2 uv = vec2(3.75f, 4.875f) * shadow.parameters.z;
    const vec2 f = {0.25f, 0.375f};
    const int bits[] = {1, 4, 10, 15};
    const float weights[] = {(1-f.x)*(1-f.y), f.x*(1-f.y), (1-f.x)*f.y, f.x*f.y};
    const float gap = 1.f/1024;
    const float nearWeight = std::pow(1.f - 140.f * gap / 1.5f, 2.f);
    float cover = -1;
    for (unsigned mask = 0; mask <= 0xffff; ++mask) {
        for (int i = 0; i < 16; ++i)
            depths[i/4][i%4] = mask & (1u << i) ? .5f - gap : .75f;
        gathers = 0;
        float old = control::filteredShadow(uv, .5f, vec2(0));
        check(gathers == 4, "control taps");
        gathers = 0;
        float now = active::filteredShadow(uv, .5f, vec2(0), cover);
        check(gathers == 4 && now == old, "changed PCF or gather count");
        float expected = 0;
        for (int j = 0; j < 4; ++j)
            if (mask & (1u << bits[j])) expected += weights[j] * nearWeight;
        check(abs(cover - expected) < 1e-6f, "incorrect gather order or per-tap falloff");
    }
    for (float texel : {.01f,.035f,.09f}) {
        shadow.camera_right.w = texel;
        for (int resolution : {512,2048,4096}) {
            shadow.parameters.z = 1.f / resolution;
            float last = 1;
            for (int step = 0; step <= 512; ++step) {
                float distance = .5f*texel + .004f*step;
                float raw = distance / (2*resolution*texel);
                float now = active::localSkyCover(vec4(raw), f, 1.f);
                check(now >= 0 && now <= last + 1e-6f, "non-monotone local falloff");
                if (distance > 1.5f) check(now == 0, "remote occluder");
                last = now;
            }
        }
    }
    shadow.parameters.z = 1.f/2048;
    shadow.camera_right.w = 70.f/2048;
    // A clear tap and a high roof cannot create a nearby phantom contact.
    check(active::localSkyCover(vec4(0,.1f,0,.1f), f, 1.f) == 0, "phantom contact");
    check(active::localSkyCover(vec4(0,.1f,0,.1f), f, 4.f) == 0, "phantom near contact");
    for (int i = 0; i <= 256; ++i) {
        float t = i/256.f;
        float value = active::localSkyCover(vec4(0,gap,0,gap), vec2(t,.7f), 1.f);
        check(abs(value - t*nearWeight) < 1e-6f, "subtexel continuity");
    }
    for (int i = 0; i <= 100; ++i) {
        shadow.camera_position_distance.z = .5f - i*.35f;
        gathers = 0;
        float direct = active::directionalVisibility({0,0,.5f}, {0,0,1}, cover);
        check(abs(cover - nearWeight*(1-direct)) < 2e-6f, "receiver fade");
    }
    shadow.camera_position_distance.z = 0;
    for (vec3 p : {vec3{0,0,-.01f}, vec3{1.1f,0,.5f}, vec3{0,0,40}, vec3{0,0,.5f}}) {
        shadow.parameters.w = p.z == .5f && p.x == 0 ? 0.f : 1.f;
        gathers = 0;
        cover = 1;
        check(active::directionalVisibility(p, {0,0,1}, cover) == 1 && cover == 0 && gathers == 0,
              "outside shadow range or disabled");
    }
    shadow.parameters.w = 1;
    for (int i=0; i<=100; ++i) {
        float ao = i*.01f;
        check(active::diffuseSkyAccess(1,ao,0,1) == 1 && active::diffuseSkyAccess(1,ao,1,0) == 1,
              "closed horizon");
        float access = active::diffuseSkyAccess(1,ao,1,1);
        check(access >= .6f && access <= 1 && abs(access - (1-.4f*ao)) < 1e-6f, "AO budget");
    }
    std::printf("65536 PCF masks identical, four gathers, cover at %.3f m = %.6f, diffuse access %.6f\n",
                140.f*gap, nearWeight, active::diffuseSkyAccess(nearWeight,1,1,1));
}

void hemisphere() {
    // Frozen afternoon sky and cosine-weighted numerical hemispherical integrals.
    novacore::render::RenderSky sky{};
    sky.enabled = true;
    sky.zenithColor = {.016f,.16f,.51f,1};
    sky.horizonColor = {.66f,.60f,.49f,1};
    sky.groundColor = {.13f,.085f,.055f,1};
    sky.gradientPower = .31f;
    sky.horizonHeight = .46f;
    sky.hazeStrength = .09f;
    sky.exposure = 1.10f;
    sky.cloudStrength = 0;
    auto snapshot = detail::skyRadianceSnapshot(sky);
    check(snapshot.has_value(), "sky snapshot");
    auto slope = detail::hemisphereAmbientSlope(sky);
    material_frame.hemisphere_slope = {slope[0],slope[1],slope[2],0};
    constexpr int n = 4096;
    double up[3]{}, down[3]{};
    for (int j=0; j<n; ++j) {
        float y = (j+.5f)/n, x = sqrt(1-y*y);
        auto u = detail::skyRadiance(*snapshot, {x,y,0});
        auto d = detail::skyRadiance(*snapshot, {x,-y,0});
        up[0] += u.x*y; up[1] += u.y*y; up[2] += u.z*y;
        down[0] += d.x*y; down[1] += d.y*y; down[2] += d.z*y;
    }
    vec3 old = control::materialDiffuseAmbient(vec3(1),0,1,{0,1,0});
    vec3 now = active::materialDiffuseAmbient(vec3(1),0,1,{0,1,0});
    for (int i=0; i<3; ++i) {
        double target = (up[i]-down[i])/(up[i]+down[i]);
        check(abs(now[i]-1-target) < abs(old[i]-1-target), "sky directional contrast error");
        std::printf("sky contrast channel %d: control %.6f, active %.6f, integrated %.6f\n",
                    i, old[i]-1, now[i]-1, target);
    }
    for (int k=-100; k<=100; ++k) {
        float y = k*.01f;
        for (float s : {-.499f,0.f,.499f}) {
            material_frame.hemisphere_slope = vec4(s);
            vec3 a = active::materialDiffuseAmbient(vec3(1),0,1,{0,y,0});
            vec3 b = active::materialDiffuseAmbient(vec3(1),0,1,{0,-y,0});
            check(a.x >= 0 && abs(a.x+b.x-2) < 1e-6f, "hemisphere mean or sign");
            check(active::materialDiffuseAmbient(vec3(1),1,1,{0,y,0}).x == 0, "metal diffuse leak");
        }
    }
}

void roughDiffuse() {
    vec3 n{0,0,1}, pigment{.2f,.45f,.13f};
    float peak = 0, worstMean = 0;
    unsigned cases = 0;
    for (float f0 : {.02037f,.04f})
    for (float a2 : {.00000256f,.0625f,.4096f,1.f})
    for (float nv : {.0001f,.01f,.2f,.5f,.8f,1.f})
    for (float nl : {.0001f,.01f,.2f,.5f,.8f,1.f}) {
        surfaceDielectricF0 = f0;
        vec3 v{sqrt(1-nv*nv),0,nv};
        double mean = 0;
        for (int i=0; i<128; ++i) {
            float phi = 2*std::numbers::pi_v<float>*i/128;
            float r = sqrt(1-nl*nl);
            vec3 l{r*std::cos(phi), r*std::sin(phi), nl};
            for (float metallic : {0.f,.4f,1.f}) {
                auto base = control::materialLightView(nv,pigment,metallic,a2);
                auto test = active::materialLightView(nv,pigment,metallic,a2);
                vec3 old = control::materialDirectLight(n,v,l,pigment,metallic,a2,base,nl);
                vec3 now = active::materialDirectLight(n,v,l,pigment,metallic,a2,test,nl);
                auto reverse = active::materialLightView(nl,pigment,metallic,a2);
                vec3 swapped = active::materialDirectLight(n,l,v,pigment,metallic,a2,reverse,nv);
                float tangent = v.x*l.x;
                float delta = (1-f0)*a2*.5f*(nv+nl)*tangent;
                for (int c=0; c<3; ++c) {
                    check(std::isfinite(now[c]) && now[c] >= 0, "negative or nonfinite response");
                    float expected = delta*pigment[c]*(1-metallic)*nl/std::numbers::pi_v<float>;
                    check(abs((now[c]-old[c])-expected) <= 3e-7f*max(1.f,now[c]), "redistribution");
                    if (metallic == 1) check(now[c] == old[c], "changed conductor");
                    check(abs(now[c]*nv-swapped[c]*nl) <= 2e-5f*max(1.f,now[c]*nv), "reciprocity");
                }
                if (metallic == 0) mean += now.g - old.g;
                peak = max(peak, abs(now.g - old.g));
                ++cases;
            }
        }
        worstMean = max(worstMean, float(abs(mean)/128));
    }
    check(peak > .035f && worstMean < 1e-6f, "directional change or energy drift");
    std::printf("%u BRDF pairs, peak green delta %.6g, max azimuth mean difference %.6g\n",
                cases, peak, worstMean);
}
} // namespace

int main() {
    contact();
    hemisphere();
    roughDiffuse();
}
