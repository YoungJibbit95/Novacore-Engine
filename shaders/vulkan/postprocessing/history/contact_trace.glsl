// Short, camera-visible blockers of direct sun. A point fetch cannot invent
// an intersection by interpolating between a silhouette and the background.
float contactTrace(ivec2 pixel, ivec2 extent, vec3 origin, vec3 sun, float reach, int quality) {
    vec3 endPoint = origin + sun * reach;
    if (quality <= 0 || reach <= 0.0 || endPoint.z <= frame.projection.z) return 0.0;
    vec2 delta = sceneUv(endPoint) * vec2(extent) - (vec2(pixel) + 0.5);
    float span = max(abs(delta.x), abs(delta.y));
    if (span <= 1.0) return 0.0;

    // March whole pixels on the major axis. Only the minor axis is rounded.
    // Raw depth is affine on a projected plane. One transverse neighbour
    // estimates exactly the slope needed to reject that plane's staircase.
    // A discontinuity at the neighbour may only *reduce* a possible hit.
    bool horizontal = abs(delta.x) >= abs(delta.y);
    vec2 stepPx = delta / span;
    ivec2 side = horizontal ? ivec2(0, 1) : ivec2(1, 0);
    if (any(greaterThanEqual(pixel + side, extent))) side = -side;
    if (any(lessThan(pixel + side, ivec2(0)))) return 0.0;
    float scale = origin.z * origin.z * (1.0 / frame.projection.z - 1.0 / frame.projection.w);
    float center = (1.0 - frame.projection.z / origin.z) / (1.0 - frame.projection.z / frame.projection.w);
    float sideSlope = (texelFetch(worldDepth, pixel + side, 0).r - center) * scale;
    // Compare inverse depths in metres at the receiver. The perspective
    // correction keeps the light ray straight even towards the camera.
    float raySlope = reach * sun.z * origin.z / (span * endPoint.z);
    float pitch = 2.0 * frame.projection.y * origin.z / float(extent.y);
    float bias = 0.002 + 0.16 * pitch + scale * 1.8e-7;
    // Bound the apparent thickness in metres, with extra depth uncertainty
    // on distant receivers. Never follow an unrelated foreground fragment.
    float thickness = min(0.18, 0.095 + pitch);
    int count = quality == 1 ? 4 : 8;
    float blocked = 0.0;
    float previousGap = 0.0;
    for (int i = 1; i <= count; ++i) {
        // Fixed near-biased offsets keep adjacent contacts coherent across
        // jitter phases. No per-frame phase or distance-dependent rescaling.
        float s = float(i + max(i - 4, 0) * max(i - 4, 0) / 2);
        if (s >= span) break;
        vec2 shift = stepPx * s;
        ivec2 offset = ivec2(floor(shift + 0.5));
        ivec2 at = pixel + offset;
        if (any(lessThan(at, ivec2(0))) || any(greaterThanEqual(at, extent))) break;
        float raw = texelFetch(worldDepth, at, 0).r;
        float gap = s * raySlope + (center - raw) * scale;
        // A foreground layer hides the rest of the ray. Never resume on
        // unrelated depth behind it, or use sky as a blocker.
        if (raw >= 1.0 || gap >= thickness) break;
        vec2 errorPx = vec2(offset) - shift;
        float error = errorPx.x * float(side.x) + errorPx.y * float(side.y);
        // A thin blocker can move across a pixel centre with the jitter.
        // Extend its front only at an approaching depth discontinuity.
        // Never dilate a feature across a flat or receding plane.
        float crossing = min(0.014, pitch * 1.25) *
                         smoothstep(0.025, 0.060, gap - previousGap);
        float clearance = gap + min(0.0, error * sideSlope) + crossing;
        previousGap = gap;
        float hit = smoothstep(bias, 2.0 * bias, clearance);
        hit *= 1.0 - smoothstep(thickness * 0.80, thickness, gap);
        hit *= 1.0 - smoothstep(0.45 * span, span, s);
        // Only a stronger, geometrically plausible hit needs a point read
        // from the existing opaque HDR image. Never interpolate flag bits.
        if (hit > blocked && contactCasts(texelFetch(hdrScene, at, 0).a)) {
            blocked = hit;
            if (blocked >= 1.0) break;
        }
    }
    return blocked;
}
