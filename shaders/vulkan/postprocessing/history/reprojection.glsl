// Per-invocation resolve state. Diagnostics observe the same decisions
// as the displayed pass. Debug colour never replaces the feedback sample.
float historyClass;
bool historyReactive(float hint) {
#ifdef NOVACORE_HISTORY_CONTACT
    // Both reactive sentinels survive the optional caster exclusion.
    // Other negative tags still describe reusable opaque surfaces.
    return hint == -1.0 || hint == -1.5;
#else
    return hint < 0.0;
#endif
}
#ifdef NOVACORE_LOCAL_MIST
vec4 currentMist;
#endif

// Bound history in the current receiver's lighting. Applying the same
// transfer to the cross avoids retaining a shaft after a blocker moves.
vec3 historySurface(vec3 linearColor) {
#ifdef NOVACORE_LOCAL_MIST
    return linearColor * currentMist.a + currentMist.rgb;
#else
    return linearColor;
#endif
}
#ifdef NOVACORE_HISTORY_DEBUG
vec2 historyMotion;
int historyReject;
bool historyDepthSplit;
float historyWeight;

vec3 historyDisplay(float tag, bool sky) {
    if (historyView == 4) {
        if (tag < 0.0) return vec3(1.0, 0.04, 0.52);
        if (tag == 1.0) return vec3(0.0, 0.62, 1.0);
        if (tag == 2.0) return vec3(0.25, 0.95, 0.05);
        if (tag == 3.0) return vec3(1.0, 0.46, 0.02);
        return vec3(sky ? 0.09 : 0.02);
    }
    if (historyReject == 5) return vec3(1.0, 0.04, 0.52); // missing pose
    if (historyReject == 1) return vec3(0.17, 0.09, 0.45); // reset
    if (historyView == 1) {
        if (sky) return vec3(0.0);
        return vec3(clamp(0.5 + historyMotion.x / 48.0, 0.0, 1.0),
                    clamp(0.5 + historyMotion.y / 48.0, 0.0, 1.0),
                    min(length(historyMotion) / 24.0, 1.0));
    }
    if (historyView == 2) {
        if (historyReject == 3) return vec3(1.0, 0.05, 0.0);
        if (historyDepthSplit) return vec3(1.0, 0.62, 0.0);
        return historyReject == 2 ? vec3(0.1, 0.19, 0.4) : vec3(0.01);
    }
    if (historyReject == 2) return vec3(0.1, 0.19, 0.4); // no projection
    if (historyReject == 3) return vec3(1.0, 0.05, 0.0); // depth
    if (historyReject == 4) return vec3(0.98, 0.8, 0.0); // fast
    if (historyReject == 6) return vec3(1.0); // invalid history
    return vec3(1.0 - historyWeight, historyWeight, 0.02);
}
#endif

// Motion confidence uses camera displacement only. These are the differences
// between adjacent taps of the backend's eight-phase Halton cycle, including the wrap.
vec2 sampleMotion(float phase) {
#if defined(NOVACORE_HISTORY_POSE) && NOVACORE_HISTORY_LAYER_SUPPORT
    if (phase >= 8.0) phase -= 8.0;
#endif
    if (phase == 0.0) return vec2(-7.0 / 16.0, 5.0 / 9.0);
    float dx = phase == 1.0 ? 0.25 : (phase == 3.0 ? 0.625 :
               (phase == 5.0 ? 0.25 : (phase == 7.0 ? 0.8125 : -0.5)));
    return vec2(dx, phase == 2.0 || phase == 5.0 ? 5.0 / 9.0 : -3.0 / 9.0);
}

