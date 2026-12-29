
// Separate shader comparisons for direct work and diffuse material response.
// The shipping path keeps its original interface and lighting equations.
#ifndef NOVACORE_MESH_SHARED_GGX
#define NOVACORE_MESH_SHARED_GGX 0
#endif
#ifndef NOVACORE_MESH_ROUGH_DIFFUSE
#define NOVACORE_MESH_ROUGH_DIFFUSE 0
#endif


layout(location = 0) in vec4 v_color;
layout(location = 8) flat in uint v_dynamic;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_uv;
layout(location = 3) in vec4 v_light_direction_ambient;
layout(location = 4) in vec4 v_fill_direction_intensity;
layout(location = 5) in vec4 v_material_response;
layout(location = 0) out vec4 out_color;
#ifndef NOVACORE_MESH_DIFFUSE_AZIMUTH
#define NOVACORE_MESH_DIFFUSE_AZIMUTH 1
#endif
#ifndef NOVACORE_MESH_SKY_GRADIENT
#define NOVACORE_MESH_SKY_GRADIENT 1
#endif
#ifndef NOVACORE_MESH_SKY_CONTACT
#define NOVACORE_MESH_SKY_CONTACT 1
#endif
#if NOVACORE_MESH_SKY_CONTACT && !NOVACORE_MESH_SHARED_GGX && defined(MATERIAL_TEXTURES) && defined(DIRECTIONAL_SHADOW_RECEIVER)
#define MESH_RECEIVER_COVER 1
#endif
#ifdef DIRECTIONAL_SHADOW_RECEIVER
#include "shadow_data.glsl"
#include "shadow_sampling.glsl"
#include "lighting/contact_solar.glsl"
#endif
vec3 contactSolar = vec3(0.0);
layout(location = 6) in vec3 v_world_position;
#include "material_frame.glsl"
#include "lighting/local_irradiance.glsl"
#include "height_fog.glsl"
#include "material_filter.glsl"
#ifdef MATERIAL_TEXTURES
#include "material_textures.glsl"
#include "materials/surface_ripples.glsl"
#define NOVACORE_WATER_LIGHTING 1
#include "materials/water_light.glsl"
#ifndef NOVACORE_REFERENCE_LOOK
#define NOVACORE_REFERENCE_LOOK 1
#endif
#if NOVACORE_REFERENCE_LOOK
#include "materials/weather_response.glsl"
#include "materials/shore_bed.glsl"
#endif
#if NOVACORE_REFERENCE_LOOK
// Per-fragment value shared by all direct lights and the filtered environment.
float surfaceDielectricF0;
#endif
#if NOVACORE_MESH_SHARED_GGX
#undef NOVACORE_MESH_LIGHT_REUSE
#define NOVACORE_MESH_LIGHT_REUSE 1
#endif
#ifndef NOVACORE_MESH_LIGHT_REUSE
#define NOVACORE_MESH_LIGHT_REUSE 1
#endif
#include "material_direct_light.glsl"
#include "lighting/downlight.glsl"
#include "environment/atmosphere/solar_atmosphere.glsl"
#include "environment/atmosphere/cloud_shadow_math.glsl"
#ifdef MATERIAL_ENVIRONMENT
#include "material_environment.glsl"
#endif
#include "lighting/diffuse_ambient.glsl"
layout(location = 7) in vec2 v_uv1;
#endif

#ifdef MATERIAL_TEXTURES
float cloudSunVisibility(vec3 position, vec3 sun) {
    vec4 atmosphere = material_frame.solar_atmosphere;
    if (dynamicDaylight()) position.y -= material_frame.sky_ground.w;
    if (atmosphere.x < 0.0 || atmosphere.y <= 0.0 || sun.y <= 0.03
        || position.y >= 1000.0 || material_frame.panorama.w > 0.5) return 1.0;
    float height = cloudShadowHeight(position.y);
    // At ground level the sunward offset uses the sky's own curved-layer
    // projection. Both wind components wrap by whole 64-cell noise tiles.
    vec2 p = cloudDomain(vec3(position.xz * 0.00265, height), sun, atmosphere.x);
    const mat2 octave = mat2(2.0, 1.0, -1.0, 2.0);
    float field = (0.52 * skyNoise(p) + 0.26 * skyNoise(octave * p)) / 0.78;
    if (dynamicDaylight()) field += cloudDeckShift(atmosphere.y) / 0.78;
    float density = smoothstep(0.42, 0.68, field);
    return cloudShadowVisibility(density, atmosphere.y, sun.y, height);
}

#if NOVACORE_REFERENCE_LOOK
#include "materials/outdoor.glsl"
#include "materials/terrain_layers.glsl"
#endif

