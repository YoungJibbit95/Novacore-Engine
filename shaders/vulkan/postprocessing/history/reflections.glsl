// Only mix radiance from the same depth layer. The HDR sampler is linear,
// so use point fetches here to keep sky and foreground out of the footprint.
vec3 reflectionRadiance(vec2 hit, vec2 texel, float z, float spread) {
    ivec2 pixel = ivec2(hit / texel);
    vec3 sum = texelFetch(hdrScene, pixel, 0).rgb;
    if (spread < 0.5) return sum;

    const ivec2 offsets[4] = ivec2[4](ivec2(-1, 0), ivec2(1, 0), ivec2(0, -1), ivec2(0, 1));
    int radius = int(min(spread + 0.5, 3.0));
    float weight = 1.0;
    for (int i = 0; i < 4; ++i) {
        ivec2 tap = pixel + radius * offsets[i];
        float depth = texelFetch(worldDepth, tap, 0).r;
        if (depth < 1.0 && abs(viewDepth(depth) - z) < 0.02 * z) {
            sum += texelFetch(hdrScene, tap, 0).rgb;
            weight += 1.0;
        }
    }
    return sum / weight;
}

vec3 localReflection(vec2 uv, vec2 texel, vec3 p, vec3 normal, float roughness, vec3 base) {
    if (roughness >= 0.83) return vec3(0);
    vec3 incident = normalize(p);
    float facing = -dot(incident, normal);
    vec3 ray = reflect(incident, normal);
    // Rays toward the camera mostly see missing back faces. Ignore those
    // and near-tangent reconstructed normals with unreliable separation.
    if (ray.z <= 0.04 || facing <= 0.025) return vec3(0);

    // Quadratic view-space distances favor nearby contacts. Require a
    // sample in front of geometry before considering a crossing.
    const float reach = 20.0;
    float front = 0.0;
    float frontDepth = 0.0;
    for (int i = 1; i <= 12; ++i) {
        float t = float(i) / 12.0;
        float back = reach * t * t;
        vec3 samplePoint = p + ray * back;
        vec2 hit = sceneUv(samplePoint);
        if (any(greaterThanEqual(abs(hit - 0.5), vec2(0.5)))) break;
        float raw = textureLod(worldDepth, hit, 0).r;
        float z = viewDepth(raw);
        if (raw >= 1.0 || samplePoint.z < z) {
            front = back;
            frontDepth = raw < 1.0 ? z : 0.0;
            continue;
        }
        if (front == 0.0) break;

        for (int j = 0; j < 5; ++j) {
            float mid = (front + back) * 0.5;
            vec3 q = p + ray * mid;
            vec2 coord = sceneUv(q);
            float d = textureLod(worldDepth, coord, 0).r;
            float sceneZ = viewDepth(d);
            if (d >= 1.0 || q.z < sceneZ) {
                front = mid;
                frontDepth = d < 1.0 ? sceneZ : 0.0;
            } else {
                back = mid;
                hit = coord;
                z = sceneZ;
            }
        }

        // A narrow ray interval can straddle a silhouette even when its
        // back endpoint lies within thickness. Require scene depth on both
        // sides and fade as the sampled depth layers diverge.
        float gap = p.z + ray.z * back - z;
        float thickness = 0.075 + 0.006 * z;
        float depthJump = abs(frontDepth - z);
        if (frontDepth == 0.0 || depthJump >= 2.0 * thickness || gap >= thickness) break;
        vec2 edge = min(hit, 1.0 - hit);
        float pixels = length((hit - uv) / texel);
        if (pixels <= 2.0 || any(lessThan(edge, 4.0 * texel))) break;
        float confidence = 1.0 - smoothstep(0.3 * thickness, thickness, gap);
        confidence *= 1.0 - smoothstep(thickness, 2.0 * thickness, depthJump);
        confidence *= smoothstep(2.0, 7.0, pixels) * smoothstep(0.0, 0.075, min(edge.x, edge.y));
        confidence *= (1.0 - smoothstep(0.7 * reach, reach, back)) * (1.0 - smoothstep(45.0, 65.0, p.z));
        confidence *= smoothstep(0.04, 0.2, ray.z) * smoothstep(0.025, 0.1, facing);

        float spread = roughness * roughness * pixels * 0.07;
        vec3 radiance = reflectionRadiance(hit, texel, z, spread);
        // No separate specular buffer. Approximate a dielectric Fresnel mix
        // against the lit surface so equal radiance never adds energy.
        float grazing = 1.0 - clamp(facing, 0.0, 1.0);
        float fresnel = 0.04 + 0.42 * pow(grazing, 5.0);
        float gloss = 1.0 - smoothstep(0.15, 0.83, roughness);
        return (radiance - base) * (confidence * gloss * fresnel);
    }
    return vec3(0);
}
