// Clang vector swizzles run the production normal, direct BRDF and split-sum
// paths. Simulate a fragment and its two finite differences, not rasterization.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
using vec2 = float __attribute__((ext_vector_type(2)));
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using mask2 = int __attribute__((ext_vector_type(2)));
using mask3 = int __attribute__((ext_vector_type(3)));
using std::abs;
using std::clamp;
using std::max;
using std::min;
using std::sqrt;

void check(bool valid, const char* text) {
    if (!valid) {
        std::fprintf(stderr, "FAIL: %s\n", text);
        std::exit(1);
    }
}

vec3 make3(float x) { return x; }
vec3 make3(float x, float y, float z) { return {x,y,z}; }
vec4 make4(float x) { return x; }
vec4 make4(vec3 p, float w) { return {p.x,p.y,p.z,w}; }
vec4 make4(float x, float y, float z, float w) { return {x,y,z,w}; }
#define vec2(x,y) (vec2{float(x),float(y)})
#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)

float dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
vec3 cross(vec3 a, vec3 b) { return a.yzx*b.zxy - a.zxy*b.yzx; }
vec3 normalize(vec3 a) { return a / sqrt(dot(a,a)); }
float inversesqrt(float x) { return 1.f / sqrt(x); }
float sign(float a) { return (a>0)-(a<0); }
mask2 isinf(vec2 x) { return __builtin_elementwise_abs(x) == INFINITY; }
mask3 isinf(vec3 x) { return __builtin_elementwise_abs(x) == INFINITY; }
mask2 isnan(vec2 x) { return x != x; }
mask3 isnan(vec3 x) { return x != x; }
bool any(mask2 v) { return v.x || v.y; }
bool any(mask3 v) { return v.x || v.y || v.z; }
vec4 min(vec4 a, vec4 b) { return __builtin_elementwise_min(a,b); }
vec3 reflect(vec3 i, vec3 n) { return i - 2.f*dot(n,i)*n; }
vec3 mix(vec3 a, vec3 b, float t) { return (1.f-t)*a+t*b; }

constexpr int normal_map=0, sky_environment=1, sky_brdf=2;
struct {
    vec4 enabled_maps{0,0,1,0}, emissive_normal_scale{0,0,0,1};
} material;
struct {
    vec4 parameters{0,1,7,0}, solar_atmosphere{-1,0,0,0}, key_radiance{};
} material_frame;
const vec3 up{0,0,1};
vec3 texel, right, down;
vec2 u{1,0}, v{0,1};
int reads, derivatives, skyReads;
float skyMip, lutRoughness;
vec4 texture(int s, vec2) {
    check(s == normal_map, "unexpected material texture");
    ++reads;
    return vec4(.5f*texel+.5f, 1);
}
vec2 dFdx(vec2) { return u; }
vec2 dFdy(vec2) { return v; }
vec3 dFdx(vec3 n) {
    if (n.z == 4.f) return vec3(1,0,0);
    ++derivatives;
    return right - n;
}
vec3 dFdy(vec3 n) {
    if (n.z == 4.f) return vec3(0,1,0);
    ++derivatives;
    return down - n;
}
vec4 textureLod(int s, vec3 d, float mip) {
    check(s == sky_environment && abs(dot(d,d)-1) < 1e-5f, "sky direction");
    ++skyReads;
    skyMip = mip;
    return vec4(1);
}
vec4 textureLod(int s, vec2 uv, float mip) {
    check(s == sky_brdf && mip == 0.f, "BRDF binding");
    ++skyReads;
    lutRoughness = uv.y;
    return vec4(.7f,.03f,0,0);
}
vec3 solarTint(vec3 v) { return v; }
vec3 skyScatter(vec3 background, vec3, vec3, vec3, vec4, float) { return background; }

#include "material_filter.glsl"
#include "direct.inc"
#include "sky.inc"
namespace control {
#define NOVACORE_GGX_FOOTPRINT 0
#include "normal.inc"
#undef NOVACORE_GGX_FOOTPRINT
}
namespace filtered {
#include "normal.inc"
}

struct Result { vec3 n; float variance; };
Result sample(bool enabled, vec3 center, vec3 nx, vec3 ny, float scale=1) {
    texel=center;
    right=nx;
    down=ny;
    material.emissive_normal_scale.w=scale;
    reads=derivatives=0;
    float variance=-1;
    auto function=enabled ? filtered::materialNormal : control::materialNormal;
    vec3 n=function(vec3(0,0,4),up,vec2(.5,.5),variance);
    check(reads <= 1 && derivatives == (enabled && reads ? 2 : 0), "map or derivative budget");
    check(std::isfinite(variance) && variance>=0 && abs(dot(n,n)-1)<1e-5f, "invalid response");
    return {n,variance};
}

