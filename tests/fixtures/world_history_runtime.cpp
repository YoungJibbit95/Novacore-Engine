// Clang vector replay of the actual resolve. A tiny orthographic test scene
// controls the layers, jitter and colour passing through the same invocation.
#include "render/postprocessing/history/WorldHistory.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using bvec3 = int __attribute__((ext_vector_type(3)));
using bvec4 = int __attribute__((ext_vector_type(4)));
void require(bool ok, const char* message) {
    if (!ok) { std::fprintf(stderr, "%s\n", message); std::exit(1); }
}
vec2 v2(ivec2 i) { return __builtin_convertvector(i, vec2); }
vec2 v2(float x) { return x; }
vec2 v2(float x,float y) { return {x,y}; }
vec3 v3(float x) { return x; }
vec3 v3(float x,float y,float z) { return {x,y,z}; }
vec3 v3(vec2 xy, float z) { return {xy.x,xy.y,z}; }
vec4 v4(float x,float y,float z,float w) { return {x,y,z,w}; }
vec4 v4(float x) { return x; }
vec4 v4(vec3 c, float a) { return {c.x,c.y,c.z,a}; }
ivec2 index2(int i) { return i; }
ivec2 index2(int x, int y) { return {x,y}; }
#define vec2(...) v2(__VA_ARGS__)
#define vec3(...) v3(__VA_ARGS__)
#define vec4(...) v4(__VA_ARGS__)
#define ivec2(...) index2(__VA_ARGS__)

using std::isnan;
using std::isinf;
template<class T> T max(T a, T b) { return __builtin_elementwise_max(a,b); }
template<class T> T min(T a, T b) { return __builtin_elementwise_min(a,b); }
template<class T> T clamp(T v, T a, T b) { return min(max(v,a),b); }
vec3 clamp(vec3 v, float a, float b) { return clamp(v,vec3(a),vec3(b)); }
template<class T> T abs(T v) { return __builtin_elementwise_abs(v); }
template<class T> T mix(T a,T b,float t) { return a+(b-a)*t; }
vec3 mix(vec3 a,vec3 b,bvec3 m) { return m ? b : a; }
vec4 mix(vec4 a,vec4 b,bvec4 m) { return m ? b : a; }
template<class T> bool any(T v) { return __builtin_reduce_or(v)!=0; }
template<class T> bool all(T v) { return __builtin_reduce_and(v)!=0; }
template<class T> auto greaterThanEqual(T a,T b) { return a>=b; }
template<class T> auto greaterThan(T a,T b) { return a>b; }
template<class T> auto lessThan(T a,T b) { return a<b; }
template<class T> auto lessThanEqual(T a,T b) { return a<=b; }
bvec3 isnan(vec3 v) { return v!=v; }
bvec3 isinf(vec3 v) { return abs(v)==INFINITY; }
vec2 floor(vec2 x) { return __builtin_elementwise_floor(x); }
vec2 fract(vec2 x) { return x-floor(x); }
vec2 step(vec2 edge,vec2 x) { return __builtin_convertvector(-(x>=edge),vec2); }
vec3 sqrt(vec3 v) { return __builtin_elementwise_sqrt(v); }
float length(vec2 v) { return std::hypot(v.x,v.y); }
float length(vec3 v) { return std::hypot(v.x,v.y,v.z); }
float dot(vec3 a,vec3 b) { vec3 v=a*b; return v.x+v.y+v.z; }
float dot(vec4 a,vec4 b) { return dot(a.xyz,b.xyz)+a.w*b.w; }
float smoothstep(float a,float b,float x) {
    const float t=clamp((x-a)/(b-a),0.F,1.F);
    return t*t*(3-2*t);
}

