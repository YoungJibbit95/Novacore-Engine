#include "environment/atmosphere/solar_atmosphere.glsl"

#ifndef NOVACORE_REFERENCE_LOOK
#define NOVACORE_REFERENCE_LOOK 1
#endif

// Khronos split-sum GGX specular IBL. Filtered sky with optional planar visibility.
layout(set = 2, binding = 0) uniform samplerCube sky_environment;
layout(set = 2, binding = 1) uniform sampler2D sky_brdf;

#if NOVACORE_REFERENCE_LOOK
// Approximate the fraction of a reflected GGX slope distribution above
// a tangent plane. Reflection doubles the angular spread of small slopes.
float waterVisibleLobe(float elevation, float alpha) {
    return 0.5 + 0.5 * elevation * inversesqrt(elevation * elevation + 4.0 * alpha * alpha);
}
#endif

// Split-sum A and B integrate Schlick Fresnel for the first bounce. The
// missing fraction of white GGX energy can scatter again. Approximate
// successive bounces by the cosine-weighted mean Fresnel (1+20*F0)/21.
// Evaluate the conductor and dielectric separately before mixing them.
vec4 environmentReflectance(vec3 albedo, vec2 ab) {
#if NOVACORE_REFERENCE_LOOK
    vec4 f0 = vec4(albedo, surfaceDielectricF0);
#else
    vec4 f0 = vec4(albedo, 0.04);
#endif
    vec4 firstBounce = f0 * ab.x + ab.y;
    float missing = 1.0 - clamp(ab.x + ab.y, 0.0001, 1.0);
    vec4 averageFresnel = (1.0 + 20.0 * f0) * (1.0 / 21.0);
    return min(firstBounce / (1.0 - missing * averageFresnel), vec4(1.0));
}

#ifdef NOVACORE_LOCAL_TRANSPORT
// Lagarde specular occlusion, with perceptual roughness converted to GGX
// alpha. Tight cavities mask smooth grazing reflections more strongly than
// broad lobes. This only describes texture-scale occlusion, never a sun ray.
float materialSpecularAccess(float nv, float visibility, float roughness) {
    float power = exp2(-16.0 * roughness * roughness - 1.0);
    float base = clamp(nv, 0.0, 1.0) + visibility;
    return clamp(pow(base, power) + visibility - 1.0, 0.0, 1.0);
}
#endif

// RGB is reflected light. Alpha is the fraction left for dielectric diffuse
// scattering. The diffuse material term already contains (1 - metallic).
vec4 materialSkyEnvironment(vec3 normal, vec3 surfaceNormal, vec3 view, vec3 albedo,
                            float metallic, float roughness, vec3 sun
#ifdef NOVACORE_LOCAL_TRANSPORT
                            , LocalSky localSky, bool enhanced
#endif
                            ) {
    float nv = clamp(dot(normal, view), 0.0, 1.0);
    // A coincident eye produces zero V; back-facing/invalid pairs have no
    // reflected contribution. Never sample a cube with a zero direction.
    if (!(nv > 0.0)) {
        return vec4(0.0, 0.0, 0.0, 1.0);
    }
    vec3 mirror = reflect(-view, normal);
    // At grazing incidence the visible part of a wide GGX lobe lies above
    // the mirror ray. Shift the cubemap lookup towards the shading normal.
    float alpha = roughness * roughness;
    float smoothness = 1.0 - alpha;
    float mirrorWeight = smoothness * (sqrt(smoothness) + alpha);
    vec3 reflection = normalize(mix(normal, mirror, mirrorWeight));
    float maximumMip = material_frame.parameters.z;
    vec3 radiance = textureLod(sky_environment, reflection, roughness * maximumMip).rgb;
    if (material_frame.solar_atmosphere.x >= 0.0) {
        radiance = skyScatter(radiance, reflection, sun, solarTint(material_frame.key_radiance.rgb),
                              material_frame.solar_atmosphere, roughness);
    }
#ifdef NOVACORE_LOCAL_TRANSPORT
    // Test the same roughness-dependent dominant direction as the cubemap.
    // The lower cube already contains ground color. Retain its reflected
    // energy in blocked directions using the first bounce's luminance only.
    // A sealed volume has neither aperture nor incident bounce.
    if (enhanced && localIrradianceEnabled()) {
        float access = localSkyVisibility(localSky, reflection);
        float bounce = dot(localSky.bounce.rgb, vec3(0.2126, 0.7152, 0.0722));
        radiance *= mix(access, 1.0, bounce);
    }
#endif
#ifdef NOVACORE_WATER_LIGHTING
    radiance = planarRadiance(radiance, view, mirror, roughness);
#endif
    vec2 ab = textureLod(sky_brdf, vec2(nv, roughness), 0.0).rg;
    vec4 reflectance = environmentReflectance(albedo, ab);
    vec3 specular = mix(vec3(reflectance.a), reflectance.rgb, metallic);
    float visibility = materialHorizonVisibility(dot(reflection, surfaceNormal));
#if NOVACORE_REFERENCE_LOOK
#ifdef NOVACORE_WATER_LIGHTING
    if (waterCoverage > 0.0) {
        float water = waterCoverage;
#else
    if (v_material_response.x > 0.5 && surfaceNormal.y > 0.48) {
        float water = smoothstep(0.48, 0.88, surfaceNormal.y);
#endif
        // The LUT already accounts for the shading hemisphere. Only mask the
        // extra part hidden by the geometric horizon when a crest tilts away.
        // A flat sheet therefore retains its full grazing Fresnel response.
        float aboveSurface = waterVisibleLobe(dot(reflection, surfaceNormal), alpha);
        float aboveFacet = waterVisibleLobe(max(dot(reflection, normal), 0.0), alpha);
        visibility = mix(visibility, min(aboveSurface / aboveFacet, 1.0), water);
    }
#endif
    return vec4(radiance * specular * visibility, 1.0 - reflectance.a);
}
