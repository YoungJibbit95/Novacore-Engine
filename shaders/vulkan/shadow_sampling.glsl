layout(set = 0, binding = 1) uniform sampler2DShadow directional_shadow;

float shadowPcf3x3(vec2 uv, float reference) {
    float texel_size = shadow.parameters.z;
    vec2 texel_position = uv / texel_size - 0.5;
    vec2 fraction = fract(texel_position);
    vec2 complement = 1.0 - fraction;
    vec2 lower = floor(texel_position) * texel_size;
    vec2 upper = lower + 2.0 * texel_size;
    // Blend adjacent 3x3 box filters. Each axis has weights (1-f, 1, 1, f).
    // Each gather reads a disjoint 2x2 quadrant in order (0,1), (1,1), (1,0), (0,0).
    vec4 lower_left = textureGather(directional_shadow, lower, reference);
    vec4 lower_right = textureGather(directional_shadow, vec2(upper.x, lower.y), reference);
    vec4 upper_left = textureGather(directional_shadow, vec2(lower.x, upper.y), reference);
    vec4 upper_right = textureGather(directional_shadow, upper, reference);
    float visible = dot(lower_left, vec4(complement.x, 1.0, complement.y, complement.x * complement.y))
        + dot(lower_right, vec4(1.0, fraction.x, fraction.x * complement.y, complement.y))
        + dot(upper_left, vec4(complement.x * fraction.y, fraction.y, 1.0, complement.x))
        + dot(upper_right, vec4(fraction.y, fraction.x * fraction.y, fraction.x, 1.0));
    return visible * (1.0 / 9.0);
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
    float slope = 1.0 - max(dot(normalize(world_normal), shadow.toward_sun.xyz), 0.0);
    float reference = position.z - shadow.parameters.x - shadow.parameters.y * slope;
    float edge_fade = smoothstep(0.8, 1.0, normalized_distance);
    return mix(shadowPcf3x3(uv, reference), 1.0, edge_fade);
}
