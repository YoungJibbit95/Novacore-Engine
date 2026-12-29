// Replay the GLSL, supplying point-sampled world depth from ray/plane and
// ray/box intersections, independently projected by the engine's camera.
#include "render/postprocessing/history/WorldHistory.hpp"
#include "render/lighting/DirectionalShadowMath.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "vectors.inc" // also opens the anonymous namespace
using namespace novacore::render;
using namespace novacore::render::detail;
ivec2 index2(vec2 xy) { return __builtin_convertvector(xy, ivec2); }
vec3 unit(vec3 v) { return v / length(v); }
struct { vec4 sampling, projection, lighting; } frame;
struct { vec4 rightRay, downRay, forwardRay, sun; } mist;
using uint = unsigned;
float planeOffset = 0;
#include "projection.inc"

enum Texture { worldDepth, hdrScene };
bool reviewCase{};
float blockerTag{};
int casterReads{};
ivec2 dimensions, receiver;
int fetches, peak[3]{};
vec3 eye, right, down, forward, normal;
vec3 lower, upper;
bool box, sky, occluded;
Mat4 clip;

vec4 project(vec3 p) {
    vec4 result{};
    for (int i = 0; i < 4; ++i)
        result[i] = clip.at(i,0)*p.x + clip.at(i,1)*p.y + clip.at(i,2)*p.z + clip.at(i,3);
    return result;
}

void camera(ivec2 size, float x, unsigned phase, float pitch = -13, float roll = 0) {
    dimensions = size;
    eye = {x, 1.65f, 0.f};
    RenderFrameInfo info{};
    info.temporalResolve = info.camera3D.enabled = true;
    info.camera3D.position = {x, eye.y, 0.f};
    info.camera3D.pitchDegrees = pitch;
    info.camera3D.rollDegrees = roll;
    auto params = historyParams(info, {}, size.x, size.y, phase);
    clip = jitterProjection(cameraViewProjection(info.camera3D, size.x, size.y),
                            {params.sampling[0], params.sampling[1]});
    for (int i = 0; i < 4; ++i) {
        frame.projection[i] = params.projection[i];
        frame.sampling[i] = params.sampling[i];
    }
    const auto axes = cameraFrame(info.camera3D);
    right = {axes.right.x, axes.right.y, axes.right.z};
    down = {-axes.up.x, -axes.up.y, -axes.up.z};
    forward = {axes.forward.x, axes.forward.y, axes.forward.z};
    auto basis = skyRayBasis(info.camera3D, size.x, size.y);
    auto ray = [](auto d) { return vec4(d.x,d.y,d.z,0.f); };
    mist.rightRay = ray(basis.right);
    mist.downRay = ray(basis.down);
    mist.forwardRay = ray(basis.forward);
}

ivec2 locate(vec3 p) {
    auto q = project(p);
    return ivec2(floor((q.xy * (0.5f / q.w) + 0.5f) * vec2(dimensions)));
}

float surface(ivec2 p) {
    auto uv = (vec2(p) + 0.5f) / vec2(dimensions);
    auto slopes = ((uv - frame.sampling.xy) * 2.f - 1.f) * frame.projection.xy;
    auto ray = forward + right * slopes.x + down * slopes.y;
    float z = (planeOffset - dot(eye, normal)) / dot(ray, normal);
    if (z <= 0 || sky) z = frame.projection.w;
    if (box) {
        vec3 a = (lower - eye) / ray, b = (upper - eye) / ray;
        auto entry = min(a, b), exit = max(a, b);
        float first = max(entry.x, max(entry.y, entry.z));
        if (first > 0 && first <= min(exit.x, min(exit.y, exit.z))) z = min(z, first);
    }
    if (z >= frame.projection.w) return 1.f;
    auto q = project(eye + ray * z);
    return q.z / q.w;
}

vec4 texelFetch(Texture image, ivec2 p, int level) {
    require(level == 0 && all(p >= 0) && all(p < dimensions), "out-of-bounds depth fetch");
    require(any(p != receiver), "receiver depth fetched twice");
    if (image == hdrScene) {
        ++casterReads;
        return vec4(0.f, 0.f, 0.f, blockerTag);
    }
    ++fetches;
    if (reviewCase) {
        float z = all(p == receiver + ivec2(0,-1)) ? 2.96f : 3.0f;
        return vec4((1.f - frame.projection.z / z) / (1.f - frame.projection.z / frame.projection.w));
    }
    // Let a false contact lurk immediately behind a strong depth discontinuity.
    if (occluded && p.x > receiver.x)
        return vec4(p.x == receiver.x + 1 ? 0.9f : surface(receiver) - 0.00002f);
    return vec4(surface(p));
}
#include "contact.inc"

