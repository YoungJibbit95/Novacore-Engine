#version 450
#extension GL_GOOGLE_include_directive : require
#include "photometry.glsl"
layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 outColor;
layout(set = 0, binding = 0) uniform sampler2D source;
layout(push_constant) uniform Settings { uint first; uint flags; } settings;

vec4 reduceSample(vec2 p) {
    vec4 c = textureLod(source, p, 0.0);
    if (settings.first == 0u) return c;
    vec3 linear = clamp(c.rgb, vec3(0.0), vec3(65504.0));
    vec3 emission = vec3(0.0);
    if ((settings.flags & 8u) != 0u)
        emission = extractedLight(linear, float(settings.flags >> 16u) / 1024.0);
    return vec4(emission, logLight(linear));
}

void main() {
    // Four bilinear taps implement separable [1 3 3 1]/8 at a 2:1 ratio.
    // Normalized coordinates also cover the last column of odd-sized inputs.
    vec2 d = 0.75 / vec2(textureSize(source, 0));
    vec2 e = vec2(d.x, -d.y);
    outColor = 0.25 * (reduceSample(uv + d) + reduceSample(uv - d)
                     + reduceSample(uv + e) + reduceSample(uv - e));
}
