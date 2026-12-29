// Execute production GLSL with the WorldHistory texture fixture. Its high
// contrast cross lets stale light survive ordinary neighbourhood clipping.
#include "contact.inc"

namespace {
void checkResponse() {
    const vec3 base{1.8f, .8f, .3f}, sun{1.6f, .4f, .21f};
    for (int quality : {0, 1, 2}) {
        for (float reach : {-.1f, 0.f, .2f, .8f, 1.f, 1.1f}) {
            float previous = 0.f;
            for (int i = -1; i <= 101; ++i) {
                const float hit = i * .01f;
                const float a = contactResponse(hit, .5f, reach, quality);
                require(a >= previous && a <= .2f, "coverage not monotone or over budget");
                require(all(base * a <= sun * .4f), "darkened indirect light");
                require(contactResponse(hit, 0.f, reach, quality) == 0.f, "double shadow");
                if (!quality || reach <= 0.f || hit <= 0.f)
                    require(a == 0.f, "inactive contact changed the receiver");
                previous = a;
            }
            if (quality) require(abs(previous - .2f * clamp(reach, 0.f, 1.f)) < 1.e-6f,
                                 "quality or reach changed full coverage");
        }
    }
    require(contactHistoryWeight(vec3(0.f), vec3(0.f), 0.f, 0.f) == 1.f, "black is unstable");
    require(contactHistoryWeight(vec3(.8f, .4f, .2f), vec3(.2f, .4f, .8f), .1f, .5f) == 1.f,
            "changed history on a chroma-only edge");
    for (float a : {0.f, .2f}) {
        float last = 1.f;
        for (int i = 0; i <= 100; ++i) {
            const vec3 old = vec3(.8f + (a > 0.f ? 1.f : -1.f) * i * .002f);
            const float weight = contactHistoryWeight(vec3(.8f), old, a, .5f);
            require(weight >= 0.f && weight <= last && last - weight < .1f,
                    "non-monotone or abrupt transition");
            last = weight;
        }
        require(last == 0.f, "failed to release large change");
    }
    for (float intensity : {.01f, .1f, 1.f, 16.f, 65000.f}) {
        const vec3 lit = base * (intensity / base.x);
        const vec3 shaded = .8f * lit;
        require(contactHistoryWeight(lit, shaded, 0.f, .5f) == 0.f, "stale coloured shadow");
        require(contactHistoryWeight(shaded, lit, .2f, .5f) == 0.f, "stale coloured direct");
        require(contactHistoryWeight(shaded, lit, 0.f, 0.f) == 0.f, "stale shadow-map light");
        require(contactHistoryWeight(lit, lit * .98f, 0.f, 0.f) == 1.f, "lost stable shading");
    }
}

float resolve(float now, float old, float depth, bool still, unsigned phase, bool compare = false) {
    prior = vec4(vec3(old), depth);
    for (auto& tap : taps) tap = prior;
    frame.sampling.w = float(phase);
    if (still) return compare ? control::resolveStationary(center, vec3(now), 20.f).r :
                                candidate::resolveStationary(center, vec3(now), 20.f).r;
    const vec2 texel = 1.f / vec2(size);
    const vec2 uv = (vec2(center) + .5f) * texel;
    const vec2 oldUv = uv + (control::sampleMotion(float(phase)) + vec2(2.f, -1.f)) * texel;
    frame.previousClipFromView.clip = vec4((2.f * oldUv.x - 1.f) * 20.f,
                                           (2.f * oldUv.y - 1.f) * 20.f, 19.f, 20.f);
    return compare ? control::resolveHistory(center, uv, texel, vec3(0.f, 0.f, 20.f), vec3(now)).r :
                     candidate::resolveHistory(center, uv, texel, vec3(0.f, 0.f, 20.f), vec3(now)).r;
}

void checkChanges(bool still) {
    struct Step { float old, source, share, hit; };
    const Step steps[] = {
        {.8f, .8f, .5f, 1.f},  // blocker enters at unchanged surface depth
        {.64f, .8f, .5f, 0.f}, // blocker leaves
        {.64f, .4f, 0.f, 0.f}, // shadow map takes over
        {.4f, .8f, .5f, 1.f},  // sun returns with contact still present
    };
    float errorBefore = 0.f, errorAfter = 0.f;
    for (const Step& step : steps) {
        const float a = contactResponse(step.hit, step.share, 1.f, 2);
        const float now = step.source * (1.f - a);
        candidate::contactAttenuation = a;
        candidate::contactShare = step.share;
        for (unsigned phase = 0; phase < 8; ++phase) {
            const float control = resolve(now, step.old, 20.f, still, phase, true);
            const float candidate = resolve(now, step.old, 20.f, still, phase);
            require(abs(control - now) > .10f, "control no longer reproduces stale light");
            require(abs(candidate - now) < 1.e-6f, "stale light remained after change");
            errorBefore += abs(control - now);
            errorAfter += abs(candidate - now);
        }
    }
    require(resolve(.8f, .79f, 10.f, still, 0) == .8f, "reused a different layer");
    frame.sampling.z = 0.f;
    require(resolve(.8f, .79f, 20.f, still, 0) == .8f, "reused a reset camera");
    frame.sampling.z = .9f;
    std::printf("still=%d, 32 transitions mean first-frame error %.6f -> %.6f\n",
                int(still), errorBefore / 32.f, errorAfter / 32.f);
}

void checkJitter(bool still) {
    novacore::render::RenderFrameInfo info{};
    info.temporalResolve = info.camera3D.enabled = true;
    float last = .7f, first = 1.f, peak = 0.f, rawFirst = 1.f, rawPeak = 0.f;
    for (unsigned i = 0; i < 128; ++i) {
        // A shallow coverage gradient sampled with the actual Halton cycle.
        const auto jitter = novacore::render::detail::historyParams(info, {}, 1920, 1080, i).sampling;
        const float hit = .5f + .08f * (1920.f * jitter[0] + 1080.f * jitter[1]);
        const float a = contactResponse(hit, .625f, 1.f, 1);
        candidate::contactAttenuation = a;
        candidate::contactShare = .625f;
        const float now = .8f * (1.f - a);
        require(contactHistoryWeight(vec3(now), vec3(last), a, .625f) == 1.f,
                "reduced history on subpixel coverage jitter");
        last = resolve(now, last, 20.f, still, i % 8);
        if (i < 64) continue;
        rawFirst = min(rawFirst, now);
        rawPeak = max(rawPeak, now);
        first = min(first, last);
        peak = max(peak, last);
    }
    require(rawPeak - rawFirst > .02f && peak - first < .20f * (rawPeak - rawFirst),
            "insufficient temporal smoothing");
    std::printf("still=%d, 64 settled samples, raw span %.6f, resolved span %.6f\n",
                int(still), rawPeak - rawFirst, peak - first);
}
} // namespace

int main() {
    checkResponse();
    for (bool still : {true, false}) {
        checkChanges(still);
        checkJitter(still);
    }
}