// A water reflection and the emitter seen in it move independently of
// the receiver. Limit their memory, especially on a large radiance step.
float surfaceWeight(vec3 current, vec3 prior) {
    if (frame.lighting.w == 0.0) return 1.0;
    vec3 delta = abs(prior - current);
    float peak = max(max(current.x, current.y), current.z);
    float change = max(delta.x, max(delta.y, delta.z));
    // Last frame's light may have left this pixel, so the current material
    // alone cannot identify the edge. Release large HDR steps on every class.
    if (historyClass == 0.0 || historyClass == 2.0) {
        float low = min(peak, max(prior.x, max(prior.y, prior.z)));
        // A wind-blown leaf can change illumination without changing depth.
        // Keep subpixel coverage for small fluctuations, release a light
        // step relative to the darker sample in either direction.
        if (historyClass == 2.0) {
            float limit = 0.10 + 0.50 * low;
            return 0.94 * (1.0 - smoothstep(limit, 2.0 * limit, change));
        }
        float limit = 0.50 + 0.75 * low;
        return 1.0 - smoothstep(limit, 2.0 * limit, change);
    }
    float contrast = change / (peak + 0.08);
    return (historyClass == 1.0 ? 0.57 : 0.36) * (1.0 - smoothstep(0.12, 0.80, contrast));
}

// Keep the clipping box in luma and chroma so high-contrast color edges retain
// their current color when history is pulled toward the nearest valid sample.
vec3 historyColorSpace(vec3 rgb) {
    return vec3(dot(rgb, vec3(0.25, 0.5, 0.25)),
                0.5 * (rgb.r - rgb.b),
                0.5 * rgb.g - 0.25 * (rgb.r + rgb.b));
}

vec3 historyLinearRgb(vec3 ycocg) {
    return vec3(ycocg.x + ycocg.y - ycocg.z,
                ycocg.x + ycocg.z,
                ycocg.x - ycocg.y - ycocg.z);
}

#if NOVACORE_HISTORY_LAYER_SUPPORT
// Gather order is (01,11,10,00). Keep a single linear RGB lookup.
// In a split footprint project it onto a fully matched edge, or onto
// the sole corner that owns a strict majority of the original weight.
// Return the new fraction within the same cell and its temporal support.
vec3 historyLayerSample(vec2 f, vec4 footprint, bvec4 valid, float depth) {
    bool left = valid.w && valid.x;
    bool right = valid.z && valid.y;
    bool top = valid.w && valid.z;
    bool bottom = valid.x && valid.y;
    bool column = left || right;
    bool row = top || bottom;
    vec2 sampleAt;
    float retained;
    if (column || row) {
        vec2 corner = vec2(right ? 1.0 : 0.0, bottom ? 1.0 : 0.0);
        vec2 delta = abs(corner - f);
        if (column && row) {
            // Three matches form an L. Collapse the shorter axis and
            // shorten the other by the same amount. The two choices meet
            // continuously at the common corner instead of switching rows.
            float shift = min(delta.x, delta.y);
            sampleAt = corner + sign(f - corner) * (delta - shift);
            retained = 1.0 - shift;
        } else {
            sampleAt = column ? vec2(corner.x, f.y) : vec2(f.x, corner.y);
            retained = 1.0 - (column ? delta.x : delta.y);
        }
    } else {
        vec4 accepted = mix(vec4(0.0), footprint, valid);
        retained = max(max(accepted.x, accepted.y), max(accepted.z, accepted.w));
        if (retained <= 0.5) return vec3(0.0);
        sampleAt = step(vec2(0.5), f);
    }
    // At close range keep the old 2% rejection boundary. Beyond it,
    // confidence falls continuously to zero at a half-pixel correction.
    float nearSupport = smoothstep(0.98, 1.0, retained);
    float farSupport = smoothstep(0.5, 1.0, retained);
    return vec3(sampleAt, mix(nearSupport, farSupport, smoothstep(5.0, 12.0, depth)));
}
#endif

