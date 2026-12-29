// Execute one cooperative 8x8 tile on CPU. All 64 producers finish before
// any consumer reads shared storage. Uniform depth simulates a fully closed
// or open shadow map. Depth and light are varied independently.
#include "render/lighting/DirectionalShadowMath.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using std::abs;
using std::exp;
using std::sin;
using std::min;
using std::max;
using std::clamp;
template<class T> T mix(T a,T b,float t) { return a+(b-a)*t; }
vec3 clamp(vec3 p,float lo,float hi) { return __builtin_elementwise_max(vec3(lo), __builtin_elementwise_min(p,vec3(hi))); }
float dot(vec3 a,vec3 b) { vec3 v=a*b; return v.x+v.y+v.z; }
float dot(vec4 a,vec4 b) { return dot(a.xyz,b.xyz)+a.w*b.w; }
float inversesqrt(float d) { return 1.F/std::sqrt(d); }
vec2 fract(vec2 x) { return x-__builtin_elementwise_floor(x); }
vec3 normalize(vec3 v) { return v*inversesqrt(dot(v,v)); }
vec4 step(vec4 a,vec4 b) { return __builtin_convertvector(-(b>=a),vec4); }
float smoothstep(float a,float b,float x) {
    float t=clamp((x-a)/(b-a),0.F,1.F);
    return t*t*(3.F-2.F*t);
}
struct Shadow {
    vec4 operator*(vec4 v) const { return {.01F*v.x,.01F*v.y,.5F*v.w,v.w}; }
};
struct {
    Shadow lightFromWorld;
    vec4 rightRay{1,0,0,0},downRay{0,-1,0,0},forwardRay{0,0,1,0},eyeRadius{0,1,0,35},
         sun{0,0,1,0},bias{.002F,0,1.F/2048,0},cascade{};
} mist;
struct { vec4 lighting{0,0,0,.004F},sampling{},mistLight{7.9F,6.23F,4.52F,1.2F}; } frame;
vec2 mistColumn[225];
int gl_LocalInvocationIndex{},mistDepth{},mistNearDepth{1},gathers{},nearGathers{};
ivec2 gl_WorkGroupID{},gl_LocalInvocationID{};
float shadowDepth{};
vec4 textureGather(int image,vec2 uv,int) {
    if (__builtin_reduce_or((uv<0.f) | (uv>1.f))) std::abort();
    ++gathers;
    nearGathers += (image==mistNearDepth);
    return vec4(image==mistNearDepth ? 1.f-shadowDepth : shadowDepth);
}
void barrier() {}
vec2 pair(float a,float b) { return {a,b}; }
vec2 pair(float a) { return a; }
vec2 pair(ivec2 v) { return __builtin_convertvector(v,vec2); }
ivec2 gridIndex(ivec2 v) { return v; }
ivec2 gridIndex(int x,int y) { return {x,y}; }
vec3 triple(float x,float y,float z) { return {x,y,z}; }
vec3 triple(float x) { return x; }
vec4 quad(float x) { return x; }
vec4 quad(vec3 p,float w) { return {p.x,p.y,p.z,w}; }
#define vec2(...) pair(__VA_ARGS__)
#define vec3(...) triple(__VA_ARGS__)
#define vec4(...) quad(__VA_ARGS__)
#define ivec2(...) gridIndex(__VA_ARGS__)
#include "mist.inc"

vec3 scatterMist(vec3 base, float distance) {
    auto transfer = mistAtReceiver(distance);
    return base * transfer.a + transfer.rgb;
}

void check(bool condition) { if (!condition) std::abort(); }
void fill(int x,int y,float visible) {
    gl_WorkGroupID={x,y};
    shadowDepth=visible;
    gathers=nearGathers=0;
    for(int lane=0;lane<64;++lane) {
        gl_LocalInvocationIndex=lane;
        buildMist(ivec2(127,99));
    }
    check(gathers <= (mist.cascade.w > 0 ? 225 : 200));
    for(int i=0;i<25;++i) for(int j=1;j<=8;++j) {
        const vec2 a=mistColumn[9*i+j-1],b=mistColumn[9*i+j];
        check(b.x>=a.x && b.y>=a.y && b.x<=.12801F && b.y<=3.F*(1.F-std::exp(-b.x))+.00001F);
    }
}
} // namespace

