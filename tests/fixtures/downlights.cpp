#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

namespace downlight {
using uint = unsigned;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using uvec3 = uint __attribute__((ext_vector_type(3)));
using uvec4 = uint __attribute__((ext_vector_type(4)));
using mask = int __attribute__((ext_vector_type(3)));
using std::abs;
using std::clamp;
using std::exp;
using std::max;
using std::sqrt;
float dot(vec3 a,vec3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
float inversesqrt(float x){return 1.F/std::sqrt(x);}
vec3 normalize(vec3 a){return a*inversesqrt(dot(a,a));}
vec3 cross(vec3 a,vec3 b){return a.yzx*b.zxy-a.zxy*b.yzx;}
float length(vec2 a){return std::hypot(a.x,a.y);}
float sign(float a){return float((a>0)-(a<0));}
vec3 floor(vec3 v){return __builtin_elementwise_floor(v);}
mask lessThan(vec3 a,vec3 b){return a<b;}
mask greaterThanEqual(vec3 a,vec3 b){return a>=b;}
bool any(mask m){return m.x||m.y||m.z;}
vec4 unpackUnorm4x8(uint w){
    return vec4{float(w&255),float((w>>8)&255),float((w>>16)&255),float(w>>24)}/255.F;
}
unsigned gradientCalls{};
vec2 dFdx(vec2){++gradientCalls;return {.004F,0};}
vec2 dFdy(vec2){++gradientCalls;return {0,.004F};}
vec3 dFdx(vec3){++gradientCalls;return {0,0,.004F};}
vec3 dFdy(vec3){++gradientCalls;return {-.00026943F,.004F,0};}
vec2 make2(float x,float y){return {x,y};}
vec3 make3(float x){return x;}
vec3 make3(vec2 a,float z){return {a.x,a.y,z};}
vec3 make3(float x,float y,float z){return {x,y,z};}
vec3 make3(uvec3 v){return __builtin_convertvector(v,vec3);}
struct { vec4 origin{},spacing{1,1,1,0}; uvec4 dimensions{2,2,2,0},probes[8]{}; } local_irradiance;
bool grid = false;
bool localIrradianceEnabled(){return grid;}
#define NOVACORE_DAYLIGHT_FRAME 1
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define uvec3(x) __builtin_convertvector(x,uvec3)
#include "downlight.inc"
#undef uvec3
#undef vec3
#undef vec2
#undef NOVACORE_DAYLIGHT_FRAME

struct { vec4 eye{}, parameters{}, point_radiance[8]{}, position_radius[8]{}, ambient_radiance{}; } material_frame;
vec3 reflect(vec3 v_world_position,vec3 n,vec3 base,vec2 v_uv1={}) {
    vec3 direct{},emission{},glassEmission{};
#include "mirror.inc"
    return direct*base+emission;
}
void check() {
    const vec4 lamp{21.F,11.13F,3.99F,.18F};
    const vec3 base{.5F,.5F,.5F}, up{0,1,0};
    material_frame.position_radius[0]={-12,2.6F,-5,9};
    material_frame.point_radiance[0]=lamp;
    material_frame.parameters.w=1;
    material_frame.eye={-10,-1.9F,-5,.35F};
    const auto foot=reflect(vec3{-12,.7F,-5},up,base);
    const auto near=reflect(vec3{-10,.7F,-5},up,base);
    const auto mid=reflect(vec3{-8,.7F,-5},up,base);
    const auto edge=reflect(vec3{-6,.7F,-5},up,base);
    const auto outside=reflect(vec3{-2,.7F,-5},up,base);
    assert(near.x>near.y && near.y>near.z && near.x>mid.x && mid.x>edge.x && edge.x>0 && outside.x==0);
    assert(near.x>foot.x && foot.x>edge.x); // pedestal's shadow
    const vec3 normal=normalize(vec3{1,.0673575F,0}), pane{-11.879622F,-1.9F,-5};
    const vec2 glass{64,-64};
    assert(reflect(pane,normal,base,glass).x==0);
    assert(gradientCalls==0);
    material_frame.ambient_radiance.w=1;
    // At 4 mm per pixel an edge lane at 179 mm has a helper outside
    // the 181 mm UV threshold. Both must execute all four derivatives.
    const auto border=reflect(pane,normal,base,vec2{64,-62.21F});
    assert(gradientCalls==4 && border.x>0);
    const auto helper=reflect(pane,normal,base,vec2{64,-62.17F});
    assert(gradientCalls==8 && helper.x==0);
    const auto bulb=reflect(pane,normal,base,glass);
    const auto frame=reflect(pane,normal,base);
    const auto side=reflect(pane,normal,base,vec2{64.66F,-64});
    assert(bulb.x>5 && frame.x==0 && side.x>0 && side.x<bulb.x*.15F);
    material_frame.eye.z=-4;
    assert(reflect(pane,normal,base,glass).x<bulb.x*.25F);
    material_frame.eye.z=-5;
    material_frame.parameters.w=0;
    assert(reflect(vec3{-12,.7F,-5},up,base).x==0 && reflect(pane,normal,base,glass).x==bulb.x);
    assert(downlightWeight(vec4{1,1,1,0},up,1,-1)==1);
    assert(downlightWeight(vec4{1,1,1,-1},up,1,-1)==0);
    const vec4 tilted{1,1,1,float(0xfe7f7f)};
    assert(downlightWeight(tilted,vec3{-1,0,0},1,0)==0 && downlightWeight(tilted,vec3{1,0,0},1,0)>0);
    // One static wall +X, 85/255 of the three-metre span.
    grid=true;
    local_irradiance.probes[0]={0,0,0xffffff55u,0xff000000u};
    assert(lanternVisibility(lamp,{},vec3{.95F,0,0})==1);
    assert(lanternVisibility(lamp,{},vec3{1.4F,0,0})==0);
    assert(lanternVisibility(lamp,{},vec3{-4,0,0})==1);
    assert(lanternVisibility(lamp,vec3{3,0,0},vec3{4,0,0})==1);
    grid=false;
    std::printf("Reflected linear red. Pole %.5f, 2m %.5f, 4m %.5f, 6m %.5f, outside %.5f, bulb %.5f, pane %.5f, frame %.5f\n",
                foot.x,near.x,mid.x,edge.x,outside.x,bulb.x,side.x,frame.x);
}
}
#ifndef AURELIA_REPLAY
int main(){downlight::check();}
#endif
