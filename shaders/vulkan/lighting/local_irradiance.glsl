// Immutable, world-aligned diffuse transport. Sky visibility and first
// reflection are dimensionless so daylight changes do not require a rebake.
#ifndef LOCAL_IRRADIANCE_CPU_FIXTURE
layout(std430, set = 1, binding = 7) readonly buffer LocalIrradiance {
    vec4 origin;
    vec4 spacing;
    uvec4 dimensions;
    uvec4 probes[];
} local_irradiance;

bool localIrradianceEnabled() {
    return (material_frame.inspection.w & 16u) != 0u;
}
#endif

// Interpolate the six sky coefficients once. Diffuse, fill and the dominant
// GGX reflection can then use different directions without extra field reads.
#define NOVACORE_LOCAL_TRANSPORT 1
struct LocalSky {
    vec3 positive;
    vec3 negative;
    vec4 bounce;
};

LocalSky openLocalSky() {
    return LocalSky(vec3(1.0f), vec3(1.0f), vec4(0.0f));
}

float localSkyVisibility(LocalSky sky, vec3 direction) {
    vec3 access = mix(sky.negative, sky.positive, greaterThanEqual(direction, vec3(0.0f)));
    // Squared cosine lobes form a partition of unity for a unit direction.
    return min(dot(access, direction * direction), 1.0f);
}

LocalSky localIrradianceTap(LocalSky sum, uvec4 words, vec3 delta, float high,
                            float x, float z, float acrossX, float acrossZ) {
    vec4 vertical = unpackUnorm4x8(words.y);
    vec3 reach = 3.0f * vec3(x, mix(vertical.z, vertical.w, high), z);
    vec3 gap = reach - delta;
    float clearance = min(gap.x, min(gap.y, gap.z));
    // Equal finite intercepts along a row identify an axis-aligned wall.
    // Otherwise, even a saturated ray only guarantees three free cells.
    // Use the two horizontal intercepts as a conservative plane and
    // require dx/rx + dz/rz < 1. Reserve half a quantization step.
    bool axial = (x < 1.0f && x == acrossX) || (z < 1.0f && z == acrossZ);
    float diagonal = gap.x * reach.z - delta.z * reach.x;
    float scale = max(reach.x + reach.z, 0.001f);
    float margin = axial ? clearance * scale : min(diagonal, clearance * scale);
    float visible = smoothstep(0.006f * scale, 0.034f * scale, margin);

    vec4 sky = unpackUnorm4x8(words.x);
    vec4 bounce = unpackUnorm4x8(words.w);
    vec3 basis = 1.0f - delta;
    float weight = basis.x * basis.y * basis.z * visible * bounce.w;
    sum.positive += vec3(sky.x, vertical.x, sky.z) * weight;
    sum.negative += vec3(sky.y, vertical.y, sky.w) * weight;
    sum.bounce += vec4(bounce.rgb, 1.0f) * weight;
    return sum;
}

LocalSky localSkyAt(vec3 worldPosition, vec3 normal) {
    vec3 last = vec3(local_irradiance.dimensions.xyz - 1u);
    vec3 grid = (worldPosition - local_irradiance.origin.xyz) / local_irradiance.spacing.xyz;
    // The first row is above the floor, so use its full half-cell below
    // the centre too. Fade to the ordinary sky beyond the grid's footprint.
    vec3 outside = max(-grid, grid - last);
    float edge = max(outside.x, max(outside.y, outside.z));
    if (edge >= 1.0f) return openLocalSky();

    // Bias into free space using the geometric normal. A normal map must
    // never move the lookup across a thin partition. Units below are cells.
    grid = clamp(grid + normal * 0.04f, vec3(0.0f), last);
    vec3 base = min(floor(grid), last - 1.0f);
    vec3 fraction = grid - base;
    uvec3 p = uvec3(base);
    uint nx = local_irradiance.dimensions.x;
    uint ny = local_irradiance.dimensions.y;
    uint first = p.x + nx * (p.y + ny * p.z);
    LocalSky sum = LocalSky(vec3(0.0f), vec3(0.0f), vec4(0.0f));
    for (uint i = 0u; i < 2u; ++i) {
        uint row = first + i * nx;
        uvec4 a = local_irradiance.probes[row];
        uvec4 b = local_irradiance.probes[row + 1u];
        uvec4 c = local_irradiance.probes[row + nx * ny];
        uvec4 d = local_irradiance.probes[row + nx * ny + 1u];
        vec4 sa = unpackUnorm4x8(a.z);
        vec4 sb = unpackUnorm4x8(b.z);
        vec4 sc = unpackUnorm4x8(c.z);
        vec4 sd = unpackUnorm4x8(d.z);
        float y = float(i);
        vec3 p0 = vec3(fraction.x, abs(fraction.y - y), fraction.z);
        vec3 p1 = 1.0f - p0;
        sum = localIrradianceTap(sum, a, p0, y, sa.x, sa.z, sc.x, sb.z);
        sum = localIrradianceTap(sum, b, vec3(p1.x,p0.y,p0.z), y, sb.y, sb.z, sd.y, sa.z);
        sum = localIrradianceTap(sum, c, vec3(p0.x,p0.y,p1.z), y, sc.x, sc.w, sa.x, sd.w);
        sum = localIrradianceTap(sum, d, vec3(p1.x,p0.y,p1.z), y, sd.y, sd.w, sb.y, sc.w);
    }
    // Do not fall back to open sky in solid cells or amplify a single
    // nearly occluded bright probe as its support tends to zero.
    float fade = smoothstep(0.5f, 1.0f, edge);
    float scale = (1.0f - fade) / max(sum.bounce.w, 0.0125f);
    return LocalSky(sum.positive * scale + fade, sum.negative * scale + fade, sum.bounce * scale);
}

vec3 localIrradianceFactor(vec3 worldPosition, vec3 normal) {
    LocalSky sky = localSkyAt(worldPosition, normal);
    return localSkyVisibility(sky, normal) + sky.bounce.rgb;
}
