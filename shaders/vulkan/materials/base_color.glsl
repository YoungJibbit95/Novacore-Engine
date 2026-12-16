#ifdef MATERIAL_TEXTURES
// glTF base color is the linear factor times the optional sRGB texture.
// The sampler performs the sRGB decode. An absent texture contributes white.
vec3 materialBaseColor(vec3 factor, vec2 uv) {
    if (material.enabled_maps.x > 0.5) {
        return factor * texture(base_color_map, uv * material.occlusion.w, material_frame.forward.w).rgb;
    }
    return factor;
}
#else
// The descriptor-free preview uses procedural detail in place of material maps.
float fallbackAlbedoVariation(vec2 uv, float roughness) {
    float scale = mix(10.0, 34.0, roughness);
    vec2 footprint = fwidth(uv) * scale;
    float detail = materialFallbackDetailWeight(max(footprint.x, footprint.y));
    if (detail <= 0.0) {
        return 1.0;
    }
    vec2 tiled = uv * scale;
    float weave = sin(tiled.x * 6.28318) * sin(tiled.y * 6.28318);
    float grain = fract(sin(dot(floor(tiled * 2.0), vec2(12.9898, 78.233))) * 43758.5453);
    float variation = mix(0.94, 1.06, grain) + weave * (0.018 + roughness * 0.018);
    return mix(1.0, variation, detail);
}
#endif
