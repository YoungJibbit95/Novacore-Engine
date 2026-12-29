#version 450
#extension GL_GOOGLE_include_directive : require
#include "material_frame.glsl"
#include "lighting/local_irradiance.glsl"
#include "height_fog.glsl"

layout(location = 0) in vec4 v_color;
layout(location = 1) in vec3 v_world_position;
layout(location = 2) in vec3 v_world_normal;
layout(location = 4) flat in vec3 v_to_sun;
layout(location = 7) flat in uint v_box_flags;
layout(location = 5) flat in vec3 v_base_color;
layout(location = 0) out vec4 out_color;

void main() {
    if (material_frame.inspection.x != 0u) {
        out_color = vec4(inspectionColor(v_world_normal, v_base_color), linearHdr ? 1.0 : v_color.a);
        return;
    }
    vec4 fog = heightFog(v_world_position, v_to_sun);
    vec3 lit = v_color.rgb;
    float ambient = material_frame.sky_zenith.w;
    vec3 localAmbient = vec3(ambient);
    bool localLight = localIrradianceEnabled() && (v_box_flags & 2u) == 0u;
    if (localLight) {
        vec3 factor = localIrradianceFactor(v_world_position, v_world_normal);
        localAmbient *= enhancedMaterialLighting() ? min(factor, vec3(1.0)) : factor;
    }
    if (dynamicDaylight()) {
        float diffuse = max(dot(v_world_normal, v_to_sun), 0.0);
        lit = v_base_color * (localAmbient * material_frame.ambient_radiance.rgb
            + (1.0 - ambient) * diffuse * material_frame.key_radiance.rgb);
        if (!linearHdr) lit /= lit + vec3(1.0);
    } else if (localLight) {
        // The vertex color already contains the unoccluded ambient term.
        lit += v_base_color * (localAmbient - ambient);
    }
    out_color = vec4(blendDisplayHeightFog(lit, fog), linearHdr ? 1.0 : v_color.a);
}
