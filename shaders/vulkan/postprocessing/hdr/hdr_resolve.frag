#version 450

layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 outColor;
layout(set = 0, binding = 0) uniform sampler2D world;
layout(push_constant) uniform Settings { uint encodeSrgb; uint flags; } settings;

// Reduced Catmull-Rom. Merge the central weights into one filtered fetch
// on each axis, omit four tiny corner lobes and renormalize for unit gain.
vec3 upscaleWorld(vec2 coords) {
    vec2 size = vec2(textureSize(world, 0));
    vec2 x = coords * size - 0.5;
    vec2 f = fract(x);
    vec2 base = floor(x) + 0.5;
    vec2 farLeft = -0.5 * f * (1.0 - f) * (1.0 - f);
    vec2 farRight = -0.5 * f * f * (1.0 - f);
    vec2 middle = 1.0 - farLeft - farRight;
    vec2 right = f * (0.5 + f * (2.0 - 1.5 * f));
    vec2 centerUv = (base + right / middle) / size;
    vec2 low = (base - 1.0) / size;
    vec2 high = (base + 2.0) / size;
    vec3 center = textureLod(world, centerUv, 0.0).rgb;
    vec3 row = textureLod(world, vec2(low.x, centerUv.y), 0.0).rgb * farLeft.x
             + textureLod(world, vec2(high.x, centerUv.y), 0.0).rgb * farRight.x;
    vec3 column = textureLod(world, vec2(centerUv.x, low.y), 0.0).rgb * farLeft.y
                + textureLod(world, vec2(centerUv.x, high.y), 0.0).rgb * farRight.y;
    float weight = middle.x + middle.y - middle.x * middle.y;
    vec3 result = (center * middle.x * middle.y + row * middle.y + column * middle.x) / weight;
    // Negative lobes near the sun or emissive pixels can black out adjacent
    // texels. Bound the correction relative to the positive central sample.
    return clamp(result, center * 0.82, center * 1.18);
}

void main() {
    vec3 color = (settings.flags & 2u) != 0u ? upscaleWorld(uv)
        : texelFetch(world, ivec2(gl_FragCoord.xy), 0).rgb;
    color = clamp(color, vec3(0.0), vec3(65504.0));
    if ((settings.flags & 1u) == 0u) {
        color = color / (color + vec3(1.0));
    }
    if (settings.encodeSrgb != 0u) {
        color = mix(1.055 * pow(color, vec3(1.0 / 2.4)) - 0.055,
                    12.92 * color, lessThanEqual(color, vec3(0.0031308)));
    }
    outColor = vec4(color, 1.0);
}