#if NOVACORE_MESH_SHARED_GGX
// Called after the normal, base and ORM samples. Early returns leave only
// this helper. Indirect lighting, emissive sampling and fog stay in main.
vec3 materialSceneDirect(vec3 position, vec3 geometricNormal, vec3 normal, vec3 view, float nv,
                         vec3 albedo, float metallic, float alphaSquared,
                         vec3 lightDir, vec3 fillDir, float ambient, float fill) {
    if (!(nv > 0.0)) return vec3(0.0);
    float keyCos = clamp(dot(normal, lightDir), 0.0, 1.0);
    float fillCos = clamp(dot(normal, fillDir), 0.0, 1.0);
    float keyVisibility = 0.0;
    if (keyCos > 0.0 || materialTransmittedSun > 0.0) {
#ifdef DIRECTIONAL_SHADOW_RECEIVER
        keyVisibility = directionalVisibility(position, materialTransmittedSun > 0.0 ? -geometricNormal : geometricNormal);
#else
        keyVisibility = 1.0;
#endif
    }
    bool useFill = fillCos > 0.0 && fill > 0.0;
    int count = int(material_frame.parameters.w);
    if (!(keyVisibility > 0.0) && !useFill && count == 0) return vec3(0.0);

    MaterialLightView prepared = materialLightView(normal, view, albedo, metallic, alphaSquared, nv);
    vec3 radiance = vec3(0.0);
    if (keyVisibility > 0.0) {
        keyVisibility *= cloudSunVisibility(position, lightDir);
        radiance = (materialTransmittedSun > 0.0 ? albedo * materialTransmittedSun
                                                : materialDirectLobe(prepared, lightDir, keyCos))
                 * (1.0 - ambient) * keyVisibility * material_frame.key_radiance.rgb;
#ifdef NOVACORE_WATER_LIGHTING
        radiance += waterBedTint * (waterBedFocus * keyCos * (1.0 - ambient) * keyVisibility)
             * material_frame.key_radiance.rgb;
#endif
    }
    contactSolar = radiance;
    if (useFill) {
        radiance += materialDirectLobe(prepared, fillDir, fillCos) * fill * material_frame.fill_radiance.rgb;
    }
    for (int i = 0; i < count; ++i) {
        vec3 toLight = material_frame.position_radius[i].xyz - position;
        float r = material_frame.position_radius[i].w;
        float d2 = dot(toLight, toLight);
        if (d2 <= 0.000001 || d2 >= r * r) continue;
        vec3 direction = toLight * inversesqrt(d2);
        float beam = downlightWeight(material_frame.point_radiance[i], toLight, d2, direction.y);
        float nl = clamp(dot(normal, direction), 0.0, 1.0);
        if (!(nl > 0.0 && beam > 0.0)) continue;
#ifdef NOVACORE_DAYLIGHT_FRAME
        beam *= lanternVisibility(material_frame.point_radiance[i], material_frame.position_radius[i].xyz, position);
#endif
        float ratio2 = d2 / (r * r);
        float window = 1.0 - ratio2 * ratio2;
        float attenuation = window * window / max(d2, 0.04);
        radiance += materialDirectLobe(prepared, direction, nl)
                  * material_frame.point_radiance[i].rgb * (attenuation * beam);
    }
    return radiance;
}
#elif NOVACORE_MESH_LIGHT_REUSE
// Double-sided geometry can present a closed shading hemisphere even
// when a triangle is visible. Only the direct lobes vanish in that case.
// Texture gradients, ambient, environment, emissive and fog stay outside.
vec3 meshDirectLighting(vec3 normal, vec3 surfaceNormal, vec3 view, vec3 albedo,
                        float metallic, float alphaSquared, vec3 lightDir, vec3 fillDir,
                        float ambient, float fill
#if MESH_RECEIVER_COVER
                        , out float skyCover
#endif
                        ) {
#if MESH_RECEIVER_COVER
    skyCover = 0.0;
#endif
    float nv = clamp(dot(normal, view), 0.0, 1.0);
    if (!(nv > 0.0)) return vec3(0.0);

    float keyCosine = clamp(dot(normal, lightDir), 0.0, 1.0);
    float keyVisibility = max(keyCosine, materialTransmittedSun) > 0.0 ? 1.0 : 0.0;
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    vec3 receiver = materialTransmittedSun > 0.0 ? -surfaceNormal : surfaceNormal;
    if (keyVisibility > 0.0)
#if MESH_RECEIVER_COVER
        keyVisibility = directionalVisibility(v_world_position, receiver, skyCover);
#else
        keyVisibility = directionalVisibility(v_world_position, receiver);
#endif
#endif
    float fillCosine = clamp(dot(normal, fillDir), 0.0, 1.0);
    bool hasFill = fillCosine > 0.0 && fill > 0.0;
    int count = int(material_frame.parameters.w);
    if (keyVisibility <= 0.0 && !hasFill && count == 0) return vec3(0.0);

    MaterialLightView prepared = materialLightView(nv, albedo, metallic, alphaSquared);
    vec3 direct = vec3(0.0);
    if (keyVisibility > 0.0) {
        keyVisibility *= cloudSunVisibility(v_world_position, lightDir);
        direct = (materialTransmittedSun > 0.0 ? albedo * materialTransmittedSun
               : materialDirectLight(normal, view, lightDir, albedo, metallic, alphaSquared, prepared, keyCosine))
            * (1.0 - ambient) * keyVisibility * material_frame.key_radiance.rgb;
#ifdef NOVACORE_WATER_LIGHTING
        direct += waterBedTint * (waterBedFocus * keyCosine * (1.0 - ambient) * keyVisibility)
             * material_frame.key_radiance.rgb;
#endif
    }
    contactSolar = direct;
    if (hasFill) {
        direct += materialDirectLight(normal, view, fillDir, albedo, metallic, alphaSquared, prepared, fillCosine)
            * fill * material_frame.fill_radiance.rgb;
    }
    for (int i = 0; i < count; ++i) {
        vec3 delta = material_frame.position_radius[i].xyz - v_world_position;
        float r = material_frame.position_radius[i].w;
        float d2 = dot(delta, delta);
        if (d2 <= 0.000001 || d2 >= r * r) continue;
        vec3 direction = delta * inversesqrt(d2);
        float beam = downlightWeight(material_frame.point_radiance[i], delta, d2, direction.y);
        float nl = clamp(dot(normal, direction), 0.0, 1.0);
        if (!(nl > 0.0 && beam > 0.0)) continue;
#ifdef NOVACORE_DAYLIGHT_FRAME
        beam *= lanternVisibility(material_frame.point_radiance[i], material_frame.position_radius[i].xyz, v_world_position);
#endif
        float ratio2 = d2 / (r * r);
        float window = 1.0 - ratio2 * ratio2;
        float attenuation = window * window / max(d2, 0.04);
        direct += materialDirectLight(normal, view, direction, albedo, metallic, alphaSquared, prepared, nl)
            * material_frame.point_radiance[i].rgb * (attenuation * beam);
    }
    return direct;
}
#endif