struct Camera {
    vec4 clip;
    vec4 operator*(vec4) const { return clip; }
};
struct {
    Camera previousClipFromView{};
    vec4 sampling{0,0,.9F,0}, lighting{1,0,1,1}, projection{1,1,.1F,100};
} frame;
enum Texture { hdrScene, worldDepth, previousScene, nextScene, historyDiagnostic };
int historyView{};
const ivec2 size{127,99}, center{63,49};
vec4 colors[4]{}, feedback{}, display{}, prior{}, input{}, taps[4]{};
float roughnessSeen{};
int outputs{}, views{}, samples{};
ivec2 textureSize(Texture,int) { return size; }
vec4 texelFetch(Texture resource,ivec2 at,int) {
    if(resource==worldDepth) return vec4((1.F-.1F/20.F)/(1.F-.1F/100.F));
    if(resource==previousScene) { ++samples; return prior; }
    if(!any(at!=center)) return input;
    return vec4(vec3(at.x+at.y>center.x+center.y ? 12.F : 0.F),.6F);
}
vec4 textureGather(Texture,vec2,int) {
    ++samples;
    return {taps[0].w,taps[1].w,taps[2].w,taps[3].w};
}
vec4 textureLod(Texture,vec2 uv,float) {
    ++samples;
    vec2 f=fract(uv*vec2(size)-.5F);
    return mix(mix(taps[3],taps[2],f.x),mix(taps[0],taps[1],f.x),f.y);
}
void imageStore(Texture target,ivec2,vec4 value) {
    if (target==nextScene) { feedback=value; ++outputs; }
    else { display=value; ++views; }
}
vec3 normalFromDepth(vec2,vec2,vec3) { return vec3(0.F); }
vec3 diffuseBounce(vec2,vec2,vec3,vec3,vec3) { return vec3(0.F); }
vec3 localReflection(vec2,vec2,vec3,vec3,float rough,vec3) {
    roughnessSeen=rough;
    return vec3(0.F);
}
namespace normal {
#include "resolve.inc"
}
#define NOVACORE_HISTORY_DEBUG 1
namespace inspection {
#include "resolve.inc"
}
#undef NOVACORE_HISTORY_DEBUG

// Inject a controlled air column at the boundary between the two tested
// shader stages. Its physical integration is exercised in local_mist.cpp.
#define NOVACORE_LOCAL_MIST 1
namespace fogged {
vec4 transfer;
float distance;
void buildMist(ivec2) {}
vec4 mistAtReceiver(float d) { distance=d; return transfer; }
#include "resolve.inc"
}
#undef NOVACORE_LOCAL_MIST

float shade(float tag, float depth, float last, float current, bool stable=true) {
    input=vec4(vec3(current),tag);
    prior=vec4(vec3(last),depth);
    frame.lighting.w=float(stable);
    outputs=views=samples=0;
    normal::run(center);
    require(outputs==1 && !views,"normal target only");
    const auto reference=feedback;
    for(historyView=1;historyView<=4;++historyView) {
        inspection::run(center);
        colors[historyView-1]=display;
        require(!any(reference!=feedback),"inspection modified the temporal colour or depth");
        require(!any(isnan(display.rgb)) && !any(isinf(display.rgb)),"invalid debug colour");
    }
    require(outputs==5 && views==4,"diagnostic writes");
    return feedback.x;
}

