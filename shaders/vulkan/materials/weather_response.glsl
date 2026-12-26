#ifndef NOVACORE_REFERENCE_LOOK
#define NOVACORE_REFERENCE_LOOK 1
#endif

#ifndef NOVACORE_WEATHER_RESPONSE_GLSL
#define NOVACORE_WEATHER_RESPONSE_GLSL

#if NOVACORE_REFERENCE_LOOK
// Smooth world-space patches. Adjacent cells share their four corner samples,
// including across the origin. Integer mixing avoids a per-pixel sine hash.
vec3 surfaceField(vec2 p) {
    uvec2 cell = uvec2(ivec2(floor(p)));
    const uint dx = 0x9e3779b9u;
    const uint dy = 0x85ebca6bu;
    uvec4 h = uvec4(cell.x * dx + cell.y * dy) + uvec4(0u, dx, dy, dx + dy);
    h = (h ^ (h >> 16u)) * 0x7feb352du;
    h = (h ^ (h >> 15u)) * 0x846ca68bu;
    vec4 corners = vec4(h >> 8u) * (1.0 / 16777216.0);
    vec2 f = fract(p);
    vec2 t = f * f * (3.0 - 2.0 * f);
    vec2 rows = mix(corners.xz, corners.yw, t.x);
    // Analytic derivatives of the same cubic. Scalar weather samples
    // discard them. Terrain can use slopes without neighbouring fetches.
    vec2 across = corners.yw - corners.xz;
    vec2 slope = 6.0 * f * (1.0 - f) * vec2(mix(across.x, across.y, t.y), rows.y - rows.x);
    return vec3(mix(rows.x, rows.y, t.y), slope);
}

float weatherField(vec2 p) {
    return surfaceField(p).x;
}
#endif

// Y-up world metres, unit mesh and mapped normals, linear material channels.
// wetSnow is the externally masked rain film and snow load. Visibility is
// material AO (one in the open), not a directional shadow or a screen sample.
void applySurfaceWeather(vec3 position, vec3 geometryNormal, float visibility, vec2 wetSnow,
                         inout vec3 albedo, inout vec3 normal, inout float roughness, inout float metallic) {
#if NOVACORE_REFERENCE_LOOK
    // Called with a draw-uniform weather mask. Evaluate the footprint
    // before the per-pixel slope and shelter tests.
    vec2 footprint = fwidth(position.xz);
    if (max(wetSnow.x, wetSnow.y) <= 0.0 || geometryNormal.y <= 0.0) return;
    float ao = clamp(visibility, 0.0, 1.0);
    float exposure = smoothstep(0.04, 0.40, ao);
    vec2 support = smoothstep(vec2(0.0, 0.32), vec2(0.52, 0.86), vec2(geometryNormal.y));
    vec2 load = clamp(wetSnow, 0.0, 1.0) * exposure * support;
    if (max(load.x, load.y) <= 0.0) return;

    // Two rotated scales break up the shore of a puddle without introducing
    // sub-pixel grain. Vertical offset decorrelates stacked surfaces.
    vec2 p = position.xz + position.y * vec2(0.37, -0.23);
    float basin = weatherField(mat2(0.48, 0.36, -0.36, 0.48) * p);
    vec3 grains = surfaceField(mat2(3.6, -1.5, 1.5, 3.6) * p + vec2(13.2, 7.4));
    float resolved = 1.0 - smoothstep(0.055, 0.24, max(footprint.x, footprint.y));
    float detail = mix(0.5, grains.x, resolved);
    float field = mix(basin, detail, 0.30);

    // Recesses retain water before ridges. Only shallow slopes can pool.
    // The thin film preserves normal-map grooves even on fully wet surfaces.
    float groove = 1.0 - ao;
    float retention = min(1.0, field + 0.42 * groove);
    float film = load.x * (0.65 + 0.35 * retention);
    float pool = smoothstep(0.79, 0.995, geometryNormal.y) *
                 smoothstep(0.70, 1.10, load.x * (0.46 + 0.76 * retention));
    float threshold = 0.04 + 0.57 * field + 0.09 * groove;
    float cover = smoothstep(threshold, threshold + 0.30, load.y * (1.0 - 0.40 * pool));
    if (film + cover <= 0.0) return;

    // Darken porous diffuse substrates, never boost conductor F0. Smooth water
    // by narrowing the existing GGX lobe. Keep already polished finishes.
    float porosity = (1.0 - metallic) * smoothstep(0.12, 0.80, roughness);
    albedo *= 1.0 - 0.43 * porosity * mix(film, 1.0, pool);
    float damp = min(roughness, 0.17 + 0.24 * roughness);
    roughness = mix(roughness, damp, film);
    roughness = mix(roughness, min(roughness, 0.13 + 0.06 * detail), pool);

    // Snow replaces the exposed material, including metal, with a rough
    // dielectric. Its tint comes primarily from lighting. No added radiance.
    vec3 powder = vec3(0.79, 0.81, 0.84) * (0.91 + 0.09 * detail);
    albedo = mix(albedo, powder, cover);
    roughness = mix(roughness, 0.78 + 0.12 * detail, cover);
    metallic *= 1.0 - cover;
#ifdef NOVACORE_WATER_LIGHTING
    // The thin film between pools still catches grazing reflections of
    // luminous signs. Retain the grooves and roughness of its substrate.
    float sheen = 0.32 * smoothstep(0.58, 0.95, film) * smoothstep(0.85, 0.99, geometryNormal.y);
    poolCoverage = mix(pool, 1.0, sheen) * (1.0 - cover) * (1.0 - metallic);
#endif
    float infill = mix(0.10 * film + 0.54 * pool, 0.48, cover);
    vec3 softened = mix(normal, geometryNormal, infill);
    if (cover > 0.0) {
        // Surface gradient of the same deposition field, rotated back into
        // world space. Keep the powder on the local tangent plane.
        vec3 relief = vec3(3.6 * grains.y - 1.5 * grains.z, 0.0, 1.5 * grains.y + 3.6 * grains.z);
        softened -= (0.008 * cover * resolved) * (relief - geometryNormal * dot(geometryNormal, relief));
    }
    float len2 = dot(softened, softened);
    normal = len2 > 1e-8 ? softened * inversesqrt(len2) : geometryNormal;
#endif
}

#endif
