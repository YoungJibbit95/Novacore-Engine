// Scalar fog integration shared with sky_environment_tests.cpp.
const int fogShadowSamples = 6;

// Average of exp(clamp(logDensity, -16, 3)) along a straight segment.
// Clip the integration intervals as well as the endpoint densities. A high
// camera otherwise stretches the whole lower atmosphere up to its altitude.
float fogMeanDensity(float beginLog, float endLog) {
    float hi = max(beginLog, endLog);
    float lo = beginLog < endLog ? beginLog : endLog;
    float top = clamp(hi, -16.0F, 3.0F);
    float bottom = clamp(lo, -16.0F, 3.0F);
    float span = top - bottom;
    if (span == 0.0F) return exp(top);
    float mean = exp(top) * (span < 0.01F
        ? 1.0F - 0.5F * span + span * span / 6.0F
        : (1.0F - exp(-span)) / span);
    if (top == hi && bottom == lo) return mean;
    float lowerPlateau = max(-16.0F - lo, 0.0F);
    float upperPlateau = max(hi - 3.0F, 0.0F);
    return (lowerPlateau * 0.000000112535175F + span * mean + upperPlateau * 20.085537F) / (hi - lo);
}

float fogDensityScale(float banks, float wisps) {
    // Both noise fields have a mean of 0.5. Bound the deviation from the
    // analytic optical depth, including for nearly opaque fog.
    return 1.0F + (banks - 0.5F) * 0.52F + (wisps - 0.5F) * 0.20F;
}

// Fraction of all visible single scattering that originated before the end
// of the shadow map. In thick fog a nearby occluder can shape most of it.
float fogScatterFraction(float coveredDepth, float transmittance) {
    return clamp((1.0F - exp(-coveredDepth)) / max(1.0F - transmittance, 1e-8F), 0.0F, 1.0F);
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
