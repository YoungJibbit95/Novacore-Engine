#ifndef NOVACORE_SOLAR_ATMOSPHERE
#define NOVACORE_SOLAR_ATMOSPHERE
#include "daylight_transport.glsl"

#ifndef NOVACORE_REFERENCE_LOOK
#define NOVACORE_REFERENCE_LOOK 1
#endif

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

// Shared curved layer for free camera rays, reflected rays and light rays.
// Coordinates are in 64-cell tiles, world height is relative to the deck.
vec3 cloudOrigin(vec3 position, float referenceHeight) {
    return vec3(position.xz * 0.00265, clamp(1.0 - (position.y - referenceHeight) * 0.001, 0.0, 1.0));
}

vec2 cloudDomain(vec3 origin, vec3 ray, float seconds) {
    return origin.xy + ray.xz * (2.65 * origin.z / (ray.y + 0.16))
        + vec2(7.4, 18.2) - seconds * vec2(0.0625, 0.03125);
}

vec3 projectedSkyScatter(vec3 background, vec3 ray, vec3 sun, vec3 tint, vec4 atmosphere,
                         float roughness, bool dynamicSky, vec3 origin, vec3 horizon, vec3 zenith, vec3 solar) {
    float alignment = clamp(dot(ray, sun), -1.0, 1.0);
    float lowSky = 1.0 - smoothstep(0.0, 0.65, abs(ray.y));
    float forwardLobe = 1.0 / (1.0 + (1.0 - alignment) * 9.0 + roughness * roughness * 3.0);
    vec3 scatter = tint * atmosphere.z * forwardLobe * (0.32 + 1.2 * lowSky);
#if NOVACORE_REFERENCE_LOOK
    // Keep the horizon, zenith, ground and solar core anchored. The clear
    // column between them is bluer away from the forward aerosol lobe.
    // Apply this to both the exposed IBL source and the visible linear sky.
    float day = smoothstep(0.0, 0.48, sun.y);
    float column = 4.0 * max(ray.y, 0.0) * (1.0 - ray.y);
    float clear = column * day * (1.0 - atmosphere.z) * (1.0 - forwardLobe);
    vec3 color = background * (1.0 + vec3(-0.57, -0.035, 0.34) * clear) + scatter * atmosphere.w;
#else
    vec3 color = background + scatter * atmosphere.w;
#endif
    if (dynamicSky) {
        // Rayleigh phase averages to one. The base gradient already includes
        // diffuse sky energy, so use a normalized redistribution here.
        float molecular = molecularPhase(alignment);
        float skyWeight = smoothstep(0.0, 0.25, ray.y) * smoothstep(0.0, 0.22, sun.y);
        float directionality = skyWeight * (1.0 - atmosphere.y) * (1.0 - roughness);
        color = background * mix(1.0, molecular, directionality) + scatter * atmosphere.w;
    }
#if NOVACORE_REFERENCE_LOOK
    float twilight = twilightWeight(sun.y);
    float arc = twilight * (1.0 - roughness) * (1.0 - 0.52 * atmosphere.y);
    // Narrow the warm band above the horizon. More haze smears it
    // upwards. The solar disc is a separate emitter, never part of IBL.
    float altitude = max(ray.y, 0.0);
    float slope = altitude * (12.0 - 8.0 * atmosphere.z);
    if (dynamicSky) color = mix(color, zenith * atmosphere.w, arc * (slope / (1.0 + slope)));
    color = twilightAir(color, alignment, ray.y, arc);
    color += solar;
#endif
    float cover = atmosphere.y * smoothstep(0.015, 0.20, ray.y);
    if (dynamicSky) cover *= smoothstep(0.0, 0.25, origin.z);
    if (cover <= 0.0) return color;

    // At high roughness the projected wind field is below the reflection
    // footprint. Blend into its mean instead of tracing high frequencies.
    float detail = 1.0 - smoothstep(0.07, 0.33, roughness);
#if NOVACORE_REFERENCE_LOOK
    // Density and density-weighted direct transport. Broad reflections
    // approach the layer means, without evaluating noise or a solar disc.
    float shift = dynamicSky ? cloudDeckShift(atmosphere.y) : 0.0;
    vec2 layer = vec2(0.385, 0.147) + shift * vec2(1.65, 0.34);
    float rim = 0.155;
#else
    float density = 0.37;
    float light = 0.53;
#endif
    if (detail > 0.0) {
        // A curved layer compresses toward the horizon. Integer octave
        // rotations keep the 2048-second wind cycle continuous at the seam.
        vec2 p = cloudDomain(origin, ray, atmosphere.x);
        const mat2 octave = mat2(2.0, 1.0, -1.0, 2.0);
        float base = skyNoise(p);
        float towardLight = skyNoise(p + sun.xz * 0.34);
        vec2 q = octave * p;
        float field = 0.52 * base + 0.26 * skyNoise(q);
        q = octave * q;
#if NOVACORE_REFERENCE_LOOK
        // The lower deck shares its large scales with cloudSunVisibility.
        // Reuse the two finer octaves for erosion and a thin upper veil.
        float wisps = 0.64 * skyNoise(q) + 0.36 * skyNoise(octave * q);
        float body = smoothstep(0.43, 0.67, field + 0.22 * wisps + shift);
        float veil = 0.21 * smoothstep(0.53, 0.79, wisps) * (1.0 - body);
        // One finite difference along the incident light approximates
        // shelter by neighbouring cloud. Thick columns shade their bases.
        float lit = clamp(0.90 + 1.65 * (base - towardLight) - 0.72 * body, 0.0, 1.0);
        layer = mix(layer, vec2(body + veil, body * lit + veil * 0.86), detail);
        rim = mix(rim, 4.0 * body * body * (1.0 - body) * (0.35 + lit), detail);
#else
        field += 0.14 * skyNoise(q) + 0.08 * skyNoise(octave * q);
        density = mix(density, smoothstep(0.42, 0.68, field), detail);
        light = mix(light, clamp(0.70 + (base - towardLight) * 1.8 - density * 0.35, 0.0, 1.0), detail);
#endif
    }

#if NOVACORE_REFERENCE_LOOK
    // Premultiplied scatter. Cool skylight survives in the shaded base.
    // Thin sun-facing edges inherit key chromaticity and redden at low sun.
    vec3 edgeTint = tint * mix(vec3(1.0, 0.68, 0.42), vec3(1.0, 1.06, 1.15), day);
    vec3 baseLight = dynamicSky ? mix(horizon, zenith, 0.65 * twilight) * 0.38 : vec3(0.18, 0.255, 0.37);
    vec3 cloud = baseLight * layer.x + tint * layer.y;
    cloud += edgeTint * (rim * (0.35 + 1.35 * forwardLobe));
    // Sunlit upper edges persist after the direct ground beam is lost.
    // The finite difference already suppresses the leeward side.
    if (dynamicSky) cloud += horizon * twilight * (0.4 * layer.y + rim * (0.55 + forwardLobe));
    float opacity = cloudOpacity(layer.x, cover, ray.y);
    return mix(color, cloud * (atmosphere.w / max(layer.x, 0.001)), opacity);
#else
    float rim = forwardLobe * (1.0 - density) * 1.35;
    vec3 baseLight = dynamicSky ? horizon * 0.38 : vec3(0.22, 0.26, 0.33);
    vec3 cloud = background * 0.40 + (baseLight + tint * (light + rim)) * atmosphere.w;
    return mix(color, cloud, density * cover);
#endif
}

#if defined(MATERIAL_ENVIRONMENT) && defined(NOVACORE_DAYLIGHT_FRAME)
// For daylight, the cube stores GGX-filtered weights for all three anchors.
// Evaluate the live radiance before cloud transport. The direct disc stays
// out of IBL because the BRDF already receives the directional light.
vec3 skyScatter(vec3 radiance, vec3 ray, vec3 sun, vec3 tint, vec4 atmosphere, float roughness) {
    bool dynamicSky = dynamicDaylight();
    vec3 origin = vec3(0.0, 0.0, 1.0);
    if (dynamicSky) {
        origin = cloudOrigin(v_world_position, material_frame.sky_ground.w);
        radiance = daylightRadiance(radiance, material_frame.sky_zenith.rgb,
                                   material_frame.sky_horizon.rgb, material_frame.sky_ground.rgb) * atmosphere.w;
    }
    return projectedSkyScatter(radiance, ray, sun, tint, atmosphere, roughness,
                               dynamicSky, origin, material_frame.sky_horizon.rgb,
                               material_frame.sky_zenith.rgb, vec3(0.0));
}
#endif
#endif