int main() {
    const vec3 base{.5F,.5F,.5F};
    float peak=0;
    int pixels=0;
    for(int y=0;y<13;++y) for(int x=0;x<16;++x) {
        fill(x,y,0);
        float shaded[64]{};
        for(int i=0;i<64;++i) {
            gl_LocalInvocationID={i%8,i/8};
            shaded[i]=scatterMist(base,30).x;
        }
        fill(x,y,1);
        for(int i=0;i<64;++i) {
            gl_LocalInvocationID={i%8,i/8};
            if (x*8+i%8>=127 || y*8+i/8>=99) continue;
            ++pixels;
            check(!__builtin_reduce_or(scatterMist(base,2)!=base));
            check(!__builtin_reduce_or(scatterMist(base,34)!=scatterMist(base,1200)));
            float lit=scatterMist(base,30).x;
            check(lit>=shaded[i] && std::isfinite(lit));
            peak=max(peak,lit-shaded[i]);
        }
    }
    check(pixels==127*99 && peak>.01F);
    // The overlap column must agree even at an odd viewport extent.
    fill(7,6,1);
    vec2 edge[9];
    std::copy_n(mistColumn+4*9,9,edge);
    fill(8,6,1);
    for(int i=0;i<9;++i) check(!__builtin_reduce_or(mistColumn[i]!=edge[i]));
    // At a fixed world point the cloud clock controls drift. Pausing, a
    // full weather wrap and scrubbing back must produce the same density.
    novacore::render::RenderSky sky{};
    sky.solarAtmosphere=true;
    const auto sample=[&](float seconds) {
        sky.cloudSeconds=seconds;
        mist.downRay.w=novacore::render::detail::shadowWindCycle(sky);
        return bankDensity(vec3(0,1.2F,0),1.2F);
    };
    const float still=sample(0);
    check(still==sample(2048) && still==sample(NAN) && still==sample(0));
    check(abs(sample(2047.999F)-still)<.0002F);
    check(abs(sample(8)-still)>.1F && sample(8)==sample(2056));
    check(sample(0)==still);
    // A close and a distant receiver in the same 2x2 cell must not share
    // their integration endpoint. Keep a lower bound on actor contrast.
    fill(7,6,1);
    gl_LocalInvocationID={6,2};
    const auto near=mistAtReceiver(3);
    const auto far=mistAtReceiver(34);
    check(near.a>=std::exp(-.0041F) && far.a>=std::exp(-.1281F) && far.a<near.a);
    // Vary the unobserved far end of every column. No light after the
    // end of the first segment can affect a receiver inside it.
    for (int i=0;i<25;++i) for(int j=2;j<=8;++j) mistColumn[i*9+j].y=20;
    check(!__builtin_reduce_or(near!=mistAtReceiver(3)));
    check(mistAtReceiver(34).x>far.x);
    // At 15 m, one of the eight 4 m steps lies inside the overlap.
    // The opposing depth fields make an inverted mix or a hole observable.
    mist.cascade = {4.f,.001f,-.001f,15.f};
    shadowDepth=0;
    float last = 1;
    for (unsigned i=0; i<=180; ++i) {
        gathers=nearGathers=0;
        const float d = i * .1F;
        const float visibility = mistShadowVisibility(vec3(0.F,0.F,.5F),d);
        check(abs(visibility - (1.f - smoothstep(12.f,15.f,d))) < .00001F);
        check(last>=visibility && last-visibility<.051F);
        check(gathers==(1+int(d>12.f && d<15.f)) && nearGathers==int(d<15.f));
        last=visibility;
    }
    fill(7,6,0);
    check(nearGathers>0 && nearGathers<gathers);
    mist.cascade={};
    frame.lighting.w=0;
    fill(7,6,1);
    check(gathers==0 && !__builtin_reduce_or(scatterMist(base,10)!=base));
    std::printf("%d pixels, shadow contrast %.6f, wind wrap, opaque stop, border, zero fog and 200-gather cap passed\n",pixels,peak);
}
