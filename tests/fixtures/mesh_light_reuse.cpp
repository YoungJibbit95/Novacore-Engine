// Clang vector swizzles evaluate shader expressions, including the shared
// VIS38 dielectric term and water horizon. Texture and visibility results
// are deterministic inputs. The fixture never needs a graphics context.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <random>

namespace {
using uint = std::uint32_t;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using mask2 = int __attribute__((ext_vector_type(2)));
using mask3 = int __attribute__((ext_vector_type(3)));
using mask4 = int __attribute__((ext_vector_type(4)));
using std::abs;
using std::clamp;
using std::max;
using std::min;

void check(bool valid, const char* message) {
    if (!valid) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

struct Counters {
    int dot{}, root{}, shadows{}, clouds{}, cube{}, brdf{}, sky{};
} counts;
vec2 make2(float x) { return x; }
vec2 make2(float x, float y) { return {x,y}; }
vec3 make3(float x) { return x; }
vec3 make3(vec2 v, float z) { return {v.x,v.y,z}; }
vec3 make3(float x, float y, float z) { return {x,y,z}; }
vec4 make4(float x) { return x; }
vec4 make4(vec3 v, float a) { return {v.x,v.y,v.z,a}; }
vec4 make4(float x, float y, float z, float w) { return {x,y,z,w}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)

float dot(vec3 a, vec3 b) {
    ++counts.dot;
    return a.x*b.x + a.y*b.y + a.z*b.z;
}
float sqrt(float x) { ++counts.root; return std::sqrt(x); }
float inversesqrt(float x) { return 1.f/std::sqrt(x); }
vec3 normalize(vec3 a) { return a*inversesqrt(a.x*a.x + a.y*a.y + a.z*a.z); }
vec3 reflect(vec3 i, vec3 n) { return i - 2.f*dot(n,i)*n; }
mask3 isnan(vec3 a) { return a != a; }
mask3 isinf(vec3 a) { return __builtin_elementwise_abs(a) == INFINITY; }
mask2 greaterThanEqual(vec2 a, vec2 b) { return a >= b; }
bool any(mask3 v) { return v.x || v.y || v.z; }
bool any(mask4 v) { return v.x || v.y || v.z || v.w; }
float mix(float a, float b, float t) { return a*(1.f-t)+b*t; }
vec2 mix(vec2 a, vec2 b, mask2 v) { return v ? b : a; }
vec3 mix(vec3 a, vec3 b, float t) { return a*(1.f-t)+b*t; }
vec4 min(vec4 a, vec4 b) { return __builtin_elementwise_min(a,b); }
float smoothstep(float lo, float hi, float x) {
    float t = clamp((x-lo)/(hi-lo),0.f,1.f);
    return t*t*(3.f-2.f*t);
}
vec2 sign(vec2 a) {
    return {float((a.x>0)-(a.x<0)), float((a.y>0)-(a.y<0))};
}
vec2 unpackUnorm2x16(uint word) {
    return vec2(float(word & 65535u),float(word >> 16))/65535.f;
}

namespace oldVertex {
#define NOVACORE_MESH_COMPACT_OCT 0
#include "decode.inc"
#undef NOVACORE_MESH_COMPACT_OCT
}
namespace newVertex {
#define NOVACORE_MESH_COMPACT_OCT 1
#include "decode.inc"
#undef NOVACORE_MESH_COMPACT_OCT
}

struct {
    vec4 eye{0,0,1,1}, parameters{0,1,6,0}, panorama{}, solar_atmosphere{};
    vec4 key_radiance{7.90f,6.23f,4.52f,1}, fill_radiance{.83f,1.03f,1.22f,1};
    vec4 ambient_radiance{.88f,.96f,1.12f,1}, hemisphere_slope{.17f,.22f,.33f,0};
    vec4 position_radius[8]{}, point_radiance[8]{};
} material_frame;
struct Surface {
    vec3 normal{0,0,1}, geometry{0,0,1}, albedo{.2f,.4f,.3f};
    vec3 key{0,0,1}, fillDir{0,0,1};
    float ambient=.26f, fill=.23f, metallic=.35f, roughness=.3f, variance=.02f, visibility=.8f;
};

vec3 v_world_position{};
vec4 v_material_response{};
uint v_dynamic{};
bool linearHdr=true;
float surfaceDielectricF0=.04f, shadow=1.f, cloud=1.f;
float directionalVisibility(vec3, vec3) { ++counts.shadows; return shadow; }
float cloudSunVisibility(vec3, vec3) { ++counts.clouds; return cloud; }
constexpr int sky_environment=1, sky_brdf=2;
vec4 textureLod(int s, vec3 v, float mip) {
    check(s==sky_environment && mip>=0 && mip<=6, "invalid sky mip");
    ++counts.cube;
    return vec4(v*.2f+.5f,mip) * (1.f+.03f*mip);
}
vec4 textureLod(int s, vec2 uv, float mip) {
    check(s==sky_brdf && uv.x>0 && uv.x<=1 && uv.y>=0 && uv.y<=1 && mip==0, "invalid sky LUT");
    ++counts.brdf;
    return vec4(.8f-.3f*uv.y,.1f*(1.f-uv.x),0,1);
}
vec3 solarTint(vec3 v) { return v/max(1.f,max(v.x,max(v.y,v.z))); }
vec3 skyScatter(vec3 incident, vec3 ray, vec3 sun, vec3 tint, vec4, float roughness) {
    ++counts.sky;
    return incident + tint*(1.f-roughness)*max(dot(ray,sun),0.f)*.2f;
}

#include "material_filter.glsl"
#include "lighting/diffuse_ambient.glsl"
#define MATERIAL_TEXTURES
#define MATERIAL_ENVIRONMENT
#define DIRECTIONAL_SHADOW_RECEIVER
#define NOVACORE_REFERENCE_LOOK 1
namespace original {
#define NOVACORE_MESH_LIGHT_REUSE 0
#include "mesh_light_variant.inc"
#undef NOVACORE_MESH_LIGHT_REUSE
}
namespace reuse {
#define NOVACORE_MESH_LIGHT_REUSE 1
#include "mesh_light_variant.inc"
#undef NOVACORE_MESH_LIGHT_REUSE
}
#undef DIRECTIONAL_SHADOW_RECEIVER
#undef MATERIAL_ENVIRONMENT
#undef NOVACORE_REFERENCE_LOOK
#define NOVACORE_REFERENCE_LOOK 0
namespace plain {
#define NOVACORE_MESH_LIGHT_REUSE 0
#include "mesh_light_variant.inc"
#undef NOVACORE_MESH_LIGHT_REUSE
}
namespace plainReuse {
#define NOVACORE_MESH_LIGHT_REUSE 1
#include "mesh_light_variant.inc"
#undef NOVACORE_MESH_LIGHT_REUSE
}
#undef NOVACORE_REFERENCE_LOOK
#undef MATERIAL_TEXTURES

void checkDirections() {
    int tests=0;
    for (uint lo=0; lo<65536; ++lo) {
        // Both folds, the four edges, both sides of zero, diagonal and
        // arbitrary opposite coordinates including all UNORM endpoints.
        for (uint hi : {0u,1u,32767u,32768u,65534u,65535u,lo,65535u-lo,(lo*23893u)&65535u}) {
            const uint p=lo|(hi<<16);
            vec3 a=oldVertex::unpackDirection(p), b=newVertex::unpackDirection(p);
            check(!any(a!=b) && abs(dot(b,b)-1.f)<5e-7f, "packed direction changed");
            ++tests;
        }
    }
    std::printf("%d packed directions identical\n",tests);
}

struct Result { Counters a,b; vec4 output; };
Result compare(const Surface& in, bool full=true) {
    counts={};
    const vec4 a=full ? original::shade(in) : plain::shade(in);
    const Counters before=counts;
    counts={};
    const vec4 b=full ? reuse::shade(in) : plainReuse::shade(in);
    check(!any(a!=b) && !any(isnan(b.rgb)) && !any(isinf(b.rgb)), "lighting or roughness mismatch");
    check(before.shadows==counts.shadows && before.clouds==counts.clouds &&
          before.cube==counts.cube && before.brdf==counts.brdf && before.sky==counts.sky,
          "visibility or environment sampling changed");
    return {before,counts,b};
}

void checkCases() {
    Surface in;
    for (int k=0; k<8; ++k) {
        material_frame.position_radius[k]=vec4(.1f*k,0,1,2);
        material_frame.point_radiance[k]=vec4(.1f,.3f,.6f,0); // spherical control
    }
    for (int n : {0,1,8}) {
        material_frame.parameters.w=float(n);
        const auto lit=compare(in);
        std::printf("front, %d points: shader-expression dot %d -> %d, sqrt %d -> %d\n",
                    n,lit.a.dot,lit.b.dot,lit.a.root,lit.b.root);
        check(lit.b.dot<lit.a.dot && lit.b.root<lit.a.root, "no direct work saved");
        check(lit.b.shadows==1 && lit.b.clouds==1 && lit.b.cube==1, "lit hemisphere");
    }
    material_frame.eye.z=-1;
    const auto back=compare(in);
    check(back.b.dot<back.a.dot && back.b.shadows==0 && back.b.clouds==0 &&
          back.b.cube==0 && back.output.x>0, "back-facing diffuse ambient lost");
    std::printf("closed, 8 points: shader-expression dot %d -> %d\n",back.a.dot,back.b.dot);
    material_frame.eye.z=0;
    compare(in);
    material_frame.eye.z=std::numeric_limits<float>::infinity();
    compare(in);
    material_frame.eye.z=1;
    in.fill=0;
    in.roughness=.04f;
    in.variance=0;
    material_frame.parameters.w=0;
    for (float v : {0.f,1e-8f,.3f,.99f,1.f}) {
        shadow=v;
        auto pair=compare(in);
        check(pair.b.shadows==1 && pair.b.clouds==int(v>0), "partial visibility dropped");
    }
    shadow=1;
    in.fill=.2f;
    material_frame.parameters.w=1;
    for (float z : {0.f,.0009f,.001f,.0011f,1.f,1.999999f,2.f,2.1f,-1.f}) {
        material_frame.position_radius[0]=vec4(0,0,z,2);
        compare(in);
        compare(in,false);
    }
    // A visible light and a visible eye with opposing tangent components.
    for (float z : {1e-8f,1e-6f,.001f,.1f}) {
        material_frame.eye=vec4(1,0,z,0);
        in.key=normalize(vec3(-1,0,z));
        compare(in);
    }
    material_frame.eye=vec4(0,0,1,0);
    material_frame.parameters.w=0;
    in.key=vec3(0,0,1);
    in.metallic=0;
    const auto ordinary=compare(in).output;
    surfaceDielectricF0=.02037f;
    check(compare(in).output.r<ordinary.r, "water Fresnel not wired");
    surfaceDielectricF0=.04f;

    in.key = vec3(0,0,-1);
    in.fill = 0;
    in.visibility = 0;
    const auto opaque = compare(in);
    check(opaque.output.g == 0 && opaque.b.shadows == 0, "opaque backside cannot transmit sunlight");
    const float fraction = materialLeafTransmission(.8f, 0, 0);
    in.albedo *= 1.f - fraction;
    materialTransmittedSun = materialBacklight(dot(in.normal, in.key), fraction);
    const auto leaf = compare(in);
    check(leaf.output.g > 0 && leaf.b.shadows == 1 && leaf.b.clouds == 1,
          "backlit foliage uses one sun visibility sample");
    cloud = .5f;
    check(compare(in).output.g == .5f * leaf.output.g, "clouds attenuate transmitted sunlight");
    shadow = 0;
    const auto blocked = compare(in);
    check(blocked.output.g == 0 && blocked.b.shadows == 1 && blocked.b.clouds == 0,
          "an occluder blocks the leaf lobe before cloud work");
    materialTransmittedSun = 0;
    shadow = cloud = 1;
}

void checkSweep() {
    std::mt19937 gen(390517);
    auto unit=[&]() { return float(gen()>>8)*(1.f/16777216.f); };
    auto color=[&]() { return vec3(unit(),unit(),unit()); };
    auto direction=[&]() { return normalize(color()*2.f-1.f); };
    int closed=0, water=0, dynamic=0, shaded=0;
    constexpr int n=65536;
    for (int i=0; i<n; ++i) {
        Surface in;
        in.geometry=direction();
        in.normal=direction();
        in.albedo=color();
        in.key=newVertex::unpackDirection(gen());
        in.fillDir=newVertex::unpackDirection(gen());
        in.roughness=(i%7==0) ? .04f : (i%9==0) ? 1.f : .04f+.96f*unit();
        in.metallic=(i%3==0) ? 1.f : (i%3==1) ? 0.f : unit();
        in.variance=(i%2==0) ? 0 : .25f*unit();
        in.ambient=.02f+.93f*unit();
        in.visibility=unit();
        in.fill=i%5==1 ? 0.f : unit();
        v_world_position=direction()*(unit()*180.f);
        material_frame.eye=vec4(v_world_position+direction()*15.f,1);
        material_frame.solar_atmosphere.x=i%3==1 ? -1.f : unit();
        material_frame.parameters.y=i%4==1 ? 0.f : 1.f;
        material_frame.panorama.w=i%23==0 ? 1.f : 0.f;
        v_dynamic=uint(i%17==0);
        linearHdr=(i%5!=0);
        shadow=i%4==0 ? 0.f : (i%4==1 ? 1.f : unit());
        cloud=.76f+.24f*unit();
        v_material_response.x=i%3==1 ? 1.f : .25f*unit();
        float mask=v_material_response.x>.5f ? smoothstep(.48f,.88f,in.geometry.y) : 0.f;
        constexpr float ratio=.333f/2.333f;
        surfaceDielectricF0=mix(.04f,ratio*ratio,mask);
        water+=int(mask>0);
        int lights=i%9;
        material_frame.parameters.w=float(lights);
        for (int k=0; k<lights; ++k) {
            material_frame.position_radius[k]=vec4(v_world_position+direction()*unit()*8.f,unit()*10.f);
            constexpr float profiles[]{0.f, -1.f, .18f, float(0xfe7f7f), 1.f};
            material_frame.point_radiance[k]=vec4(color()*10.f,profiles[(i+k)%5]);
        }
        auto p=compare(in);
        compare(in,false);
        if (linearHdr && v_dynamic) {
            ++dynamic;
            check(p.output.a==-1, "reactive hint lost");
        } else if (linearHdr && material_frame.panorama.w>.5f) {
            check(p.output.a==1, "panorama hint lost");
        }
        closed+=int(dot(in.normal,material_frame.eye.xyz-v_world_position)<=0);
        shaded+=p.b.shadows-p.b.clouds;
    }
    check(closed>n/3 && water>2000 && dynamic>2000 && shaded>2000, "missing degeneracies");
    std::printf("%d pairs identical, %d closed, %d water, %d reactive, %d blocked\n",
                2*n,closed,water,dynamic,shaded);
}
} // namespace

int main() {
    checkDirections();
    checkCases();
    checkSweep();
}
