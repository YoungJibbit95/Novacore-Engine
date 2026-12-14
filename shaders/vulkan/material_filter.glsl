// Scalar material filtering helpers. The CPU regression tests compile the
// same functions to cover the bounds and neutral-input behavior.
float materialNormalMapVariance(float meanLengthSquared, float normalScale) {
    // Filtered unit normals shorten as their directions diverge. Tolerate
    // the signed length error from quantizing an RGB8 normal before filtering.
    float variation = max(0.0F, 1.0F - meanLengthSquared - 0.028F);
    float scale = min(abs(normalScale), 2.0F);
    return min(variation * (scale * scale) * 0.12F, 0.125F);
}

float materialGgxAlphaSquared(float perceptualRoughness, float normalVariance) {
    float alpha = perceptualRoughness * perceptualRoughness;
    return min(alpha * alpha + normalVariance, 1.0F);
}

float materialEffectiveRoughness(float roughness, float normalVariance, float alphaSquared) {
    return normalVariance > 0.0F ? sqrt(sqrt(alphaSquared)) : roughness;
}

// A perturbed shading normal can reflect the sky through the smooth surface.
// Fade that part of the specular lobe below the local mesh horizon.
float materialHorizonVisibility(float reflectionElevation) {
    float visibility = clamp(1.0F + reflectionElevation, 0.0F, 1.0F);
    return visibility * visibility;
}

float materialFallbackDetailWeight(float cellsPerPixel) {
    // The grain has two cells per weave period. Fade before either becomes
    // a subpixel pattern, leaving its average albedo in distant fragments.
    float fade = clamp((cellsPerPixel - 0.12F) / 0.23F, 0.0F, 1.0F);
    return 1.0F - fade * fade * (3.0F - 2.0F * fade);
}

float materialSchlickWeight(float cosine) {
    float complement = 1.0F - cosine;
    float squared = complement * complement;
    return squared * squared * complement;
}
