layout(constant_id = 0) const bool linearHdr = false;

layout(set = 1, binding = 0, std140) uniform MaterialFrame {
    vec4 right;
    vec4 down;
    vec4 forward;
    vec4 eye;
    vec4 parameters;
    vec4 key_radiance;
    vec4 fill_radiance;
    vec4 ambient_radiance;
    vec4 position_radius[8];
    vec4 point_radiance[8];
    vec4 fog_color_density;
    vec4 fog_height_start_phase;
    vec4 panorama;
    uvec4 inspection;
    vec4 solar_atmosphere; // cloud seconds (-1 for legacy), strength, haze, exposure
    vec4 hemisphere_slope;
    vec4 sky_zenith;
    vec4 sky_horizon;
    vec4 sky_ground;
    vec4 terrain_paths[8];
    vec4 terrain_bank;
    vec4 terrain_info;
    vec4 grass_wind;
    vec4 grass_bounds;
    vec4 grass_clip[3];
    vec4 grass_feet[8];
    vec4 grass_trail[8];
} material_frame;

#define NOVACORE_DAYLIGHT_FRAME 1
bool dynamicDaylight() { return material_frame.inspection.z != 0u; }
bool enhancedMaterialLighting() { return (material_frame.inspection.w & 32u) != 0u; }

vec3 materialWorldPosition(vec4 camera_clip) {
    camera_clip.xy -= 2.0 * vec2(material_frame.right.w, material_frame.down.w) * camera_clip.w;
    return material_frame.eye.xyz + material_frame.right.xyz * camera_clip.x
        + material_frame.down.xyz * camera_clip.y + material_frame.forward.xyz * camera_clip.w;
}

vec3 materialEncodeSrgb(vec3 linear_color) {
    return mix(1.055 * pow(linear_color, vec3(1.0 / 2.4)) - 0.055,
               12.92 * linear_color, lessThanEqual(linear_color, vec3(0.0031308)));
}

const uint debugWorldNormals = 1u;
const uint debugBaseColor = 2u;
const uint debugRoughness = 3u;
const uint debugMetallic = 4u;
const uint debugOcclusion = 5u;

// Capture the surface signal before illumination, tone mapping, atmosphere and bloom.
vec3 inspectionColor(vec3 worldNormal, vec3 baseColor, float roughness, float metallic, float visibility) {
    vec3 color = material_frame.inspection.x == debugWorldNormals
        ? 0.5 * worldNormal + 0.5 : baseColor;
    if (material_frame.inspection.x == debugRoughness) color = vec3(roughness);
    if (material_frame.inspection.x == debugMetallic) color = vec3(metallic);
    if (material_frame.inspection.x == debugOcclusion) color = vec3(visibility);
    color = clamp(color, vec3(0.0), vec3(1.0));
    return !linearHdr && material_frame.parameters.x > 0.5 ? materialEncodeSrgb(color) : color;
}

// World boxes have no glTF surface data.
vec3 inspectionColor(vec3 worldNormal, vec3 baseColor) {
    return inspectionColor(worldNormal, baseColor, 1.0, 0.0, 1.0);
}
