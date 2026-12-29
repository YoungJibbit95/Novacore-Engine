// Linear RGB. Scale all channels together so narrow-band emitters keep
// their hue. Suppress isolated hot samples above diffuse white smoothly.
vec3 extractedLight(vec3 radiance, float threshold) {
    float peak = max(radiance.x, max(radiance.y, radiance.z));
    float knee = max(0.0001, 0.25 * threshold);
    float soft = clamp(peak - threshold + knee, 0.0, 2.0 * knee);
    float energy = max(peak - threshold, soft * soft / (4.0 * knee));
    float limited = energy / (1.0 + energy * (1.0 / 12.0));
    return radiance * (limited / max(peak, 0.0001));
}

float logLight(vec3 c) {
    return log2(clamp(dot(c, vec3(0.2126, 0.7152, 0.0722)), 0.0078125, 4.0));
}

// The five normalized filters redistribute part of the excess, not the
// diffuse base. A constant field and zero radiance are both fixed points.
vec3 scatterLight(vec3 scene, vec3 blurred, float gain, float threshold) {
    return scene + gain * (blurred - extractedLight(scene, threshold));
}

float meterTarget(float logMean) {
    // Partial compensation around 18% grey keeps shade darker than sun.
    return clamp(0.56 * (log2(0.18) - logMean), -1.35, 1.15);
}

float approachEv(float current, float target, float seconds) {
    // An explicit discontinuity snaps to the new scene on the first frame.
    if (seconds < 0.0) return target;
    float delta = target - current;
    float travel = max(abs(delta) - 0.018, 0.0);
    float rate = delta < 0.0 ? 8.0 : 3.2;
    return current + sign(delta) * travel * (1.0 - exp2(-rate * seconds));
}
