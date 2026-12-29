// Returns view-ray travel in metres and confidence. The caller has already
// masked unsupported receivers and classified the centre depth and lighting.
vec2 contactWork(ivec2 pixel, ivec2 extent, vec3 origin, vec3 sun, float solarShare, int quality,
                 float sunHeight) {
    // At low sun, distant facade relief can still occupy several samples
    // even after the projected size of a near-field ray has collapsed.
    float grazing = 1.0 - smoothstep(0.10, 0.42, sunHeight);
    float nearLimit = frame.projection.z + 0.28;
    float farLimit = quality == 1 ? 26.0 + 26.0 * grazing : 36.0 + 44.0 * grazing;
    if (quality <= 0 || solarShare <= 0.02 || origin.z <= nearLimit || origin.z >= farLimit)
        return vec2(0.0);
    float reach = 0.28 + grazing * min(max(origin.z - 14.0, 0.0) * 0.009, 0.37);

    // Keep even the last tap inside the image. A symmetric inset shortens
    // the ray continuously when the camera turns through a screen edge.
    ivec2 inset = min(pixel, extent - pixel - 1);
    float limit = min(quality == 1 ? 23.5 : 39.5, float(min(inset.x, inset.y)));
    if (limit <= 1.25) return vec2(0.0);

    // Projected displacement at distance t is slope * t / (z + t * sun.z).
    // Cancel jitter at the pixel centre and solve for t, including when
    // travelling towards the eye. A linear pixels-per-metre cap overshoots.
    vec2 axis = vec2(extent) * (0.5 * sun.xy / frame.projection.xy + (0.5 + frame.sampling.xy) * sun.z);
    float slope = length(axis - (vec2(pixel) + 0.5) * sun.z);
    float span = min(limit, slope * reach / (origin.z + reach * sun.z));
    if (span <= 1.25) return vec2(0.0);
    reach = min(reach, limit * origin.z / max(slope - limit * sun.z, 0.0001));

    float weight = smoothstep(1.25, 4.0, span) * smoothstep(0.02, 0.10, solarShare);
    weight *= smoothstep(nearLimit, nearLimit + 0.2, origin.z);
    weight *= 1.0 - smoothstep(farLimit * 0.7, farLimit, origin.z);
    return vec2(reach, weight);
}
