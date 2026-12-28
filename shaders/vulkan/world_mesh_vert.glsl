
layout(location = 0) in vec3 in_position;
layout(location = 1) in vec3 in_normal;
layout(location = 2) in vec2 in_texcoord;
#ifdef MATERIAL_TEXTURES
layout(location = 3) in vec2 in_texcoord1;
layout(location = 7) out vec2 v_uv1;
#endif
#include "material_frame.glsl"

#ifdef MESH_INSTANCES
layout(location = 4) in mat4 instance_world_view_projection;
layout(location = 8) in vec4 instance_color;
layout(location = 9) in vec4 instance_normal_rotation;
layout(location = 10) in vec3 instance_inverse_scale;
layout(location = 11) in uint instance_sun_direction;
layout(location = 12) in uvec4 instance_lighting_material;
layout(location = 13) in uint instance_reactive;
#define MESH_FIELD(name) instance_ ## name
#else
layout(push_constant) uniform MeshPushConstants {
    mat4 world_view_projection;
    vec4 color;
    vec4 normal_rotation;
    vec3 inverse_scale;
    uint sun_direction;
    uvec4 lighting_material;
} pc;
#define MESH_FIELD(name) pc.name
#endif

layout(location = 0) out vec4 v_color;
layout(location = 1) out vec3 v_normal;
layout(location = 2) out vec2 v_uv;
layout(location = 3) out vec4 v_light_direction_ambient;
layout(location = 4) out vec4 v_fill_direction_intensity;
layout(location = 5) out vec4 v_material_response;
#ifdef DIRECTIONAL_SHADOW_RECEIVER
#include "shadow_data.glsl"
#endif
layout(location = 6) out vec3 v_world_position;
layout(location = 8) flat out uint v_dynamic;

// Opt-in for matched GPU trials. Keep the measured shipping path by default.
#ifndef NOVACORE_MESH_UPRIGHT_NORMAL
#define NOVACORE_MESH_UPRIGHT_NORMAL 0
#endif
#ifndef NOVACORE_MESH_FRAGMENT_UNIT_LIGHT
#define NOVACORE_MESH_FRAGMENT_UNIT_LIGHT 0
#endif
#ifndef NOVACORE_MESH_COMPACT_OCT
#define NOVACORE_MESH_COMPACT_OCT 1
#endif

// A draw or instance supplies a single direction to all three corners.
// The unfolded octahedron has nonzero length. Interpolation preserves
// its direction and every world mesh fragment already normalizes it.
vec3 unpackDirection(uint packed) {
    vec2 oct = unpackUnorm2x16(packed) * 2.0 - 1.0;
#if NOVACORE_MESH_COMPACT_OCT
    // The UNORM input bounds z to [-1,1]. A negative z implies both
    // coordinates are nonzero. Keep the original subtraction order.
    float z = 1.0 - abs(oct.x) - abs(oct.y);
#if NOVACORE_MESH_FRAGMENT_UNIT_LIGHT
    return vec3(oct + sign(oct) * min(z, 0.0), z);
#else
    return normalize(vec3(oct + sign(oct) * min(z, 0.0), z));
#endif
#else
    vec3 direction = vec3(oct, 1.0 - abs(oct.x) - abs(oct.y));
    float fold = clamp(-direction.z, 0.0, 1.0);
    direction.xy += mix(vec2(fold), vec2(-fold), greaterThanEqual(direction.xy, vec2(0.0)));
#if NOVACORE_MESH_FRAGMENT_UNIT_LIGHT
    return direction;
#else
    return normalize(direction);
#endif
#endif
}

vec3 rotateNormal(vec4 rotation, vec3 value) {
#if NOVACORE_MESH_UPRIGHT_NORMAL
    // The CPU's upright transform has q.x == q.z == 0, including
    // signed zeros. Both cross products then have zero Y. Keep the two
    // nested products in XZ, including for mirrored or nonuniform scales.
    bool zeroX = rotation.x == 0.0;
    bool zeroZ = rotation.z == 0.0;
    if (zeroX && zeroZ) {
        vec2 inner = rotation.y * vec2(value.z, -value.x) + rotation.w * value.xz;
        vec3 rotated = value;
        rotated.xz += 2.0 * (rotation.y * vec2(inner.y, -inner.x));
        return rotated;
    }
#endif
    return value + 2.0 * cross(rotation.xyz, cross(rotation.xyz, value) + rotation.w * value);
}

void main() {
    v_color = MESH_FIELD(color);
#ifdef MESH_INSTANCES
    v_dynamic = instance_reactive;
#else
    v_dynamic = gl_InstanceIndex != 0 ? 1u : 0u;
#endif
    // Inverse transpose of the render instance T*R*S. Imported/skinned vertex
    // normals already include their node transforms; apply the instance once.
    vec3 scaled_normal = in_normal * MESH_FIELD(inverse_scale);
    // Remove a common magnitude before squaring/rotating, avoiding overflow for
    // small finite instance scales without changing the normal's direction.
    float normal_scale = max(max(abs(scaled_normal.x), abs(scaled_normal.y)), abs(scaled_normal.z));
    scaled_normal = normal_scale > 0.0 ? scaled_normal / normal_scale : vec3(0.0, 1.0, 0.0);
    v_normal = normalize(rotateNormal(MESH_FIELD(normal_rotation), scaled_normal));
    v_uv = in_texcoord;
#ifdef MATERIAL_TEXTURES
    // A ribbon with no secondary texture coordinates carries its
    // normalized height in the spare pair. Materials keep the UV0 fallback.
    bool grass = in_texcoord1.x == -8192.0 && in_texcoord1.y >= 0.0 && in_texcoord1.y <= 1.0;
    v_uv1 = grass ? in_texcoord : in_texcoord1;
#endif
    vec2 ambient_fill = unpackUnorm2x16(MESH_FIELD(lighting_material).y);
    v_light_direction_ambient = vec4(unpackDirection(MESH_FIELD(sun_direction)), ambient_fill.x);
    v_fill_direction_intensity = vec4(unpackDirection(MESH_FIELD(lighting_material).x), ambient_fill.y);
    v_material_response = vec4(unpackUnorm2x16(MESH_FIELD(lighting_material).z), unpackUnorm2x16(MESH_FIELD(lighting_material).w));
    gl_Position = MESH_FIELD(world_view_projection) * vec4(in_position, 1.0);
    v_world_position = materialWorldPosition(gl_Position);
}