void checkMaterials() {
    material.enabled_maps.z=0;
    check(sample(true,up,-up,up).variance==0 && !reads, "absent normal texture");
    material.enabled_maps.z=1;
    u=vec2(0,0);
    check(sample(true,up,-up,up).variance==0 && derivatives==2, "degenerate UV quad");
    u=vec2(1,0);
    check(sample(true,vec3(0),up,up).variance==0, "zero vector");
    check(sample(true,up,normalize(vec3(.004f,0,1)),up).variance==0, "quantization noise");
    check(sample(true,up,-up,up).variance==.04f, "discontinuity cap");
    const auto mip=sample(false,up*.75f,up,up);
    check(mip.variance>.04f && mip.variance==sample(true,up*.75f,-up,up).variance, "double-counted mip");
    int count=0;
    for (float scale : {-2.f,0.f,.5f,1.f,2.f,100.f})
    for (float mirror : {-1.f,1.f})
    for (int i=0; i<=64; ++i) {
        u=vec2(mirror,0);
        const vec3 t=normalize(vec3(i*.004f,-.04f,1));
        const vec3 n=normalize(vec3(t.x*scale,t.y*scale,t.z));
        const vec3 neighbor=normalize(vec3((t.x+.08f)*scale,t.y*scale,t.z));
        const auto a=sample(false,t,n,n,scale);
        const auto flat=sample(true,t,n,n,scale);
        const auto b=sample(true,t,neighbor,n,scale);
        const auto c=sample(true,t,n,neighbor,scale);
        check(!any(a.n!=b.n) && !any(a.n!=flat.n) && flat.variance==a.variance, "normal or flat change");
        check(b.variance==c.variance && b.variance>=a.variance && b.variance<=.04f, "axis or bound");
        if (scale==0) check(b.variance==0, "zero normal scale");
        ++count;
    }
    std::printf("%d mirrored and scaled map cases, exact normal parity\n",count);
}

float specular(vec3 n, float a2) {
    return materialDirectLight(n,up,up,vec3(1),1,a2).r;
}

void checkWaves() {
    // Smooth unit-length normals. The old mip-length test reports no variance.
    // Integrate an independent double-precision GGX/Smith box reference.
    constexpr double pi=3.141592653589793;
    for (double period : {3.,4.,6.,8.}) {
        double baseError=0, filteredError=0, basePeak=0, filteredPeak=0;
        const double step=2*pi/period;
        const auto normal=[](double x) { return normalize(vec3(float(.16*std::sin(x)),0,1)); };
        for (int i=0; i<256; ++i) {
            double phase=2*pi*i/256;
            auto n=normal(phase), nx=normal(phase+step);
            auto a=sample(false,n,nx,n), b=sample(true,n,nx,n);
            const double plain=specular(a.n,materialGgxAlphaSquared(.14f,a.variance));
            const double wide=specular(b.n,materialGgxAlphaSquared(.14f,b.variance));
            double truth=0;
            for (int k=0;k<128;++k) {
                const double slope=.16*std::sin(phase+step*((k+.5)/128.-.5));
                const double c2=1./(1.+slope*slope), alpha2=.14*.14*.14*.14;
                const double d=1.-c2+c2*alpha2;
                truth+=alpha2/(4*pi*d*d*sqrt(c2*(1-alpha2)+alpha2)*128.);
            }
            baseError+=(plain-truth)*(plain-truth);
            filteredError+=(wide-truth)*(wide-truth);
            basePeak=max(basePeak,plain);
            filteredPeak=max(filteredPeak,wide);
        }
        std::printf("%.0f px period, HDR peak %.3f -> %.3f, RMS vs 128 samples %.4f -> %.4f\n",
                    period,basePeak,filteredPeak,sqrt(baseError/256),sqrt(filteredError/256));
        check(filteredPeak<.65*basePeak && filteredError<.6*baseError, "subpixel highlight instability");
    }
}

void checkEnergy() {
    // Integrate D(h)*N.H using slope-squared quantiles. The Jacobian below
    // flattens narrow GGX peaks, including authored near-mirror surfaces.
    float maxError=0;
    for (float r : {.04f,.14f,.3f,.6f,.9f,1.f})
    for (float v : {0.f,.001f,.01f,.04f,.125f}) {
        const float a2=materialGgxAlphaSquared(r,v);
        const float effective=materialEffectiveRoughness(r,v,a2);
        check(effective>=r-1e-6f && effective<=1 && (v!=0 || effective==r), "effective roughness");
        double integral=0;
        for (int k=0;k<4096;++k) {
            const double p=(k+.5)/4096., t=a2*p/(1.-p);
            const double nh2=1./(1.+t), den=1.-nh2+nh2*a2;
            integral+=a2/(den*den)*nh2*nh2*a2/((1.-p)*(1.-p)*4096.);
        }
        check(abs(integral-1)<1e-8, "GGX normalization");
        for (float metal : {0.f,.5f,1.f}) {
            skyReads=0;
            auto sky=materialSkyEnvironment(up,up,up,vec3(1),metal,effective,up);
            check(skyReads==2 && skyMip==effective*7 && lutRoughness==effective, "split-sum mismatch");
            maxError=max(maxError,abs(sky.r+(1-metal)*sky.a-1));
        }
    }
    std::printf("white-sky max closure error %.9g\n",maxError);
    check(maxError<2e-6f, "white sky energy");
}
} // namespace

int main() {
    checkMaterials();
    checkWaves();
    checkEnergy();
}
