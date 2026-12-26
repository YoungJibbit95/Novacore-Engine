#ifndef NOVACORE_DAYLIGHT_TRANSPORT
#define NOVACORE_DAYLIGHT_TRANSPORT

// Linear operators shared by the sky view, prefiltered IBL and camera ray.
// The scalar CPU contract test also compiles these expressions.
vec3 daylightRadiance(vec3 weights, vec3 zenith, vec3 horizon, vec3 ground) {
    return zenith * weights.x + horizon * weights.y + ground * weights.z;
}

float molecularPhase(float cosine) {
    return 0.75F * (1.0F + cosine * cosine);
}

float cloudDeckShift(float cover) {
    return 0.17F * (cover - 0.35F);
}

// Sun elevation sine, from civil twilight to broad daylight. No clock
// dependency: latitude, season and arbitrary north rotations still work.
float twilightWeight(float sunY) {
    float t = clamp((sunY + 0.105F) * 12.5F, 0.0F, 1.0F)
            * clamp((0.32F - sunY) * 4.0F, 0.0F, 1.0F);
    return t * t * (3.0F - 2.0F * t);
}

// A broad cool anti-solar hemisphere with a warm, narrower solar arc.
// The same directional field drives sky, reflected rays and distant fog.
vec3 twilightAir(vec3 light, float sunCosine, float rayY, float amount) {
    float front = max(sunCosine, 0.0F);
    float arc = front * front * front * front;
    float band = amount / (1.0F + 30.0F * rayY * rayY);
    vec3 gain = mix(vec3(0.44F, 0.79F, 1.18F), vec3(1.72F, 1.18F, 0.76F), arc);
    return mix(light, light * gain, band);
}

// Curved layer with a finite grazing path. Optical depth controls both
// disc extinction and the amount of cloud radiance entering the view.
float cloudOpacity(float density, float cover, float rayY) {
    float path = 1.3F / (0.46F + 0.84F * rayY);
    return 1.0F - exp(-density * cover * (1.2F + cover) * path);
}

// The tall molecular column remains visible from above the low fog banks.
// Integrate the exponential profile along an arbitrary segment. Near the
// horizon the midpoint limit avoids cancellation. Units are world metres.
float molecularDepth(float eyeHeight, float endHeight, float distanceInAir) {
    const float reciprocalHeight = 1.0F / 8000.0F;
    float a = clamp(-eyeHeight * reciprocalHeight, -16.0F, 1.0F);
    float b = clamp(-endHeight * reciprocalHeight, -16.0F, 1.0F);
    float slope = abs(b - a);
    float average = slope < 0.01F ? 1.0F - 0.5F * slope + slope * slope / 6.0F
                                  : (1.0F - exp(-slope)) / slope;
    return 0.000018F * distanceInAir * exp(max(a, b)) * average;
}

// Return source radiance. The caller integrates it once using 1-exp(-tau).
// Visibility masks only single scatter from the sun, not the diffuse field.
vec3 daylightInscatter(vec3 horizon, vec3 zenith, vec3 ground, vec3 key,
                       float rayY, float sunCosine, float miePhase, float molecularFraction,
                       float visibility) {
    float upward = clamp(rayY, 0.0F, 1.0F);
    float downward = clamp(-rayY, 0.0F, 1.0F);
    vec3 diffuse = mix(horizon, zenith, upward * upward);
    diffuse = mix(diffuse, ground, 0.5F * downward * downward);
    vec3 molecular = vec3(0.32F, 0.62F, 1.0F) * molecularPhase(sunCosine);
    vec3 phase = mix(vec3(miePhase, miePhase, miePhase), molecular, molecularFraction);
    return diffuse + key * phase * (0.055F * visibility);
}

#endif
