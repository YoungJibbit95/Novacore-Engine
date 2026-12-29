// Included by sun_contacts.cpp to use the same gather, receiver and geometry oracle.
namespace cover {
#define NOVACORE_SHADOW_RECEIVER_CONTACT 0
#define NOVACORE_SHADOW_LOCAL_PENUMBRA 0
#define MESH_RECEIVER_COVER 1
#include "shadow.inc"
#undef MESH_RECEIVER_COVER
#undef NOVACORE_SHADOW_LOCAL_PENUMBRA
#undef NOVACORE_SHADOW_RECEIVER_CONTACT
}

detail::DirectionalShadowCamera setupPair(int size, vec3 sun, vec3 eye) {
    setup(size, 60.f, sun, eye);
    auto nearLight = detail::nearShadowCamera(light, toMath(eye), size);
    if (!nearLight) std::abort();
    detail::DirectionalShadowUniforms u{};
    detail::setNearShadow(u, light, *nearLight);
    shadow.cascade = toVec(u.cascade);
    nearDepths = depths;
    return *nearLight;
}

void checkSplit() {
    float worst = 0.f;
    for (int size : {256, 512, 1024, 2048})
    for (vec3 sun : {axial, afternoon, vec3{1.f, .06f, .1f}}) {
        setupPair(size, sun, park);
        const vec3 normal = toVec(light.towardSun);
        const float split = shadow.cascade.w;
        const vec4 cascade = shadow.cascade;
        depths.pattern = Pattern::Clear;
        nearDepths.pattern = Pattern::Solid;
        for (vec3 direction : {toVec(light.right), toVec(light.up), normal, normalize(vec3{.5f,-.2f,.8f})}) {
            float previous = 0.f;
            for (int i = 0; i <= 1024; ++i) {
                const float f = .7f + .4f * float(i) / 1024.f;
                const vec3 p = park + direction * (f * split);
                nearGathers = 0;
                // A world-space addition at park coordinates can round a
                // boundary sample to either side. Use the actual radius.
                const float d = length(p - park);
                const float v = shade(Mode::Control, p, normal, d > .8f * split && d < split ? 8 : 4);
                check(nearGathers == (d < split ? 4 : 0), "unexpected cascade sampler");
                const float t = clamp((f - .8f) * 5.f, 0.f, 1.f);
                worst = max(worst, abs(v - t * t * (3.f - 2.f * t)));
                check(v >= previous && v - previous < .003f, "discontinuous radial transition");
                previous = v;
            }
        }
        shadow.cascade = {};
        check(shade(Mode::Control, park, normal) == 1.f, "single-map control substituted near depth");
        shadow.cascade = cascade;
        shadow.parameters.w = 0;
        check(shade(Mode::Control, park, normal, 0) == 1.f, "disabled cascades sampled");
    }
    check(worst < 1e-5f, "radial blend disagrees across directions");
    std::printf("radial split (4 resolutions x 3 suns x 4 rays x 1025 steps), max error %.8g\n", worst);
}

void checkDetailAndSnaps() {
    // Same world-space edge at the origin on both grids. The receiver
    // resolves the transition four times faster in the near field.
    const auto nearLight = setupPair(2048, axial, origin);
    const vec3 axis = toVec(light.right);
    const float h = nearLight.texelWorldSize;
    const vec4 cascade = shadow.cascade;
    depths.pattern = nearDepths.pattern = Pattern::Line;
    for (Mode mode : modes) {
        float delta[2]{};
        for (int pair = 0; pair <= 1; ++pair) {
            shadow.cascade = pair ? cascade : vec4(0);
            delta[pair] = shade(mode, origin, axial) - shade(mode, axis * (.5f * h), axial);
        }
        check(delta[1] > .49f && abs(delta[1] / delta[0] - 4.f) < .001f, "near edge resolution");
    }
    float worst = 0;
    for (int i = -256; i <= 256; ++i) {
        const auto eye = axis * (h * float(i) / 16.f) + toVec(light.up) * (h * .7f);
        const auto nearCamera = setupPair(2048, axial, eye);
        nearDepths.pattern = Pattern::Line;
        nearDepths.lineOffset = -int(std::round(dot(axis, toVec(nearCamera.center)) / h));
        for (Mode mode : modes) {
            const float v = shade(mode, axis * (.75f * h), axial);
            worst = max(worst, abs(v - .25f));
        }
    }
    check(worst < .001f, "near edge drift at independent snap boundaries");
    std::printf("near edge resolution 4x, 513 camera positions, max drift %.8g\n", worst);
}

