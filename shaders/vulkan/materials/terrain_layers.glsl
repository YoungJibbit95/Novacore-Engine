// World-space stochastic tiling, after Mikkelsen's Practical Real-Time
// Hex-Tiling. Use translations only: every tangent-space sample then
// describes the same +X/+Z frame. No transformed source textures or LUTs.
struct GroundTiles {
    vec2 a, b, c;
    vec3 weights;
};

vec2 groundOffset(vec2 cell) {
    uvec2 i = uvec2(ivec2(cell));
    uint h = i.x * 0x9e3779b9u + i.y * 0x85ebca6bu;
    h = (h ^ (h >> 16u)) * 0x7feb352du;
    h = (h ^ (h >> 15u)) * 0x846ca68bu;
    h ^= h >> 16u;
    return vec2(float(h & 65535u), float(h >> 16u)) * (1.0 / 65536.0);
}

GroundTiles groundTiles(vec2 uv) {
    vec2 grid = vec2(uv.x - 0.57735027 * uv.y, 1.15470054 * uv.y) * 1.73;
    vec2 cell = floor(grid);
    vec2 f = grid - cell;
    float w = 1.0 - f.x - f.y;
    // Both halves of a cell share the two vertices of the diagonal.
    // Cubic weights reduce contrast loss without a hard winner switch.
    vec3 bary = w >= 0.0 ? vec3(w, f.x, f.y) : vec3(-w, 1.0 - f.y, 1.0 - f.x);
    bary = bary * bary * bary;
    GroundTiles t;
    t.weights = bary / (bary.x + bary.y + bary.z);
    t.a = uv + groundOffset(cell + (w >= 0.0 ? 0.0 : 1.0));
    t.b = uv + groundOffset(cell + vec2(1.0, 0.0));
    t.c = uv + groundOffset(cell + vec2(0.0, 1.0));
    return t;
}

vec3 groundSample(sampler2D source, GroundTiles t, vec2 dx, vec2 dy) {
    // Gradients belong to the continuous projection, never the offset hash.
    return textureGrad(source, t.a, dx, dy).rgb * t.weights.x
         + textureGrad(source, t.b, dx, dy).rgb * t.weights.y
         + textureGrad(source, t.c, dx, dy).rgb * t.weights.z;
}

float pathDistance(vec2 p) {
    float distanceToPath = 1e5;
    for (int i = 0; i < int(material_frame.terrain_info.x); ++i) {
        vec4 rect = material_frame.terrain_paths[i];
        vec2 d = abs(p - rect.xy) - rect.zw;
        distanceToPath = min(distanceToPath, max(d.x, d.y));
    }
    return distanceToPath;
}

// Both sides approach the same damp earth along a gravel edge. Use the
// actual top of the meadow to feather the skirts of irregular soil meshes.
float groundContact(int layer, vec3 world, float soil, float footprint) {
    if (material_frame.terrain_info.z == 0.0) return 0.0;
    float margin = 0.27 + 0.32 * soil + min(0.20, footprint);
    float edge = 0.0;
    if (layer <= 2)
        edge = 1.0 - smoothstep(0.025, margin, abs(pathDistance(world.xz)));
    if (layer == 1 || layer == 4 || layer == 5) {
        vec4 bank = material_frame.terrain_bank;
        if (bank.z > 0.0 && bank.w > 0.0) {
            float radius = length((world.xz - bank.xy) / bank.zw);
            float shore = abs(radius - 1.04) * min(bank.z, bank.w);
            edge = max(edge, 1.0 - smoothstep(0.08, 0.48 + margin, shore));
        }
    }
    if (layer >= 3) {
        float height = abs(world.y - material_frame.terrain_info.y);
        // The visible shingle crest is only a few centimetres high. Keep
        // its normal and colour variation above the actual grass contact.
        float skirt = 1.0 - smoothstep(0.001, 0.009 + 0.005 * soil, height);
        edge = max(edge * (1.0 - smoothstep(0.004, 0.026, height)), skirt);
    }
    return edge;
}

void applyGroundLayers(int layer, vec3 world, vec3 up, vec3 factor, vec2 authoredMR,
                       inout vec3 albedo, inout vec3 normal, inout float metallic, inout float roughness,
                       inout float ao, inout float variance) {
    vec2 p = world.xz;
    vec2 dx = dFdx(p), dy = dFdy(p);
    float footprint = max(length(dx), length(dy));
    float support = smoothstep(0.48, 0.88, up.y) * (1.0 - smoothstep(0.24, 0.62, footprint));
    if (support <= 0.0) return;
    // A repeat spans metres, independent of how long or narrow a box is.
    float scale = layer == 1 ? 0.34 : layer == 2 ? 0.52 : layer == 3 ? 0.38 : 0.46;
    GroundTiles tiles = groundTiles(p * scale);
    vec3 colour = factor * groundSample(base_color_map, tiles, dx * scale, dy * scale);
    float r = authoredMR.y;
    float metal = authoredMR.x;
    float visibility = 1.0;
    if (material.enabled_maps.y > 0.5) {
        vec3 orm = groundSample(metallic_roughness_map, tiles, dx * scale, dy * scale);
        r *= orm.g;
        metal *= orm.b;
        if (material.occlusion.y == 1.0) visibility = mix(1.0, orm.r, material.occlusion.x);
    }
    if (material.occlusion.y == 2.0) {
        float occ = groundSample(occlusion_map, tiles, dx * scale, dy * scale).r;
        visibility = mix(1.0, occ, material.occlusion.x);
    }
    vec2 tilt = vec2(0.0);
    float microVariance = 0.0;
    if (material.enabled_maps.z > 0.5) {
        vec3 n = 2.0 * groundSample(normal_map, tiles, dx * scale, dy * scale) - 1.0;
        float intensity = material.emissive_normal_scale.w;
        tilt = n.xy * (intensity / max(0.35, n.z));
        microVariance = materialNormalMapVariance(dot(n, n), intensity);
    }
    vec3 broad = surfaceField(p * 0.113);
    float fine = materialFallbackDetailWeight(footprint * 12.0);
    vec3 grit = vec3(0.5, 0.0, 0.0);
    if (fine > 0.0) grit = surfaceField(p * 12.0);
    float height = (broad.x - 0.5) * 0.68 + (grit.x - 0.5) * fine * 0.32;
    float join = groundContact(layer, world, broad.x, footprint);
    vec3 earth = vec3(0.086, 0.071, 0.041) * (1.0 + height);
    colour = mix(colour * (1.0 + 0.43 * height), earth, join);
    r = mix(r, 0.79, join) + 0.13 * height;
    tilt = tilt * (1.0 - join) - broad.yz * 0.019 - grit.yz * (0.092 * fine);
    vec3 slope = vec3(tilt.x, 0.0, tilt.y);
    vec3 mapped = normalize(up + (slope - up * dot(slope, up)));
    albedo = mix(albedo, colour, support);
    normal = normalize(mix(normal, mapped, support));
    metallic = mix(metallic, metal * (1.0 - join), support);
    roughness = mix(roughness, clamp(r, 0.04, 1.0), support);
    ao = mix(ao, mix(visibility, 1.0, join), support);
    variance = mix(variance, microVariance * (1.0 - join) + 0.003 * (1.0 - fine), support);
}
