// Evaluate the footprint in uniform control flow, before the slope test.
// The two rotated fields span ~5 m and ~28 cm. World XZ avoids seams
// between adjacent objects with unrelated tiling or mirrored UVs.
void applyTerrainDetail(vec2 p, float up, float metallic,
                        inout vec3 albedo, inout vec3 normal, inout float roughness) {
    vec2 width = fwidth(p);
    float footprint = max(width.x, width.y);
    float support = smoothstep(0.35, 0.85, up) * (1.0 - metallic);
    float broad = support * materialFallbackDetailWeight(footprint * 0.2);
    if (broad <= 0.0) return;
    const mat2 rotation = mat2(0.8, 0.6, -0.6, 0.8);
    vec3 field = surfaceField(rotation * p * 0.2);
    float height = (field.x - 0.5) * broad;
    vec2 slope = (field.yz * rotation) * (0.024 * broad);
    float fine = support * materialFallbackDetailWeight(footprint * 3.6);
    if (fine > 0.0) {
        vec3 grains = surfaceField(p * 3.6 + vec2(8.7, -13.1));
        height += (grains.x - 0.5) * (0.46 * fine);
        slope += grains.yz * (0.055 * fine);
    }
    albedo *= 1.0 + 0.24 * height;
    roughness = clamp(roughness + 0.09 * height, 0.04, 1.0);
    // Perturb the mapped normal in its tangent plane. The correction is
    // orthogonal, so the sum retains nonzero length even on steep slopes.
    vec3 gradient = vec3(slope.x, 0.0, slope.y);
    normal = normalize(normal - (gradient - dot(gradient, normal) * normal));
}
