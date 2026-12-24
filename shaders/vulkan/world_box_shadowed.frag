#version 450
#extension GL_GOOGLE_include_directive : require
#define DIRECTIONAL_SHADOW_RECEIVER
#include "shadow_data.glsl"
#include "shadow_sampling.glsl"
#include "material_frame.glsl"
#include "height_fog.glsl"
layout(location = 0) in vec4 v_color;
layout(location = 1) in vec3 v_world_position;
layout(location = 2) in vec3 v_world_normal;
layout(location = 3) in vec2 v_ambient_diffuse;
layout(location = 4) flat in vec3 v_to_sun;
layout(location = 5) flat in float v_receives_shadow;
layout(location = 0) out vec4 out_color;
void main() {
    if (material_frame.inspection.x != 0u) {
        out_color = vec4(inspectionColor(v_world_normal, v_color.rgb), linearHdr ? 1.0 : v_color.a);
        return;
    }
    float visibility = v_receives_shadow > 0.5 ? directionalVisibility(v_world_position, v_world_normal) : 1.0;
    float shade = clamp(v_ambient_diffuse.x + v_ambient_diffuse.y * visibility, 0.0, 1.0);
    vec4 fog = heightFog(v_world_position, v_to_sun);
    vec3 lit = v_color.rgb * shade;
    if (dynamicDaylight()) {
        lit = v_color.rgb * (v_ambient_diffuse.x * material_frame.ambient_radiance.rgb
            + v_ambient_diffuse.y * visibility * material_frame.key_radiance.rgb);
        if (!linearHdr) lit /= lit + vec3(1.0);
    }
    out_color = vec4(blendDisplayHeightFog(lit, fog), linearHdr ? 1.0 : v_color.a);
}
