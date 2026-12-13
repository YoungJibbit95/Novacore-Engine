// The derivative of four sinusoidal height components gives a world-space
// slope. Spatial frequencies are radians per metre. Integer cycle counts
// over the 32-second clock approximate deep-water dispersion and loop cleanly.
vec2 rippleSlope(vec2 p, float timePhase, vec4 kx, vec4 kz, vec4 cycles,
                 vec4 amplitude, vec4 offset, inout float variance) {
    vec4 spatial = p.x * kx + p.y * kz;
    // Fade before the Nyquist limit. Unresolved slopes widen the existing
    // GGX lobe and environment footprint instead of producing distant sparkle.
    vec4 resolved = 1.0 - smoothstep(vec4(0.65), vec4(3.0), fwidth(spatial));
    vec4 phase = spatial - 6.28318530718 * cycles * timePhase + offset;
    vec4 gradient = amplitude * resolved * cos(phase);
    vec4 meanSquare = 0.5 * amplitude * amplitude * (kx * kx + kz * kz);
    variance += dot(meanSquare, 1.0 - resolved * resolved);
    return vec2(dot(kx, gradient), dot(kz, gradient));
}

vec3 rippleSurfaceNormal(vec3 normal, float geometricY, vec2 worldXZ, float timePhase, inout float mapVariance) {
    float variance = 0.0;
    vec2 slope = rippleSlope(worldXZ, timePhase,
        vec4(3.2, 6.9, -5.3, 14.6), vec4(1.3, -3.4, 10.1, 8.7),
        vec4(30, 44, 54, 66), vec4(0.015, 0.0058, 0.0024, 0.0016), vec4(0.2, 2.3, 4.1, 1.7), variance);
    slope += rippleSlope(worldXZ, timePhase,
        vec4(20.3, -14.1, 39.2, 67.4), vec4(-17.2, 32.5, 28.1, -22.4),
        vec4(82, 95, 111, 134), vec4(0.00086, 0.00046, 0.00032, 0.00017), vec4(3.5, 0.7, 5.3, 2.6), variance);
    // Preserve authored side walls and undersides. Retain the normal map
    // detail by applying the perturbation in the existing tangent plane.
    float mask = smoothstep(0.48, 0.88, geometricY);
    vec3 tilt = vec3(slope.x, 0.0, slope.y);
    mapVariance += variance * mask * mask;
    return normalize(normal - mask * (tilt - normal * dot(tilt, normal)));
}
