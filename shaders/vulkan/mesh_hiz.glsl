// Current-frame CPU coverage, normalized Vulkan depth (0 near, 1 far).
// Every stored value bounds the farthest visible depth in its entire tile.
layout(std430, set = 0, binding = 3) readonly buffer MeshHiZDepth {
    uvec4 hizInfo;
    float hizDepth[];
};

#if NOVACORE_MESH_HIZ_REFINE
const float meshHiZBias = 0.000002;

// Called only for a parent whose farthest child failed the depth test.
// Intersect its four children with the exact inclusive query rectangle.
// If the intersection is 2x2 the parent already proves failure. Otherwise
// it is a point or a strip of length two, so its endpoints exhaust it.
bool meshHiZPartial(ivec2 parent, ivec2 fineLo, ivec2 fineHi, int origin, int stride, float nearest) {
    ivec2 first = max(2 * parent, fineLo);
    ivec2 last = min(2 * parent + 1, fineHi);
    if (all(notEqual(first, last))) return false;
    float a = hizDepth[origin + first.y * stride + first.x];
    if (!(a >= 0.0 && nearest > a + meshHiZBias)) return false;
    if (all(equal(first, last))) return true;
    float b = hizDepth[origin + last.y * stride + last.x];
    return b >= 0.0 && nearest > b + meshHiZBias;
}
#endif

bool meshHiZOccluded(mat4 clip, vec4 center, vec4 extent) {
    if (hizInfo.x == 0u) return false;
#if NOVACORE_MESH_HIZ_REFINE
    // An inactive slot initializes only the ready word. Do not consult the
    // remaining header or any stale levels before the early return above.
    if (hizInfo.x != 1u || hizInfo.y == 0u || hizInfo.z == 0u || hizInfo.w == 0u || hizInfo.w > 128u ||
        center.w != 1.0 || extent.w != 0.0 || any(lessThan(extent, vec4(0.0)))) return false;
#endif
    vec4 magnitude = abs(clip[0]) * (abs(center.x) + extent.x) +
                     abs(clip[1]) * (abs(center.y) + extent.y) +
                     abs(clip[2]) * (abs(center.z) + extent.z) + abs(clip[3]);
    vec4 error = (magnitude + 1.0) * 0.000003814697265625;
    if (any(isinf(error)) || any(isnan(error))) return false;
    vec4 c = clip * center;
    vec4 dx = clip[0] * extent.x, dy = clip[1] * extent.y, dz = clip[2] * extent.z;
    vec2 low = vec2(1), high = vec2(-1);
    float nearest = 1.0;
    for (uint corner = 0u; corner < 8u; ++corner) {
        vec4 v = c + ((corner & 1u) != 0u ? dx : -dx)
                   + ((corner & 2u) != 0u ? dy : -dy)
                   + ((corner & 4u) != 0u ? dz : -dz);
        float wMin = v.w - error.w;
        // A projection that touches the clip planes, crosses the eye or maps
        // far outside the viewport is simply left for the graphics pipeline.
        if (wMin <= 0.0 || v.z <= error.z || v.z + error.z >= wMin) return false;
        vec2 xy = v.xy / v.w;
        if (any(greaterThan(abs(xy), vec2(8)))) return false;
        vec2 delta = (error.xy + abs(xy) * error.w) / wMin;
        low = min(low, xy - delta);
        high = max(high, xy + delta);
        nearest = min(nearest, (v.z - error.z) / (v.w + error.w));
    }

    // Pad by a full raster pixel on each side before converting to the
    // fixed 128x64 grid. This also covers nonintegral/odd viewport ratios.
    vec2 guard = 2.0 / vec2(hizInfo.yz);
    low -= guard;
    high += guard;
    if (any(lessThan(low, vec2(-1))) || any(greaterThan(high, vec2(1)))) return false;
    ivec2 size = ivec2(128, 64);
    ivec2 lo = clamp(ivec2(floor((low * 0.5 + 0.5) * vec2(size))), ivec2(0), size - 1);
    ivec2 hi = clamp(ivec2(floor((high * 0.5 + 0.5) * vec2(size))), ivec2(0), size - 1);
    int start = 0;
#if NOVACORE_MESH_HIZ_REFINE
    ivec2 fineLo = lo, fineHi = hi;
#endif
    // Pick the finest level where the rectangle overlaps at most four
    // texels. Read *all* of those texels, including uncovered far-depth ones.
    while (any(greaterThan(hi - lo, ivec2(1)))) {
#if NOVACORE_MESH_HIZ_REFINE
        // Save the last integer rectangle, never reproject or round again.
        fineLo = lo;
        fineHi = hi;
#endif
        start += size.x * size.y;
        size = max(size / 2, ivec2(1));
        lo /= 2;
        hi /= 2;
    }
#if NOVACORE_MESH_HIZ_REFINE
    vec4 depths = vec4(hizDepth[start + lo.y * size.x + lo.x], hizDepth[start + lo.y * size.x + hi.x],
                       hizDepth[start + hi.y * size.x + lo.x], hizDepth[start + hi.y * size.x + hi.x]);
    if (!all(greaterThanEqual(depths, vec4(0.0))) || !all(lessThanEqual(depths, vec4(1.0)))) return false;
    bvec4 covered = lessThan(depths + meshHiZBias, vec4(nearest));
    if (all(covered)) return true;
    if (start == 0) return false;

    // The coarsest selectable level is 2x1, never the 1x1 root. The
    // preceding level is therefore twice as wide and twice as high.
    // Skip duplicate and proven parents. At most eight additional reads.
    int origin = start - 4 * size.x * size.y;
    int stride = 2 * size.x;
    if (!covered.x && !meshHiZPartial(lo, fineLo, fineHi, origin, stride, nearest)) return false;
    if (lo.x != hi.x && !covered.y &&
        !meshHiZPartial(ivec2(hi.x, lo.y), fineLo, fineHi, origin, stride, nearest)) return false;
    if (lo.y != hi.y && !covered.z &&
        !meshHiZPartial(ivec2(lo.x, hi.y), fineLo, fineHi, origin, stride, nearest)) return false;
    if (lo.x != hi.x && lo.y != hi.y && !covered.w &&
        !meshHiZPartial(hi, fineLo, fineHi, origin, stride, nearest)) return false;
    return true;
#else
    float upper = max(max(hizDepth[start + lo.y * size.x + lo.x], hizDepth[start + lo.y * size.x + hi.x]),
                      max(hizDepth[start + hi.y * size.x + lo.x], hizDepth[start + hi.y * size.x + hi.x]));
    return nearest > upper + 0.000002;
#endif
}
