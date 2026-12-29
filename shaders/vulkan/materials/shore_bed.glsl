// The lake is opaque. Extend its low-frequency baked colour with a
// submerged shingle bed. Sample in metres so the grains stay fixed as the
// waves, camera and shadow move. Filter before shading or absorption.
vec3 shoreBed(vec3 base, vec2 worldXZ, float footprint, float depth) {
    float shelf = 1.0 - smoothstep(0.10, 1.65, depth);
    if (shelf <= 0.0) return base;
    float stones = materialFallbackDetailWeight(footprint * 5.5);
    float grain = materialFallbackDetailWeight(footprint * 23.0);
    float variation = 0.0;
    if (stones > 0.0)
        variation += stones * (weatherField(worldXZ * 5.5) - 0.5);
    if (grain > 0.0)
        variation += grain * (weatherField(worldXZ * 23.0 + vec2(3.2, 1.7)) - 0.5) * 0.62;
    vec3 gravel = vec3(0.145, 0.116, 0.084) * (1.0 + variation);
    return mix(base, 0.48 * base + gravel, shelf);
}
