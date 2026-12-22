// Diffuse sky fill for a metallic-roughness material. Authored radiance
// controls its level. A world-space gradient supplies its direction.
vec3 materialDiffuseAmbient(vec3 albedo, float metallic, float ambient, vec3 normal) {
    vec3 diffuse = albedo * (1.0 - metallic) * ambient * material_frame.ambient_radiance.rgb;
#if NOVACORE_MESH_SKY_GRADIENT
    // HemisphereAmbient.hpp stores half the normalized contrast at the
    // cosine-weighted mean elevations. Restore the full first moment.
    // The existing low-radiance floor bounds it below unity. Opposite
    // directions still average to the authored level in every channel.
    return diffuse * (vec3(1.0) + (2.0 * normal.y) * material_frame.hemisphere_slope.rgb);
#else
    return diffuse * (vec3(1.0) + normal.y * material_frame.hemisphere_slope.rgb);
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
