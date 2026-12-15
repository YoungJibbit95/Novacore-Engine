// Diffuse sky fill for a metallic-roughness material. Authored radiance
// controls its level. A world-space gradient supplies its direction.
vec3 materialDiffuseAmbient(vec3 albedo, float metallic, float ambient, vec3 normal) {
    vec3 diffuse = albedo * (1.0 - metallic) * ambient * material_frame.ambient_radiance.rgb;
#ifdef MATERIAL_ENVIRONMENT
    if (material_frame.parameters.y > 0.5) return diffuse * skyAmbientTint(normal);
#endif
    return diffuse * (vec3(1.0) + normal.y * material_frame.hemisphere_slope.rgb);
}
