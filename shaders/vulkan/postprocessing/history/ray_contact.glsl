layout(local_size_x = 8, local_size_y = 8) in;
layout(set = 0, binding = 1) uniform sampler2D worldDepth;
layout(push_constant) uniform RayContact {
    vec4 eye;
    vec4 right;
    vec4 down;
    vec4 forward;
    vec4 projection; // Unscaled camera axes above, ray slopes and near/far here.
    vec4 sampling;   // WorldHistory jitter in UV, maximum travel in metres, quality.
    vec4 sun;        // Unit direction from receiver to sun.
} frame;

// Keep the same screen-right, down, forward convention as WorldHistory.
vec3 rayPosition(ivec2 pixel, vec2 texel) {
    float raw = texelFetch(worldDepth, pixel, 0).r;
    vec2 uv = (vec2(pixel) + 0.5) * texel - frame.sampling.xy;
    float z = frame.projection.z / max(1.0 - raw * (1.0 - frame.projection.z / frame.projection.w), 1e-7);
    return vec3((2.0 * uv - 1.0) * frame.projection.xy, 1.0) * z;
}

// An R32_SFLOAT image represents every 24-bit integer exactly. Keep the two
// octahedral normal coordinates with visibility to avoid a second normal
// reconstruction at every filter tap. Negative values mark invalid samples.
float packRaySample(vec3 normal, float visibility) {
    vec2 oct = normal.xy / dot(abs(normal), vec3(1.0));
    if (normal.z < 0.0)
        oct = (1.0 - abs(oct.yx)) * mix(vec2(-1.0), vec2(1.0), greaterThanEqual(oct, vec2(0.0)));
    uint code = packUnorm4x8(vec4(0.5 + 0.5 * oct, visibility, 0.0));
    return float(code);
}

vec3 rayNormal(uint code) {
    vec2 oct = unpackUnorm4x8(code).xy * 2.0 - 1.0;
    vec3 n = vec3(oct, 1.0 - abs(oct.x) - abs(oct.y));
    n.xy -= sign(n.xy) * max(0.0, -n.z);
    return normalize(n);
}
