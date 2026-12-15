#version 450

layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 outColor;
layout(set = 0, binding = 0) uniform sampler2D scene;
layout(push_constant) uniform Sampling { float displayEncoded; float reserved; } settings;

// Contrast decisions use perceptual brightness even on sRGB swapchains,
// where the sampler has already linearized our scene. Filter in sampler space.
float luma(vec3 c) {
    float y = dot(c, vec3(0.299, 0.587, 0.114));
    return settings.displayEncoded > 0.5 ? y : sqrt(max(y, 0.0));
}

vec3 sampleAt(vec2 offset) {
    return textureLod(scene, uv + offset, 0.0).rgb;
}

void main() {
    vec2 texel = 1.0 / vec2(textureSize(scene, 0));
    vec4 center = textureLod(scene, uv, 0.0);
    float mid = luma(center.rgb);
    vec3 a = sampleAt(-texel);
    vec3 b = sampleAt(texel * vec2(1, -1));
    vec3 c = sampleAt(texel * vec2(-1, 1));
    vec3 d = sampleAt(texel);
    float nw = luma(a);
    float ne = luma(b);
    float sw = luma(c);
    float se = luma(d);
    float low = min(mid, min(min(nw, ne), min(sw, se)));
    float high = max(mid, max(max(nw, ne), max(sw, se)));
    if (high - low < max(0.03125, high * 0.125)) {
        // Restore low-contrast texture detail within the existing footprint.
        // Bound each channel by actual samples to prevent bright/dark ringing.
        vec3 lo = min(min(a, b), min(c, d));
        vec3 hi = max(max(a, b), max(c, d));
        vec3 detail = center.rgb - 0.25 * (a + b + c + d);
        vec3 sharpened = center.rgb + 0.42 * detail;
        outColor = vec4(clamp(sharpened, min(center.rgb, lo), max(center.rgb, hi)), center.a);
        return;
    }

    // Follow the local edge, limiting the span across corners and isolated
    // details. Reject a wider filter if it draws in an unrelated colour.
    vec2 tangent = vec2((sw + se) - (nw + ne), (nw + sw) - (ne + se));
    // A one-pixel feature against a uniform background has no edge tangent.
    // Spread only isolated impulses, preserving connected wires and trim.
    float cornerRange = max(max(nw, ne), max(sw, se)) - min(min(nw, ne), min(sw, se));
    if (cornerRange < 0.25 * (high - low)) {
        vec3 sides = 0.25 * (sampleAt(vec2(texel.x, 0)) + sampleAt(vec2(-texel.x, 0))
            + sampleAt(vec2(0, texel.y)) + sampleAt(vec2(0, -texel.y)));
        float isolation = abs(luma(sides) - mid) / (high - low);
        outColor = vec4(mix(center.rgb, sides, 0.48 * smoothstep(0.52, 0.96, isolation)), center.a);
        return;
    }
    float noiseFloor = max((nw + ne + sw + se) * 0.03125, 1.0 / 128.0);
    float scale = min(abs(tangent.x), abs(tangent.y)) + noiseFloor;
    vec2 span = texel * clamp(tangent / scale, vec2(-8.0), vec2(8.0));
    vec3 inner = 0.5 * (sampleAt(-span / 6.0) + sampleAt(span / 6.0));
    vec3 wide = inner * 0.5 + 0.25 * (sampleAt(-span * 0.5) + sampleAt(span * 0.5));
    float result = luma(wide);
    outColor = vec4(result < low || result > high ? inner : wide, center.a);
}
