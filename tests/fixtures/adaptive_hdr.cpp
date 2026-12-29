#include "engine/src/render/postprocessing/resolve/HdrResolvePlan.hpp"
#include <cassert>
#include <cstdio>
#include <vector>

namespace {
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using ivec3 = int __attribute__((ext_vector_type(3)));
using std::abs;
using std::exp2;
using std::floor;
using std::log2;
using std::max;
using std::min;
using std::clamp;
float sign(float x) { return float((x > 0) - (x < 0)); }
vec2 floor(vec2 x) { return __builtin_elementwise_floor(x); }
vec2 fract(vec2 x) { return x - floor(x); }
vec3 max(vec3 a, vec3 b) { return __builtin_elementwise_max(a, b); }
vec3 min(vec3 a, vec3 b) { return __builtin_elementwise_min(a, b); }
vec3 clamp(vec3 x, vec3 lo, vec3 hi) { return min(max(x, lo), hi); }
vec3 pow(vec3 x, vec3 y) { return {std::pow(x.r,y.r), std::pow(x.g,y.g), std::pow(x.b,y.b)}; }
ivec3 lessThanEqual(vec3 a, vec3 b) { return a <= b; }
float dot(vec3 a, vec3 b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
float dot(vec2 a, vec2 b) { return a.x*b.x+a.y*b.y; }
vec3 mix(vec3 a, vec3 b, ivec3 mask) { return mask ? b : a; }
template<class T> T mix(T a, T b, float t) { return a + (b-a)*t; }
float smoothstep(float lo, float hi, float x) {
    float t = clamp((x-lo)/(hi-lo),0.F,1.F);
    return t*t*(3-2*t);
}
struct Image {
    int w,h;
    std::vector<vec4> p;
    void size(int x, int y) { w=x; h=y; p.resize(w*h); }
    vec4& at(int x, int y) { return p[clamp(y,0,h-1)*w+clamp(x,0,w-1)]; }
};
Image images[8];
int source;
constexpr int world=0,glow2=1,glow4=2,glow8=3,glow16=4,glow32=5,reduced=5,previous=6,exposure=7;
vec2 uv;
vec4 outColor, gl_FragCoord;
struct { unsigned flags,first,encodeSrgb; float seconds; } settings;
vec2 textureSize(int id, int) { return {float(images[id].w),float(images[id].h)}; }
vec4 texelFetch(int id, ivec2 xy, int) { return images[id].at(xy.x,xy.y); }
vec4 textureLod(int id, vec2 pos, float) {
    auto& img=images[id];
    vec2 p=pos*textureSize(id,0)-.5F;
    auto f=fract(p);
    int x=int(floor(p).x),y=int(floor(p).y);
    return mix(mix(img.at(x,y),img.at(x+1,y),f.x),mix(img.at(x,y+1),img.at(x+1,y+1),f.x),f.y);
}
vec2 make2(vec2 xy){return xy;}
vec2 make2(float x,float y){return {x,y};}
vec3 make3(float x){return x;}
vec3 make3(float x,float y,float z){return {x,y,z};}
vec4 make4(vec3 c,float a){return {c.x,c.y,c.z,a};}
vec4 make4(float a,float b,float c,float d){return {a,b,c,d};}
ivec2 int2(int x){return x;}
ivec2 int2(vec2 xy){return __builtin_convertvector(xy,ivec2);}
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)
#define ivec2(x) int2(x)
#define NOVACORE_HDR_COMPOSITE
#define main run
#include "stages.inc"
#undef main

// Round finite, in-range values to the half-float attachment grid, including
// subnormals, without depending on optional CPU half conversion instructions.
vec4 storeHalf(vec4 v) {
    for (int c=0;c<4;++c) {
        int exponent{};
        std::frexp(v[c], &exponent);
        float unit=std::ldexp(1.F,max(-24,exponent-11));
        v[c]=std::nearbyint(v[c]/unit)*unit;
    }
    return v;
}

void pyramid() {
    for(int i=1;i<=5;++i){
        source=i-1;
        settings.first=i==1;
        auto& dst=images[i];
        dst.size(images[source].w/2,images[source].h/2);
        for(int y=0;y<dst.h;++y)for(int x=0;x<dst.w;++x){
            uv=(vec2(x,y)+.5F)/textureSize(i,0);
            down::run();
            dst.at(x,y)=storeHalf(outColor);
        }
    }
}

float adapt(float seconds) {
    settings.seconds=seconds;
    meter::run();
    outColor=storeHalf(outColor);
    images[previous].p[0]=images[exposure].p[0]=outColor;
    return outColor.r+outColor.b;
}

vec3 resolve(int x,int y) {
    uv=(vec2(x,y)+.5F)/textureSize(0,0);
    gl_FragCoord=vec4(x+.5F,y+.5F,0,1);
    run();
    return outColor.rgb;
}

void check() {
    using namespace novacore::render::detail;
    const auto bloom=hdrBloomFlags(.23F,.72F);
    settings.flags=bloom|12U;
    auto& scene=images[world];
    scene.size(320,192);
    images[previous].size(1,1);
    images[exposure].size(1,1);
    auto flat=[&](vec3 c){std::fill(scene.p.begin(),scene.p.end(),vec4(c,1)); pyramid();};
    flat(vec3(0));
    adapt(-1);
    for(int k=0;k<4;++k){
        settings.flags=bloom|(k<<2);
        auto black=resolve(10,10);
        assert(dot(black,black)==0);
    }
    flat(vec3(8,2,.25F));
    adapt(-1);
    settings.flags=bloom|8U;
    vec3 same=resolve(77,99)-filmicDisplay(vec3(8,2,.25F));
    assert(dot(same,same)<1e-10F);
    flat(vec3(.03F));
    float dark=adapt(-1);
    flat(vec3(1.7F));
    float sun=adapt(-1);
    assert(dark>1 && sun<-1);
    for(int hz:{60,165,240}){
        images[previous].p[0]=vec4(dark,0,0,1);
        float ev=dark;
        for(int i=0;i<hz;++i){ float next=adapt(1.F/hz);assert(next<=ev && next>=sun);ev=next; }
        assert(ev-sun<.035F);
        std::printf("%d Hz, after 1 s from shade %.4f EV to sun %.4f EV, reset %.4f EV\n",hz,dark,ev,sun);
    }
    float locked=adapt(-1);
    for(int i=0;i<200;++i)assert(adapt(.006F)==locked);
    flat(vec3(.03F));
    for(int hz:{60,165,240}){
        images[previous].p[0]=vec4(sun,0,0,1);
        float ev=sun;
        for(int i=0;i<4*hz;++i)ev=adapt(1.F/hz);
        assert(ev<=dark && dark-ev<.020F);
    }
    assert(approachEv(0,.01F,.07F)==0);
    flat(vec3(0));
    double least=1e10,most=0;
    for(int i=0;i<32;++i){
        int cx=144+i,cy=96;
        for(auto& p:scene.p)p=vec4(0,0,0,1);
        for(int y=cy-4;y<=cy+4;++y)for(int x=cx-4;x<=cx+4;++x)scene.at(x,y)=vec4(16,4,.25F,1);
        settings.flags=bloom|8U;
        pyramid();
        auto glow=resolve(cx+14,cy),core=resolve(cx,cy);
        assert(glow.r>glow.g && glow.g>glow.b && glow.r>.0005F && core.r>core.g && core.g>core.b);
        settings.flags=bloom;
        auto old=resolve(cx+14,cy);
        assert(old.r==0);
        double energy=0;
        for(int y=0;y<scene.h;++y)for(int x=0;x<scene.w;++x){
            uv=(vec2(x,y)+.5F)/textureSize(0,0);
            energy+=broadBloom(uv).r;
        }
        least=min(least,energy);most=max(most,energy);
        if(!i)std::printf("14 px from centre, R57 %.6f R58 %.6f %.6f %.6f\n",old.r,glow.r,glow.g,glow.b);
    }
    assert(most<least*1.04 && most<16*81);
    std::printf("32 translations, integrated red light %.4f..%.4f, relative range %.4f\n",least,most,most/least-1);
}
} // namespace
int main(){check();}
