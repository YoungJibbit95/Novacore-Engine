#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

namespace ground {
using std::abs;
using std::clamp;
using std::max;
using std::min;
using std::round;
using std::sqrt;
using uint = unsigned;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using uvec2 = uint __attribute__((ext_vector_type(2)));
using uvec4 = uint __attribute__((ext_vector_type(4)));
using sampler2D = int;
struct mat2 { float a,b,c,d; };
vec2 operator*(mat2 m, vec2 v) { return {m.a*v.x + m.c*v.y, m.b*v.x + m.d*v.y}; }
vec2 operator*(vec2 v, mat2 m) { return {m.a*v.x + m.b*v.y, m.c*v.x + m.d*v.y}; }
vec2 make2(float x) { return x; }
vec2 make2(float x, float y) { return {x, y}; }
vec3 make3(float x, vec2 yz) { return {x,yz.x,yz.y}; }
vec3 make3(float x, float y, float z) { return {x,y,z}; }
uvec4 make4(uint x) { return x; }
uvec4 make4(uint a, uint b, uint c, uint d) { return {a,b,c,d}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define ivec2(v) __builtin_convertvector(v, ivec2)
#define uvec2(v) __builtin_convertvector(v, uvec2)
#define uvec4(...) make4(__VA_ARGS__)
#define vec4(v) __builtin_convertvector(v, vec4)
vec2 floor(vec2 p) { return __builtin_elementwise_floor(p); }
vec2 fract(vec2 p) { return p - floor(p); }
vec2 abs(vec2 p) { return __builtin_elementwise_abs(p); }
vec2 clamp(vec2 v, float a, float b) { return {clamp(v.x,a,b),clamp(v.y,a,b)}; }
float dot(vec3 a, vec3 b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
float length(vec2 p) { return sqrt(p.x*p.x+p.y*p.y); }
float inversesqrt(float x) { return 1.F / sqrt(x); }
vec3 normalize(vec3 p) { return p * inversesqrt(dot(p,p)); }
template<class T> T mix(T a, T b, float t) { return a*(1-t)+b*t; }
float smoothstep(float a, float b, float x) {
    float t = clamp((x-a)/(b-a),0.F,1.F);
    return t*t*(3-2*t);
}
vec2 smoothstep(vec2 a, vec2 b, vec2 x) {
    return {smoothstep(a.x,b.x,x.x),smoothstep(a.y,b.y,x.y)};
}
vec2 dxPixel{.003F,0}, dyPixel{0,.003F};
vec2 dFdx(vec2) { return dxPixel; }
vec2 dFdy(vec2) { return dyPixel; }
vec2 fwidth(vec2) { return abs(dxPixel)+abs(dyPixel); }
struct { vec4 terrain_paths[8]{}, terrain_bank{}, terrain_info{}; } material_frame;
struct {
    vec4 enabled_maps{1,1,1,0}, occlusion{1,1,0,1}, emissive_normal_scale{0,0,0,1};
} material;
constexpr int base_color_map = 0, metallic_roughness_map = 1, normal_map = 2, occlusion_map = 3;
vec4 textureGrad(int, vec2, vec2, vec2);
float poolCoverage{};
#define NOVACORE_WATER_LIGHTING 1
#include "ground.inc"
#undef vec2
#undef vec3
#undef ivec2
#undef uvec2
#undef uvec4
#undef vec4

#ifndef TERRAIN_ASSET_REPLAY
int reads{};
vec4 textureGrad(int slot, vec2 p, vec2 dx, vec2 dy) {
    ++reads;
    assert(length(dx) > 0 && length(dx) < .01F && length(dy) > 0 && length(dy) < .01F);
    float v = .5F+.25F*std::cos(p.x*6.2831853F)+.25F*std::sin(p.y*6.2831853F);
    if (slot == 2) return {.5F,.48F+.04F*v,.995F,1};
    return {v,.2F+.65F*v,0,1};
}
void check() {
    material_frame.terrain_info = {2,.022F,1,1};
    material_frame.terrain_paths[0] = {-99,12,39,2};
    material_frame.terrain_paths[1] = {-80,-18,2,30};
    assert(pathDistance(vec2{-80,10}) < -1.F);
    vec3 last{};
    for (int i=0; i<=10000; ++i) {
        vec2 uv{-71.2F+i*.0002F,-17.F-i*.00018F};
        auto t=groundTiles(uv);
        assert(abs(t.weights.x+t.weights.y+t.weights.z-1) < .000001F);
        vec3 sample=groundSample(base_color_map,t,dxPixel,dyPixel);
        if (i) assert(abs(sample.x-last.x)<.01F);
        last=sample;
    }
    vec3 colours[2], normals[2];
    float rough[2];
    for (int i=0; i<2; ++i) {
        colours[i] = float(i);
        normals[i] = {0,1,0};
        rough[i] = .2F+i*.5F;
        float ao=1, variance=0, metal=1;
        applyGroundLayers(i+1,vec3{-99,i?.06F:.022F,10},vec3{0,1,0},vec3{1,1,1},vec2{0,1},
                          colours[i],normals[i],metal,rough[i],ao,variance);
        assert(metal==0);
    }
    auto delta=colours[1]-colours[0], tilt=normals[1]-normals[0];
    assert(dot(delta,delta)<1e-10F && dot(tilt,tilt)<1e-10F && rough[0]==rough[1]);
    float metal=0, dry=rough[1];
    applySurfaceWeather(vec3{-99,.06F,10},vec3{0,1,0},1,vec2{1,0},colours[1],normals[1],rough[1],metal);
    assert(rough[1] < dry && poolCoverage > 0);
    dxPixel.x=1.F;
    reads=0;
    float ao=1, var=0;
    applyGroundLayers(2,vec3{-99,.06F,10},vec3{0,1,0},vec3{1,1,1},vec2{0,1},
                      colours[0],normals[0],metal,rough[0],ao,var);
    assert(!reads && rough[0]==dry);
    std::printf("10001 continuous samples, path union and matching boundaries, roughness %.4f -> %.4f, far reads %d\n",
                dry,rough[1],reads);
}
#endif
} // namespace ground

#ifndef TERRAIN_ASSET_REPLAY
int main() { ground::check(); }
#endif