bool dynamicDaylight() { return false; }
// Direct box / instanced box / static mesh / posed mesh. The named inputs
// are the fragment shader inputs immediately before encoding the HDR hint.
float materialTag(int kind, bool receives, bool casts, float roughness = .5f) {
    struct { vec4 parameters; } shadow{{0,0,0,(kind == 1 || receives) ? 1.f : 0.f}};
    struct { struct { unsigned w; } inspection; vec4 key_radiance; } material_frame{{8u},{1,1,1,1}};
    vec4 fog(1.f);
    if (kind <= 1) {
        float v_receives_shadow = kind == 0 || receives ? 1.f : 0.f;
        float v_exclude_caster = casts ? 0.f : 1.f;
        bool linearHdr = true;
        float visibility = 1.f, shade = .5f;
        vec4 v_color(1.f);
        vec2 v_ambient_diffuse{.1f,.4f};
        vec3 source(.5f);
#include "box_tag.inc"
        return hint;
    }
    float hint = roughness;
    uint v_dynamic = (kind == 3 ? 1u : 0u) | (casts ? 0u : 2u);
    vec3 contactSolar(.4f), lit(.5f);
#define DIRECTIONAL_SHADOW_RECEIVER
#include "mesh_tag.inc"
#undef DIRECTIONAL_SHADOW_RECEIVER
    return hint;
}

float trace(ivec2 pixel, vec3 light, int quality, float reach = .28f) {
    receiver = pixel;
    auto sun = unit(vec3(dot(right, light), dot(down, light), dot(forward, light)));
    auto p = viewPosition((vec2(pixel) + .5f) / vec2(dimensions), viewDepth(surface(pixel)));
    // Apply the same physical and screen-space limits as the caller.
    auto end = sceneUv(p + sun * reach) * vec2(dimensions);
    float span = length(end - vec2(pixel) - .5f);
    float cap = quality == 1 ? 23.5f : 39.5f;
    if (span > cap) reach *= cap * p.z / (span * (p.z + reach * sun.z) - cap * reach * sun.z);
    fetches = 0;
    float result = contactTrace(pixel, dimensions, p, sun, reach, quality);
    require(result >= 0 && result <= 1, "invalid blocker");
    require(fetches <= (quality == 0 ? 0 : quality == 1 ? 5 : 9), "depth fetch budget");
    peak[quality] = max(peak[quality], fetches);
    return result;
}

void planes(int quality) {
    int rows = 0;
    for (auto size : {ivec2(1920,1080), ivec2(1536,864), ivec2(891,507)})
    for (unsigned phase = 0; phase < 8; ++phase)
    for (float roll : {-17.f, 0.f, 38.f}) {
        camera(size, .1f * phase, phase, -18.f, roll);
        for (auto n : {vec3(0,1,0), vec3(.24f,1,-.12f), vec3(-.6f,1,.04f)}) {
            normal = n;
            for (float z : {2.f, 4.f, 9.f, 17.f, 23.f})
            for (float x : {-.4f, 0.f, .25f}) {
                auto p = locate(vec3(x*z, -(n.x*x+n.z)*z, z));
                if (any(p < 0) || any(p >= dimensions)) continue;
                for (auto sun : {vec3(-.62f,.81f,-.63f), vec3(.19f,.29f,1), vec3(-.87f,.54f,-.46f),
                                 vec3(.68f,.63f,.73f), vec3(1,.04f,.11f)}) {
                    if (dot(n,sun) <= 0) continue;
                    require(trace(p, sun, quality) == 0, "planar surface shadowed itself");
                    ++rows;
                }
            }
        }
    }
    std::printf("Q%d planes=%d false=0 peakFetch=%d\n", quality, rows, peak[quality]);
    require(peak[quality] == (quality == 1 ? 5 : 9), "budget case did not exercise every tap");
}

void motion(int quality, ivec2 size, float radius) {
    normal = {0,1,0};
    vec3 sun = unit(vec3(-.62f,.81f,-.63f));
    vec3 ground{0,0,6};
    vec3 center = ground + sun * (radius < .02f ? .057f : .115f);
    lower = {center.x - radius, 0, center.z - radius};
    upper = {center.x + radius, radius < .02f ? 1.2f : .13f, center.z + radius};
    int covered = 0;
    float sum = 0, variation = 0, last = 0;
    for (unsigned i = 0; i < 64; ++i) {
        camera(size, float(i) * .007f - .22f, i);
        auto p = locate(ground);
        box = true;
        float hit = trace(p, sun, quality);
        require(trace(p, sun, quality) == hit, "unstable repeated sample");
        require(trace(p, vec3(1,1,0), quality) == 0, "post blocked opposite direction");
        if (i) variation += abs(last-hit);
        last = hit;
        covered += hit > .2f;
        sum += hit;
        box = false;
        require(trace(p, sun, quality) == 0, "removed contact lingered");
    }
    std::printf("Q%d width=%d caster=%.0fmm covered=%d/64 mean=%.3f meanDelta=%.3f\n",
                quality, size.x, radius * 2000, covered, sum / 64, variation / 63);
    require(covered >= 60 && variation < 6.f, "moving camera lost near contact");
}

