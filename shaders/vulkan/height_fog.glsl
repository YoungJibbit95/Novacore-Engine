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
    float beginExponent = clamp((baseHeight - startHeight) * falloff, -16.0, 3.0);
    float endExponent = clamp((baseHeight - position.y) * falloff, -16.0, 3.0);
    float slope = abs(beginExponent - endExponent);
    // Symmetric form of the integral of exponential density. Use its
    // small-slope limit to avoid cancellation at the horizon.
    float integral = slope < 0.01 ? 1.0 - 0.5 * slope + slope * slope / 6.0
                                 : (1.0 - exp(-slope)) / slope;
    float opticalDepth = density * (distance - start) * exp(max(beginExponent, endExponent)) * integral;
    float molecular = dynamicDaylight()
        ? molecularDepth(startHeight - baseHeight, position.y - baseHeight, distance - start) : 0.0;
    float sunVisibility = 1.0;
    if (material_frame.inspection.y != 0u && material_frame.solar_atmosphere.x >= 0.0) {
        float lengthInFog = distance - start;
        if (lengthInFog <= 0.0) return vec4(0.0, 0.0, 0.0, 1.0);
        opticalDepth *= driftingFog(material_frame.eye.xyz + direction * start,
                                    direction * lengthInFog, material_frame.solar_atmosphere.x);
#ifdef DIRECTIONAL_SHADOW_RECEIVER
        if (!dynamicDaylight() || toSun.y > 0.0)
            sunVisibility = fogShaftVisibility(direction, start, lengthInFog,
                                               endExponent - beginExponent, opticalDepth + molecular);
#endif
    }
    float transmittance = exp(-(opticalDepth + molecular));

    float g = material_frame.fog_height_start_phase.w;
    float sunAngle = clamp(dot(direction, toSun), -1.0, 1.0);
    float phaseRoot = inversesqrt(max(0.04, 1.0 + g*g - 2.0*g*sunAngle));
    float phase = (1.0 - g*g) * phaseRoot * phaseRoot * phaseRoot;
    if (dynamicDaylight()) {
        float fraction = molecular / max(opticalDepth + molecular, 1e-8);
        vec3 source = daylightInscatter(material_frame.fog_color_density.rgb, material_frame.sky_zenith.rgb,
                                       material_frame.sky_ground.rgb, material_frame.key_radiance.rgb,
                                       direction.y, sunAngle, phase, fraction, sunVisibility);
        return vec4(source, transmittance);
    }
    vec3 scatter = material_frame.fog_color_density.rgb *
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
