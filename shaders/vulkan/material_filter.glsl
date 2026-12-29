// Scalar material filtering helpers. The CPU regression tests compile the
// same functions to cover the bounds and neutral-input behavior.
// The two extra weather bands are separated by unused UNORM16 codes.
// Round away sub-code interpolation noise so dry materials stay exactly dry.
bool materialTerrain(float response) { return response > 0.30F && response < 0.390625F; }
bool materialThinFoliage(float response) { return response >= 0.390625F && response < 0.5F; }

// Layer 0 is the conventional material. Round the packed UNORM before
// splitting dampness and substrate so a dry boundary stays dry.
int terrainLayer(float response) {
    if (response <= 0.25390625F || response >= 0.296875F) return 0;
    int code = int(round(response * 65535.0F)) - 16896;
    return code >= 0 && code < 2560 && (code & 511) <= 255 ? 1 + code / 512 : 0;
}

float materialProfileWetness(float response) {
    int layer = terrainLayer(response);
    if (layer > 0) return float(int(round(response * 65535.0F)) & 255) / 255.0F;
    if (response <= 0.28125F) return clamp(response * 4.0F, 0.0F, 1.0F);
    if (response >= 0.5F) return 0.0F;
    float base = materialTerrain(response) ? 20480.0F : 26624.0F;
    float code = round(response * 65535.0F - base);
    return clamp(code / 4096.0F, 0.0F, 1.0F);
}

// For a linearly varying perceptual roughness r, GGX uses r^4. A box
// footprint has variance |grad r|^2 / 12. Keep the second-order term of
// E[r^4], ignoring a UNORM8 step and bounding discontinuities like normal maps.
float materialRoughnessVariance(float roughness, float gradientSquared) {
    float spread = max(0.0F, gradientSquared - 2.0F / (255.0F * 255.0F));
    return min(0.04F, 0.5F * roughness * roughness * spread);
}

float materialLeafTransmission(float roughness, float metallic, float snow) {
    // Reserve part of the diffuse budget for transport through the blade.
    // Snow, conductors and smooth waxy surfaces transmit less.
    return (0.12F + 0.18F * roughness) * (1.0F - metallic) * (1.0F - snow);
}

// Per-fragment solar lobe supplied to each direct-light implementation.
// The reflected albedo already excludes this share. Undo that attenuation
// for the transmitted term only. Both lobes use the same shadow lookup.
float materialTransmittedSun = 0.0F;
float materialBacklight(float cosine, float fraction) {
    const float diffuse = 0.96F / 3.141592653589793F;
    return clamp(-cosine, 0.0F, 1.0F) * diffuse * fraction / (1.0F - fraction);
}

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