#if defined(NOVACORE_HISTORY_POSE) && NOVACORE_HISTORY_LAYER_SUPPORT
#define NOVACORE_BLADE_COVERAGE 1
// A stationary subpixel edge can alternate between two depth layers with
// every Halton sample. Recover a coverage fraction, never the missing
// layer's RGB. Both endpoint colours must be present in this frame, and
// on a depth change a neighbour must confirm the old layer itself.
vec4 edgeCoverage(ivec2 at, vec4 tap, vec3 current, vec3 source, vec4 old, bool changed) {
    float hint = abs(tap.a);
    if (!(hint <= 1.0 || (hint >= 4.0 && hint <= 5.0) || hint >= 7.25))
        return vec4(0.0);
    vec3 other = historySurface(tap.rgb);
    vec3 axis = other - current;
    float contrast = dot(axis, axis);
    // The cross predates screen-space lighting. A contact alone must
    // not masquerade as an edge and pin a departed caster to the wall.
    vec3 spatial = other - source;
    if (contrast < 0.00001 || dot(spatial, spatial) < 0.25 * contrast) return vec4(0.0);
    if (changed) {
        float raw = texelFetch(worldDepth, at, 0).r;
        if (old.a < 0.0 ? raw < 1.0 :
            (raw >= 1.0 || abs(viewDepth(raw) - old.a) > 0.02 + 0.02 * old.a)) return vec4(0.0);
    }
    vec3 delta = old.rgb - current;
    float fraction = min(1.0, max(0.0, dot(delta, axis) / contrast));
    vec3 residual = delta - fraction * axis;
    float error = dot(residual, residual) / max(dot(delta, delta), 0.00001);
    // If the previous result is entirely the other endpoint there is
    // no accumulated coverage. Bootstrap a newly sampled thin feature
    // from this frame instead of erasing it with background history.
    float release = historyClass == 2.0 && changed ? 1.0 : 0.74;
    float trust = (1.0 - release * smoothstep(0.92, 0.995, fraction)) * (1.0 - smoothstep(0.01, 0.16, error));
    return vec4(fraction * axis, trust);
}

// Only reconstruct a boundary where *this frame* contains a blade. This
// makes the filter symmetric on grass and the ground revealed behind it.
// Do not borrow actor, reflection or emitter colour, even on a depth miss.
// Non-casters may carry the same tag with the opposite sign.
vec3 bladeCoverage(vec4 tap, vec3 current, bool blade, ivec2 offset, vec2 shift) {
    if (historyReactive(tap.a)) return vec3(0.0);
    float hint = abs(tap.a);
    bool otherBlade = hint >= 4.0 && hint <= 5.0;
    bool opaque = hint <= 1.0 || hint >= 7.25;
    if (!(blade ? opaque : otherBlade)) return vec3(0.0);
    // Reconstruct displaced subpixel samples toward the display centre.
    // The four weights sum to <= 0.62. Use the same HDR bound from
    // either side of an edge, limiting the influence of a bright window.
    vec3 other = historySurface(tap.rgb);
    vec3 limit = min(current, other) * 1.25 + vec3(0.35);
    vec2 d = vec2(offset) * shift;
    if (frame.sampling.w >= 8.0)
        return clamp(other - current, -limit, limit) * (0.04 + 0.52 * max(0.0, d.x + d.y));
    return clamp(other - current, -limit, limit) * (0.075 + 0.26 * max(0.0, d.x + d.y));
}
#endif

#if NOVACORE_HISTORY_LIGHT_BOUNDS
// Neighbors are pre-SSR/GI, the current pixel and history are post-SSR/GI.
// On uniform material the raw cross would therefore clamp every other
// sample to the dimmer (or brighter) half of a fluctuating reflection.
// Permit only a fraction of the CURRENT residual, bounded by local light.
// No residual means no extra room, including a disappearing reflection.
vec3 historyLightRoom(vec3 residual, vec3 limit) {
    return min(0.25 * abs(residual), 0.04 * max(limit, vec3(0.0)));
}
#endif

