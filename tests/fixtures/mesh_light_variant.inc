// Intentionally included in separate namespaces for the control and candidate.
// The inputs are the same already sampled, post-weather surface in each case.
vec3 contactSolar{};
#include "lighting/downlight.glsl"
#include "direct.inc"
#ifdef MATERIAL_ENVIRONMENT
#include "environment.inc"
#endif

vec4 shade(const Surface& surface) {
    vec3 normal = surface.normal;
    vec3 surfaceNormal = surface.geometry;
    vec3 albedo = surface.albedo;
    vec3 lightDir = surface.key;
    vec3 fillDir = surface.fillDir;
    float ambient = surface.ambient;
    float fill = surface.fill;
    float metallic = surface.metallic;
    float roughness = surface.roughness;
    float normalVariance = surface.variance;
    float alphaSquared = materialGgxAlphaSquared(roughness, normalVariance);
    vec3 waterBedTint{};
    constexpr bool meshWater = false;
#include "scene.inc"
#include "ambient.inc"
    lit += indirect * surface.visibility;
    if (!linearHdr) return vec4(lit, 0);
#include "hint.inc"
    return vec4(lit, hint);
}