vec2 panoramaUv(vec2 uv) {
    float elevationMask = smoothstep(0.06, 0.32, 0.5 - uv.y);
    float longitude = uv.x * 6.2831853;
    float clock = material_frame.panorama.x;
    // All longitudinal waves wrap at the panorama seam. The horizon and
    // painted terrain remain anchored; cloud movement only affects upper sky.
    vec2 wave = vec2(sin(longitude * 2.0 + uv.y * 9.0 + clock * 0.095)
                   + 0.5 * sin(longitude * 3.0 - clock * 0.063),
                     sin(longitude + uv.y * 18.0 - clock * 0.071));
    // The panorama sampler repeats in U. Keeping U continuous here also keeps
    // its implicit mip derivatives continuous across the animated seam.
    return vec2(uv.x + wave.x * elevationMask * material_frame.panorama.y * 0.004,
                clamp(uv.y + wave.y * elevationMask * material_frame.panorama.y * 0.0018, 0.0, 1.0));
}
#endif

#include "materials/base_color.glsl"

void main() {
    // Vertex normals, key direction and fill direction all use world space.
    vec3 normal = normalize(v_normal);
    vec3 lightDir = normalize(v_light_direction_ambient.xyz);
    vec3 fillDir = normalize(v_fill_direction_intensity.xyz);
    float ambient = clamp(v_light_direction_ambient.w, 0.02, 0.95);
    float fill = clamp(v_fill_direction_intensity.w, 0.0, 1.0);
#ifndef MATERIAL_TEXTURES
    float rimStrength = clamp(v_material_response.x, 0.0, 1.0);
    float specStrength = clamp(v_material_response.y, 0.0, 1.0);
#endif
    float metallic = clamp(v_material_response.z, 0.0, 1.0);
    float roughness = clamp(v_material_response.w, 0.04, 1.0);
#ifdef MATERIAL_TEXTURES
    vec3 glassEmission = vec3(0.0);
    if (material_frame.ambient_radiance.w > 0.0)
        glassEmission = lanternGlass(v_uv1, v_world_position, normal, material_frame.eye.xyz,
                                     material_frame.ambient_radiance.w);
    vec2 uv_base = materialUv(material.uv_sets.x, v_uv, v_uv1);
    vec2 uv_mr = materialUv(material.uv_sets.y, v_uv, v_uv1);
    vec2 uv_normal = materialUv(material.uv_sets.z, v_uv, v_uv1);
    vec2 uv_emissive = materialUv(material.uv_sets.w, v_uv, v_uv1);
    if (material_frame.panorama.w > 0.5) {
        uv_base = panoramaUv(uv_base);
        uv_emissive = material.uv_sets.x == material.uv_sets.w ? uv_base : panoramaUv(uv_emissive);
    }
    vec3 surfaceNormal = normal;
    // Variance of the interpolated mesh normal over one pixel. Add this to
    // the normal-map variance before evaluating both direct and sky GGX.
    vec3 normalDx = dFdx(surfaceNormal);
    vec3 normalDy = dFdy(surfaceNormal);
    float geometryVariance = min(0.125, 0.25 * (dot(normalDx, normalDx) + dot(normalDy, normalDy)));
    float geometricY = normal.y;
    float mapVariance;
    normal = materialNormal(v_world_position, normal, uv_normal, mapVariance);
    // The flag is constant over the entire draw. Evaluate derivatives before
    // the normal-dependent slope mask so edge pixels have valid footprints.
    float bedDepth = 0.0;
    float bedFootprint = 0.0;
    if (v_material_response.x > 0.5) {
        normal = rippleSurfaceNormal(normal, geometricY, v_world_position.xz, v_material_response.y, mapVariance);
        waterCoverage = smoothstep(0.48, 0.88, geometricY);
        bedDepth = clamp(8.0 * (1.0 - v_material_response.x), 0.0, 3.75);
        vec2 footprint = fwidth(v_world_position.xz);
        meshWater = lakeDepthAvailable(v_uv1);
        if (meshWater) bedDepth = min(v_uv1.x, 3.75);
        float depthWidth = fwidth(bedDepth);
        if (meshWater) {
            waterCoverage *= lakeCoverage(bedDepth, depthWidth);
            normal = normalize(mix(surfaceNormal, normal, waterCoverage));
            mapVariance *= waterCoverage * waterCoverage;
            bedFootprint = max(footprint.x, footprint.y);
            // Bound the change in the refracted sun footprint on steep shelves.
            footprint += abs(lightDir.xz) * (1.14 * depthWidth);
        }
        waterBedFocus = waterFocus(v_world_position.xz, footprint, lightDir,
                                   bedDepth, v_material_response.y) * waterCoverage;
    }
    float normalVariance = geometryVariance + mapVariance;
    float sampledOcclusion = 1.0;
    float roughnessGradientSquared = 0.0;
    if (material.enabled_maps.y > 0.5) {
        vec4 mr = texture(metallic_roughness_map, uv_mr);
        metallic = clamp(metallic * mr.b, 0.0, 1.0);
        roughness = clamp(roughness * mr.g, 0.04, 1.0);
        vec2 roughnessGradient = vec2(dFdx(roughness), dFdy(roughness));
        roughnessGradientSquared = dot(roughnessGradient, roughnessGradient);
        if (material.occlusion.y == 1.0) {
            sampledOcclusion = mr.r;
        }
    }
    if (material.occlusion.y == 2.0) {
        sampledOcclusion = texture(occlusion_map, materialUv(uint(material.occlusion.z), v_uv, v_uv1)).r;
    }
    float ambientVisibility = mix(1.0, sampledOcclusion, material.occlusion.x);
    if (meshWater) roughness = mix(0.86, roughness, waterCoverage);
    // Evaluate texture gradients before entering the per-surface weather branch.
    // Change the shared BRDF inputs once, before direct lights, sky IBL and
    // the roughness hint consumed by reflections. Debug base color stays raw.
#if NOVACORE_REFERENCE_LOOK
    vec3 surfaceAlbedo = materialBaseColor(v_color.rgb, uv_base);
    const float waterRatio = (1.333 - 1.0) / (1.333 + 1.0);
    bool thinFoliage = materialThinFoliage(v_material_response.x);
    int layer = terrainLayer(v_material_response.x);
    if (layer != 0 && material_frame.terrain_info.w > 0.5 && material.enabled_maps.x > 0.5 &&
        (layer == 1 || (material.enabled_maps.y > 0.5 && material.enabled_maps.z > 0.5))) {
        applyGroundLayers(layer, v_world_position, surfaceNormal, v_color.rgb, v_material_response.zw,
                          surfaceAlbedo, normal, metallic, roughness, ambientVisibility, mapVariance);
        normalVariance = geometryVariance + mapVariance;
        vec2 slope = vec2(dFdx(roughness), dFdy(roughness));
        roughnessGradientSquared = dot(slope, slope);
    } else if (materialTerrain(v_material_response.x) || (layer >= 1 && layer <= 3))
        applyTerrainDetail(v_world_position.xz, geometricY, metallic, surfaceAlbedo, normal, roughness);
    vec2 weather = vec2(materialProfileWetness(v_material_response.x), v_material_response.y);
    if (v_material_response.x < 0.5 && any(greaterThan(weather, vec2(0.0)))) {
        applySurfaceWeather(v_world_position, surfaceNormal, ambientVisibility, weather,
                            surfaceAlbedo, normal, roughness, metallic);
    }
    if (!thinFoliage) waterCoverage = max(waterCoverage, poolCoverage);
    surfaceDielectricF0 = mix(0.04, waterRatio * waterRatio, waterCoverage);
    // Thin opaque sheets are rasterized from both sides. Orient the entire
    // mapped frame together after weather, whose deposition is world-up.
    if (thinFoliage && dot(surfaceNormal, material_frame.eye.xyz - v_world_position) < 0.0) {
        surfaceNormal = -surfaceNormal;
        normal = -normal;
    }
#endif
    // Lambertian concentration on the bed only. Opaque material AO
    // and the same directional/cloud visibility as the primary sun apply.
    waterBedFocus *= (1.0 - metallic) * ambientVisibility * 0.318309886;
    // The fallback atlas also serves unlit previews. Do not copy its
    // stone relief or chalky diffuse response onto the opal glass.
    bool pane = lanternPane(v_uv1);
    if (pane) {
        metallic = 0.0;
        roughness = 0.24;
        normal = surfaceNormal;
        normalVariance = geometryVariance;
        roughnessGradientSquared = 0.0;
    }
    normalVariance += materialRoughnessVariance(roughness, roughnessGradientSquared);
    float alphaSquared = materialGgxAlphaSquared(roughness, normalVariance);
#endif

    if (material_frame.inspection.x != 0u) {
        vec3 baseColor = v_color.rgb;
        float surfaceRoughness = roughness;
#ifdef MATERIAL_TEXTURES
        if (material_frame.inspection.x == debugBaseColor) {
            baseColor = materialBaseColor(v_color.rgb, uv_base);
        } else if (material_frame.inspection.x == debugRoughness) {
            surfaceRoughness = materialEffectiveRoughness(roughness, normalVariance, alphaSquared);
        }
#else
        const float ambientVisibility = 1.0;
#endif
        out_color = vec4(inspectionColor(normal, baseColor, surfaceRoughness, metallic, ambientVisibility), linearHdr ? 1.0 : v_color.a);
        return;
    }

    vec3 albedo = v_color.rgb;
#ifdef MATERIAL_TEXTURES
#if NOVACORE_REFERENCE_LOOK
    albedo = surfaceAlbedo;
#else
    albedo = materialBaseColor(albedo, uv_base);
#endif
    if (pane) albedo = vec3(0.14, 0.17, 0.18);
#else
    albedo *= fallbackAlbedoVariation(v_uv, roughness);
#endif
    albedo = clamp(albedo, vec3(0.0), vec3(1.0));

#ifdef MATERIAL_TEXTURES
#if NOVACORE_REFERENCE_LOOK
    if (thinFoliage) {
        float fraction = materialLeafTransmission(roughness, metallic, weather.y);
        materialTransmittedSun = materialBacklight(dot(normal, lightDir), fraction);
        albedo *= 1.0 - fraction;
    }
#endif
    vec3 view = materialSafeDirection(material_frame.eye.xyz - v_world_position);
    waterBedTint = albedo;
#if NOVACORE_REFERENCE_LOOK && defined(NOVACORE_WATER_LIGHTING)
    // Avoid tinting the specular sky, mirror image, emission or the air
    // between camera and lake. Thin films carry no virtual water column.
    if (meshWater)
        albedo = shoreBed(albedo, v_world_position.xz, bedFootprint, bedDepth);
    if (bedDepth > 0.0 && waterCoverage > 0.0) {
        albedo = mix(albedo, lakeDiffuse(albedo, bedDepth, lightDir.y, view.y),
                     waterCoverage * (1.0 - metallic));
    }
#endif
    if (!meshWater) waterBedTint = albedo;
#ifdef NOVACORE_LOCAL_TRANSPORT
    // Keep projection bias in the geometric frame, even when a normal map,
    // rain or a ripple changes the direction of the incoming light.
    bool enhanced = enhancedMaterialLighting() && (v_dynamic & 4u) == 0u;
    LocalSky localSky = openLocalSky();
    if (localIrradianceEnabled() && (v_dynamic & 4u) == 0u) {
        localSky = localSkyAt(v_world_position, surfaceNormal);
        // Fill is a broad sky lobe. Sun and actual emitters retain their
        // own visibility, including the value used by contact shadows.
        if (enhanced) fill *= localSkyVisibility(localSky, fillDir);
    }
#endif
#if MESH_RECEIVER_COVER
    float skyCover = 0.0;
#endif
#if NOVACORE_MESH_SHARED_GGX
    vec3 lit = materialSceneDirect(v_world_position, surfaceNormal, normal, view, clamp(dot(normal, view), 0.0, 1.0), albedo,
                                   metallic, alphaSquared, lightDir, fillDir, ambient, fill);
#elif NOVACORE_MESH_LIGHT_REUSE
    vec3 lit = meshDirectLighting(normal, surfaceNormal, view, albedo, metallic,
                                  alphaSquared, lightDir, fillDir, ambient, fill
#if MESH_RECEIVER_COVER
                                  , skyCover
#endif
                                  );
#else
    // The direct GGX lobe is zero outside either shading hemisphere. Skip
    // only its shadow gathers and cloud field. Fog and indirect light are
    // independent, and all material derivatives have already been evaluated.
    vec3 lit = vec3(0.0);
    if ((dot(normal, lightDir) > 0.0 || materialTransmittedSun > 0.0) && dot(normal, view) > 0.0) {
        float keyVisibility = 1.0;
        vec3 receiver = materialTransmittedSun > 0.0 ? -surfaceNormal : surfaceNormal;
#if MESH_RECEIVER_COVER
        keyVisibility = directionalVisibility(v_world_position, receiver, skyCover);
#elif defined(DIRECTIONAL_SHADOW_RECEIVER)
        keyVisibility = directionalVisibility(v_world_position, receiver);
#endif
        // A completely blocked sun has no cloud or direct BRDF term.
        // Keep every positive penumbra value, however small.
        if (keyVisibility > 0.0) {
            keyVisibility *= cloudSunVisibility(v_world_position, lightDir);
            lit = (materialTransmittedSun > 0.0 ? albedo * materialTransmittedSun
                 : materialDirectLight(normal, view, lightDir, albedo, metallic, alphaSquared))
                * (1.0 - ambient) * keyVisibility * material_frame.key_radiance.rgb;
#ifdef NOVACORE_WATER_LIGHTING
            lit += waterBedTint * (waterBedFocus * max(dot(normal, lightDir), 0.0) * (1.0 - ambient) * keyVisibility)
                 * material_frame.key_radiance.rgb;
#endif
        }
    }
    contactSolar = lit;
    lit += materialDirectLight(normal, view, fillDir, albedo, metallic, alphaSquared)
        * fill * material_frame.fill_radiance.rgb;
    for (int i = 0; i < int(material_frame.parameters.w); ++i) {
        vec3 to_light = material_frame.position_radius[i].xyz - v_world_position;
        float r = material_frame.position_radius[i].w;
        float d2 = dot(to_light, to_light);
        if (d2 <= 0.000001 || d2 >= r * r) continue;
        float ratio2 = d2 / (r * r);
        float window = 1.0 - ratio2 * ratio2;
        float attenuation = window * window / max(d2, 0.04);
        vec3 direction = to_light * inversesqrt(d2);
        float beam = downlightWeight(material_frame.point_radiance[i], to_light, d2, direction.y);
#ifdef NOVACORE_DAYLIGHT_FRAME
        beam *= lanternVisibility(material_frame.point_radiance[i], material_frame.position_radius[i].xyz, v_world_position);
#endif
        lit += materialDirectLight(normal, view, direction, albedo, metallic, alphaSquared)
            * material_frame.point_radiance[i].rgb * (attenuation * beam);
    }
#endif
#if NOVACORE_MESH_LIGHT_REUSE && defined(MATERIAL_ENVIRONMENT)
    // Both HDR history and sky sampling use the identical post-weather lobe.
    float filteredRoughness = roughness;
    if (linearHdr || material_frame.parameters.y > 0.5)
        filteredRoughness = materialEffectiveRoughness(roughness, normalVariance, alphaSquared);
#endif
    vec3 indirect = materialDiffuseAmbient(albedo, metallic, ambient, normal
#if NOVACORE_MESH_ROUGH_DIFFUSE
                                           , view.y, clamp(dot(normal, view), 0.0, 1.0), roughness
#endif
                                           );
    float skyAccess = 1.0;
#if MESH_RECEIVER_COVER
    // The local blocker only informs the diffuse sky term, never a mirror
    // ray, the sun, local lights, emission or the air between eye and surface.
#ifdef NOVACORE_DAYLIGHT_FRAME
    // A below-horizon shadow map provides no information about sky access.
    skyCover *= mix(1.0, smoothstep(0.0, 0.12, lightDir.y), dynamicDaylight());
#endif
    skyAccess = diffuseSkyAccess(skyCover, ambientVisibility, dot(normal, lightDir), dot(normal, view));
#endif
#ifdef NOVACORE_LOCAL_TRANSPORT
    if (enhanced) {
        // A near blocker and the field can observe the same roof. Use the
        // stronger visibility bound once and retain the colored first bounce.
        float access = min(skyAccess, localSkyVisibility(localSky, normal));
        indirect *= min(vec3(1.0), access + localSky.bounce.rgb);
    } else {
        indirect *= skyAccess;
        if (localIrradianceEnabled() && (v_dynamic & 4u) == 0u)
            indirect *= localSkyVisibility(localSky, surfaceNormal) + localSky.bounce.rgb;
    }
#else
    indirect *= skyAccess;
#ifdef NOVACORE_DAYLIGHT_FRAME
    // Both terrain and skinned surfaces use the final world-space geometry.
    // Apply transport before adding specular IBL, reflections and emission.
    if (localIrradianceEnabled() && (v_dynamic & 4u) == 0u)
        indirect *= localIrradianceFactor(v_world_position, surfaceNormal);
#endif
#endif
#ifdef MATERIAL_ENVIRONMENT
    if (material_frame.parameters.y > 0.5) {
#if NOVACORE_MESH_LIGHT_REUSE
        float environmentRoughness = filteredRoughness;
#else
        float environmentRoughness = materialEffectiveRoughness(roughness, normalVariance, alphaSquared);
#endif
        vec4 environment = materialSkyEnvironment(normal, surfaceNormal, view, albedo, metallic,
                                                   environmentRoughness, lightDir
#ifdef NOVACORE_LOCAL_TRANSPORT
                                                   , localSky, enhanced
#endif
                                                   );
#ifdef NOVACORE_LOCAL_TRANSPORT
        if (enhanced && ambientVisibility < 1.0) {
            // Separate material-cavity visibility from the world-space sky
            // aperture. The latter was applied before any planar replacement.
            float specularAccess = materialSpecularAccess(dot(normal, view), ambientVisibility,
                                                          environmentRoughness);
            // Replace the scalar AO applied below. Fade to the bed's original
            // visibility continuously along the edges of water and puddles.
            lit += environment.rgb * ((specularAccess - ambientVisibility) * (1.0 - waterCoverage));
        }
#endif
#ifdef NOVACORE_WATER_LIGHTING
        // A visible reflected silhouette has already passed a depth test.
        // Substrate AO still shades the bed and the fallback environment.
        lit += environment.rgb * (planarHit * (1.0 - ambientVisibility));
#endif
        indirect = indirect * environment.a + environment.rgb;
    }
#endif
    lit += indirect * ambientVisibility;
#else
    float keyDiffuse = max(dot(normal, lightDir), 0.0);
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    float keyVisibility = directionalVisibility(v_world_position, normal);
    keyDiffuse *= keyVisibility;
#endif
    float fillDiffuse = max(dot(normal, fillDir) * 0.5 + 0.5, 0.0) * fill;
    vec3 halfVector = normalize(lightDir + vec3(0.0, 0.22, 0.98));
    float specPower = mix(96.0, 9.0, roughness);
    float specular = pow(max(dot(normal, halfVector), 0.0), specPower) * specStrength;
#ifdef DIRECTIONAL_SHADOW_RECEIVER
    specular *= keyVisibility;
#endif
    vec3 fresnelColor = mix(vec3(0.04), albedo, metallic);
    float rim = pow(1.0 - clamp(abs(normal.z), 0.0, 1.0), 2.4) * rimStrength;
    vec3 diffuseColor = albedo * (1.0 - metallic * 0.72);
    vec3 localAmbient = vec3(ambient);
    if (localIrradianceEnabled() && (v_dynamic & 4u) == 0u) {
        LocalSky sky = localSkyAt(v_world_position, normal);
        float access = localSkyVisibility(sky, normal);
        vec3 factor = access + sky.bounce.rgb;
        if (enhancedMaterialLighting()) {
            factor = min(factor, vec3(1.0));
            fillDiffuse *= localSkyVisibility(sky, fillDir);
            rim *= access;
        }
        localAmbient *= factor;
    }
    contactSolar = diffuseColor * (keyDiffuse * (1.0 - ambient)) + fresnelColor * specular;
    vec3 lit = diffuseColor * (localAmbient + keyDiffuse * (1.0 - ambient) + fillDiffuse);
    lit += fresnelColor * (specular + rim * 0.28);
    if (dynamicDaylight()) {
        vec3 key = material_frame.key_radiance.rgb;
        vec3 bounce = material_frame.ambient_radiance.rgb;
        contactSolar *= key;
        lit = diffuseColor * (bounce * localAmbient + key * (keyDiffuse * (1.0 - ambient))
                             + material_frame.fill_radiance.rgb * fillDiffuse);
        lit += fresnelColor * (key * specular + bounce * (rim * 0.28));
    }
#endif
#ifdef MATERIAL_TEXTURES
    vec3 emissive = material.emissive_normal_scale.rgb;
    if (material.enabled_maps.w > 0.5) {
        emissive *= texture(emissive_map, uv_emissive).rgb;
    }
    // Classify actual emissive texels before scintillation so the history
    // response does not switch on and off with the brightness of a star.
    emissive += glassEmission;
    vec3 sampledEmission = emissive;
    if (material_frame.panorama.z > 0.0) {
        float bright = max(emissive.r, max(emissive.g, emissive.b));
        float high = smoothstep(0.08, 0.30, 0.5 - uv_emissive.y);
        vec2 skyCell = floor(vec2(fract(uv_emissive.x), uv_emissive.y) * vec2(900,450));
        float phase = 6.2831853 * fract(sin(dot(skyCell, vec2(12.7,41.3))) * 871.32);
        emissive *= 1.0 + material_frame.panorama.z * high * smoothstep(0.55, 1.1, bright)
                          * 0.075 * sin(material_frame.panorama.x * 1.3 + phase);
    }
    lit += emissive;
#endif
    vec4 fog = heightFog(v_world_position, lightDir);
    if (linearHdr) {
        // Opaque draws have blending disabled. The history pass samples
        // effective perceptual roughness from alpha before translucent draws.
        float hint = roughness;
#if NOVACORE_MESH_LIGHT_REUSE && defined(MATERIAL_ENVIRONMENT)
        hint = filteredRoughness;
#elif defined(MATERIAL_TEXTURES)
        hint = materialEffectiveRoughness(roughness, normalVariance, alphaSquared);
#endif
#if defined(NOVACORE_WATER_LIGHTING) && defined(MATERIAL_ENVIRONMENT)
        // The history SSR path stops at 0.83. Leave misses unchanged.
        hint = mix(hint, 1.0, planarHit);
        // Never fill a depth-rejected mirror ray with a second, screen-space hit.
        if (meshWater && (material_frame.inspection.w & 4u) != 0u) hint = 1.0;
#endif
        if (material_frame.panorama.w > 0.5) hint = 1.0;
#ifdef NOVACORE_WATER_LIGHTING
        // Textured draws only. WorldHistory point-fetches disjoint FP16
        // bands and subtracts the offset before SSR, including planar hits.
        // Coverage includes rain pools but excludes dry surfaces and banks.
        float band = waterCoverage > 0.0 ? 2.0 : 0.0;
        band = materialThinFoliage(v_material_response.x) ? 4.0 : band;
        // Also pick up dimmer moving emissions above the panorama horizon.
        float peak = max(sampledEmission.r, max(sampledEmission.g, sampledEmission.b));
        float skyThreshold = material_frame.panorama.y > 0.0 ? 0.04 : 0.55;
        float threshold = uv_emissive.y < 0.44 ? skyThreshold : 0.55;
        hint += peak >= threshold ? 6.0 : band;
#endif
        // A negative alpha excludes deforming vertices from both sides of
        // the temporal match until a previous pose is available.
        if ((v_dynamic & 8u) != 0u) hint = 4.0 + clamp(roughness, 0.0, 1.0);
        if ((v_dynamic & 1u) != 0u) hint = -1.0;
#ifdef DIRECTIONAL_SHADOW_RECEIVER
        if ((material_frame.inspection.w & 8u) != 0u) {
            if (shadow.parameters.w >= 0.5 && hint >= 0.0 && hint <= 1.0)
                hint = contactHint(hint, contactSolar * fog.a, mix(fog.rgb, lit, fog.a));
            // All material classes contribute depth, even without a solar tag.
            hint = contactCasterHint(hint, (v_dynamic & 2u) == 0u);
        }
#endif
        out_color = vec4(clamp(mix(fog.rgb, lit, fog.a), vec3(0.0), vec3(65504.0)), hint);
        return;
    }
#ifdef MATERIAL_TEXTURES
    lit = mix(fog.rgb, lit, fog.a);
    lit = lit / (lit + vec3(1.0));
    if (material_frame.parameters.x > 0.5) {
        lit = materialEncodeSrgb(clamp(lit, vec3(0.0), vec3(1.0)));
    }
#else
    lit = blendDisplayHeightFog(lit / (lit + vec3(1.0)), fog);
#endif
    out_color = vec4(clamp(lit, vec3(0.0), vec3(1.0)), v_color.a);
}
