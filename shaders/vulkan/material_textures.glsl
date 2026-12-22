layout(set = 1, binding = 1, std140) uniform MaterialTextures {
    vec4 enabled_maps;
    vec4 emissive_normal_scale;
    uvec4 uv_sets;
    vec4 occlusion; // strength, sampling mode (0 disabled, 1 ORM, 2 separate), AO UV set, base-color UV tiling
} material;
layout(set = 1, binding = 2) uniform sampler2D base_color_map;
layout(set = 1, binding = 3) uniform sampler2D metallic_roughness_map;
layout(set = 1, binding = 4) uniform sampler2D normal_map;
layout(set = 1, binding = 5) uniform sampler2D emissive_map;
layout(set = 1, binding = 6) uniform sampler2D occlusion_map;

vec2 materialUv(uint selected, vec2 uv0, vec2 uv1) {
    return selected == 1u ? uv1 : uv0;
}

// Opt-in for matched GPU trials. Keep the measured shipping path by default.
#ifndef NOVACORE_MESH_FRAME_CHECKS
#define NOVACORE_MESH_FRAME_CHECKS 0
#endif

// Set to 0 for the original mip-length-only material response.
#ifndef NOVACORE_GGX_FOOTPRINT
#define NOVACORE_GGX_FOOTPRINT 1
#endif

#if NOVACORE_GGX_FOOTPRINT
// Unit normals can vary rapidly across a pixel even when the mip sample
// retains its full length. Differentiate in tangent space, before constructing
// the derivative-based frame. Never differentiate that frame a second time.
float materialFootprintVariance(vec3 scaledSample) {
    vec3 n = scaledSample * inversesqrt(max(dot(scaledSample, scaledSample), 1e-12));
    vec3 nx = dFdx(n);
    vec3 ny = dFdy(n);
    // The second moment of a linear slope across a one-pixel box is 1/12.
    // Ignore one decoded RGB8 step and bound discontinuities at alpha=0.2.
    float spread = dot(nx, nx) + dot(ny, ny);
    return clamp((spread - 4.0 / (255.0 * 255.0)) * (1.0 / 12.0), 0.0, 0.04);
}
#endif

vec3 materialNormal(vec3 position, vec3 normal, vec2 uv, out float mapVariance) {
    mapVariance = 0.0;
    if (material.enabled_maps.z < 0.5) {
        return normal;
    }
#if NOVACORE_GGX_FOOTPRINT
    // This guard is draw-uniform. Both the implicit LOD and the normal
    // derivatives must precede all per-fragment tangent validity exits.
    vec3 sampled = texture(normal_map, uv).xyz * 2.0 - 1.0;
    float meanLengthSquared = dot(sampled, sampled);
    float normalScale = material.emissive_normal_scale.w;
    sampled.xy *= normalScale;
    float sample_scale = max(max(abs(sampled.x), abs(sampled.y)), abs(sampled.z));
    sampled /= max(sample_scale, 1e-20);
    float footprint = materialFootprintVariance(sampled);
#endif
    vec3 dx = dFdx(position);
    vec3 dy = dFdy(position);
    vec2 ux = dFdx(uv);
    vec2 uy = dFdy(uv);
    float uv_scale = max(max(abs(ux.x), abs(ux.y)), max(abs(uy.x), abs(uy.y)));
#if NOVACORE_MESH_FRAME_CHECKS
    // Evaluate these independent predicates together. Short-circuiting
    // each classification creates four nested selections on valid materials.
    bool uvInfX = any(isinf(ux));
    bool uvInfY = any(isinf(uy));
    bool uvNanX = any(isnan(ux));
    bool uvNanY = any(isnan(uy));
    if (!(uv_scale > 0.0) || uvInfX || uvInfY || uvNanX || uvNanY) {
#else
    if (!(uv_scale > 0.0) || any(isinf(ux)) || any(isinf(uy)) || any(isnan(ux)) || any(isnan(uy))) {
#endif
        return normal;
    }
    ux /= uv_scale;
    uy /= uv_scale;
    float determinant = ux.x * uy.y - ux.y * uy.x;
    if (!(abs(determinant) > 1e-8)) {
        return normal;
    }
    vec3 tangent = (dx * uy.y - dy * ux.y) * sign(determinant);
    vec3 bitangent = (dy * ux.x - dx * uy.x) * sign(determinant);
    tangent -= normal * dot(normal, tangent);
    float largest = max(max(abs(tangent.x), abs(tangent.y)), abs(tangent.z));
#if NOVACORE_MESH_FRAME_CHECKS
    bool basisInfX = any(isinf(tangent));
    bool basisInfY = any(isinf(bitangent));
    bool basisNanX = any(isnan(tangent));
    bool basisNanY = any(isnan(bitangent));
    if (!(largest > 1e-12) || basisInfX || basisInfY || basisNanX || basisNanY) {
#else
    if (!(largest > 1e-12) || any(isinf(tangent)) || any(isnan(tangent))
        || any(isinf(bitangent)) || any(isnan(bitangent))) {
#endif
        return normal;
    }
    tangent = normalize(tangent / largest);
    float handedness = dot(cross(normal, tangent), bitangent) < 0.0 ? -1.0 : 1.0;
    bitangent = cross(normal, tangent) * handedness;
#if !NOVACORE_GGX_FOOTPRINT
    vec3 sampled = texture(normal_map, uv).xyz * 2.0 - 1.0;
    float meanLengthSquared = dot(sampled, sampled);
    float normalScale = material.emissive_normal_scale.w;
    sampled.xy *= normalScale;
    float sample_scale = max(max(abs(sampled.x), abs(sampled.y)), abs(sampled.z));
#endif
    if (!(sample_scale > 0.0)) {
        return normal;
    }
#if !NOVACORE_GGX_FOOTPRINT
    sampled /= sample_scale;
#endif
    vec3 mapped = tangent * sampled.x + bitangent * sampled.y + normal * sampled.z;
    float lengthSquared = dot(mapped, mapped);
    if (!(lengthSquared > 1e-12)) {
        return normal;
    }
    mapVariance = materialNormalMapVariance(meanLengthSquared, normalScale);
#if NOVACORE_GGX_FOOTPRINT
    // Mip shortening and screen gradients can describe the same variation.
    // Take their envelope once. Mesh curvature and unresolved ripples are
    // independent and are added by the caller before direct and sky GGX.
    mapVariance = max(mapVariance, footprint);
#endif
    return mapped * inversesqrt(lengthSquared);
}
