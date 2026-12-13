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
    float nw = luma(sampleAt(-texel));
    float ne = luma(sampleAt(texel * vec2(1, -1)));
    float sw = luma(sampleAt(texel * vec2(-1, 1)));
    float se = luma(sampleAt(texel));
    float low = min(mid, min(min(nw, ne), min(sw, se)));
    float high = max(mid, max(max(nw, ne), max(sw, se)));
    if (high - low < max(0.03125, high * 0.125)) {
        outColor = center;
        return;
    }

    // Follow the local edge, limiting the span across corners and isolated
    // details. Reject a wider filter if it draws in an unrelated colour.
    vec2 tangent = vec2((sw + se) - (nw + ne), (nw + sw) - (ne + se));
    float noiseFloor = max((nw + ne + sw + se) * 0.03125, 1.0 / 128.0);
    float scale = min(abs(tangent.x), abs(tangent.y)) + noiseFloor;
    vec2 span = texel * clamp(tangent / scale, vec2(-8.0), vec2(8.0));
    vec3 inner = 0.5 * (sampleAt(-span / 6.0) + sampleAt(span / 6.0));
    vec3 wide = inner * 0.5 + 0.25 * (sampleAt(-span * 0.5) + sampleAt(span * 0.5));
    float result = luma(wide);
    outColor = vec4(result < low || result > high ? inner : wide, center.a);
}