void checkMotion() {
    using namespace novacore::render;
    RenderFrameInfo info{};
    info.temporalResolve=info.camera3D.enabled=true;
    frame.lighting.z=0;
    for (auto& tap:taps) tap=vec4(vec3(.4F),20.F);
    for(unsigned phase=0;phase<8;++phase) {
        const auto jitter=[&](unsigned i) {
            auto a=detail::historyParams(info,{},size.x,size.y,i).sampling;
            return vec2(a[0],a[1]);
        };
        vec2 delta=(jitter(phase+7)-jitter(phase))*vec2(size);
        require(length(delta-normal::sampleMotion(float(phase)))<1.e-5F,"inverse Halton phase");
        frame.sampling.w=float(phase);
        vec2 move{3.F,-2.F};
        auto uv=(vec2(center)+.5F+delta+move)/vec2(size);
        frame.previousClipFromView.clip=vec4(vec3((2.F*uv-1.F)*20.F,19.F),20.F);
        shade(.6F,20,.4F,.5F);
        require(length(inspection::historyMotion-move)<.0001F,"jitter polluted backward pixel motion");
    }
    // A masked leaf retains its dominant tap. The exposed sky is intentionally bright.
    frame.previousClipFromView.clip=vec4(vec3(.125F*40.F/size.x,.125F*40.F/size.y,19.F),20.F);
    taps[3]=vec4(vec3(.5F),20.F);
    for(int i=0;i<3;++i) taps[i]=vec4(vec3(16.F),-1.F);
    float leaf=shade(4.5F,20,0,.3F);
    require(leaf>.3F && leaf<=.5002F && inspection::historyDepthSplit,"leaf edge reused sky or lost support");
    taps[3]=vec4(vec3(.86F),20.F);
    require(shade(4.5F,20,0,.3F)==.3F,"moving sunlit edge retained light on a shaded leaf");
    require(shade(.5F,20,0,.3F)==.3F && inspection::historyReject==3,"mixed-depth history bled through");
    frame.lighting.z=1;
}
void movingSilhouette() {
    // At a fixed camera a foreground actor crosses two leaves. The same
    // backdrop remains visible at the control pixel throughout the shot.
    vec4 leaf{.2F,.2F,.2F,20.F};
    int releases=0;
    for(int tick=0;tick<96;++tick) {
        const bool actor=(tick%12)>=4 && (tick%12)<9;
        const float inputColor=actor ? 6.F : .2F;
        const vec4 last=leaf;
        const float out=shade(actor ? -1.F : 4.5F,last.w,last.x,inputColor);
        leaf=feedback;
        if(actor) {
            require(leaf.w==0 && !samples && out==6.F,"deforming silhouette leaked into history");
            require(colors[0].x==1.F && colors[3].z>.5F,"missing pose looks like zero motion");
        } else if(last.w==0) {
            require(out==.2F && inspection::historyWeight==0 && colors[1].x==1.F &&
                    colors[2].x==1.F && colors[3].y>.9F,"actor exit did not immediately reveal leaf");
            ++releases;
        }
        shade(.5F,20,.32F,.30F);
        require(inspection::historyWeight>.85F && feedback.x>.31F,"background lost its temporal sample");
    }
    require(releases==8,"stationary silhouette coverage");
    std::printf("fixed camera: %d exposed leaf pixels, zero retained actor weight, background %.3f\n",
                releases,inspection::historyWeight);
}
void checkMistHistory() {
    frame.sampling.z=.9F;
    frame.lighting.z=1;
    frame.lighting.w=.0023F;
    input=vec4(vec3(.25F),-1.F);
    fogged::transfer=vec4(vec3(.12F),.90F);
    samples=0;
    fogged::run(center);
    require(std::abs(fogged::distance-20.F)<.001F && std::abs(feedback.x-.345F)<1.e-6F &&
            feedback.a==0 && !samples,"mist bypassed actor depth or retained its pose");
    prior=feedback;
    input=vec4(vec3(.25F),4.5F);
    fogged::transfer=vec4(vec3(0.F),.90F);
    fogged::run(center);
    require(feedback.x==.225F && feedback.a>0,"old shaft remained behind moving actor");
    frame.sampling.z=frame.lighting.z=0;
    prior=vec4(vec3(7.F),20.F);
    samples=0;
    fogged::run(center);
    require(feedback.x==.225F && !samples,"camera cut read an old shaft");
    std::puts("mist at actor depth, exposed leaf and camera cut passed");
}
} // namespace

int main() {
    checkMotion();
    movingSilhouette();
    const float shaded=shade(4.5F,20,.86F,.30F);
    std::printf("same-depth leaf light residual %.6f\n",shaded-.30F);
    require(shaded==.30F,"same-depth leaf retained light after shadow arrived");
    require(shade(4.5F,20,.31F,.30F)>.307F,"low-contrast foliage stopped accumulating");
    const float legacy=shade(.5F,10,1,.2F,false);
    const float released=shade(.5F,10,1,.2F);
    require(legacy>.7F && released==.2F && inspection::historyReject==3,"newly exposed surface retained old colour");
    std::printf("exposed edge absolute error %.6f -> %.6f\n",legacy-.2F,released-.2F);
    for(float tag:{.5F,2.5F,4.5F,6.5F}) {
        shade(tag,20,1,.2F);
        require(roughnessSeen==.5F,"SSR roughness includes a reactive tag");
        const float control=shade(tag,20,8,.1F,false);
        const float pulse=shade(tag,20,8,.1F);
        require(pulse==.1F,"bright reflection or lamp trailed");
        std::printf("class %.1f pulse residual %.6f -> %.6f\n",tag,control-.1F,pulse-.1F);
    }
    require(shade(-1,20,4,.2F)==.2F && feedback.w==0 && !samples,"deforming geometry retained history");
    frame.sampling.z=frame.lighting.z=0;
    require(shade(2.5F,20,4,.2F)==.2F && !samples,"camera reset read prior scene");
    checkMistHistory();
    std::puts("four diagnostic views preserve feedback");
}
