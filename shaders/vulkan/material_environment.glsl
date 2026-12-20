#include "environment/atmosphere/solar_atmosphere.glsl"

// Khronos split-sum GGX specular IBL. Scene-global sky radiance only.
layout(set = 2, binding = 0) uniform samplerCube sky_environment;
layout(set = 2, binding = 1) uniform sampler2D sky_brdf;

// Split-sum A and B integrate Schlick Fresnel for the first bounce. The
// missing fraction of white GGX energy can scatter again. Approximate
// successive bounces by the cosine-weighted mean Fresnel (1+20*F0)/21.
// Evaluate the conductor and dielectric separately before mixing them.
vec4 environmentReflectance(vec3 albedo, vec2 ab) {
    vec4 f0 = vec4(albedo, 0.04);
    vec4 firstBounce = f0 * ab.x + ab.y;
    float missing = 1.0 - clamp(ab.x + ab.y, 0.0001, 1.0);
    vec4 averageFresnel = (1.0 + 20.0 * f0) * (1.0 / 21.0);
    return min(firstBounce / (1.0 - missing * averageFresnel), vec4(1.0));
}

// RGB is reflected light. Alpha is the fraction left for dielectric diffuse
// scattering. The diffuse material term already contains (1 - metallic).
vec4 materialSkyEnvironment(vec3 normal, vec3 surfaceNormal, vec3 view, vec3 albedo,
                            float metallic, float roughness, vec3 sun) {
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
    vec2 ab = textureLod(sky_brdf, vec2(nv, roughness), 0.0).rg;
    vec4 reflectance = environmentReflectance(albedo, ab);
    vec3 specular = mix(vec3(reflectance.a), reflectance.rgb, metallic);
    float visibility = materialHorizonVisibility(dot(reflection, surfaceNormal));
    return vec4(radiance * specular * visibility, 1.0 - reflectance.a);
}
