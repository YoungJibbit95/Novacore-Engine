#ifndef NOVACORE_REFERENCE_LOOK
#define NOVACORE_REFERENCE_LOOK 1
#endif

#if NOVACORE_REFERENCE_LOOK
// Four travelling modes in a wind-aligned frame. k is measured in rad/m,
// height in metres. Project the pixel onto each wave vector independently:
// distant crests spanning several pixels across the wind can still resolve
// even when the footprint along the view is large.
vec2 windWaveBand(vec2 p, vec2 dx, vec2 dy, float timePhase,
                  vec4 along, vec4 across, vec4 cycles, vec4 height, vec4 offset,
                  inout float variance) {
    vec4 phaseDx = dx.x * along + dx.y * across;
    vec4 phaseDy = dy.x * along + dy.y * across;
    vec4 footprint = sqrt(phaseDx * phaseDx + phaseDy * phaseDy);
    vec4 resolved = 1.0 - smoothstep(vec4(0.45), vec4(2.85), footprint);
    // A sinusoid's mean squared slope is (height * |k|)^2 / 2. Transfer
    // the missing power, not the missing amplitude, to both GGX paths.
    vec4 power = 0.5 * height * height * (along * along + across * across);
    variance += dot(power, 1.0 - resolved * resolved);
    vec4 phase = p.x * along + p.y * across + offset
               - 6.28318530718 * fract(cycles * timePhase);
    vec4 slope = height * resolved * cos(phase);
    return vec2(dot(along, slope), dot(across, slope));
}
#else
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
#endif

vec3 rippleSurfaceNormal(vec3 normal, float geometricY, vec2 worldXZ, float timePhase, inout float mapVariance) {
    float variance = 0.0;
#if NOVACORE_REFERENCE_LOOK
    // Same +X:+Z drift as the atmosphere's (0.0625, 0.03125) cloud field.
    // The surface clock can freeze independently of clouds and camera motion.
    const vec2 wind = vec2(0.89442719, 0.44721360);
    const vec2 crosswind = vec2(-wind.y, wind.x);
    vec2 p = vec2(dot(worldXZ, wind), dot(worldXZ, crosswind));
    vec2 dx = dFdx(p), dy = dFdy(p);
    // Quantize sqrt(g*k + surface_tension/density*k^3) to whole cycles
    // per 32 s. Long modes travel together, shorter ones spread in angle.
    // The differing group velocities create moving patches of interference.
    vec2 gradient = windWaveBand(p, dx, dy, timePhase,
        vec4(1.35, 2.50, 4.00, 5.30), vec4(0.17, -0.88, 0.38, -2.62),
        vec4(19, 26, 32, 39), vec4(0.027193, 0.016979, 0.013439, 0.005074),
        vec4(0.23, 2.36, 4.18, 1.79), variance);
    gradient += windWaveBand(p, dx, dy, timePhase,
        vec4(8.95, 11.30, 15.20, 22.10), vec4(2.10, -1.70, 9.30, -13.70),
        vec4(48, 54, 67, 82), vec4(0.005548, 0.003850, 0.001796, 0.000961),
        vec4(3.43, 0.76, 5.31, 2.69), variance);
    gradient += windWaveBand(p, dx, dy, timePhase,
        vec4(33.0, 43.5, 44.7, 104.0), vec4(12.7, -31.6, 62.2, -38.5),
        vec4(95, 118, 143, 176), vec4(0.000679, 0.000353, 0.000196, 0.000099),
        vec4(4.95, 1.05, 2.04, 5.82), variance);
    vec2 slope = wind * gradient.x + crosswind * gradient.y;
#else
    vec2 slope = rippleSlope(worldXZ, timePhase,
        vec4(3.2, 6.9, -5.3, 14.6), vec4(1.3, -3.4, 10.1, 8.7),
        vec4(30, 44, 54, 66), vec4(0.015, 0.0058, 0.0024, 0.0016), vec4(0.2, 2.3, 4.1, 1.7), variance);
    slope += rippleSlope(worldXZ, timePhase,
        vec4(20.3, -14.1, 39.2, 67.4), vec4(-17.2, 32.5, 28.1, -22.4),
        vec4(82, 95, 111, 134), vec4(0.00086, 0.00046, 0.00032, 0.00017), vec4(3.5, 0.7, 5.3, 2.6), variance);
#endif
    // Preserve authored side walls and undersides. Retain the normal map
    // detail by applying the perturbation in the existing tangent plane.
    float mask = smoothstep(0.48, 0.88, geometricY);
    vec3 tilt = vec3(slope.x, 0.0, slope.y);
    mapVariance += variance * mask * mask;
    return normalize(normal - mask * (tilt - normal * dot(tilt, normal)));
}
