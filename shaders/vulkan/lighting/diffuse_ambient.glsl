// Diffuse sky fill for a metallic-roughness material. Authored radiance
// controls its level. A world-space gradient supplies its direction.
#if NOVACORE_MESH_ROUGH_DIFFUSE
// A reciprocal, normalized rough-diffuse lobe for this first-order sky.
// For W in the upper hemisphere, u = N.W and T = W - u*N, let
// P(W) = u*(sqrt(3)*T + (4*u-3)*N). Its cosine-weighted mean is zero
// and |P| <= 1. Thus 1 + roughness^2 * dot(P(V),P(L)) redistributes
// diffuse energy without adding any under uniform radiance.
// Integrate L.y against that kernel and divide by Lambert's 2/3.
float materialSkyMoment(float normalY, float viewY, float nv, float roughness) {
    return normalY + roughness * roughness * nv * (0.60 * viewY - 0.45 * normalY);
}

vec3 materialDiffuseAmbient(vec3 albedo, float metallic, float ambient, vec3 normal,
                           float viewY, float nv, float roughness) {
#else
vec3 materialDiffuseAmbient(vec3 albedo, float metallic, float ambient, vec3 normal) {
#endif
    vec3 diffuse = albedo * (1.0 - metallic) * ambient * material_frame.ambient_radiance.rgb;
#if NOVACORE_MESH_ROUGH_DIFFUSE
    float moment = materialSkyMoment(normal.y, viewY, nv, roughness);
    return diffuse * (vec3(1.0) + moment * material_frame.hemisphere_slope.rgb);
#else
#if NOVACORE_MESH_SKY_GRADIENT
    // HemisphereAmbient.hpp stores half the normalized contrast at the
    // cosine-weighted mean elevations. Restore the full first moment.
    // The existing low-radiance floor bounds it below unity. Opposite
    // directions still average to the authored level in every channel.
    return diffuse * (vec3(1.0) + (2.0 * normal.y) * material_frame.hemisphere_slope.rgb);
#else
    return diffuse * (vec3(1.0) + normal.y * material_frame.hemisphere_slope.rgb);
#endif
#endif
}

#if MESH_RECEIVER_COVER
float diffuseSkyAccess(float cover, float visibility, float nl, float nv) {
    // The direct path has no shadow observations beyond either horizon.
    // Fade their confidence to zero there. One directional observation
    // can close at most 40% of the sky, less inside authored AO cavities.
    float confidence = smoothstep(0.0, 0.25, min(nl, nv));
    return 1.0 - (0.40 * cover) * confidence * visibility;
}
#endif
