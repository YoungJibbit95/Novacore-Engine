#version 450
#extension GL_GOOGLE_include_directive : require
#define MATERIAL_TEXTURES
#include "material_frame.glsl"
#include "lighting/local_irradiance.glsl"
#include "material_filter.glsl"
#include "material_textures.glsl"
#include "materials/base_color.glsl"
#include "lighting/downlight.glsl"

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
    // Undo the plane reflection before taking glass derivatives. A helper
    // lane may be below the water line, so clip only after this call.
    vec3 n = normalize(v_normal);
    vec3 glassEmission = vec3(0.0);
    vec3 point = v_world_position;
    point.y = 2.0 * material_frame.eye.w - point.y;
    if (material_frame.ambient_radiance.w > 0.0) {
        vec3 eye = material_frame.eye.xyz;
        eye.y = 2.0 * material_frame.eye.w - eye.y;
        glassEmission = lanternGlass(v_uv1, point, n, eye, material_frame.ambient_radiance.w);
    }
    vec2 uv = materialUv(material.uv_sets.x, v_uv, v_uv1);
    // Keep implicit texture gradients outside the clip branch.
    vec3 base = materialBaseColor(v_color.rgb, uv);
    if (lanternPane(v_uv1)) base = vec3(0.14, 0.17, 0.18);
    vec3 emission = material.emissive_normal_scale.rgb;
    if (material.enabled_maps.w > 0.5)
        emission *= texture(emissive_map, materialUv(material.uv_sets.w, v_uv, v_uv1)).rgb;
    // A real point above the surface has reflected Y below the surface.
    // Reject the bed and coplanar paving before they can write depth.
    if (v_world_position.y >= material_frame.eye.w - 0.005) discard;
    float ambient = clamp(v_light_direction_ambient.w, 0.02, 0.95);
    float sun = max(dot(n, normalize(v_light_direction_ambient.xyz)), 0.0) * (1.0 - ambient);
    float fill = max(dot(n, normalize(v_fill_direction_intensity.xyz)), 0.0) * v_fill_direction_intensity.w;
    vec3 bounce = material_frame.ambient_radiance.rgb * ambient;
    vec3 direct = (material_frame.key_radiance.rgb * sun + material_frame.fill_radiance.rgb * fill) / 3.14159265;
    for (int i = 0; i < int(material_frame.parameters.w); ++i) {
        vec4 lamp = material_frame.point_radiance[i];
        if (lamp.w == 0.0) continue;
        vec4 source = material_frame.position_radius[i];
        vec3 delta = source.xyz - point;
        float d2 = dot(delta, delta);
        if (d2 <= 0.000001 || d2 >= source.w * source.w) continue;
        vec3 direction = delta * inversesqrt(d2);
        float beam = downlightWeight(lamp, delta, d2, direction.y);
        beam *= lanternVisibility(lamp, source.xyz, point);
        float u = d2 / (source.w * source.w);
        float window = 1.0 - u * u;
        direct += lamp.rgb * (beam * max(dot(n, direction), 0.0) * window * window /
                              (3.14159265 * max(d2, 0.04)));
    }
    emission += glassEmission;
    float metal = lanternPane(v_uv1) ? 0.0 : v_material_response.z;
    vec3 radiance = base * (bounce + direct) * (1.0 - 0.85 * metal) + emission;
    // For the lake, store the depth-tested hit's linear camera Z alongside
    // radiance. Clear stays zero and legacy mirrors retain unit coverage.
    float hit = (material_frame.inspection.w & 4u) != 0u ? min(1.0 / gl_FragCoord.w, 65504.0) : 1.0;
    out_color = vec4(clamp(radiance, vec3(0.0), vec3(65504.0)), hit);
}
