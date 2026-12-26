#version 450
#extension GL_GOOGLE_include_directive : require
#define MATERIAL_TEXTURES
#include "material_frame.glsl"
#include "material_filter.glsl"
#include "material_textures.glsl"
#include "materials/base_color.glsl"

// Reuse the textured vertex stage. The clip matrix reflects positions only.
// Shading normals, sun, fill and material factors stay in true world space.
layout(location = 0) in vec4 v_color;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_uv;
layout(location = 3) in vec4 v_light_direction_ambient;
layout(location = 4) in vec4 v_fill_direction_intensity;
layout(location = 5) in vec4 v_material_response;
layout(location = 6) in vec3 v_world_position;
layout(location = 7) in vec2 v_uv1;
layout(location = 0) out vec4 out_color;

void main() {
    vec2 uv = materialUv(material.uv_sets.x, v_uv, v_uv1);
    // Keep implicit texture gradients outside the clip branch.
    vec3 base = materialBaseColor(v_color.rgb, uv);
    vec3 emission = material.emissive_normal_scale.rgb;
    if (material.enabled_maps.w > 0.5)
        emission *= texture(emissive_map, materialUv(material.uv_sets.w, v_uv, v_uv1)).rgb;
    // A real point above the surface has reflected Y below the surface.
    // Reject the bed and coplanar paving before they can write depth.
    if (v_world_position.y >= material_frame.eye.w - 0.005) discard;
    vec3 n = normalize(v_normal);
    float ambient = clamp(v_light_direction_ambient.w, 0.02, 0.95);
    float sun = max(dot(n, normalize(v_light_direction_ambient.xyz)), 0.0) * (1.0 - ambient);
    float fill = max(dot(n, normalize(v_fill_direction_intensity.xyz)), 0.0) * v_fill_direction_intensity.w;
    vec3 bounce = material_frame.ambient_radiance.rgb * ambient;
    vec3 direct = (material_frame.key_radiance.rgb * sun + material_frame.fill_radiance.rgb * fill) / 3.14159265;
    vec3 radiance = base * (bounce + direct) * (1.0 - 0.85 * v_material_response.z) + emission;
    out_color = vec4(clamp(radiance, vec3(0.0), vec3(65504.0)), 1.0);
}