void receiverContract() {
    const vec3 rgb{1.8f, .8f, .3f};
    for (unsigned j = 0; j <= 13; ++j) {
        float share = (j + .1f) / 13.f;
        const vec3 direct = rgb * share;
        for (int i = 0; i <= 1024; ++i) {
            float roughness = float(i) / 1024;
            auto a = contactHint(roughness, direct, rgb);
            if (j) require(unpackHalf2x16(packHalf2x16(vec2(a,0))).x == a, "not an exact FP16 marker");
            auto decoded = contactDecode(a);
            require(abs(decoded.x-roughness) <= .00049f, "lost roughness");
            require(abs(decoded.y - j/13.f) < 1.e-6f, "incorrect light share");
            require(all(decoded.y * rgb <= direct), "darkened indirect light");
            auto masked = contactCasterHint(a,false);
            require(!contactCasts(masked) && contactCasts(a), "caster and receiver are coupled");
            require(all(contactDecode(masked) == decoded), "caster exclusion modified receiver");
        }
    }
    for (float tag : {-1.f,0.f,1.f,2.4f,4.7f,6.f,7.f}) {
        require(contactDecode(tag).y == 0.f, "classified nonreceiver as sunlit");
        if (tag < 0.f || tag > 1.f) require(contactHint(tag, rgb, rgb) == tag, "overwrote material class");
    }
    require(contactHint(.7f, vec3(.6f,0.f,.2f), rgb) == .7f, "no direct green contribution");
    require(contactHint(.7f, vec3(0.f), rgb) == .7f, "double shadow");
    std::puts("14350 HDR solar/roughness pairs and class exclusions passed");
    for (unsigned bits = 1024; bits <= 0x7bff; ++bits) {
        float a = unpackHalf2x16(bits).x;
        if ((a > 1.f && a < 2.f) || (a > 3.f && a < 4.f) || (a > 5.f && a < 6.f) || (a > 7.f && a < 8.f))
            continue;
        auto masked = contactCasterHint(a, false);
        auto stored = unpackHalf2x16(packHalf2x16(vec2(masked,0))).x;
        require(!contactCasts(stored) && all(contactDecode(stored)==contactDecode(a)), "half caster collision");
    }
    require(contactCasts(-1.f) && !contactCasts(contactCasterHint(-1.f,false)), "dynamic caster");
    require(contactDecode(contactCasterHint(-1.f,false)).x == -1.f, "reactive marker");
    require(contactDecode(contactCasterHint(.99995f,false)).x == 1.f, "rounded roughness");
    require(!contactCasts(contactCasterHint(0.f,false)) && contactDecode(contactCasterHint(0.f,false)).x == 0.f, "zero roughness");
}

void review(ivec2 size, int quality, int cascades) {
    // R60 review. The only possible hit is one pixel towards the sun,
    // at 2.96 m for a 3 m receiver at normal incidence to the view ray.
    reviewCase = true;
    dimensions = size;
    receiver = size / 2;
    RenderCamera3D c{};
    c.enabled = true;
    c.verticalFovDegrees = 70.f;
    c.nearPlane = .05f;
    c.farPlane = 150.f;
    auto light = directionalShadowCamera(c.position,{0,1,0},60.f,2048);
    require(light.has_value(), "review shadow camera");
    auto data = directionalShadowUniforms(*light, c, size.x, size.y,.0007f,.002f,true);
    if (cascades == 2) setNearShadow(data, *light, *nearShadowCamera(*light,c.position,2048));
    require((data.cascade[3] > 3.f) == (cascades==2), "receiver cascade");
    for (int i=0;i<4;i++) {
        mist.sun[i] = data.towardSun[i];
        mist.rightRay[i] = data.cameraRight[i];
        mist.downRay[i] = data.cameraDown[i];
        mist.forwardRay[i] = data.cameraForward[i];
    }
    float slope = std::tan(35.f * 3.14159265f / 180.f);
    frame.projection = {slope * size.x / size.y,slope,c.nearPlane,c.farPlane};
    frame.sampling = {};
    const float raw = (1.f - c.nearPlane/3.f) / (1.f - c.nearPlane/c.farPlane);
    vec3 rgb(.5f);
    float lit = 0.f;
    for (int target : {0,1,2}) for (int blocker : {0,1,2,3})
    for (bool receives : {false,true}) for (bool casts : {false,true})
    for (bool castsSelf : {false,true}) for (bool blockerReceives : {false,true}) {
        blockerTag = materialTag(blocker,blockerReceives,casts);
        float a = materialTag(target,receives,castsSelf);
        fetches = casterReads = 0;
        auto value = shade(receiver, size, vec4(rgb,a), raw, quality);
        if (receives && casts) {
            lit = value.x;
            require(all(abs(value - vec3(.34615385f)) < .00001f), "missed legal contact");
        } else {
            require(all(value == rgb), "excluded object darkened receiver");
        }
        require(casterReads == (receives ? 1 : 0), "unexpected caster read");
        if (!receives) require(!fetches, "work for excluded receiver");
    }
    for (int weapon : {2,3}) {
        float m4 = materialTag(weapon,false,false);
        require(!contactCasts(m4) && contactDecode(m4).y == 0.f, "world weapon participates");
        require(all(shade(receiver, size, vec4(rgb,m4), raw, quality) == rgb), "weapon receiver");
    }
    for (float band : {2.3f,4.f,6.f}) {
        auto tag = materialTag(2,true,false,band);
        require(!contactCasts(tag) && contactDecode(tag).x == band, "water/foliage/emission exclusion");
    }
    std::printf("review Q%d %dx%d maps=%d excluded=0.5 legal=%.7f\n",quality,size.x,size.y,cascades,lit);
    reviewCase = false;
    blockerTag = 0.f;
}

