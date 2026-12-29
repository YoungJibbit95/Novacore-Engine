// Both sampling rates remove the same fraction of direct light. Flatten the
// response at a grazing miss and at full coverage, before the distance fade.
float contactResponse(float occlusion, float solarShare, float reachWeight, int quality) {
    if (quality <= 0) return 0.0;
    float coverage = smoothstep(0.0, 1.0, occlusion);
    return 0.40 * clamp(solarShare, 0.0, 1.0) * coverage * clamp(reachWeight, 0.0, 1.0);
}

// Compare the shaded centre with unclipped history in the resolve's luma
// space. At fixed depth a moving caster can leave both samples inside the
// neighbourhood box. Only reduce existing confidence, never widen the box.
float contactHistoryWeight(vec3 current, vec3 previous, float attenuation, float solarShare) {
    float now = dot(current, vec3(0.25, 0.5, 0.25));
    float old = dot(previous, vec3(0.25, 0.5, 0.25));
    // Allow small coverage jitter in proportion to the possible contact
    // change in this direction. A shadow-map takeover can drop BOTH inputs
    // to zero, so the radiance test must still run in that case.
    float swing = old > now ? attenuation : max(0.40 * solarShare - attenuation, 0.0);
    float scale = max(now, old) + 0.006;
    return 1.0 - smoothstep((0.025 + 0.04 * swing) * scale,
                            (0.070 + 0.10 * swing) * scale, abs(now - old));
}
