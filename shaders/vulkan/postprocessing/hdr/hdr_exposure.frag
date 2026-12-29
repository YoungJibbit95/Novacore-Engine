#version 450
#extension GL_GOOGLE_include_directive : require
#include "photometry.glsl"
layout(location = 0) out vec4 outColor;
layout(set = 0, binding = 0) uniform sampler2D reduced;
layout(set = 0, binding = 1) uniform sampler2D previous;
layout(push_constant) uniform Settings { float seconds; uint unused; } settings;

void main() {
    // A fixed stratified meter, evaluated once per frame. The input alpha
    // is an average of bounded log luminance, independent of bloom gain.
    float sum = 0.0, total = 0.0;
    for (int j = 0; j < 9; ++j) {
        for (int i = 0; i < 16; ++i) {
            vec2 p = (vec2(i, j) + 0.5) / vec2(16.0, 9.0);
            vec2 offset = p - 0.5;
            float w = 1.0 / (1.0 + 8.0 * dot(offset, offset));
            sum += w * textureLod(reduced, p, 0.0).a;
            total += w;
        }
    }
    float target = meterTarget(sum / total);
    vec3 prior = settings.seconds < 0.0 ? vec3(0.0) : texelFetch(previous, ivec2(0), 0).rgb;
    float ev = approachEv(prior.r + prior.b, target, settings.seconds);
    // At 165+ Hz a single half-float would quantize small EV steps to zero
    // before reaching the dead band. Keep the residual in the spare channel.
    float coarse = floor(ev * 64.0) / 64.0;
    outColor = vec4(coarse, exp2(ev), ev - coarse, 1.0);
}
