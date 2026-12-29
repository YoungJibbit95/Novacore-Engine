// The regular material contract occupies [-1,7]. Use the 13 remaining
// normal positive half-float exponents, retaining ten roughness bits.
// No filtered access to this tag is permitted. WorldHistory removes it
// before interpreting near-field roughness or storing view depth.
float contactHint(float roughness, vec3 directSun, vec3 source) {
    if (!(roughness >= 0.0 && roughness <= 1.0)) return roughness;
    vec3 part = directSun / max(source, vec3(0.0001));
    float share = min(part.r, min(part.g, part.b));
    if (!(share >= 1.0 / 13.0)) return roughness;
    // Round down. Even in deep shadow, colored ambient or fog, the
    // subtraction is bounded independently by each direct RGB channel.
    uint solar = uint(min(share, 1.0) * 13.0);
    uint code = ((17u + solar) << 10u) | uint(roughness * 1023.0 + 0.5);
    return unpackHalf2x16(code).x;
}

// The caster is independent of the receiver. Negate the stored half for
// non-casters, keeping -1 for a reactive caster (e.g. a posed character).
// The gaps between material classes provide collision-free escapes for
// reactive, 1 and 0, including roughness which rounds to 1 in RGBA16F.
float contactCasterHint(float hint, bool castsShadow) {
    if (castsShadow) return hint;
    if (hint < 0.0) return -1.5;
    if (hint < 0.00006103515625) return -7.5; // Avoid signed zero and denormals.
    if (hint >= 0.999755859375 && hint <= 1.0) return -7.25; // Halfway to the preceding half.
    return -hint;
}

bool contactCasts(float hint) {
    return hint >= 0.0 || hint == -1.0;
}

vec2 contactDecode(float hint) {
    if (hint == -1.5 || hint == -1.0) return vec2(-1.0, 0.0);
    if (hint == -7.5) return vec2(0.0);
    if (hint == -7.25) return vec2(1.0, 0.0);
    hint = abs(hint);
    if (!(hint >= 8.0 && hint <= 65504.0)) return vec2(hint, 0.0);
    uint code = packHalf2x16(vec2(hint, 0.0));
    return vec2(float(code & 1023u) / 1023.0, float((code >> 10u) - 17u) / 13.0);
}