void checkCoverAndPenumbra() {
    setupPair(2048, axial, origin);
    const vec3 axis = toVec(light.right);
    const float h = light.texelWorldSize;
    // Same blocker clearance in metres on the two grids. The direct and
    // sky estimates must use the same split, also when the depths disagree.
    depths.pattern = nearDepths.pattern = Pattern::Plane;
    depths.z0 = nearDepths.z0 = .5;
    shadow.parameters.xy = vec2(0);
    for (float nearGap : {0.f, .25f}) for (float farGap : {0.f, .25f}) {
        depths.gap = farGap / (4. * light.radius);
        nearDepths.gap = nearGap / (4. * light.radius);
        for (float f : {.5f, .85f, .9f, .95f, 1.1f}) {
            const vec3 p = axis * (f * shadow.cascade.w);
            float sky = -1.f;
            gathers = 0;
            const float v = cover::directionalVisibility(p, axial, sky);
            checked(v, f > .8f && f < 1.f ? 8 : 4);
            const float occ = mix(float(nearGap > 0), float(farGap > 0), smoothstep(.8f, 1.f, f));
            check(abs(v - (1.f - occ)) < 2e-6f && abs(sky - occ * 25.f / 36.f) < 3e-5f,
                  "cover disagrees with gap in metres or cascade weight");
        }
    }
    depths.pattern = nearDepths.pattern = Pattern::Line;
    depths.lineDepth = .5f - .75f / shadow.toward_sun.w;
    nearDepths.lineDepth = .5f - .75f / (4.f * shadow.toward_sun.w);
    for (Mode mode : modes) {
        const float v = shade(mode, axis * (.125f * h), axial);
        const vec4 saved = shadow.cascade;
        shadow.cascade = {};
        const float single = shade(mode, axis * (.5f * h), axial);
        shadow.cascade = saved;
        check(abs(v - single) < 2e-5f && abs(v - 1.f / 3.f) < 2e-5f, "penumbra scale in texels");
    }
}

void checkCascadePlanes() {
    int count = 0;
    float worst = 0, singleWorst = 0;
    for (int size : {256, 512, 1024, 2048})
    for (float height : {.06f, .12f, .25f, .5f})
    for (bool d16 : {false, true}) {
        const vec3 sun = normalize(vec3{.8f, height, .6f});
        const vec3 normal{0,1,0};
        const auto nearLight = setupPair(size, sun, park);
        const vec4 cascade = shadow.cascade;
        for (float radius : {0.f, .9f, 1.1f})
        for (int step = 0; step < 128; ++step) {
            const vec3 point = park + toVec(light.right) * (radius * cascade.w)
                             + toVec(light.up) * (step * light.texelWorldSize / 128.f);
            plane(point, normal, d16, true);
            nearDepths = depths;
            const vec3 delta = point - toVec(nearLight.center);
            nearDepths.x0 = .5 * (size - 1) + project(delta, toVec(light.right)) / nearLight.texelWorldSize;
            nearDepths.y0 = .5 * (size - 1) - project(delta, toVec(light.up)) / nearLight.texelWorldSize;
            nearDepths.dx *= .25;
            nearDepths.dy *= .25;
            nearDepths.casterBias = .65 * std::abs(nearDepths.dy) + 1.25 * (d16 ? 1. / 65535. : 1. / 16777216.);
            for (Mode mode : modes) {
                shadow.cascade = {};
                singleWorst = max(singleWorst, 1.f - shade(mode, point, normal));
                shadow.cascade = cascade;
                const float v = shade(mode, point, normal, radius == .9f ? 8 : 4);
                worst = max(worst, 1.f - v);
                ++count;
            }
        }
    }
    std::printf("%d grazing receiver samples, peak self shadow single %.8g cascades %.8g\n",
                count, singleWorst, worst);
    check(singleWorst > .1f && worst < 1e-4f, "grazing plane self shadow");
}

void checkCascades() {
    checkSplit();
    checkDetailAndSnaps();
    checkCoverAndPenumbra();
    checkCascadePlanes();
}
