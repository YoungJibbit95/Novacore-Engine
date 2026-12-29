#include "solar_atmosphere.glsl"
#include "fog_transport.glsl"

float driftingFog(vec3 origin, vec3 segment, float seconds) {
    // Advect low, slanted sheets through two points of the air column.
    // Integer multiples of the 64-cell period keep the solar clock's
    // 2048-second wrap invisible, even when playback is paused or scrubbed.
    vec3 nearAir = origin + segment * 0.29;
    vec3 farAir = origin + segment * 0.71;
    vec2 wind = seconds * vec2(0.0625, 0.03125);
    vec2 banks = nearAir.xz * vec2(0.27, 0.39) + nearAir.y * vec2(0.53, -0.81) - wind;
    float broad = skyNoise(banks);
    vec2 detail = farAir.xz * vec2(0.78, 1.13) + farAir.y * vec2(-1.6, 2.4) - 3.0 * wind;
    return fogDensityScale(broad, skyNoise(detail + broad * 1.7));
}

#ifdef DIRECTIONAL_SHADOW_RECEIVER
float fogShaftVisibility(vec3 direction, float start, float lengthInFog, float densityChange, float depth) {
    float radius = shadow.camera_position_distance.w;
    // This variant always binds the shadow map. parameters.w controls the
    // receiving surface only. Air in front of it uses the same visibility.
    if (radius <= start) return 1.0;
    float covered = min(lengthInFog, radius - start);
    float coverage = covered / lengthInFog;
    // The light projection is orthographic. Transform the ray once, then
    // step in shadow space. The receiver sphere fits within the map border.
    vec3 origin = material_frame.eye.xyz + direction * start;
    vec3 first = (shadow.light_view_projection * vec4(origin, 1.0)).xyz;
    vec3 delta = (shadow.light_view_projection * vec4(direction * covered, 0.0)).xyz;
    float blocked = 0.0;
    float total = 0.0;
    // A small fixed screen-space offset breaks up regularly spaced bands.
    // No frame jitter or history buffer is needed.
    float offset = fract(dot(floor(gl_FragCoord.xy), vec2(0.75487766, 0.56984029))) * 0.5 + 0.25;
    // Equally spaced samples have a constant exponential weight ratio.
    // The common first weight cancels in blocked / total, including jitter.
    float ratio = fogSampleWeightRatio(densityChange * coverage, depth * coverage);
    float weight = 1.0;
    for (int i = 0; i < fogShadowSamples; ++i) {
        float t = (float(i) + offset) / float(fogShadowSamples);
        vec3 p = first + t * delta;
        float split = shadow.cascade.w;
        float blend = split > 0.0 ? 1.0 - smoothstep(0.8 * split, split, start + t * covered) : 0.0;
        vec4 visibility = vec4(0.0);
        if (blend < 1.0) {
            vec4 depths = textureGather(directional_shadow, p.xy * 0.5 + 0.5, 0);
            visibility = step(vec4(p.z - shadow.parameters.x), depths);
        }
        if (blend > 0.0) {
            vec2 uv = (p.xy * shadow.cascade.x + shadow.cascade.yz) * 0.5 + 0.5;
            vec4 depths = textureGather(directional_shadow_near, uv, 0);
            vec4 detail = step(vec4(p.z - shadow.parameters.x / shadow.cascade.x), depths);
            visibility = mix(visibility, detail, blend);
        }
        float occlusion = 1.0 - dot(visibility, vec4(0.25));
        float edge = 1.0 - smoothstep(0.8, 1.0, (start + t * covered) / radius);
        blocked += weight * edge * occlusion;
        total += weight;
        weight *= ratio;
    }
    return fogSunVisibility(blocked, total, coverage);
}
#endif
