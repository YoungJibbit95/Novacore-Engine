#version 450
#ifdef NOVACORE_HDR_COMPOSITE
#extension GL_GOOGLE_include_directive : require
#include "photometry.glsl"
layout(set = 0, binding = 1) uniform sampler2D glow2;
layout(set = 0, binding = 2) uniform sampler2D glow4;
layout(set = 0, binding = 3) uniform sampler2D glow8;
layout(set = 0, binding = 4) uniform sampler2D glow16;
layout(set = 0, binding = 5) uniform sampler2D glow32;
layout(set = 0, binding = 6) uniform sampler2D exposure;

vec3 broadBloom(vec2 p) {
    // Fuse reconstruction with display output, avoiding a second pyramid.
    return 0.32 * textureLod(glow2, p, 0.0).rgb
         + 0.25 * textureLod(glow4, p, 0.0).rgb
         + 0.20 * textureLod(glow8, p, 0.0).rgb
         + 0.14 * textureLod(glow16, p, 0.0).rgb
         + 0.09 * textureLod(glow32, p, 0.0).rgb;
}
#endif

layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 outColor;
layout(set = 0, binding = 0) uniform sampler2D world;
layout(push_constant) uniform Settings { uint encodeSrgb; uint flags; } settings;

// Contrast-adaptive detail recovery in scene-linear light. Keep one
// gain for all channels so fine coloured trim keeps its hue. A directional
// low-pass uses the smoother axis beside a silhouette. Clamp against actual
// neighbours before bloom so a bright window cannot light adjacent walls.
vec3 recoverDetail(vec3 base, vec3 center, vec3 l, vec3 r, vec3 t, vec3 b, float level) {
    const vec3 y = vec3(0.2126, 0.7152, 0.0722);
    float mid = dot(center, y);
    vec4 taps = vec4(dot(l, y), dot(r, y), dot(t, y), dot(b, y));
    float low = min(min(taps.x, taps.y), min(taps.z, taps.w));
    float high = max(max(taps.x, taps.y), max(taps.z, taps.w));
    float floorLight = 0.003 + mid * 0.025;
    vec4 offset = abs(taps - mid);
    vec2 spread = max(offset.xz, offset.yw);
    vec2 weights = 1.0 / (spread + floorLight);
    float surround = dot(weights, taps.xz + taps.yw) / (2.0 * (weights.x + weights.y));
    float contrast = (max(high, mid) - min(low, mid)) / (high + mid + 0.01);
    float gain = level * (1.0 - smoothstep(0.18, 0.58, contrast));
    float detail = mid - surround;
    // Ignore nearly flat compression noise. Limit small highlights without
    // creating black outlines or exaggerating subpixel leaves in motion.
    float correction = sign(detail) * max(0.0, abs(detail) - floorLight * 0.16);
    float delta = clamp(gain * correction, -mid * 0.14, mid * 0.14);
    delta = clamp(delta, min(0.0, low - mid), max(0.0, high - mid));
    return base * (1.0 + delta / max(0.004, mid));
}

vec3 nativeWorld(float level) {
    vec3 center = texelFetch(world, ivec2(gl_FragCoord.xy), 0).rgb;
    if (level <= 0.0) return center;
    vec2 stepUv = 1.0 / vec2(textureSize(world, 0));
    return recoverDetail(center, center,
        textureLod(world, uv - vec2(stepUv.x, 0), 0.0).rgb,
        textureLod(world, uv + vec2(stepUv.x, 0), 0.0).rgb,
        textureLod(world, uv - vec2(0, stepUv.y), 0.0).rgb,
        textureLod(world, uv + vec2(0, stepUv.y), 0.0).rgb, level);
}

// Reduced Catmull-Rom. Merge the central weights into one filtered fetch
// on each axis, omit four tiny corner lobes and renormalize for unit gain.
vec3 upscaleWorld(vec2 coords, float level) {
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
    result = clamp(result, center * 0.82, center * 1.18);
    // Recover fine contrast after temporal accumulation and 0.8x rendering.
    // Four cardinal samples bound the correction to the local dynamic range,
    // avoiding bright/dark halos on silhouettes and HDR emissive surfaces.
    vec2 texel = 1.0 / size;
    vec3 l = textureLod(world, coords - vec2(texel.x, 0), 0.0).rgb;
    vec3 r = textureLod(world, coords + vec2(texel.x, 0), 0.0).rgb;
    vec3 t = textureLod(world, coords - vec2(0, texel.y), 0.0).rgb;
    vec3 b = textureLod(world, coords + vec2(0, texel.y), 0.0).rgb;
    vec3 localMin = min(center, min(min(l, r), min(t, b)));
    vec3 localMax = max(center, max(max(l, r), max(t, b)));
    if (level > 0.0) result = recoverDetail(result, center, l, r, t, b, level);
    return clamp(result, localMin, localMax);
}

