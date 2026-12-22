// Clang vector extensions execute the production expressions on the CPU.
// The matrix producer is shared with the engine. No graphics API is involved.
#include "render/lighting/DirectionalShadowMath.hpp"
#include "render/lighting/MeshLighting.hpp"
#include "render/vulkan/passes/mesh/MeshDrawMath.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <random>

namespace {
namespace render = novacore::render;
namespace detail = novacore::render::detail;
using detail::Mat4;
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
using std::sqrt;

void require(bool ok, const char* text) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", text);
        std::exit(1);
    }
}

vec2 make2(float x) { return x; }
vec2 make2(float x, float y) { return {x, y}; }
vec3 make3(float x) { return x; }
vec3 make3(vec2 xy, float z) { return {xy.x, xy.y, z}; }
vec3 make3(float x, float y, float z) { return {x, y, z}; }
vec4 make4(vec3 xyz, float w) { return {xyz.x, xyz.y, xyz.z, w}; }
#define vec2(...) make2(__VA_ARGS__)
#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)

float dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
float inversesqrt(float x) { return 1.0f / sqrt(x); }
float mix(float a, float b, float t) { return a*(1.f-t)+b*t; }
vec3 mix(vec3 a, vec3 b, float t) { return a*(1.f-t)+b*t; }
vec3 normalize(vec3 a) { return a * inversesqrt(dot(a, a)); }
int crosses;
vec3 cross(vec3 a, vec3 b) { ++crosses; return a.yzx*b.zxy - a.zxy*b.yzx; }
vec2 sign(vec2 a) { return {float((a.x>0)-(a.x<0)), float((a.y>0)-(a.y<0))}; }
float sign(float a) { return float((a>0)-(a<0)); }
vec2 unpackUnorm2x16(uint word) { return vec2(float(word & 65535u), float(word >> 16))/65535.f; }
mask2 isinf(vec2 x) { return __builtin_elementwise_abs(x) == INFINITY; }
mask3 isinf(vec3 x) { return __builtin_elementwise_abs(x) == INFINITY; }
mask2 isnan(vec2 x) { return x != x; }
mask3 isnan(vec3 x) { return x != x; }
bool any(mask2 a) { return a.x || a.y; }
bool any(mask3 a) { return a.x || a.y || a.z; }
bool any(mask4 a) { return a.x || a.y || a.z || a.w; }

struct mat4x3 { const Mat4& source; };
float row(const Mat4& matrix, unsigned i, vec4 v) {
    return matrix.at(i,0)*v.x + matrix.at(i,1)*v.y + matrix.at(i,2)*v.z + matrix.at(i,3)*v.w;
}
vec3 operator*(mat4x3 m, vec4 v) {
    return {row(m.source,0,v), row(m.source,1,v), row(m.source,2,v)};
}
vec4 operator*(const Mat4& m, vec4 v) {
    return {row(m,0,v), row(m,1,v), row(m,2,v), row(m,3,v)};
}

#include "material_filter.glsl"
struct {
    vec4 enabled_maps{0,0,1,0}, emissive_normal_scale{0,0,0,1};
} material;
constexpr int normal_map = 0;
vec3 texel;
vec2 uxInput, uyInput;
vec3 dxInput, dyInput;
int reads;
vec4 texture(int, vec2) { ++reads; return vec4(texel,1); }
vec2 dFdx(vec2) { return uxInput; }
vec2 dFdy(vec2) { return uyInput; }
vec3 dFdx(vec3 p) { return p.z == 4.f ? dxInput : vec3(.2f, .1f, 0); }
vec3 dFdy(vec3 p) { return p.z == 4.f ? dyInput : vec3(.1f, .2f, 0); }

#define NOVACORE_MESH_COMPACT_OCT 1
#define NOVACORE_GGX_FOOTPRINT 1
namespace control {
#define NOVACORE_MESH_UPRIGHT_NORMAL 0
#define NOVACORE_MESH_FRAGMENT_UNIT_LIGHT 0
#define NOVACORE_DIRECTIONAL_AFFINE 0
#define NOVACORE_MESH_FRAME_CHECKS 0
#include "mesh_work.inc"
#include "shadow_mesh.inc"
#include "shadow_mesh_instanced.inc"
#undef NOVACORE_MESH_UPRIGHT_NORMAL
#undef NOVACORE_MESH_FRAGMENT_UNIT_LIGHT
#undef NOVACORE_DIRECTIONAL_AFFINE
#undef NOVACORE_MESH_FRAME_CHECKS
}
namespace candidate {
#define NOVACORE_MESH_UPRIGHT_NORMAL 1
#define NOVACORE_MESH_FRAGMENT_UNIT_LIGHT 1
#define NOVACORE_DIRECTIONAL_AFFINE 1
#define NOVACORE_MESH_FRAME_CHECKS 1
#include "mesh_work.inc"
#include "shadow_mesh.inc"
#include "shadow_mesh_instanced.inc"
}

