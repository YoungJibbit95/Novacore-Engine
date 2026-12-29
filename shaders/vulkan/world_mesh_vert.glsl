
// Compile-time comparison only. Both branches export the same full-precision
// varyings. The shared fragment path consumes directional XYZ inputs.
#ifndef NOVACORE_MESH_VERTEX_LIGHTING
#define NOVACORE_MESH_VERTEX_LIGHTING 0
#endif

layout(location = 0) in vec3 in_position;
layout(location = 1) in vec3 in_normal;
layout(location = 2) in vec2 in_texcoord;
layout(location = 3) in vec2 in_texcoord1;
#ifdef MATERIAL_TEXTURES
layout(location = 7) out vec2 v_uv1;
#endif
#include "material_frame.glsl"
layout(constant_id = 1) const bool mirroredGrass = false;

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

// Evaluate on undeformed world positions, so adjacent patches share gusts
// even across rotated, scaled instances. Both frequencies loop after 20*pi.
vec3 grassBend(vec3 world, float height, float t, float distance2) {
    vec4 gust = material_frame.grass_wind;
    float wave = sin(dot(world.xz, vec2(0.82, 0.39)) - 2.4 * gust.z);
    float ripple = sin(dot(world.xz, vec2(2.75, -1.32)) - 4.7 * gust.z);
    vec2 tilt = gust.xy * (0.50 + 0.58 * wave + 0.24 * ripple)
              + vec2(-gust.y, gust.x) * (0.31 * ripple);
    vec4 bounds = material_frame.grass_bounds;
    float pressure = 0.0;
    vec2 sweep = vec2(0.0);
    if (gust.w > 0.0 && world.x >= bounds.x && world.z >= bounds.y &&
        world.x <= bounds.z && world.z <= bounds.w) {
        float ground = world.y - height;
        for (int i = 0; i < int(gust.w); ++i) {
            vec4 feet = material_frame.grass_feet[i];
            vec4 trail = material_frame.grass_trail[i];
            vec2 delta = world.xz - feet.xz;
            float along = clamp(dot(delta, trail.xy) * trail.z, 0.0, 1.0);
            vec2 side = delta - trail.xy * along;
            float falloff = max(0.0, 1.0 - dot(side, side) * feet.w);
            float floorMask = 1.0 - smoothstep(0.09, 0.30, abs(ground - feet.y));
            float hit = trail.w * floorMask * falloff * falloff * (1.0 - 0.78 * along);
            // Use the strongest contact. Crossing two players cannot double
            // the compression or fold a thin strip through the ground.
            if (hit > pressure) {
                pressure = hit;
                sweep = side * 2.5 - trail.xy * inversesqrt(0.07 + dot(trail.xy, trail.xy)) * 0.62;
            }
        }
    }
    tilt = tilt * (1.0 - pressure) + pressure * sweep;
    float sink = min(0.64, 0.52 * pressure + 0.46 * dot(tilt, tilt));
    vec3 bend = vec3(tilt.x, -sink, tilt.y) * (height * t);
    // Keep motion within the conservative culling margin and disappear
    // smoothly before the shortest distant Erba impostors.
    return bend * (min(1.0, 0.21 * inversesqrt(max(dot(bend,bend), 0.000001))) *
                   (1.0 - smoothstep(225.0, 1024.0, distance2)));
}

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
#if NOVACORE_MESH_VERTEX_LIGHTING
    // z lies in [-1,1]. Folding only occurs for z < 0, where neither
    // coordinate can be zero. Preserve the subtraction order for z.
    direction.xy += sign(oct) * min(direction.z, 0.0);
#else
    float fold = clamp(-direction.z, 0.0, 1.0);
    direction.xy += mix(vec2(fold), vec2(-fold), greaterThanEqual(direction.xy, vec2(0.0)));
#endif
#if NOVACORE_MESH_FRAGMENT_UNIT_LIGHT
    return direction;
#else
    return normalize(direction);
#endif
#endif
}

vec3 rotateNormal(vec4 rotation, vec3 value) {
#if NOVACORE_MESH_UPRIGHT_NORMAL || NOVACORE_MESH_VERTEX_LIGHTING
    // The CPU's upright transform has q.x == q.z == 0, including
    // signed zeros. Both cross products then have zero Y. Keep the two
    // nested products in XZ, including for mirrored or nonuniform scales.
#if NOVACORE_MESH_UPRIGHT_NORMAL
    bool zeroX = rotation.x == 0.0;
    bool zeroZ = rotation.z == 0.0;
    if (zeroX && zeroZ) {
#else
    if (rotation.x == 0.0 && rotation.z == 0.0) {
#endif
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
    // Bit 0 marks a reactive surface. Bits 1 and 2 independently exclude
    // contact casting and local irradiance on world-space camera geometry.
    // With an instance stream gl_InstanceIndex addresses the row instead.
#ifdef MESH_INSTANCES
    v_dynamic = instance_reactive;
#else
    v_dynamic = uint(gl_InstanceIndex);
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
    bool grass = in_texcoord1.x == -8192.0 && in_texcoord1.y >= 0.0 && in_texcoord1.y <= 1.0;
#ifdef MATERIAL_TEXTURES
    v_uv1 = grass ? in_texcoord : in_texcoord1;
#endif
    vec2 ambient_fill = unpackUnorm2x16(MESH_FIELD(lighting_material).y);
    v_light_direction_ambient = vec4(unpackDirection(MESH_FIELD(sun_direction)), ambient_fill.x);
    v_fill_direction_intensity = vec4(unpackDirection(MESH_FIELD(lighting_material).x), ambient_fill.y);
    v_material_response = vec4(unpackUnorm2x16(MESH_FIELD(lighting_material).z), unpackUnorm2x16(MESH_FIELD(lighting_material).w));
    gl_Position = MESH_FIELD(world_view_projection) * vec4(in_position, 1.0);
    v_world_position = materialWorldPosition(gl_Position);
    if (grass && (any(notEqual(material_frame.grass_wind.xy, vec2(0.0))) || material_frame.grass_wind.w > 0.0)) {
        // The reflection pass supplies a mirrored clip position. Evaluate
        // the same real blade, then reflect only the resulting offset.
        vec3 blade = v_world_position;
        if (mirroredGrass) blade.y = 2.0 * material_frame.eye.w - blade.y;
        vec3 fromEye = blade - material_frame.eye.xyz;
        float distance2 = dot(fromEye, fromEye);
        if (distance2 < 1024.0) {
            // Flat output must also be set on the provoking root vertex.
            v_dynamic |= 8u;
            if (in_texcoord1.y > 0.0 && in_position.y > 0.0) {
                float height = in_position.y / max(abs(MESH_FIELD(inverse_scale).y), 0.0001);
                vec3 bend = grassBend(blade, height, in_texcoord1.y, distance2);
                if (mirroredGrass) bend.y = -bend.y;
                v_world_position += bend;
                gl_Position += material_frame.grass_clip[0] * bend.x +
                               material_frame.grass_clip[1] * bend.y +
                               material_frame.grass_clip[2] * bend.z;
            }
        }
    }
}
