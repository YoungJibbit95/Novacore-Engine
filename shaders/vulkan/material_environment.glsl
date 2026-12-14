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
    vec3 reflection = reflect(-view, normal);
    float maximumMip = material_frame.parameters.z;
    vec3 radiance = textureLod(sky_environment, reflection, roughness * maximumMip).rgb;
    if (material_frame.solar_atmosphere.x >= 0.0) {
        radiance = skyScatter(radiance, reflection, sun, solarTint(material_frame.key_radiance.rgb),
                              material_frame.solar_atmosphere, roughness);
    }
    vec2 ab = texture(sky_brdf, vec2(nv, roughness)).rg;
    vec3 f0 = mix(vec3(0.04), albedo, metallic);
    float visibility = materialHorizonVisibility(dot(reflection, surfaceNormal));
    return radiance * (f0 * ab.x + ab.y) * visibility;
}

// The broadest GGX mip approximates hemispherical irradiance. Modulate only
// part of the authored diffuse ambient to keep interiors readable.
vec3 skyAmbientTint(vec3 normal) {
    if (material_frame.solar_atmosphere.x < 0.0) return vec3(1.0);
    vec3 sky = textureLod(sky_environment, normal, material_frame.parameters.z).rgb;
    return mix(vec3(1.0), clamp(sky * 2.0, vec3(0.0), vec3(1.6)), 0.32);
}