std::mt19937 rng{0x683479u};
float randomUnit() { return float(rng() >> 8) * (1.f / 16777216.f); }
float bipolar() { return 2.f * randomUnit() - 1.f; }
vec3 random3() { return vec3(bipolar(), bipolar(), bipolar()); }

namespace brdf {
constexpr float surfaceDielectricF0 = .04f;
#define NOVACORE_MESH_LIGHT_REUSE 1
#define NOVACORE_MESH_DIFFUSE_AZIMUTH 1
#define NOVACORE_REFERENCE_LOOK 1
#include "mesh_work_brdf.inc"
}

void testTransforms() {
    int upright = 0, tilted = 0;
    for (int i=0; i<65536; ++i) {
        render::RenderMesh3D mesh{};
        mesh.position = {bipolar()*512.f, bipolar()*512.f, bipolar()*512.f};
        mesh.yawDegrees = i%7 ? 360.f*bipolar() : 0.f;
        mesh.pitchDegrees = i%4 == 0 ? bipolar()*179.f : -0.f;
        mesh.rollDegrees = i%4 == 2 ? bipolar()*179.f : 0.f;
        if (i%67 == 0) mesh.pitchDegrees = 1.e-6f;
        mesh.scale = {i%2 ? -1.05f : .03f, i%3 ? 3.f : -.09f, i%5 ? .47f : -2.f};
        if (i%9 == 0) mesh.scale = {1.e-30f, -1.e30f, .33f};
        if (i%13 == 0) mesh.scale = {1.e28f, -1.e28f, 1.e28f};
        const auto pack = detail::meshNormalTransform(mesh);
        require(bool(pack), "valid inverse scale rejected");
        const auto& q = pack->rotation;
        const auto& k = pack->inverseScale;
        const vec4 rotation{q[0],q[1],q[2],q[3]};
        const vec3 scale{k[0],k[1],k[2]};
        const vec3 input = i%83 ? normalize(random3()) : vec3(0.f);
        const vec3 ref = control::transform(input,scale,rotation);
        crosses = 0;
        const vec3 out = candidate::transform(input,scale,rotation);
        const bool yaw = rotation.x == 0.f && rotation.z == 0.f;
        require(crosses == (yaw ? 0 : 2), "non-yaw rotation used shortcut");
        if (yaw) ++upright; else ++tilted;
        require(!any(ref!=out) && abs(dot(out,out)-1.f)<1.e-6f, "normal transform drift");

        const auto sun = detail::directionalShadowCamera({1,3,-4},
            i%11 ? novacore::math::Vec3{bipolar(),bipolar(),bipolar()} : novacore::math::Vec3{0,1,0},
            1.f + randomUnit()*149.f, 256u << (i%4));
        require(bool(sun), "directional camera rejected");
        const auto matrix = detail::multiply(sun->viewProjection,detail::mesh_draw::modelMatrixForMesh(mesh));
        require(matrix.at(3,0)==0 && matrix.at(3,1)==0 && matrix.at(3,2)==0 && matrix.at(3,3)==1,
                "directional shadow projection must be affine");
        const vec3 position = random3()*37.5f;
        const vec4 old = control::shadow_mesh(matrix,position);
        require(old.w==1.f && !any(old!=control::shadow_mesh_instanced(matrix,position))
                && !any(old!=candidate::shadow_mesh(matrix,position))
                && !any(old!=candidate::shadow_mesh_instanced(matrix,position)), "shadow position drift");
    }
    require(upright>30000 && tilted>30000,"rotation coverage");
    std::printf("PASS %d upright, %d general normals, 65536 direct and instanced affine clip positions\n",
                upright,tilted);
}

struct Interpolation {
    float a, b, c;

    static Interpolation perspective() {
        const float u=randomUnit(), v=(1.f-u)*randomUnit(), w=1.f-u-v;
        return {u*std::exp2(12.f*bipolar()), v*std::exp2(12.f*bipolar()), w*std::exp2(12.f*bipolar())};
    }

    vec3 sample(vec3 d) const { return normalize((a*d+b*d+c*d)/(a+b+c)); }
};

void testLights() {
    // All three vertices see the same packed words. Simulate perspective
    // interpolation before the fragment's unconditional normalization.
    float maxChord=0, minLength2=1;
    int count=0;
    auto compare = [&](uint word) {
        const vec3 old = control::unpackDirection(word);
        const vec3 raw = candidate::unpackDirection(word);
        const float length2=dot(raw,raw);
        minLength2=min(minLength2,length2);
        require(length2>=.333332f && length2<=1.000002f, "invalid octahedral length");
        const auto weights=Interpolation::perspective();
        const vec3 n=weights.sample(raw), delta=n-weights.sample(old);
        require(abs(dot(n,n)-1.f)<8.e-7f, "non-unit fragment input");
        maxChord=max(maxChord,sqrt(dot(delta,delta)));
        ++count;
    };
    for (uint lo=0; lo<65536; ++lo) {
        for (uint hi : {0u,1u,32767u,32768u,65534u,65535u,lo,65535u-lo})
            compare(lo|(hi<<16));
        compare(rng());
        compare(detail::packLightDirection({bipolar(),bipolar(),bipolar()}));
    }
    require(maxChord<1.e-6f, "direction error");
    std::printf("PASS %d directions, min length^2 %.8g, max unit-vector chord %.8g\n", count,minLength2,maxChord);
}

