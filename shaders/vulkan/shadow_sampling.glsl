layout(set = 0, binding = 1) uniform sampler2D directional_shadow;
layout(set = 0, binding = 2) uniform sampler2D directional_shadow_near;

// Independent build-time comparisons. The unqualified build is the
// existing four-gather receiver, including its original bias and softness.
#ifndef NOVACORE_SHADOW_RECEIVER_CONTACT
#define NOVACORE_SHADOW_RECEIVER_CONTACT 0
#endif
#ifndef NOVACORE_SHADOW_LOCAL_PENUMBRA
#define NOVACORE_SHADOW_LOCAL_PENUMBRA 0
#endif

// Each gather covers a 2x2 quadrant in order (0,1), (1,1), (1,0), (0,0).
// The plane of the receiver gives the comparison depth at each texel center.
vec4 blockerGap(vec2 uv, vec4 receiver_depth, bool nearMap) {
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    if (nearMap) {
        return max(receiver_depth - textureGather(directional_shadow_near, uv, 0), vec4(0.0));
    }
#endif
    return max(receiver_depth - textureGather(directional_shadow, uv, 0), vec4(0.0));
}

// Four 3x3 means centered on the inner texels, ordered (0,0), (1,0),
// (0,1), (1,1). Each shares the inner 2x2 and two side pairs. Keep
// filtering local to each center until the final bilinear reconstruction.
vec4 shadowNeighborhood(vec4 q00, vec4 q10, vec4 q01, vec4 q11, vec4 center) {
    float commonSum = (center.x + center.y) + (center.z + center.w);
    vec2 columns = vec2(q00.x + q01.w, q10.y + q11.z);
    vec2 rows = vec2(q00.z + q10.w, q01.y + q11.x);
    vec4 corners = vec4(q00.w, q10.z, q01.x, q11.y);
    return (commonSum + columns.xyxy + rows.xxyy + corners) * (1.0 / 9.0);
}

// Bound each tap's penumbra independently. A distant roof sharing a
// gather with the foot of a wall must not push the contact edge out.
// The small minimum footprint softens the 1-texel staircase even where
// the solar disc is smaller than a texel. Keep fractional coverage.
vec4 shadowSpread(vec4 gap, vec4 coverage, float scale) {
    vec4 r = min(gap * scale, vec4(1.0));
    return coverage * (0.40 + 0.60 * r * r * (3.0 - 2.0 * r));
}

#if NOVACORE_SHADOW_RECEIVER_CONTACT
// XY spans 2R, Z spans 4R. One shadow texel along the light therefore
// occupies half a UV step in depth. Keep one D16 unit and sixteen float
// epsilons for depth conversion and receiver reconstruction. Never raise a
// smaller authored bias, or undo more than one texel of a larger bias.
vec2 shadowContactWindow(float incidence, float bias, float texel, vec2 gradient) {
    const float guard = 1.0 / 65535.0 + 16.0 / 8388608.0;
    float depthStep = 0.5 * texel;
    // At and below the original gradient clamp, keep the full authored bias.
    float confidence = smoothstep(0.25, 0.75, incidence);
    // Interpolated normals can tilt above a flat triangle. Reserve the
    // central 2x2 extrapolation error up to one transition width before
    // reducing bias. A face-on surface needs no such allowance.
    float width = depthStep * 0.125;
    float uncertainty = min(width, abs(gradient.x) + abs(gradient.y));
    float recovery = min(depthStep, max(bias - guard - uncertainty, 0.0) * confidence);
    // Complete the transition by the old threshold. Thin blockers that
    // already cleared it must retain their entire comparison weight.
    return vec2(recovery, min(recovery, width));
}

#endif

#if MESH_RECEIVER_COVER
// Estimate the local part of the central PCF footprint. Classify each
// corner independently: averaging depths first would turn a canopy hole
// next to a distant roof into a fictitious blocker at an intermediate depth.
float localSkyCover(vec4 gaps, vec2 f, float density) {
    // Light depth spans 4R, UV spans 2R (DirectionalShadowMath.hpp).
    // Fade in over half a world texel beyond the biased receiver plane.
    // The projected area of a nearby blocker falls off with separation.
    // Limit this one-direction estimate to the first 1.5 metres.
    vec4 texels = gaps * (2.0 / shadow.parameters.z);
    // The contact ramp follows the footprint. Proximity stays in metres
    // because both cascades use the far map's light-depth range.
    vec4 support = min((2.0 * density) * texels, vec4(1.0));
    vec4 proximity = max(1.0 - texels * (shadow.camera_right.w / 1.5), vec4(0.0));
    vec4 weight = support * proximity * proximity;
    return mix(mix(weight.x, weight.y, f.x), mix(weight.z, weight.w, f.x), f.y);
}
#endif

