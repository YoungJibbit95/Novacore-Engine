// Current-frame CPU coverage, normalized Vulkan depth (0 near, 1 far).
// Every stored value bounds the farthest visible depth in its entire tile.
layout(std430, set = 0, binding = 3) readonly buffer MeshHiZDepth {
    uvec4 hizInfo;
    float hizDepth[];
};

bool meshHiZOccluded(mat4 clip, vec4 center, vec4 extent) {
    if (hizInfo.x == 0u) return false;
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
    // Pick the finest level where the rectangle overlaps at most four
    // texels. Read *all* of those texels, including uncovered far-depth ones.
    while (any(greaterThan(hi - lo, ivec2(1)))) {
        start += size.x * size.y;
        size = max(size / 2, ivec2(1));
        lo /= 2;
        hi /= 2;
    }
    float upper = max(max(hizDepth[start + lo.y * size.x + lo.x], hizDepth[start + lo.y * size.x + hi.x]),
                      max(hizDepth[start + hi.y * size.x + lo.x], hizDepth[start + hi.y * size.x + hi.x]));
    return nearest > upper + 0.000002;
}
