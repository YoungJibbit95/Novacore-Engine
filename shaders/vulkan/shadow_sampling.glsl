layout(set = 0, binding = 1) uniform sampler2D directional_shadow;

// Each gather covers a 2x2 quadrant in order (0,1), (1,1), (1,0), (0,0).
// The plane of the receiver gives the comparison depth at each texel center.
vec4 blockerGap(vec2 uv, vec4 receiver_depth) {
    return max(receiver_depth - textureGather(directional_shadow, uv, 0), vec4(0.0));
}

float filteredShadow(vec2 uv, float reference, vec2 gradient) {
    float texel = shadow.parameters.z;
    vec2 p = uv / texel - 0.5;
    vec2 f = fract(p);
    vec2 d = 1.0 - f;
    vec2 lower = floor(p) * texel;
    vec2 upper = lower + 2.0 * texel;
    float origin = reference - dot(f + 1.0, gradient);
    vec4 depths = origin + vec4(gradient.y, gradient.x + gradient.y, gradient.x, 0);
    vec4 g00 = blockerGap(lower, depths);
    vec4 g10 = blockerGap(vec2(upper.x, lower.y), depths + 2.0 * gradient.x);
    vec4 g01 = blockerGap(vec2(lower.x, upper.y), depths + 2.0 * gradient.y);
    vec4 g11 = blockerGap(upper, depths + 2.0 * (gradient.x + gradient.y));

    // A fully lit neighborhood needs no blocker-size or filter arithmetic.
    if (all(equal(g00 + g10 + g01 + g11, vec4(0.0)))) {
        return 1.0;
    }
    // Both normalized kernels are completely covered. Return an exact
    // zero so shaded receivers can skip work for the direct sun.
    if (all(greaterThan(min(min(g00, g10), min(g01, g11)), vec4(0.0)))) {
        return 0.0;
    }
    vec4 occupied00 = sign(g00), occupied10 = sign(g10);
    vec4 occupied01 = sign(g01), occupied11 = sign(g11);
    vec4 w00 = vec4(d.x, 1, d.y, d.x*d.y);
    vec4 w10 = vec4(1, f.x, f.x*d.y, d.y);
    vec4 w01 = vec4(d.x*f.y, f.y, 1, d.x);
    vec4 w11 = vec4(f.y, f.x*f.y, f.x, 1);
    float blocked = dot(w00, occupied00) + dot(w10, occupied10)
                  + dot(w01, occupied01) + dot(w11, occupied11);
    float broad = blocked * (1.0 / 9.0);
    // Mean blocker separation determines solar penumbra size. Both kernels
    // vary continuously with subtexel motion. Bound the widest footprint to
    // the same four gathers even for a very distant blocker.
    float gap_sum = dot(w00, g00) + dot(w10, g10) + dot(w01, g01) + dot(w11, g11);
    float radius = gap_sum * shadow.toward_sun.w / max(blocked, 0.001);
    float contact = mix(mix(occupied00.y, occupied10.x, f.x),
                        mix(occupied01.z, occupied11.w, f.x), f.y);
    return 1.0 - mix(contact, broad, smoothstep(0.0, 1.5, radius));
}

float directionalVisibility(vec3 world_position, vec3 world_normal) {
    if (shadow.parameters.w < 0.5) {
        return 1.0;
    }
    float normalized_distance = length(world_position - shadow.camera_position_distance.xyz)
        / shadow.camera_position_distance.w;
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
    float reference = position.z - shadow.parameters.x - shadow.parameters.y * slope;
    float edge_fade = smoothstep(0.8, 1.0, normalized_distance);
    // Project the tangent plane into light space. The XY projection spans
    // 2R while normalized depth spans 4R. Clamp grazing incidence where
    // interpolated normals give an unreliable estimate of the depth slope.
    vec2 gradient = (mat3(shadow.light_view_projection) * n).xy
        * (0.25 * shadow.camera_right.w / max(abs(incidence), 0.25))
        * (incidence < 0.0 ? -1.0 : 1.0);
    return mix(filteredShadow(uv, reference, gradient), 1.0, edge_fade);
}
