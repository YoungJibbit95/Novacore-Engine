#version 450
layout(early_fragment_tests) in;
layout(location = 0) in vec4 previousClip;
layout(location = 1) flat in uint flags;
layout(binding = 0) uniform sampler2D scene;
layout(binding = 1) uniform sampler2D prior;
layout(location = 0) out vec4 result;

// The alpha channel remains representable in RGBA16F. Zero denotes missing
// correspondence. Skip the entire exponent containing -1 (the sky sentinel).
float poseBucket(float z) {
    return (log2(max(z, 0.00001)) + 6.0) * 78.0;
}
float poseStamp(uint owner, float z) {
    float depth = poseBucket(z);
    if (owner == 0u || owner == 15u || !(depth >= 0.0 && depth < 1024.0)) return 0.0;
    return unpackHalf2x16(0x8000u | (owner << 10u) | uint(depth)).x;
}
bool poseMatch(float stamp, uint owner, float expected) {
    uint bits = packHalf2x16(vec2(stamp, 0.0)) & 65535u;
    return owner != 0u && owner != 15u && (bits >> 10u) == (32u | owner)
        && abs(float(bits & 1023u) + 0.5 - expected) <= 1.0;
}
float poseWeight(float coverage, float speed, float contrast) {
    return 0.82 * smoothstep(0.65, 0.97, coverage) *
        (1.0 - smoothstep(3.0, 40.0, speed)) * (1.0 - smoothstep(0.15, 0.72, contrast));
}

vec2 sampleMotion(uint phase) {
    if (phase == 0u) return vec2(-7.0 / 16.0, 5.0 / 9.0);
    float dx = phase == 1u ? 0.25 : (phase == 3u ? 0.625 :
               (phase == 5u ? 0.25 : (phase == 7u ? 0.8125 : -0.5)));
    return vec2(dx, phase == 2u || phase == 5u ? 5.0 / 9.0 : -3.0 / 9.0);
}

void main() {
    bool show = (flags & 1024u) != 0u;
    bool weapon = (flags & 2048u) != 0u;
    uint debug = show ? flags >> 16u : 0u;
    uint owner = flags & 31u, last = (flags >> 5u) & 31u;
    ivec2 pixel = ivec2(gl_FragCoord.xy);
    vec4 current = texelFetch(scene, pixel, 0);
    float z = 1.0 / gl_FragCoord.w;
    float stamp = poseStamp(owner, z);
    // Depth equality alone cannot disambiguate a coincident static surface.
    // Verify the HDR marker on resolve and our own stamp on presentation.
    if (current.a != (show ? stamp : (weapon ? -1.0 : 0.0))) discard;
    result = vec4(current.rgb, show ? 1.0 : stamp);
    if (show && debug == 0u) return;
    if (debug == 4u) {
        result.rgb = weapon ? vec3(0.68,0.22,1.0) : vec3(0.12,0.95,0.82);
        return;
    }
    if (last == 0u || stamp == 0.0) {
        if (debug > 0u) result.rgb = vec3(1.0,0.04,0.52);
        return;
    }
    if (debug > 0u) result.rgb = vec3(0.1,0.19,0.4);
    if (!(previousClip.w > 0.0 && previousClip.z >= 0.0 && previousClip.z <= previousClip.w)) return;
    ivec2 size = textureSize(scene, 0);
    vec2 grid = (previousClip.xy / previousClip.w * 0.5 + 0.5) * vec2(size) - 0.5;
    if (!(all(greaterThanEqual(grid, vec2(0.0))) && all(lessThan(grid, vec2(size - 1))))) return;
    vec2 motion = grid - vec2(pixel) - sampleMotion((flags >> 12u) & 7u);
    float speed = length(motion);
    if (debug == 1u) {
        result.rgb = clamp(vec3(0.5 + motion / 48.0, speed / 24.0), 0.0, 1.0);
        return;
    }
    if (speed >= 40.0) {
        if (debug > 0u) result.rgb = vec3(0.98,0.8,0.0);
        return;
    }

    // Reject each contributor before interpolation. A near and a far sheet
    // must not masquerade as the expected owner at their average depth.
    vec3 old = vec3(0.0);
    float coverage = 0.0;
    float expected = poseBucket(previousClip.w);
    vec2 f = fract(grid);
    for (int i = 0; i < 4; ++i) {
        ivec2 o = ivec2(i & 1, i >> 1);
        vec4 tap = texelFetch(prior, ivec2(grid) + o, 0);
        if (!poseMatch(tap.a, last, expected) || any(isnan(tap.rgb)) || any(isinf(tap.rgb))) continue;
        vec2 a = mix(1.0 - f, f, vec2(o));
        old += tap.rgb * (a.x * a.y);
        coverage += a.x * a.y;
    }
    if (debug == 2u) {
        result.rgb = coverage <= 0.65 ? vec3(1.0,0.05,0.0) :
                     coverage < 0.999 ? vec3(1.0,0.62,0.0) : vec3(0.01);
        return;
    }
    if (coverage <= 0.65) {
        if (debug > 0u) result.rgb = vec3(1.0,0.05,0.0);
        return;
    }
    old /= coverage;
    vec3 delta = abs(old - current.rgb);
    float contrast = max(delta.r,max(delta.g,delta.b)) /
                     (0.08 + max(current.r,max(current.g,current.b)));
    float weight = poseWeight(coverage, speed, contrast);
    if (debug > 0u) {
        result.rgb = vec3(1.0 - weight, weight, 0.02);
        return;
    }
    // A small bounded response remains in flat areas. Current illumination,
    // muzzle flashes and newly exposed bright edges release immediately.
    vec3 room = vec3(0.025) + current.rgb * 0.22;
    result.rgb += clamp(old - current.rgb, -room, room) * weight;
}