float filteredShadow(vec2 uv, float reference, vec2 gradient
#ifdef DIRECTIONAL_SHADOW_RECEIVER
                     , bool nearMap
#endif
#if NOVACORE_SHADOW_RECEIVER_CONTACT
                     , float transition
#endif
#if MESH_RECEIVER_COVER
                     , out float skyCover
#endif
                     ) {
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    float density = nearMap ? shadow.cascade.x : 1.0;
#else
    const bool nearMap = false;
    const float density = 1.0;
#endif
#if MESH_RECEIVER_COVER
    skyCover = 0.0;
#endif
    float texel = shadow.parameters.z;
    vec2 p = uv / texel - 0.5;
    vec2 f = fract(p);
    vec2 d = 1.0 - f;
    vec2 lower = floor(p) * texel;
    vec2 upper = lower + 2.0 * texel;
    float origin = reference - dot(f + 1.0, gradient);
    vec4 depths = origin + vec4(gradient.y, gradient.x + gradient.y, gradient.x, 0);
    vec4 g00 = blockerGap(lower, depths, nearMap);
    vec4 g10 = blockerGap(vec2(upper.x, lower.y), depths + 2.0 * gradient.x, nearMap);
    vec4 g01 = blockerGap(vec2(lower.x, upper.y), depths + 2.0 * gradient.y, nearMap);
    vec4 g11 = blockerGap(upper, depths + 2.0 * (gradient.x + gradient.y), nearMap);

    // A fully lit neighborhood needs no blocker-size or filter arithmetic.
    if (all(equal(g00 + g10 + g01 + g11, vec4(0.0)))) {
        return 1.0;
    }
#if MESH_RECEIVER_COVER
    // Fully shadowed receivers still need the separation, not a second
    // set of texture reads. Use the same four center texels as contact.
    skyCover = localSkyCover(vec4(g00.y, g10.x, g01.z, g11.w), f, density);
#endif
    // Both normalized kernels are completely covered. Return an exact
    // zero so shaded receivers can skip work for the direct sun.
    if (shadow.parameters.w > 1.5) {
        // XY covers 2R, Z covers 4R. Use one tenth of a world texel
        // for the continuous depth transition, including at the split.
        float width = 0.05 * texel / density;
        if (all(greaterThan(min(min(g00, g10), min(g01, g11)), vec4(width)))) return 0.0;
        float inv = 1.0 / width;
        vec4 a = min(g00 * inv, vec4(1.0)), b = min(g10 * inv, vec4(1.0));
        vec4 c = min(g01 * inv, vec4(1.0)), e = min(g11 * inv, vec4(1.0));
        float scale = shadow.toward_sun.w * density * (1.0 / 1.5);
        vec4 sa = shadowSpread(g00, a, scale), sb = shadowSpread(g10, b, scale);
        vec4 sc = shadowSpread(g01, c, scale), se = shadowSpread(g11, e, scale);
        vec4 center = vec4(a.y, b.x, c.z, e.w);
        vec4 spread = vec4(sa.y, sb.x, sc.z, se.w);
        vec4 broad = shadowNeighborhood(a, b, c, e, center);
        vec4 diffuse = shadowNeighborhood(sa, sb, sc, se, spread);
        vec4 lit = (1.0 - center) * (1.0 - diffuse) + spread * (1.0 - broad);
        return clamp(mix(mix(lit.x, lit.y, f.x), mix(lit.z, lit.w, f.x), f.y), 0.0, 1.0);
    }
#if NOVACORE_SHADOW_RECEIVER_CONTACT
    if (all(greaterThan(min(min(g00, g10), min(g01, g11)), vec4(transition)))) {
        return 0.0;
    }
    // The aligned comparison plane and the blocker share one depth axis.
    // A linear coverage ramp is continuous even for a single occupied texel.
    // Below 2^-30 the ramp is narrower than one float step in the receiver
    // sphere (depth 0.25..0.75), so zero width preserves a hard comparison.
    float inverseWidth = 1.0 / max(transition, 1.0 / 1073741824.0);
    vec4 occupied00 = min(g00 * inverseWidth, vec4(1.0));
    vec4 occupied10 = min(g10 * inverseWidth, vec4(1.0));
    vec4 occupied01 = min(g01 * inverseWidth, vec4(1.0));
    vec4 occupied11 = min(g11 * inverseWidth, vec4(1.0));
#else
#if NOVACORE_SHADOW_LOCAL_PENUMBRA
    const float transition = 0.0;
#endif
    if (all(greaterThan(min(min(g00, g10), min(g01, g11)), vec4(0.0)))) {
        return 0.0;
    }
    vec4 occupied00 = sign(g00), occupied10 = sign(g10);
    vec4 occupied01 = sign(g01), occupied11 = sign(g11);
#endif
#if NOVACORE_SHADOW_LOCAL_PENUMBRA
    // Apply the original solar law BEFORE averaging. A remote caster
    // cannot widen the footprint beyond its support. Partly covered depths
    // contribute to coverage but have zero spread, so t <= occupied.
    float scale = (shadow.toward_sun.w * density) * (1.0 / 1.5);
    vec4 t00 = smoothstep(vec4(0.0), vec4(1.0), (g00 - transition) * scale);
    vec4 t10 = smoothstep(vec4(0.0), vec4(1.0), (g10 - transition) * scale);
    vec4 t01 = smoothstep(vec4(0.0), vec4(1.0), (g01 - transition) * scale);
    vec4 t11 = smoothstep(vec4(0.0), vec4(1.0), (g11 - transition) * scale);
    vec4 coverage = vec4(occupied00.y, occupied10.x, occupied01.z, occupied11.w);
    vec4 spread = vec4(t00.y, t10.x, t01.z, t11.w);
    vec4 broadCoverage = shadowNeighborhood(occupied00, occupied10, occupied01, occupied11, coverage);
    vec4 broadSpread = shadowNeighborhood(t00, t10, t01, t11, spread);
    // An open center receives only the neighboring penumbrae. A covered
    // center releases light only where its own disk reaches clear samples.
    // For equal blocker depth this is the original contact/broad blend.
    vec4 visible = (1.0 - coverage) * (1.0 - broadSpread) + spread * (1.0 - broadCoverage);
    return clamp(mix(mix(visible.x, visible.y, f.x), mix(visible.z, visible.w, f.x), f.y), 0.0, 1.0);
#else
    vec4 w00 = vec4(d.x, 1, d.y, d.x*d.y);
    vec4 w10 = vec4(1, f.x, f.x*d.y, d.y);
    vec4 w01 = vec4(d.x*f.y, f.y, 1, d.x);
    vec4 w11 = vec4(f.y, f.x*f.y, f.x, 1);
    float blocked = dot(w00, occupied00) + dot(w10, occupied10)
                  + dot(w01, occupied01) + dot(w11, occupied11);
    float broad = blocked * (1.0 / 9.0);
#if NOVACORE_SHADOW_RECEIVER_CONTACT
    g00 = max(g00 - transition, vec4(0.0));
    g10 = max(g10 - transition, vec4(0.0));
    g01 = max(g01 - transition, vec4(0.0));
    g11 = max(g11 - transition, vec4(0.0));
#endif
    // Mean blocker separation determines solar penumbra size. Both kernels
    // vary continuously with subtexel motion. Bound the widest footprint to
    // the same four gathers even for a very distant blocker.
    float gap_sum = dot(w00, g00) + dot(w10, g10) + dot(w01, g01) + dot(w11, g11);
    float radius = gap_sum * (shadow.toward_sun.w * density) / max(blocked, 0.001);
    float contact = mix(mix(occupied00.y, occupied10.x, f.x),
                        mix(occupied01.z, occupied11.w, f.x), f.y);
#if NOVACORE_SHADOW_RECEIVER_CONTACT
    return clamp(1.0 - mix(contact, broad, smoothstep(0.0, 1.5, radius)), 0.0, 1.0);
#else
    return 1.0 - mix(contact, broad, smoothstep(0.0, 1.5, radius));
#endif
#endif
}

