#include "environment/atmosphere/solar_atmosphere.glsl"

// Khronos split-sum GGX specular IBL. Scene-global sky radiance only.
layout(set = 2, binding = 0) uniform samplerCube sky_environment;
layout(set = 2, binding = 1) uniform sampler2D sky_brdf;

vec3 materialSkyEnvironment(vec3 normal, vec3 surfaceNormal, vec3 view, vec3 albedo,
                            float metallic, float roughness, vec3 sun) {
    float nv = clamp(dot(normal, view), 0.0, 1.0);
    // A coincident eye produces zero V; back-facing/invalid pairs have no
    // reflected contribution. Never sample a cube with a zero direction.
    if (!(nv > 0.0)) {
        return vec3(0.0);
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
    vec3 f0 = mix(vec3(0.04), albedo, metallic);
    // A+B is the single-scattering directional albedo for a white metal.
    // Restore the lost microfacet energy under broad illumination. Tint the
    // compensation by F0 so low-reflectance dielectrics get very little.
    float directionalAlbedo = clamp(ab.x + ab.y, 0.0001, 1.0);
    vec3 compensation = vec3(1.0) + f0 * (1.0 / directionalAlbedo - 1.0);
    float visibility = materialHorizonVisibility(dot(reflection, surfaceNormal));
    return radiance * min((f0 * ab.x + ab.y) * compensation, vec3(1.0)) * visibility;
}
