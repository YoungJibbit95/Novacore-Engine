// Scalar fog integration shared with sky_environment_tests.cpp.
const int fogShadowSamples = 6;

float fogDensityScale(float banks, float wisps) {
    // Both noise fields have a mean of 0.5. Bound the deviation from the
    // analytic optical depth, including for nearly opaque fog.
    return 1.0F + (banks - 0.5F) * 0.52F + (wisps - 0.5F) * 0.20F;
}

float fogSampleWeight(float fraction, float logDensityChange, float opticalDepth) {
    // Approximate the incoming transmittance at each stratum with the
    // segment's average extinction. Only ratios between weights matter.
    float slope = clamp(logDensityChange - opticalDepth, -16.0F, 16.0F);
    return exp((fraction - 0.5F) * slope);
}

float fogSampleWeightRatio(float logDensityChange, float opticalDepth) {
    return fogSampleWeight(0.5F + 1.0F / float(fogShadowSamples), logDensityChange, opticalDepth);
}

float fogSunVisibility(float blockedWeight, float totalWeight, float coverage) {
    // Retain a small diffuse contribution in deep shadow. Beyond the shadow
    // radius the analytic atmosphere supplies the remaining path length.
    return 1.0F - 0.90F * coverage * (blockedWeight / max(totalWeight, 0.00001F));
}
