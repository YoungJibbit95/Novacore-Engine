
layout(push_constant) uniform PushConstants {
    mat4 view_projection;
    vec4 center;
    vec4 half_extents;
    vec4 color;
    vec4 light_direction_ambient;
} pc;

#ifdef INSTANCED_BOXES
layout(location = 0) in vec4 instance_center_receiver;
layout(location = 1) in vec4 instance_extent;
layout(location = 2) in vec4 instance_color;
#endif

layout(location = 0) out vec4 v_color;
layout(location = 1) out vec3 v_world_position;
layout(location = 2) out vec3 v_world_normal;
#ifdef DIRECTIONAL_SHADOW_RECEIVER
layout(location = 3) out vec2 v_ambient_diffuse;
layout(location = 5) flat out float v_receives_shadow;
layout(location = 6) flat out float v_exclude_caster;
#else
layout(location = 5) flat out vec3 v_base_color;
#endif
layout(location = 4) flat out vec3 v_to_sun;
layout(location = 7) flat out uint v_box_flags;

#include "box_geometry.glsl"

void main() {
#ifdef INSTANCED_BOXES
    vec3 center = instance_center_receiver.xyz;
    vec3 extent = instance_extent.xyz;
    v_box_flags = uint(instance_extent.w);
    vec4 color = instance_color;
#else
    vec3 center = pc.center.xyz;
    vec3 extent = pc.half_extents.xyz;
    v_box_flags = uint(pc.half_extents.w);
    vec4 color = pc.color;
#endif
    vec3 world_position = center + (k_corners[gl_VertexIndex] * extent);
    vec3 normal = k_face_normals[gl_VertexIndex / 6];
    vec3 light_dir = normalize(pc.light_direction_ambient.xyz);
    float ambient = clamp(pc.light_direction_ambient.w, 0.02, 0.95);
    float diffuse = clamp(dot(normal, light_dir), 0.0, 1.0);
    float shade = clamp(ambient + diffuse * (1.0 - ambient), 0.0, 1.0);
    gl_Position = pc.view_projection * vec4(world_position, 1.0);
    v_world_position = world_position;
    v_to_sun = light_dir;
    v_world_normal = normal;
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    v_color = color;
#ifdef INSTANCED_BOXES
    v_receives_shadow = instance_center_receiver.w;
#else
    v_receives_shadow = 1.0; // Direct draws select the receiver descriptor per box.
#endif
    v_exclude_caster = float(v_box_flags & 1u);
    v_ambient_diffuse = vec2(ambient, diffuse * (1.0 - ambient));
#else
    v_color = vec4(color.rgb * shade, color.a);
    v_base_color = color.rgb;
#endif
}