// A stationary pixel accumulates coverage, including alternating sky/leaf
// samples. Limit the previous value to the current cross to release moved
// props and light changes. A zero history depth marks excluded geometry.
#if NOVACORE_HISTORY_LIGHT_BOUNDS
vec3 resolveStationary(ivec2 pixel, vec3 current, float depth, vec3 base) {
#else
vec3 resolveStationary(ivec2 pixel, vec3 current, float depth) {
#endif
    vec4 old = texelFetch(previousScene, pixel, 0);
#ifdef NOVACORE_HISTORY_DEBUG
    historyReject = old.a == 0.0 ? 3 : 6;
#endif
    if (isnan(old.a) || isinf(old.a)) return current;
    if (old.a == 0.0 || any(isnan(old.rgb)) || any(isinf(old.rgb))) return current;
#ifdef NOVACORE_HISTORY_POSE
    // Negative pose stamps must not be interpreted as nearly equal sky.
    if (old.a < 0.0 && old.a != -1.0) return current;
#endif
    // Keep near-field disocclusions immediate, including a rigid object
    // crossing in front of distant foliage. Distant depth changes can be
    // alternating coverage. Give those a shorter history than stable color.
    bool changed = abs(depth - old.a) > 0.015 + 0.0125 * abs(depth);
#ifdef NOVACORE_HISTORY_DEBUG
    historyDepthSplit = changed;
    historyReject = 3;
#endif
    // A changed layer is an exposure, including sky behind an actor.
#ifdef NOVACORE_BLADE_COVERAGE
    // Wind and subpixel jitter can expose the wall behind a blade even
    // with an unmoving camera. Never feed an invalid old layer back.
    bool exposed = changed && (historyClass == 2.0 || historyClass == 0.0);
    if (changed && !exposed) return current;
    vec3 coverage = vec3(0.0);
    bool nativeEdge = frame.sampling.w >= 8.0 && (historyClass == 2.0 || historyClass == 0.0)
                   && (depth < 0.0 || depth >= 1.0);
    vec4 edge = vec4(0.0);
#if NOVACORE_HISTORY_LIGHT_BOUNDS
    vec3 edgeSource = base;
#else
    vec3 edgeSource = current;
#endif
    // At walking distance the grass can be closer than the conservative
    // five-metre history cutoff. Only current-frame coverage is permitted.
    if (changed && ((depth > 0.0 && depth < 1.0) || (old.a > 0.0 && old.a < 1.0))) return current;
#else
    if (frame.lighting.w > 0.0 && changed) return current;
    if (changed && ((depth > 0.0 && depth < 5.0) || (old.a > 0.0 && old.a < 5.0))) return current;
#endif
    vec3 lo = current, hi = current;
    const ivec2 offset[4] = ivec2[4](ivec2(-1, 0), ivec2(1, 0), ivec2(0, -1), ivec2(0, 1));
    ivec2 last = textureSize(hdrScene, 0) - 1;
    for (int i = 0; i < 4; ++i) {
#if NOVACORE_HISTORY_LAYER_SUPPORT
        vec4 sampleValue = texelFetch(hdrScene, clamp(pixel + offset[i], ivec2(0), last), 0);
        if (historyReactive(sampleValue.a)) continue;
#ifdef NOVACORE_BLADE_COVERAGE
        if (nativeEdge) {
            ivec2 at = clamp(pixel + offset[i], ivec2(0), last);
            vec4 candidate = edgeCoverage(at, sampleValue, current, edgeSource, old, changed);
            // A dark sample on the same opaque layer can be a departed
            // contact, even beside a blade at the receiver depth. Check
            // depth only for a viable foliage endpoint on this path.
            float hint = abs(sampleValue.a);
            if (!changed && historyClass == 0.0 && candidate.a > 0.0) {
                bool separate = false;
                if (hint >= 4.0 && hint <= 5.0) {
                    float raw = texelFetch(worldDepth, at, 0).r;
                    separate = raw < 1.0 && (depth < 0.0 ||
                        abs(viewDepth(raw) - depth) > 0.015 + 0.0125 * abs(depth));
                }
                if (!separate) {
                    candidate.a *= surfaceWeight(current, old.rgb);
#ifdef NOVACORE_HISTORY_CONTACT
                    if (depth > 0.0)
                        candidate.a *= contactHistoryWeight(current, old.rgb, contactAttenuation, contactShare);
#endif
                }
            }
            if (candidate.a > edge.a) edge = candidate;
        }
        if (exposed) coverage += bladeCoverage(sampleValue, current, historyClass == 2.0,
            offset[i], frame.sampling.xy * vec2(last + ivec2(1)));
#endif
        vec3 sampleColor = historySurface(sampleValue.rgb);
#else
        vec4 tap = texelFetch(hdrScene, clamp(pixel + offset[i], ivec2(0), last), 0);
        if (frame.lighting.w > 0.0 && historyReactive(tap.a)) continue;
        vec3 sampleColor = historySurface(tap.rgb);
#endif
        lo = min(lo, sampleColor);
        hi = max(hi, sampleColor);
    }
#ifdef NOVACORE_BLADE_COVERAGE
    if (edge.a > 0.0) {
        float trust = 0.94 * edge.a;
#ifdef NOVACORE_HISTORY_DEBUG
        historyReject = 0;
        historyWeight = trust;
#endif
        return current + trust * edge.rgb;
    }
    if (exposed) return current + coverage;
#endif
#if NOVACORE_HISTORY_LIGHT_BOUNDS
    if (!changed && depth > 0.0) {
        vec3 extra = historyLightRoom(current - base, current);
        lo = min(lo, current - extra);
        hi = max(hi, current + extra);
    }
#endif
    float weight = min(frame.sampling.z, changed ? 0.75 : 0.875) * surfaceWeight(current, old.rgb);
#ifdef NOVACORE_HISTORY_CONTACT
    if (depth > 0.0 && historyClass == 0.0)
        weight *= contactHistoryWeight(current, old.rgb, contactAttenuation, contactShare);
#endif
#ifdef NOVACORE_HISTORY_POSE
    // Tiny highlights on a distant leaf can change in all five samples.
    // Bound a small radiance allowance even when local variance collapses.
    // The depth and large-illumination-step tests above still take priority.
    if (!changed && historyClass == 2.0 && depth >= 5.0) {
        vec3 room = vec3(0.006) + current * 0.04;
        lo = min(lo, current - room);
        hi = max(hi, current + room);
    }
#endif
#ifdef NOVACORE_HISTORY_DEBUG
    historyReject = 0;
    historyWeight = weight;
#endif
    return mix(current, clamp(old.rgb, lo, hi), weight);
}

#if NOVACORE_HISTORY_LIGHT_BOUNDS
vec3 resolveHistory(ivec2 pixel, vec2 uv, vec2 texel, vec3 p, vec3 current, vec3 base) {
#else
vec3 resolveHistory(ivec2 pixel, vec2 uv, vec2 texel, vec3 p, vec3 current) {
#endif
    // Clip W is positive forward view depth in the previous camera. The
    // transform includes both camera movement and the previous pixel jitter.
    vec4 oldClip = frame.previousClipFromView * vec4(p, 1.0);
    if (!(oldClip.w > 0.0 && oldClip.z >= 0.0 && oldClip.z <= oldClip.w)) return current;
    vec2 oldUv = 0.5 + 0.5 * oldClip.xy / oldClip.w;
    if (!(all(greaterThanEqual(oldUv, vec2(0.0))) && all(lessThan(oldUv, vec2(1.0)))))
        return current;

    // Backward screen-space motion in raster pixels. Leave subpixel shifts,
    // including the jitter cycle of an otherwise stationary camera, unpenalized.
    vec2 motion = (oldUv - uv) / texel;
    if (frame.lighting.w > 0.0) motion -= sampleMotion(frame.sampling.w);
#ifdef NOVACORE_HISTORY_DEBUG
    historyMotion = motion;
    historyReject = 4;
#endif
    float speed = length(motion);
    if (speed >= 24.0) return current;
#ifdef NOVACORE_BLADE_COVERAGE
    // History RGB is an accumulated display pixel, not the last jittered
    // point sample. Address its pixel centre like the stationary path.
    // Otherwise an arbitrarily small camera translation introduces an
    // eight-frame oscillation (up to 0.8125 pixel on the horizontal axis).
    if (frame.sampling.x != 0.0 || frame.sampling.y != 0.0)
        oldUv = uv + motion * texel;
    if (!(all(greaterThanEqual(oldUv, vec2(0.0))) && all(lessThan(oldUv, vec2(1.0)))))
        return current;
#endif

    // Test the depth at each contributor to the bilinear RGB sample. Testing
    // interpolated depth alone can mistake a near/far mixture for this surface.
    float depthTolerance = min(0.1 * oldClip.w, 0.015 + 0.0125 * oldClip.w);
#if NOVACORE_HISTORY_LAYER_SUPPORT
    // Gather at the center of the intended 2x2 cell. Near a texel center,
    // fixed-point sampler rounding must not select a different four depths
    // from the footprint used below.
    vec2 grid = oldUv / texel - 0.5;
    vec2 cell = floor(grid);
    vec4 depths = textureGather(previousScene, (cell + 1.0) * texel, 3);
    vec2 f = grid - cell;
#else
    vec2 grid = oldUv / texel - 0.5;
    vec2 gatherAt = frame.lighting.w > 0.0 ? (floor(grid) + 1.0) * texel : oldUv;
    vec4 depths = textureGather(previousScene, gatherAt, 3);
    vec2 f = fract(oldUv / texel - 0.5);
#endif
    vec4 footprint = vec4((1.0 - f.x) * f.y, f.x * f.y,
                          f.x * (1.0 - f.y), (1.0 - f.x) * (1.0 - f.y));
    bvec4 matchingDepth = lessThanEqual(abs(depths - oldClip.w), vec4(depthTolerance));
#ifdef NOVACORE_HISTORY_DEBUG
    historyDepthSplit = !all(matchingDepth);
    historyReject = 3;
#endif
#if NOVACORE_HISTORY_LAYER_SUPPORT
    float layerSupport = 1.0;
#ifdef NOVACORE_BLADE_COVERAGE
    bool blade = historyClass == 2.0;
    bool reconstruct = (blade || historyClass == 0.0) && p.z > 1.0;
#endif
    if (!all(matchingDepth)) {
        vec3 match = historyLayerSample(f, footprint, matchingDepth, min(oldClip.w, p.z));
#ifdef NOVACORE_BLADE_COVERAGE
        if (!(match.z > 0.0) && !reconstruct) return current;
#else
        if (!(match.z > 0.0)) return current;
#endif
        layerSupport = match.z;
        oldUv = (cell + 0.5 + match.xy) * texel;
    }
    vec3 prior = current;
    if (layerSupport > 0.0) {
        vec4 history = textureLod(previousScene, oldUv, 0.0);
        if (!(abs(history.a - oldClip.w) <= depthTolerance)) return current;
        prior = history.rgb;
    }
#else
    vec4 rejected = mix(footprint, vec4(0.0), matchingDepth);
    if (frame.lighting.w > 0.0 && !all(matchingDepth)) {
        // At foliage edges retain a dominant valid texel, never a mixture
        // with sky or a missing pose. Other surfaces release immediately.
        vec4 valid = mix(vec4(0.0), footprint, matchingDepth);
        float support = max(max(valid.x, valid.y), max(valid.z, valid.w));
        if (historyClass != 2.0 || support <= 0.5 || min(oldClip.w, p.z) < 5.0) return current;
        oldUv = (floor(grid) + 0.5 + step(vec2(0.5), f)) * texel;
    } else if (dot(rejected, vec4(1.0)) > 0.02) return current;
    vec4 history = textureLod(previousScene, oldUv, 0.0);
    if (frame.lighting.w > 0.0 && !(abs(history.a - oldClip.w) <= depthTolerance)) return current;
    vec3 prior = history.rgb;
#endif
#ifdef NOVACORE_HISTORY_DEBUG
    historyReject = 6;
#endif
    if (any(isnan(prior)) || any(isinf(prior))) return current;

    const ivec2 offset[4] = ivec2[4](ivec2(-1, 0), ivec2(1, 0), ivec2(0, -1), ivec2(0, 1));
    ivec2 last = textureSize(hdrScene, 0) - 1;
    vec3 center = historyColorSpace(current);
    vec3 minColor = center;
    vec3 maxColor = center;
    vec3 sum = center;
    vec3 squareSum = center * center;
    float edgeCount = 0.0;
    float sampleCount = 1.0;
#ifdef NOVACORE_BLADE_COVERAGE
    vec3 coverage = vec3(0.0);
    vec2 shift = frame.sampling.xy / texel;
#endif
    for (int i = 0; i < 4; ++i) {
        ivec2 at = clamp(pixel + offset[i], ivec2(0), last);
        float raw = texelFetch(worldDepth, at, 0).r;
#ifdef NOVACORE_BLADE_COVERAGE
        bool split = raw >= 1.0 || abs(viewDepth(raw) - p.z) > 0.02 + 0.02 * p.z;
        if (split && (!reconstruct || (!blade && raw >= 1.0))) {
#else
        if (raw >= 1.0 || abs(viewDepth(raw) - p.z) > 0.02 + 0.02 * p.z) {
#endif
            edgeCount += 1.0;
            continue;
        }
#if NOVACORE_HISTORY_LAYER_SUPPORT
        vec4 sampleValue = texelFetch(hdrScene, at, 0);
#ifdef NOVACORE_BLADE_COVERAGE
        if (reconstruct && (split || blade || !all(matchingDepth)))
            coverage += bladeCoverage(sampleValue, current, blade, offset[i], shift);
        if (split) {
            edgeCount += 1.0;
            continue;
        }
#endif
        if (historyReactive(sampleValue.a)) {
            edgeCount += 1.0;
            continue;
        }
        sampleCount += 1.0;
        vec3 color = historyColorSpace(historySurface(sampleValue.rgb));
#else
        sampleCount += 1.0;
        // Keep current indirect light and reflection in the clipping box.
        // The neighboring scene colors provide a bound for local contrast.
        vec4 tap = texelFetch(hdrScene, at, 0);
        if (frame.lighting.w > 0.0 && historyReactive(tap.a)) {
            sampleCount -= 1.0;
            edgeCount += 1.0;
            continue;
        }
        vec3 color = historyColorSpace(historySurface(tap.rgb));
#endif
        minColor = min(minColor, color);
        maxColor = max(maxColor, color);
        sum += color;
        squareSum += color * color;
    }

    vec3 mean = sum / sampleCount;
    vec3 sigma = sqrt(max(squareSum / sampleCount - mean * mean, vec3(0.0)));
    float width = mix(1.65, 1.05, smoothstep(1.0, 10.0, speed));
    vec3 lo = max(minColor, min(center, mean - width * sigma));
    vec3 hi = min(maxColor, max(center, mean + width * sigma));
    vec3 change = historyColorSpace(prior) - center;
    vec3 room = mix(center - lo, hi - center, greaterThanEqual(change, vec3(0.0)));
#if NOVACORE_HISTORY_LIGHT_BOUNDS
    // No extension at a silhouette, on mixed previous depths or during
    // rapid motion. Chroma has a quarter of the luminance allowance.
    if (edgeCount == 0.0 && all(matchingDepth)) {
        vec3 limit = center.x * vec3(1.0, 0.25, 0.25);
        vec3 extra = historyLightRoom(center - historyColorSpace(base), limit);
        room = max(room, extra * (1.0 - smoothstep(1.0, 10.0, speed)));
    }
#endif
#ifdef NOVACORE_HISTORY_POSE
    bool leaf = historyClass == 2.0 && min(oldClip.w, p.z) >= 5.0;
    if (leaf) {
        float allowance = (0.006 + 0.04 * center.x) * (1.0 - smoothstep(1.0, 8.0, speed));
        room = max(room, allowance * vec3(1.0, 0.25, 0.25));
    }
#endif
    vec3 clipRatio = mix(vec3(1.0), room / max(abs(change), vec3(1e-5)),
                         greaterThan(abs(change), vec3(1e-5)));
    float clip = min(1.0, min(clipRatio.x, min(clipRatio.y, clipRatio.z)));
    float confidence = (1.0 - smoothstep(1.0, 24.0, speed)) * (1.0 - 0.20 * edgeCount);
#ifdef NOVACORE_HISTORY_POSE
    if (leaf) confidence = (1.0 - smoothstep(1.0, 16.0, speed)) * (1.0 - 0.12 * edgeCount);
#endif
#if NOVACORE_HISTORY_LAYER_SUPPORT
    confidence *= layerSupport;
#endif
    float weight = frame.sampling.z * confidence * clip * surfaceWeight(current, prior);
#ifdef NOVACORE_HISTORY_CONTACT
    if (historyClass == 0.0)
        weight *= contactHistoryWeight(current, prior, contactAttenuation, contactShare);
#endif
#ifdef NOVACORE_HISTORY_DEBUG
    historyReject = 0;
    historyWeight = weight;
#endif
#ifdef NOVACORE_BLADE_COVERAGE
#ifdef NOVACORE_HISTORY_DEBUG
    if (layerSupport == 0.0) historyReject = 3;
#endif
    // As history confidence rises, the spatial contribution recedes.
    // No earlier colour is used if the depth layer disappeared.
    current += coverage * ((1.0 - weight) * smoothstep(1.0, 2.0, p.z));
#endif
    return current + historyLinearRgb(change) * weight;
}
#undef NOVACORE_BLADE_COVERAGE
