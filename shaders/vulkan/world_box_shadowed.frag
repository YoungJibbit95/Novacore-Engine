#version 450
#extension GL_GOOGLE_include_directive : require
#define DIRECTIONAL_SHADOW_RECEIVER
#include "shadow_data.glsl"
#include "shadow_sampling.glsl"
#include "material_frame.glsl"
#include "lighting/local_irradiance.glsl"
#include "height_fog.glsl"
#include "lighting/contact_solar.glsl"
layout(location = 0) in vec4 v_color;
layout(location = 1) in vec3 v_world_position;
layout(location = 2) in vec3 v_world_normal;
layout(location = 3) in vec2 v_ambient_diffuse;
layout(location = 4) flat in vec3 v_to_sun;
layout(location = 7) flat in uint v_box_flags;
layout(location = 5) flat in float v_receives_shadow;
layout(location = 6) flat in float v_exclude_caster;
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
    vec3 localAmbient = vec3(v_ambient_diffuse.x);
    bool localLight = localIrradianceEnabled() && (v_box_flags & 2u) == 0u;
    if (localLight) {
        vec3 factor = localIrradianceFactor(v_world_position, v_world_normal);
        localAmbient *= enhancedMaterialLighting() ? min(factor, vec3(1.0)) : factor;
    }
    if (dynamicDaylight()) {
        lit = v_color.rgb * (localAmbient * material_frame.ambient_radiance.rgb
            + v_ambient_diffuse.y * visibility * material_frame.key_radiance.rgb);
        if (!linearHdr) lit /= lit + vec3(1.0);
    } else if (localLight) {
        lit += v_color.rgb * (localAmbient - v_ambient_diffuse.x);
    }
    vec3 source = blendDisplayHeightFog(lit, fog);
    float hint = linearHdr ? 1.0 : v_color.a;
    if (linearHdr && (material_frame.inspection.w & 8u) != 0u) {
        if (shadow.parameters.w >= 0.5 && v_receives_shadow > 0.5) {
            vec3 sun = v_color.rgb * (v_ambient_diffuse.y * visibility);
            if (dynamicDaylight()) sun *= material_frame.key_radiance.rgb;
            else sun = v_color.rgb * max(0.0, shade - v_ambient_diffuse.x);
            hint = contactHint(1.0, sun * fog.a, source);
        }
        hint = contactCasterHint(hint, v_exclude_caster < 0.5);
    }
    out_color = vec4(source, hint);
}