float peakRadiance(vec3 color) { return max(max(color.r, color.g), color.b); }

vec3 bloomHighlight(vec3 radiance, float threshold) {
    float peak = peakRadiance(radiance);
    float knee = max(0.0001, 0.25 * threshold);
    float soft = clamp(peak - threshold + knee, 0.0, 2.0 * knee);
    float excess = max(peak - threshold, soft * soft / (4.0 * knee));
    return radiance * (excess / max(peak, 0.0001));
}

vec3 bloomTap(vec2 coords, float threshold) {
    return bloomHighlight(textureLod(world, coords, 0.0).rgb, threshold);
}

// A 5x5 footprint with a narrow core and longer tails. The bilinear
// weights on each side split 5:3 between the first and second neighbours.
// Preserve the centre weight and total energy at the same eight reads.
vec3 worldBloom(vec2 coords, vec3 center, float threshold) {
    vec2 d = 1.375 / vec2(textureSize(world, 0));
    vec3 axial = bloomTap(coords + vec2(d.x, 0), threshold) + bloomTap(coords - vec2(d.x, 0), threshold)
               + bloomTap(coords + vec2(0, d.y), threshold) + bloomTap(coords - vec2(0, d.y), threshold);
    vec3 diagonal = bloomTap(coords + d, threshold) + bloomTap(coords - d, threshold)
                  + bloomTap(coords + vec2(d.x, -d.y), threshold) + bloomTap(coords + vec2(-d.x, d.y), threshold);
    return (36.0 * bloomHighlight(center, threshold) + 30.0 * axial + 25.0 * diagonal) / 256.0;
}

vec3 filmicDisplay(vec3 color) {
    vec3 mapped = color * (1.46 * color + 0.37) / (color * (1.46 * color + 0.98) + 0.54);
    // Independent shoulders drive orange fire and blue signs toward white.
    // Retain some scene chromaticity above diffuse white. The neutral ramp,
    // black and the brightest channel retain their original calibration.
    float peak = peakRadiance(color);
    // Compress the colour along the original hue line in the shoulder.
    // Preserve the lowest channel as a mix of the film curve and the
    // scene-linear chroma. In particular orange cannot drift to yellow.
    float base = min(color.r, min(color.g, color.b));
    float high = peakRadiance(mapped);
    float low = mix(min(mapped.r, min(mapped.g, mapped.b)), base * high / max(peak, 0.0001), 0.45);
    vec3 shoulder = high - (peak - color) * ((high - low) / max(peak - base, 0.0001));
    return mix(mapped, shoulder, smoothstep(1.0, 4.0, peak));
}

void main() {
    float level = float((settings.encodeSrgb >> 8u) & 255u) / 255.0;
    vec3 color = (settings.flags & 2u) != 0u ? upscaleWorld(uv, level) : nativeWorld(level);
    color = clamp(color, vec3(0.0), vec3(65504.0));
    if ((settings.flags & 1u) == 0u) {
        float gain = float((settings.flags >> 4u) & 4095u) / 4095.0;
#ifdef NOVACORE_HDR_COMPOSITE
        if ((settings.flags & 8u) != 0u)
            color = scatterLight(color, broadBloom(uv), gain, float(settings.flags >> 16u) / 1024.0);
        else
#endif
        if (gain > 0.0) color += gain * worldBloom(uv, color, float(settings.flags >> 16u) / 1024.0);
#ifdef NOVACORE_HDR_COMPOSITE
        if ((settings.flags & 4u) != 0u) color *= texelFetch(exposure, ivec2(0), 0).g;
#endif
        color = filmicDisplay(color);
    }
    if ((settings.encodeSrgb & 1u) != 0u) {
        color = mix(1.055 * pow(color, vec3(1.0 / 2.4)) - 0.055,
                    12.92 * color, lessThanEqual(color, vec3(0.0031308)));
    }
    outColor = vec4(color, 1.0);
}
