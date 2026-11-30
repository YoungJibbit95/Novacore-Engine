#version 450

layout(push_constant) uniform TranslucentQuadPushConstants {
    mat4 view_projection;
    vec4 center_softness;
    vec4 right_axis;
    vec4 up_axis;
    vec4 color;
} pc;

layout(location = 0) out vec2 v_uv;

const vec2 k_corners[6] = vec2[](
    vec2(-1.0, -1.0), vec2(1.0, -1.0), vec2(1.0, 1.0),
    vec2(-1.0, -1.0), vec2(1.0, 1.0), vec2(-1.0, 1.0)
);

void main() {
    vec2 corner = k_corners[gl_VertexIndex];
    vec3 world = pc.center_softness.xyz + corner.x * pc.right_axis.xyz + corner.y * pc.up_axis.xyz;
    v_uv = corner;
    gl_Position = pc.view_projection * vec4(world, 1.0);
}
