// Keep the clipping box in luma and chroma so high-contrast color edges retain
// their current color when history is pulled toward the nearest valid sample.
vec3 historyColorSpace(vec3 rgb) {
    return vec3(dot(rgb, vec3(0.25, 0.5, 0.25)),
                0.5 * (rgb.r - rgb.b),
                0.5 * rgb.g - 0.25 * (rgb.r + rgb.b));
}

vec3 historyLinearRgb(vec3 ycocg) {
    return vec3(ycocg.x + ycocg.y - ycocg.z,
                ycocg.x + ycocg.z,
                ycocg.x - ycocg.y - ycocg.z);
}

// A stationary pixel accumulates coverage, including alternating sky/leaf
// samples. Limit the previous value to the current cross to release moved
// props and light changes. A zero history depth marks excluded geometry.
vec3 resolveStationary(ivec2 pixel, vec3 current, float depth) {
    vec4 old = texelFetch(previousScene, pixel, 0);
    if (old.a == 0.0 || any(isnan(old.rgb)) || any(isinf(old.rgb))) return current;
    // Keep near-field disocclusions immediate, including a rigid object
    // crossing in front of distant foliage. Distant depth changes can be
    // alternating coverage. Give those a shorter history than stable color.
    bool changed = abs(depth - old.a) > 0.015 + 0.0125 * abs(depth);
    if (changed && ((depth > 0.0 && depth < 5.0) || (old.a > 0.0 && old.a < 5.0))) return current;
    vec3 lo = current, hi = current;
    const ivec2 offset[4] = ivec2[4](ivec2(-1, 0), ivec2(1, 0), ivec2(0, -1), ivec2(0, 1));
    ivec2 last = textureSize(hdrScene, 0) - 1;
    for (int i = 0; i < 4; ++i) {
        vec3 sampleColor = texelFetch(hdrScene, clamp(pixel + offset[i], ivec2(0), last), 0).rgb;
        lo = min(lo, sampleColor);
        hi = max(hi, sampleColor);
    }
    return mix(current, clamp(old.rgb, lo, hi), min(frame.sampling.z, changed ? 0.75 : 0.875));
}

vec3 resolveHistory(ivec2 pixel, vec2 uv, vec2 texel, vec3 p, vec3 current) {
    // Clip W is positive forward view depth in the previous camera. The
    // transform includes both camera movement and the previous pixel jitter.
    vec4 oldClip = frame.previousClipFromView * vec4(p, 1.0);
    if (!(oldClip.w > 0.0 && oldClip.z >= 0.0 && oldClip.z <= oldClip.w)) return current;
    vec2 oldUv = 0.5 + 0.5 * oldClip.xy / oldClip.w;
    if (!(all(greaterThanEqual(oldUv, vec2(0.0))) && all(lessThan(oldUv, vec2(1.0)))))
        return current;

    // Backward screen-space motion in raster pixels. Leave subpixel shifts,
    // including the jitter cycle of an otherwise stationary camera, unpenalized.
    vec2 motion = (oldUv - uv) / texel;
    float speed = length(motion);
    if (speed >= 24.0) return current;

    // Test the depth at each contributor to the bilinear RGB sample. Testing
    // interpolated depth alone can mistake a near/far mixture for this surface.
    float depthTolerance = min(0.1 * oldClip.w, 0.015 + 0.0125 * oldClip.w);
    vec4 depths = textureGather(previousScene, oldUv, 3);
    vec2 f = fract(oldUv / texel - 0.5);
    vec4 footprint = vec4((1.0 - f.x) * f.y, f.x * f.y,
                          f.x * (1.0 - f.y), (1.0 - f.x) * (1.0 - f.y));
    bvec4 matchingDepth = lessThanEqual(abs(depths - oldClip.w), vec4(depthTolerance));
    vec4 rejected = mix(footprint, vec4(0.0), matchingDepth);
    if (dot(rejected, vec4(1.0)) > 0.02) return current;
    vec3 prior = textureLod(previousScene, oldUv, 0.0).rgb;
    if (any(isnan(prior)) || any(isinf(prior))) return current;

    const ivec2 offset[4] = ivec2[4](ivec2(-1, 0), ivec2(1, 0), ivec2(0, -1), ivec2(0, 1));
    ivec2 last = textureSize(hdrScene, 0) - 1;
    vec3 center = historyColorSpace(current);
    vec3 minColor = center;
    vec3 maxColor = center;
    vec3 sum = center;
    vec3 squareSum = center * center;
    float edgeCount = 0.0;
    float sampleCount = 1.0;
    for (int i = 0; i < 4; ++i) {
        ivec2 at = clamp(pixel + offset[i], ivec2(0), last);
        float raw = texelFetch(worldDepth, at, 0).r;
        if (raw >= 1.0 || abs(viewDepth(raw) - p.z) > 0.02 + 0.02 * p.z) {
            edgeCount += 1.0;
            continue;
        }
        sampleCount += 1.0;
        // Keep current indirect light and reflection in the clipping box.
        // The neighboring scene colors provide a bound for local contrast.
        vec3 color = historyColorSpace(texelFetch(hdrScene, at, 0).rgb);
        minColor = min(minColor, color);
        maxColor = max(maxColor, color);
        sum += color;
        squareSum += color * color;
    }

    vec3 mean = sum / sampleCount;
    vec3 sigma = sqrt(max(squareSum / sampleCount - mean * mean, vec3(0.0)));
    float width = mix(1.65, 1.05, smoothstep(1.0, 10.0, speed));
    vec3 lo = max(minColor, min(center, mean - width * sigma));
    vec3 hi = min(maxColor, max(center, mean + width * sigma));
    vec3 change = historyColorSpace(prior) - center;
    vec3 room = mix(center - lo, hi - center, greaterThanEqual(change, vec3(0.0)));
    vec3 clipRatio = mix(vec3(1.0), room / max(abs(change), vec3(1e-5)),
                         greaterThan(abs(change), vec3(1e-5)));
    float clip = min(1.0, min(clipRatio.x, min(clipRatio.y, clipRatio.z)));
    float confidence = (1.0 - smoothstep(1.0, 24.0, speed)) * (1.0 - 0.20 * edgeCount);
    return current + historyLinearRgb(change) * (frame.sampling.z * confidence * clip);
}