void testHighlights(bool interpolated) {
    // Include very smooth metal at the centre of a highlight. This measures
    // sensitivity of the direct BRDF, not the output of the full renderer.
    constexpr int samples = 131072;
    float peak=0.f;
    double sum=0;
    int affected=0;
    for (int i=0; i<samples; ++i) {
        const uint word=rng();
        const auto weights=interpolated ? Interpolation::perspective() : Interpolation{1.f,0.f,0.f};
        const vec3 old=weights.sample(control::unpackDirection(word));
        const vec3 light=weights.sample(candidate::unpackDirection(word));
        const vec3 view=normalize(random3());
        const float roughness = i%3 ? .04f+.96f*randomUnit() : .04f;
        const float alpha2=materialGgxAlphaSquared(roughness,0.f);
        const float metal = i%2 ? 1.f : 0.f;
        const vec3 base=vec3(.33f);
        const vec3 normal = i%4 ? normalize(normalize(old+view) + random3()*sqrt(alpha2)) : normalize(random3());
        const float nv=clamp(dot(normal,view),0.f,1.f);
        const auto prepared=brdf::materialLightView(nv,base,metal,alpha2);
        auto evaluate = [&](vec3 d) {
            const float nl=clamp(dot(normal,d),0.f,1.f);
            if (nv<=0.f || nl<=0.f) return 0.f;
            const auto v=brdf::materialDirectLight(normal,view,d,base,metal,alpha2,prepared,nl);
            return v.x/(1.f+v.x);
        };
        const float error=abs(evaluate(old)-evaluate(light));
        require(std::isfinite(error),"non-finite highlight");
        sum+=error;
        peak=max(peak,error);
        affected+=error>1.f/255.f;
    }
    require(peak < 1.f/255.f && sum/samples < 1.e-5, "direct highlight drift");
    std::printf("PASS BRDF %d %s samples, x/(1+x) mean %.8g, max %.8g, above 1/255 %d\n",
                samples,interpolated ? "perspective" : "direct",sum/samples,peak,affected);
}

void testMaterials() {
    int fallback=0;
    constexpr float inf=std::numeric_limits<float>::infinity(), nan=std::numeric_limits<float>::quiet_NaN();
    constexpr float extreme[]{0, -0.f, 1.e-18f, 1.e20f, inf, -inf, nan, 1.f};
    for (int i=0; i<65536; ++i) {
        const float x = extreme[(i/8)%8];
        texel = (random3()+1.f)*.5f;
        uxInput = {1,0};
        uyInput = {0, i%2 ? 1.f : -1.f};
        dxInput = {1,0,0};
        dyInput = {0,1,0};
        switch (i%8) {
        case 0: uxInput.x=x; break;
        case 1: uyInput.y=x; break;
        case 2: dxInput.x=x; break;
        case 3: dyInput.y=x; break;
        case 4: uxInput.y=x; break;
        case 5: dyInput.z=x; break;
        case 6: uyInput=uxInput; break;
        default: dxInput=random3(); dyInput=random3(); break;
        }
        material.enabled_maps.z = i%29 == 0 ? 0.f : 1.f;
        material.emissive_normal_scale.w = i%19 ? 1.f : 0.f;
        float oldVariance=-1, variance=-1;
        reads=0;
        const vec3 base{0,0,1}, p{0,0,4};
        const vec3 old=control::materialNormal(p,base,vec2(0),oldVariance);
        const int oldReads=reads;
        reads=0;
        const vec3 out=candidate::materialNormal(p,base,vec2(0),variance);
        require(reads==oldReads && reads==int(material.enabled_maps.z), "normal reads changed");
        require(!any(old!=out) && oldVariance==variance, "material frame drift");
        fallback+=!any(out!=base);
        const vec3 eye = i%3==0 ? vec3(0) : vec3(x,bipolar(),bipolar());
        require(!any(candidate::materialSafeDirection(eye)!=control::materialSafeDirection(eye)), "view drift");
    }
    require(fallback>20000 && fallback<60000,"frame validity coverage");
    std::printf("PASS 65536 material frames and view vectors, %d fallback normals\n",fallback);
}
}

int main() {
    testTransforms();
    testLights();
    testMaterials();
    testHighlights(false);
    testHighlights(true);
}
