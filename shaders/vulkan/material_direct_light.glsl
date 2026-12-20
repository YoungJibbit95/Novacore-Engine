// Opaque isotropic glTF metallic/roughness direct-light approximation.
// Formula references: glTF 2.0 Appendix B and Khronos glTF-Sample-Renderer
// source/Renderer/shaders/brdf.glsl (GGX distribution, correlated Smith,
// Schlick Fresnel, Lambert diffuse). No environment or multiple scattering.
// Audited reference revisions: glTF 521a91d491f02bb7db7d445b35f591d09d2a64ce;
// Sample Renderer 74aaf40853dd92c554101e4f9f17ba1a13d12367. See renderer docs.

vec3 materialSafeDirection(vec3 direction) {
    float scale = max(max(abs(direction.x), abs(direction.y)), abs(direction.z));
    if (!(scale > 0.0) || any(isnan(direction)) || any(isinf(direction))) {
        return vec3(0.0);
    }
    return normalize(direction / scale);
}

// View-side factors do not depend on the sun, fill or local light.
// Keep the incident side and the grazing-angle safeguards per light.
#if NOVACORE_MESH_SHARED_GGX
struct MaterialLightView {
    vec3 normal;
    vec3 view;
    vec3 albedo;
    float metallic;
    float alphaSquared;
    float nv;
    float smithRoot;
    vec3 f0;
};

MaterialLightView materialLightView(vec3 normal, vec3 view, vec3 albedo, float metallic,
                                    float alpha_squared, float nv) {
    MaterialLightView result;
    result.normal = normal;
    result.view = view;
    result.albedo = albedo;
    result.metallic = metallic;
    result.alphaSquared = alpha_squared;
    result.nv = nv;
    result.smithRoot = sqrt(nv * nv * (1.0 - alpha_squared) + alpha_squared);
    result.f0 = mix(vec3(0.04), albedo, metallic);
    return result;
}

// The caller has rejected both closed hemispheres and supplies clamped nl.
vec3 materialDirectLobe(MaterialLightView prepared, vec3 light, float nl) {
    vec3 normal = prepared.normal;
    vec3 view = prepared.view;
    vec3 albedo = prepared.albedo;
    float metallic = prepared.metallic;
    float alpha_squared = prepared.alphaSquared;
    float nv = prepared.nv;
#else
// Includes the incident cosine; caller supplies linear incoming radiance.
vec3 materialDirectLight(vec3 normal, vec3 view, vec3 light, vec3 albedo,
                         float metallic, float alpha_squared) {
    float nv = clamp(dot(normal, view), 0.0, 1.0);
    float nl = clamp(dot(normal, light), 0.0, 1.0);
    if (!(nv > 0.0) || !(nl > 0.0)) {
        return vec3(0.0);
    }
#endif
    // Both directions are bounded unit vectors. Keep the same scaling as
    // materialSafeDirection for grazing cancellation and narrow highlights,
    // without the general non-finite checks or a second length test.
    vec3 halfSum = view + light;
    float halfScale = max(max(abs(halfSum.x), abs(halfSum.y)), abs(halfSum.z));
    if (!(halfScale > 0.0)) {
        return vec3(0.0);
    }
    vec3 half_direction = normalize(halfSum / halfScale);
    float nh = clamp(dot(normal, half_direction), 0.0, 1.0);
    float vh = clamp(dot(view, half_direction), 0.0, 1.0);
    float nh_squared = nh * nh;
    // This equivalent form avoids subtracting nearly equal values at nh=1.
    float distribution_denominator = (1.0 - nh_squared) + nh_squared * alpha_squared;
    const float pi = 3.14159265358979323846;
    float distribution = alpha_squared /
        (pi * distribution_denominator * distribution_denominator);
#if NOVACORE_MESH_SHARED_GGX
    float smith_v = nl * prepared.smithRoot;
#else
    float smith_v = nl * sqrt(nv * nv * (1.0 - alpha_squared) + alpha_squared);
#endif
    float smith_l = nv * sqrt(nl * nl * (1.0 - alpha_squared) + alpha_squared);
    float smith_sum = smith_v + smith_l;
    if (!(smith_sum > 0.0)) {
        return vec3(0.0);
    }
    // Fold nl into visibility before multiplication, avoiding a grazing-angle
    // intermediate overflow from V=0.5/smith_sum followed by nl*V.
    float visibility_cosine = (0.5 * nl) / smith_sum;
    float fresnel_weight = materialSchlickWeight(vh);
#if NOVACORE_MESH_SHARED_GGX
    vec3 f0 = prepared.f0;
#else
    vec3 f0 = mix(vec3(0.04), albedo, metallic);
#endif
    vec3 fresnel = f0 + (vec3(1.0) - f0) * fresnel_weight;
    float dielectric_fresnel = 0.04 + 0.96 * fresnel_weight;
    vec3 diffuse = (1.0 - metallic) * (1.0 - dielectric_fresnel) * albedo / pi;
    return diffuse * nl + fresnel * distribution * visibility_cosine;
}
