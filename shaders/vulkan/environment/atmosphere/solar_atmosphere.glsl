#ifndef NOVACORE_SOLAR_ATMOSPHERE
#define NOVACORE_SOLAR_ATMOSPHERE

// World-space, tileable value noise. Four neighbouring lattice values in
// parallel, with a 64-cell period on both axes and no sampled textures.
float skyNoise(vec2 p) {
    ivec2 cell = ivec2(floor(p));
    uvec4 x = uvec4(cell.x + ivec4(0, 1, 0, 1)) & 63u;
    uvec4 y = uvec4(cell.y + ivec4(0, 0, 1, 1)) & 63u;
    uvec4 h = (x + y * 64u) * 0x9e3779b9u;
    h = (h ^ (h >> 16u)) * 0x7feb352du;
    vec4 values = vec4(h >> 8u) * (1.0 / 16777216.0);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    vec2 row = mix(values.xz, values.yw, f.x);
    return mix(row.x, row.y, f.y);
}

// Keep cloud highlights and the visible sun in the key light's chromaticity.
// The disc has its own exposure control. Direct GGX already accounts for it
// in reflected light, so only atmospheric scatter is added to the sky IBL.
vec3 solarTint(vec3 key) {
    return key / max(1.0, max(key.r, max(key.g, key.b)));
}

vec3 skyScatter(vec3 background, vec3 ray, vec3 sun, vec3 tint, vec4 atmosphere, float roughness) {
    float alignment = clamp(dot(ray, sun), -1.0, 1.0);
    float lowSky = 1.0 - smoothstep(0.0, 0.65, abs(ray.y));
    float forwardLobe = 1.0 / (1.0 + (1.0 - alignment) * 9.0 + roughness * roughness * 3.0);
    vec3 scatter = tint * atmosphere.z * forwardLobe * (0.32 + 1.2 * lowSky);
    vec3 color = background + scatter * atmosphere.w;
    float cover = atmosphere.y * smoothstep(0.015, 0.20, ray.y);
    if (cover <= 0.0) return color;

    // At high roughness the projected wind field is below the reflection
    // footprint. Blend into its mean instead of tracing high frequencies.
    float detail = 1.0 - smoothstep(0.07, 0.33, roughness);
    float density = 0.37;
    float light = 0.53;
    if (detail > 0.0) {
        // A curved layer compresses toward the horizon. Integer octave
        // rotations keep the 2048-second wind cycle continuous at the seam.
        vec2 p = ray.xz * (2.65 / (ray.y + 0.16)) + vec2(7.4, 18.2)
            - atmosphere.x * vec2(0.0625, 0.03125);
        const mat2 octave = mat2(2.0, 1.0, -1.0, 2.0);
        float base = skyNoise(p);
        float towardLight = skyNoise(p + sun.xz * 0.34);
        vec2 q = octave * p;
        float field = 0.52 * base + 0.26 * skyNoise(q);
        q = octave * q;
        field += 0.14 * skyNoise(q) + 0.08 * skyNoise(octave * q);
        density = mix(density, smoothstep(0.42, 0.68, field), detail);
        light = mix(light, clamp(0.70 + (base - towardLight) * 1.8 - density * 0.35, 0.0, 1.0), detail);
    }

    float rim = forwardLobe * (1.0 - density) * 1.35;
    vec3 cloud = background * 0.40 + (vec3(0.22, 0.26, 0.33) + tint * (light + rim)) * atmosphere.w;
    return mix(color, cloud, density * cover);
}
#endif