void distant(ivec2 extent, int quality) {
    const float z = quality == 1 ? 42.f : 64.f;
    planeOffset = -z;
    normal = {0,0,-1};
    const vec3 rgb{1.8f, .8f, .3f};
    vec3 surfacePoint{0,1.65f,z};
    lower = {-.36f, .8f, z-.145f};
    upper = {-.115f, 2.5f, z-.04f};
    box = true;
    int covered = 0;
    float peak = 0;
    for (unsigned i = 0; i < 64; ++i) {
        camera(extent, .004f * i-.12f, i, 0.f, 3.f);
        receiver = locate(surfacePoint);
        float raw = surface(receiver);
        mist.sun = vec4(unit(vec3(-1.f,.08f,-.21f)),0.f);
        fetches = 0;
        auto source = vec4(rgb, contactHint(.6f, .7f * rgb, rgb));
        auto lit = shade(receiver, extent, source, raw, quality);
        require(fetches <= (quality == 1 ? 5 : 9), "far work budget");
        const float amount = 1.f - lit.g / rgb.g;
        covered += amount > .025f;
        peak = max(peak, amount);
        fetches = 0;
        for(float tag : {-1.f,.6f,2.f,4.f,6.f}) {
            auto control = shade(receiver, extent, vec4(rgb,tag), raw, quality);
            require(all(control == rgb) && !fetches, "work or darkening on other material");
        }
        require(all(shade(receiver, extent, source, 1.f, quality) == rgb) && !fetches, "sky");
        mist.sun = vec4(unit(vec3(-1.f,1.f,-.21f)),0.f);
        require(all(shade(receiver, extent, source, raw, quality) == rgb) && !fetches, "high-sun range");
    }
    std::printf("Q%d width=%d distant=%.0fm coverage=%d/64 peak=%.4f\n",quality,extent.x,z,covered,peak);
    require(covered >= 60 && peak <= .28f, "distant relief missing or overdarkened");
    planeOffset = 0;
    box = false;
}

void edges() {
    camera(ivec2(1919,1079), 0, 3);
    normal = {0,1,0};
    auto p = locate(vec3(0,0,6));
    vec3 sun{-1,0,0};
    require(trace(p,sun,0) == 0 && !fetches, "disabled trace did work");
    require(trace(p,sun,2,0) == 0 && !fetches, "zero reach fetched depth");
    occluded = true;
    require(trace(p,sun,2) == 0 && fetches == 2, "traced behind foreground");
    occluded = false;
    for (auto q : {ivec2(0,700), ivec2(1918,700), ivec2(1030,1078), ivec2(0,1078)})
        for (auto direction : {vec3(-1,1,0), vec3(1,1,0), vec3(1,.1f,0)})
            require(trace(q,direction,2) == 0, "image edge leak");
    sky = true;
    require(trace(p,sun,2) == 0, "sky blocked sun");
    sky = false;
}
} // namespace

int main() {
    receiverContract();
    for (int quality : {1,2}) for (int cascades : {1,2})
        for (auto size : {ivec2(1920,1080), ivec2(1536,864)}) review(size,quality,cascades);
    for (int quality : {1,2}) {
        planes(quality);
        for (auto size : {ivec2(1920,1080), ivec2(1536,864)})
            for (float radius : {.011f, .039f}) motion(quality, size, radius);
    }
    edges();
    for (int quality : {1,2}) for (auto size : {ivec2(1920,1080), ivec2(1536,864)})
        distant(size, quality);
    return 0;
}
