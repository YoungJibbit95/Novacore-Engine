#version 450

layout(push_constant) uniform TranslucentQuadPushConstants {
    mat4 view_projection;
    vec4 center_softness;
    vec4 right_axis;
    vec4 up_axis;
    vec4 color;
} pc;

layout(location = 0) in vec2 v_uv;
layout(location = 0) out vec4 out_color;

vec4 contact_shadow(float softness) {
    float inner = mix(0.20, 0.72, softness);
    float coverage = 1.0 - smoothstep(inner, 1.0, length(v_uv));
    if (coverage <= 0.002) {
        discard;
    }
    float alpha = mix(coverage * coverage, coverage, softness) * pc.color.a;
    return vec4(pc.color.rgb * alpha, alpha);
}

vec4 light_impulse() {
    float falloff = max(1.0 - dot(v_uv, v_uv), 0.0);
    // The shared premultiplied blend state adds emission while retaining destination color.
    return vec4(pc.color.rgb * (falloff * falloff * pc.color.a), 0.0);
}

void main() {
    float softness = pc.center_softness.w;
    out_color = softness < 0.0 ? light_impulse() : contact_shadow(softness);
}
