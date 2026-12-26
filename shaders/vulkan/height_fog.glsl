#include "environment/atmosphere/solar_fog.glsl"

// Returns in-scattered radiance and transmittance for the view segment.
vec4 heightFog(vec3 position, vec3 toSun) {
    float density = material_frame.fog_color_density.w;
    if (density <= 0.0) return vec4(0.0, 0.0, 0.0, 1.0);

    vec3 ray = position - material_frame.eye.xyz;
    float squaredDistance = dot(ray, ray);
    float start = material_frame.fog_height_start_phase.z;
    if (squaredDistance <= max(start * start, 0.00000001)) return vec4(0.0, 0.0, 0.0, 1.0);

    float distance = sqrt(squaredDistance);
    vec3 direction = ray / distance;
    float baseHeight = material_frame.fog_height_start_phase.x;
    float falloff = material_frame.fog_height_start_phase.y;
    float startHeight = material_frame.eye.y + start * direction.y;
    float beginExponent = (baseHeight - startHeight) * falloff;
    float endExponent = (baseHeight - position.y) * falloff;
    float lengthInFog = distance - start;
    bool solar = material_frame.inspection.y != 0u && material_frame.solar_atmosphere.x >= 0.0;
    if (solar)
        density *= driftingFog(material_frame.eye.xyz + direction * start,
                               direction * lengthInFog, material_frame.solar_atmosphere.x);
    float opticalDepth = density * lengthInFog * fogMeanDensity(beginExponent, endExponent);
    float molecular = dynamicDaylight()
        ? molecularDepth(startHeight - baseHeight, position.y - baseHeight, distance - start) : 0.0;
    float depth = opticalDepth + molecular;
    float transmittance = exp(-depth);
    float sunVisibility = 1.0;
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    float covered = min(lengthInFog, shadow.camera_position_distance.w - start);
    if (solar && covered > 0.0 && depth > 0.0002 && (!dynamicDaylight() || toSun.y > 0.0)) {
        float coveredEnd = endExponent;
        float coveredDepth = depth;
        float fraction = 1.0;
        if (covered < lengthInFog) {
            float t = covered / lengthInFog;
            coveredEnd = mix(beginExponent, endExponent, t);
            // Molecular density has an 8 km scale height. Its variation in
            // the shadowed span is negligible beside the aerosol gradient.
            coveredDepth = density * covered * fogMeanDensity(beginExponent, coveredEnd) + molecular * t;
            fraction = fogScatterFraction(coveredDepth, transmittance);
        }
        if (coveredDepth > 0.0002) {
            float change = clamp(coveredEnd, -16.0, 3.0) - clamp(beginExponent, -16.0, 3.0);
            float sampled = fogShaftVisibility(direction, start, covered, change, coveredDepth);
            sunVisibility = mix(1.0, sampled, fraction * smoothstep(0.0002, 0.001, coveredDepth));
        }
    }
#endif

    float g = material_frame.fog_height_start_phase.w;
    float sunAngle = clamp(dot(direction, toSun), -1.0, 1.0);
    float phaseRoot = inversesqrt(max(0.04, 1.0 + g*g - 2.0*g*sunAngle));
    float phase = (1.0 - g*g) * phaseRoot * phaseRoot * phaseRoot;
    vec3 horizon = material_frame.fog_color_density.rgb;
#if NOVACORE_REFERENCE_LOOK
    if (solar) {
        float arc = twilightWeight(toSun.y) * (1.0 - 0.52 * material_frame.solar_atmosphere.y);
        horizon = twilightAir(horizon, sunAngle, direction.y, arc);
    }
#endif
    if (dynamicDaylight()) {
        float fraction = molecular / max(opticalDepth + molecular, 1e-8);
        vec3 source = daylightInscatter(horizon, material_frame.sky_zenith.rgb,
                                       material_frame.sky_ground.rgb, material_frame.key_radiance.rgb,
                                       direction.y, sunAngle, phase, fraction, sunVisibility);
        return vec4(source, transmittance);
    }
    vec3 scatter = horizon *
                   (vec3(0.72) + 0.28 * phase * sunVisibility * material_frame.key_radiance.rgb);
#if NOVACORE_REFERENCE_LOOK
    // Let sky fill cool long paths across the lower atmosphere. Preserve
    // the analytic transmission (and thus silhouette contrast), the clear
    // foreground, and the warm forward lobe in directly illuminated air.
    if (material_frame.inspection.y != 0u && material_frame.solar_atmosphere.x >= 0.0) {
        float distanceWeight = smoothstep(0.015, 0.16, 1.0 - transmittance);
        float sunward = max(sunAngle, 0.0) * sunVisibility;
        float air = distanceWeight * (1.0 - direction.y * direction.y) * (1.0 - sunward * sunward);
        scatter *= 1.0 + vec3(-0.15, -0.035, 0.115) * air;
    }
#endif
    return vec4(scatter, transmittance);
}

// Legacy world output is already display-referred. Blend the same fog colour
// without changing its source colours when the atmosphere is disabled.
vec3 blendDisplayHeightFog(vec3 displayColor, vec4 fog) {
    if (linearHdr) return clamp(mix(fog.rgb, displayColor, fog.a), vec3(0.0), vec3(65504.0));
    if (fog.a >= 1.0) return displayColor;
    vec3 scatter = fog.rgb / (fog.rgb + vec3(1.0));
    if (material_frame.parameters.x > 0.5) scatter = materialEncodeSrgb(scatter);
    return mix(scatter, displayColor, fog.a);
}
