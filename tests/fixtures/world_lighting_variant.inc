// Deliberately included once per compile-time variant in separate namespaces.
#include "vertex.inc"
#include "material_direct_light.glsl"
#include "lighting/diffuse_ambient.glsl"
#if NOVACORE_MESH_SHARED_GGX
#include "direct.inc"
#endif

Result shade(const Surface& s) {
    counts = {};
    const vec3 normal = s.normal, surfaceNormal = s.geometricNormal, v_world_position = s.position;
    const vec3 albedo = s.albedo, lightDir = s.sun, fillDir = s.fillDirection;
    const float roughness = s.roughness, metallic = s.metallic, normalVariance = s.variance;
    const float ambient = s.ambient, fill = s.fill, ambientVisibility = s.occlusion;
    const float alphaSquared = materialGgxAlphaSquared(roughness, normalVariance);
    const uint v_dynamic = s.reactive;
    const bool linearHdr = s.hdr;
#include "lighting.inc"
    const vec3 direct = lit;
#include "ambient.inc"
    float stored = -2.f;
    if (linearHdr) {
#include "hint.inc"
        stored = hint;
    }
    return {direct, indirect, lit, stored, counts};
}

#undef NOVACORE_MESH_VERTEX_LIGHTING
#undef NOVACORE_MESH_SHARED_GGX
#undef NOVACORE_MESH_ROUGH_DIFFUSE