// Authored bias is normalized to the whole depth range. Cap it in the
// receiving cascade's texels so increasing reach doesn't detach shadows.
// Keep a D16 rounding guard and allow more uncertainty at grazing angles.
float shadowReceiverBias(float authored, float footprint, float slope) {
    if (shadow.parameters.w <= 1.5) return authored;
    float stepZ = 0.5 * shadow.parameters.z * footprint;
    float guard = 0.5 / 65535.0 + 16.0 / 8388608.0;
    return min(authored, max(guard, stepZ * (0.12 + 0.20 * slope)));
}

float directionalVisibility(vec3 world_position, vec3 world_normal
#if MESH_RECEIVER_COVER
                            , out float skyCover
#endif
                            ) {
#if MESH_RECEIVER_COVER
    skyCover = 0.0;
#endif
    if (shadow.parameters.w < 0.5) {
        return 1.0;
    }
    float distance_to_eye = length(world_position - shadow.camera_position_distance.xyz);
    float normalized_distance = distance_to_eye / shadow.camera_position_distance.w;
    if (normalized_distance >= 1.0) {
        return 1.0;
    }
    vec3 position = (shadow.light_view_projection * vec4(world_position, 1.0)).xyz;
    if (any(greaterThan(abs(position.xy), vec2(1.0))) || position.z < 0.0 || position.z > 1.0) {
        return 1.0;
    }
    vec2 uv = position.xy * 0.5 + 0.5;
    vec3 n = normalize(world_normal);
    float incidence = dot(n, shadow.toward_sun.xyz);
    float slope = 1.0 - max(incidence, 0.0);
    float edge_fade = smoothstep(0.8, 1.0, normalized_distance);
    // Project the tangent plane into light space. The XY projection spans
    // 2R while normalized depth spans 4R. Clamp grazing incidence where
    // interpolated normals give an unreliable estimate of the depth slope.
    float limit = 0.25;
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    // At grazing incidence a vertical facade or an inclined bank can
    // cross as many depth texels as a horizontal floor. Preserve the
    // full plane slope in both cascades down to 0.57 degrees. Only
    // guard the singular edge-on projection. Classic mode retains
    // its original horizontal-only correction for comparison.
    if (shadow.parameters.w > 1.5) {
        limit = 0.01;
    } else if (shadow.cascade.w > 0.0) {
        limit = mix(limit, 0.04, smoothstep(0.9985, 1.0, abs(n.y)));
    }
#endif
    vec2 gradient = (mat3(shadow.light_view_projection) * n).xy
        * (0.25 * shadow.camera_right.w / max(abs(incidence), limit));
#if NOVACORE_SHADOW_RECEIVER_CONTACT
    gradient *= clamp(incidence * 2.0 / limit, -1.0, 1.0);
#else
    gradient *= incidence < 0.0 ? -1.0 : 1.0;
#endif

#ifdef DIRECTIONAL_SHADOW_RECEIVER
    // Both maps fully cover their receiver spheres. Sample one kernel
    // outside the overlap, two only in the outer fifth of the near sphere.
    float farWeight = 1.0;
    float nearVisibility = 1.0;
#if MESH_RECEIVER_COVER
    float nearCover = 0.0;
#endif
    if (distance_to_eye < shadow.cascade.w) {
        vec2 nearClip = position.xy * shadow.cascade.x + shadow.cascade.yz;
        float footprint = 1.0 / shadow.cascade.x;
        // Bias in shared Z follows world texel size, preserving one D16
        // step plus reconstruction error unless authored lower.
        const float guard = 1.0 / 65535.0 + 16.0 / 8388608.0;
        float nearBias = min(shadow.parameters.x, max(guard, shadow.parameters.x * footprint))
                       + shadow.parameters.y * slope * footprint;
        vec2 nearGradient = gradient * footprint;
        float nearReference = position.z - shadowReceiverBias(nearBias, footprint, slope);
#if NOVACORE_SHADOW_RECEIVER_CONTACT
        vec2 nearWindow = shadowContactWindow(incidence, nearBias,
                                              shadow.parameters.z * footprint, nearGradient);
        if (shadow.parameters.w <= 1.5) nearReference += nearWindow.x;
#endif
        nearVisibility = filteredShadow(nearClip * 0.5 + 0.5, nearReference, nearGradient, true
#if NOVACORE_SHADOW_RECEIVER_CONTACT
                                        , nearWindow.y
#endif
#if MESH_RECEIVER_COVER
                                        , nearCover
#endif
                                        );
        farWeight = smoothstep(0.8 * shadow.cascade.w, shadow.cascade.w, distance_to_eye);
        if (farWeight == 0.0) {
#if MESH_RECEIVER_COVER
            skyCover = nearCover * smoothstep(0.0, 0.50, incidence);
#endif
            return nearVisibility;
        }
    }
#endif
    float reference = position.z - shadow.parameters.x - shadow.parameters.y * slope;
    if (shadow.parameters.w > 1.5)
        reference = position.z - shadowReceiverBias(shadow.parameters.x + shadow.parameters.y * slope, 1.0, slope);
#if NOVACORE_SHADOW_RECEIVER_CONTACT
    vec2 window = shadowContactWindow(incidence, shadow.parameters.x + shadow.parameters.y * slope,
                                      shadow.parameters.z, gradient);
    if (shadow.parameters.w <= 1.5) reference += window.x;
#endif
    float visibility = filteredShadow(uv, reference, gradient
#ifdef DIRECTIONAL_SHADOW_RECEIVER
                                      , false
#endif
#if NOVACORE_SHADOW_RECEIVER_CONTACT
                                      , window.y
#endif
#if MESH_RECEIVER_COVER
                                      , skyCover
#endif
                                      );
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    visibility = mix(nearVisibility, visibility, farWeight);
#if MESH_RECEIVER_COVER
    skyCover = mix(nearCover, skyCover, farWeight);
#endif
#endif
#if MESH_RECEIVER_COVER
    // Both the depth-plane estimate and the importance of this patch
    // of sky vanish at grazing incidence. Respect the receiver fade.
    skyCover *= smoothstep(0.0, 0.50, incidence) * (1.0 - edge_fade);
#endif
    return mix(visibility, 1.0, edge_fade);
}
