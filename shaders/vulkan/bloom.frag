#version 450

layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 outColor;
layout(set = 0, binding = 0) uniform sampler2D sceneQuarter;
layout(push_constant) uniform BloomSettings { float strength; float threshold; } settings;

vec3 highlight(vec2 p) {
    vec3 color = texture(sceneQuarter, p).rgb;
    float peak = max(max(color.r, color.g), color.b);
    return color * smoothstep(settings.threshold, 1.0, peak);
}

void main() {
    vec2 stepUV = 2.0 / vec2(textureSize(sceneQuarter, 0));
    vec3 glow = vec3(0.0);
    for (int y = -1; y <= 1; ++y) {
        for (int x = -1; x <= 1; ++x) {
            float weight = (x == 0 ? 2.0 : 1.0) * (y == 0 ? 2.0 : 1.0);
            glow += weight * highlight(uv + vec2(x, y) * stepUV);
        }
    }
    // Fixed-function additive blending preserves the world beneath the halo.
    outColor = vec4(glow * (settings.strength / 16.0), 0.0);
}
