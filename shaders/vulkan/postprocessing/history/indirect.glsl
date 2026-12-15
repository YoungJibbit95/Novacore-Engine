vec3 diffuseBounce(vec2 uv, vec2 texel, vec3 p, vec3 normal, vec3 base) {
    vec3 surface = max(base, vec3(0.0));
    float surfacePeak = max(surface.r, max(surface.g, surface.b));
    if (p.z >= 48.0 || surfacePeak <= 1e-4 || -dot(normal, p) <= 0.025 * p.z)
        return vec3(0.0);

    // Alternate two radii without a random rotation, so a stationary camera
    // sees the same distribution even when temporal resolve is disabled.
    const vec2 offsets[6] = vec2[6](
        vec2(0.966, 0.259), vec2(0.145, 0.541), vec2(-0.707, 0.707),
        vec2(-0.541, -0.145), vec2(-0.259, -0.966), vec2(0.396, -0.396));
    vec2 viewSlope = 2.0 * frame.projection.xy;
    vec2 radius = min(vec2(0.65) / (p.z * viewSlope), 52.0 * texel);
    vec2 footprintSlope = viewSlope * texel;
    vec2 patchSlope = viewSlope * radius;
    float areaPerTap = patchSlope.x * patchSlope.y / 6.0;
    const float minimumCosine = 0.08;
    vec3 incident = vec3(0.0);
    for (int i = 0; i < 6; ++i) {
        vec2 at = uv + radius * offsets[i];
        vec2 edge = min(at, 1.0 - at);
        if (any(lessThanEqual(edge, texel))) continue;

        // The depth and linear HDR samples share the same 2x2 footprint.
        // Sky or a split depth layer cannot become a donor across an edge.
        vec4 depth = textureGather(worldDepth, at, 0);
        float nearest = min(min(depth.x, depth.y), min(depth.z, depth.w));
        float farthest = max(max(depth.x, depth.y), max(depth.z, depth.w));
        if (farthest >= 1.0) continue;
        vec2 f = fract(at / texel - 0.5);
        float z = viewDepth(mix(mix(depth.w, depth.z, f.x), mix(depth.x, depth.y, f.x), f.y));
        float depthScale = z * (1.0 / frame.projection.z - 1.0 / frame.projection.w);
        float span = (farthest - nearest) * depthScale;
        float maxSpan = max(0.01 / z, 5.0 * (footprintSlope.x + footprintSlope.y));
        if (span >= maxSpan) continue;

        vec3 q = viewPosition(at, z);
        vec3 delta = q - p;
        float dist2 = dot(delta, delta);
        const float reach2 = 2.25 * 2.25;
        if (dist2 < 0.0004 || dist2 >= reach2) continue;
        vec3 direction = delta * inversesqrt(dist2);
        float receiverCos = dot(direction, normal);
        if (receiverCos <= minimumCosine) continue;

        // Inverse view depth is affine on a projected plane. Its screen
        // gradient gives the plane normal scaled to dot(n, q/z) == -1.
        vec2 gradient = vec2(mix(depth.z - depth.w, depth.y - depth.x, f.y),
                             mix(depth.x - depth.w, depth.y - depth.z, f.x));
        vec2 normalXY = gradient * depthScale / footprintSlope;
        vec3 donorNormal = normalize(vec3(normalXY, -1.0 - dot(normalXY, q.xy / z)));
        float donorCos = -dot(direction, donorNormal);
        if (donorCos <= minimumCosine) continue;

        vec3 midpoint = (p + q) * 0.5;
        float occluder = viewDepth(textureLod(worldDepth, sceneUv(midpoint), 0.0).r);
        float thickness = 0.01 + 2.0 * max(footprintSlope.x, footprintSlope.y) * midpoint.z;
        float obstruction = midpoint.z - occluder;
        if (obstruction >= thickness) continue;

        // Bounded Lambertian form factor. The projected patch area at the
        // donor is proportional to z squared. A fixed per-tap weight keeps
        // a lone sample from gaining energy when the other taps are rejected.
        float area = areaPerTap * z * z;
        float weight = receiverCos * donorCos * area / (dist2 + area);
        weight *= smoothstep(minimumCosine, 0.2, min(receiverCos, donorCos));
        weight *= 1.0 - smoothstep(0.65 * maxSpan, maxSpan, span);
        weight *= 1.0 - smoothstep(0.5 * thickness, thickness, obstruction);
        weight *= 1.0 - smoothstep(0.4 * reach2, reach2, dist2);
        weight *= smoothstep(0.0, 0.045, min(edge.x, edge.y));
        vec3 radiance = max(textureLod(hdrScene, at, 0.0).rgb, vec3(0.0));
        float peak = max(radiance.r, max(radiance.g, radiance.b));
        incident += radiance * (weight * 4.0 / max(4.0, peak));
    }

    // The forward HDR input has lit color in place of material albedo.
    // Preserve receiver hue and reduce the bounce on dark surfaces.
    vec3 diffuseReflectance = min(vec3(0.85), surface / (0.25 + surfacePeak));
    return incident * diffuseReflectance * (1.0 - smoothstep(28.0, 48.0, p.z));
}
