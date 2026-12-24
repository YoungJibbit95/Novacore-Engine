#version 450
#extension GL_GOOGLE_include_directive : require
#include "material_frame.glsl"
#include "height_fog.glsl"

layout(location = 0) in vec4 v_color;
layout(location = 1) in vec3 v_world_position;
layout(location = 2) in vec3 v_world_normal;
layout(location = 4) flat in vec3 v_to_sun;
layout(location = 5) flat in vec3 v_base_color;
layout(location = 0) out vec4 out_color;

void main() {
    if (material_frame.inspection.x != 0u) {
        out_color = vec4(inspectionColor(v_world_normal, v_base_color), linearHdr ? 1.0 : v_color.a);
        return;
    }
    vec4 fog = heightFog(v_world_position, v_to_sun);
    vec3 lit = v_color.rgb;
    if (dynamicDaylight()) {
        float ambient = material_frame.sky_zenith.w;
        float diffuse = max(dot(v_world_normal, v_to_sun), 0.0);
        lit = v_base_color * (ambient * material_frame.ambient_radiance.rgb
            + (1.0 - ambient) * diffuse * material_frame.key_radiance.rgb);
        if (!linearHdr) lit /= lit + vec3(1.0);
    }
    out_color = vec4(blendDisplayHeightFog(lit, fog), linearHdr ? 1.0 : v_color.a);
}
