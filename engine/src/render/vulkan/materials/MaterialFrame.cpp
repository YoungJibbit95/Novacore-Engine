#include "MaterialFrame.hpp"
#include "../../camera/CameraMath.hpp"
#include "../../lighting/HemisphereAmbient.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace novacore::render::detail {

[[nodiscard]] MaterialFrameUniforms materialFrameUniforms(const RenderCamera3D& camera, std::uint32_t width,
                                                                 std::uint32_t height, bool encodeSrgb) {
    const auto rays = skyRayBasis(camera, width, height);
    return {{rays.right.x, rays.right.y, rays.right.z, 0},
            {rays.down.x, rays.down.y, rays.down.z, 0},
            {rays.forward.x, rays.forward.y, rays.forward.z, 0},
            {camera.position.x, camera.position.y, camera.position.z, 0},
            {encodeSrgb ? 1.0F : 0.0F, 0, 0, 0}};
}

void setMaterialFrameLights(MaterialFrameUniforms& frame, const RenderWorldLighting& lighting) {
    const auto radiance = [](math::Vec3 color, float scale) -> std::array<float,4> {
        if (!finiteVec3(color)) return {};
        return {std::clamp(color.x, 0.F, 64.F) * scale, std::clamp(color.y, 0.F, 64.F) * scale,
                std::clamp(color.z, 0.F, 64.F) * scale, 0.F};
    };
    frame.keyRadiance = radiance(lighting.keyRadiance, 1);
    frame.fillRadiance = radiance(lighting.fillRadiance, 1);
    frame.ambientRadiance = radiance(lighting.ambientRadiance, 1);
    if (std::isfinite(lighting.duskBlend))
        frame.ambientRadiance[3] = std::clamp(lighting.duskBlend, 0.F, 1.F);
    std::size_t written = 0;
    const auto count = std::min<std::size_t>(lighting.pointLightCount, lighting.pointLights.size());
    for (std::size_t i = 0; i < count; ++i) {
        const auto& light = lighting.pointLights[i];
        if (!finiteVec3(light.position) || !std::isfinite(light.radius) || light.radius <= 0 ||
            !std::isfinite(light.intensity) || light.intensity <= 0 || !finiteVec3(light.color)) continue;
        frame.positionRadius[written] = {light.position.x, light.position.y, light.position.z,
                                        std::min(light.radius, 10000.F)};
        frame.pointRadiance[written] = radiance(light.color, std::min(light.intensity, 10000.F));
        // Zero retains the spherical lobe. Negative means a recessed light,
        // positive gives the physical half height of an exposed lantern.
        if (light.downlight)
            frame.pointRadiance[written][3] = std::isfinite(light.emitterHalfHeight) && light.emitterHalfHeight > 0
                ? std::min(light.emitterHalfHeight, 1.F) : -1.F;
        // Keep the compact upright fast path. For tilted lanterns pack a
        // signed unit direction as three biased 8-bit integers, exactly
        // representable in a float. No extra descriptor or array access.
        const auto up = light.emitterUp;
        const float len2 = up.lengthSquared();
        if (frame.pointRadiance[written][3] > 0.F && std::isfinite(len2) && len2 > 1e-8F &&
            (up.x != 0.F || up.z != 0.F || up.y < 0.F)) {
            const float scale = 127.F / std::sqrt(len2);
            const auto lane = [scale](float x) { return 127.F + std::round(x * scale); };
            frame.pointRadiance[written][3] = 65536.F * lane(up.x) + 256.F * lane(up.y) + lane(up.z);
        }
        ++written;
    }
    frame.parameters[3] = static_cast<float>(written);
    const auto& fog = lighting.heightFog;
    frame.inspection[1] = fog.solarScattering ? 1U : 0U;
    if (finiteVec3(fog.radiance) && std::isfinite(fog.density) && std::isfinite(fog.referenceHeight) &&
        std::isfinite(fog.heightFalloff) && std::isfinite(fog.startDistance) && std::isfinite(fog.anisotropy)) {
        frame.fogColorDensity = radiance(fog.radiance, 1);
        frame.fogColorDensity[3] = std::clamp(fog.density, 0.F, 10.F);
        frame.fogHeightStartPhase = {fog.referenceHeight, std::clamp(fog.heightFalloff, 0.F, 10.F),
                                    std::max(fog.startDistance, 0.F), std::clamp(fog.anisotropy, -0.8F, 0.8F)};
    }
}

static void setGrassMotion(MaterialFrameUniforms& world, const RenderFrameInfo& frame,
                           std::uint32_t width, std::uint32_t height) {
    const auto& grass = frame.grassMotion;
    if (!frame.camera3D.enabled || !width || !height || !std::isfinite(grass.seconds) ||
        !std::isfinite(grass.wind.x) || !std::isfinite(grass.wind.y)) return;
    if (!grass.count && grass.wind.x == 0.F && grass.wind.y == 0.F) return;
    const auto clip = cameraViewProjection(frame.camera3D, width, height);
    for (std::size_t i = 0; i < 3; ++i) {
        const float w = clip.at(3, i);
        world.grassClip[i] = {clip.at(0,i) + 2.F * world.right[3] * w,
                              clip.at(1,i) + 2.F * world.down[3] * w, clip.at(2,i), w};
    }
    std::size_t n = 0;
    auto& bounds = world.grassBounds;
    for (std::size_t i = 0; i < std::min<std::size_t>(grass.count, grass.contacts.size()); ++i) {
        const auto& c = grass.contacts[i];
        const auto p = c.feet;
        const auto d = c.trail - p;
        if (!(c.pressure > 0.F && c.pressure <= 1.F && c.radius >= .1F && c.radius <= 1.F &&
              d.lengthSquared() <= 4.F && (p - frame.camera3D.position).lengthSquared() < 196.F)) continue;
        world.grassFeet[n] = {p.x, p.y, p.z, 1.F / (c.radius*c.radius)};
        world.grassTrail[n] = {d.x, d.z, 1.F / std::max(.0001F, d.x*d.x+d.z*d.z), c.pressure};
        const float x0 = std::min(p.x, c.trail.x) - c.radius, x1 = std::max(p.x, c.trail.x) + c.radius;
        const float z0 = std::min(p.z, c.trail.z) - c.radius, z1 = std::max(p.z, c.trail.z) + c.radius;
        if (!n) bounds = {x0,z0,x1,z1};
        else bounds = {std::min(bounds[0],x0), std::min(bounds[1],z0),
                       std::max(bounds[2],x1), std::max(bounds[3],z1)};
        ++n;
    }
    world.grassWind = {std::clamp(grass.wind.x, -.3F, .3F), std::clamp(grass.wind.y, -.3F, .3F),
                       grass.seconds, static_cast<float>(n)};
}

void writeMaterialFrame(std::byte* destination, std::uint32_t stride, const RenderFrameInfo& frame,
                        std::uint32_t width, std::uint32_t height, bool encode, bool environmentPrepared,
                        bool skyAvailable, std::array<float, 2> worldJitter, std::uint32_t outputHeight,
                        std::optional<float> reflectionHeight, bool depthReceiver, bool contacts, bool poseProjection,
                        bool localIrradianceActive) {
    // Frame slots are world, viewmodel and unfogged world (distant sky geometry).
    auto world = materialFrameUniforms(frame.camera3D, width, height, encode);
    // World clip coordinates include temporal jitter. Match the viewmodel
    // only when MeshPass actually uses the pose projection this frame.
    world.right[3] = worldJitter[0];
    world.down[3] = worldJitter[1];
    // Sample base color at the reconstructed resolution. Bound the bias
    // at low render scales and leave normals and microfacet filtering alone.
    if (height && height < outputHeight && worldJitter != std::array<float, 2>{}) {
        world.forward[3] = std::max(-0.5F, std::log2(static_cast<float>(height) / static_cast<float>(outputHeight)));
    }
    setMaterialFrameLights(world, frame.lighting);
    world.inspection[0] = static_cast<std::uint32_t>(frame.debugView);
    world.parameters[1] = environmentPrepared ? 1.0F : 0.0F;
    world.parameters[2] = environmentPrepared ? static_cast<float>(skyCubeMipLevels - 1) : 0.0F;
    world.solarAtmosphere = solarAtmosphereParameters(frame.sky);
    if (frame.sky.dynamicDaylight && world.solarAtmosphere[0] >= 0.F) {
        world.inspection[2] = 1;
        world.skyZenith = frame.sky.zenithColor;
        world.skyZenith[3] = std::clamp(frame.lighting.ambientIntensity, .02F, .95F);
        world.skyHorizon = frame.sky.horizonColor;
        world.skyGround = frame.sky.groundColor;
        world.skyGround[3] = world.fogHeightStartPhase[0];
    }
    if (skyAvailable && frame.materialTexturesEnabled) {
        world.hemisphereSlope = hemisphereAmbientSlope(frame.sky);
    }
    const auto& terrain = frame.terrain;
    if (terrain.enabled) {
        const auto valid = [](const std::array<float,4>& area) {
            return area[2] > 0.F && area[3] > 0.F &&
                std::ranges::all_of(area, [](float x) { return std::isfinite(x); });
        };
        std::size_t n = 0;
        for (std::size_t i = 0; i < std::min<std::size_t>(terrain.pathCount, terrain.paths.size()); ++i)
            if (valid(terrain.paths[i])) world.terrainPaths[n++] = terrain.paths[i];
        if (valid(terrain.bank)) world.terrainBank = terrain.bank;
        const bool grass = terrain.hasMeadow && std::isfinite(terrain.meadowHeight);
        world.terrainInfo = {static_cast<float>(n), grass ? terrain.meadowHeight : 0.F, grass ? 1.F : 0.F, 1.F};
    }
    world.inspection[3] = frame.meshWaterDepthEnabled ? 2U : 0U;
    if (frame.enhancedMaterialLighting) world.inspection[3] |= 32U;
    // Only the world can write solar coverage. The marker must never be
    // enabled unless a matching history variant is ready for this frame.
    if (contacts) world.inspection[3] |= 8U;
    const auto skyAmbient = world.skyZenith[3];
    if (localIrradianceActive) {
        world.inspection[3] |= 16U;
        // Unshadowed boxes also need the ambient share under static skies.
        world.skyZenith[3] = std::clamp(frame.lighting.ambientIntensity, .02F, .95F);
    }
    if (reflectionHeight && environmentPrepared && std::isfinite(*reflectionHeight)) {
        world.eye[3] = *reflectionHeight;
        world.inspection[3] |= 1U;
        if (frame.meshWaterDepthEnabled && depthReceiver) world.inspection[3] |= 4U;
    }
    setGrassMotion(world, frame, width, height);
    std::memcpy(destination, &world, sizeof(world));
    world.grassWind = {}; // never animate the sky or the viewmodel
    world.skyZenith[3] = skyAmbient;
    world.eye[3] = 0;
    world.inspection[3] = 0;
    world.terrainInfo = {};

    auto viewModel = materialFrameUniforms(viewModelCamera(frame.camera3D), width, height, encode);
    if (poseProjection) {
        viewModel.right[3] = worldJitter[0];
        viewModel.down[3] = worldJitter[1];
    }
    viewModel.parameters = world.parameters;
    viewModel.solarAtmosphere = world.solarAtmosphere;
    viewModel.inspection = world.inspection;
    viewModel.skyZenith = world.skyZenith;
    viewModel.skyHorizon = world.skyHorizon;
    viewModel.skyGround = world.skyGround;
    viewModel.keyRadiance = world.keyRadiance;
    viewModel.fillRadiance = world.fillRadiance;
    viewModel.ambientRadiance = world.ambientRadiance;
    viewModel.positionRadius = world.positionRadius;
    viewModel.pointRadiance = world.pointRadiance;
    std::memcpy(destination + materialFrameOffset(RenderMeshLayer::ViewModel, false, stride), &viewModel, sizeof(viewModel));

    const auto& sky = frame.sky;
    world.hemisphereSlope = {}; // The distant panorama supplies its own lighting.
    world.forward[3] = 0;
    world.fogColorDensity[3] = 0;
    world.panorama = {std::isfinite(sky.panoramaSeconds) ? sky.panoramaSeconds : 0,
                      std::clamp(sky.panoramaFlow, 0.F, 1.F),
                      std::clamp(sky.panoramaScintillation, 0.F, 1.F), 1.F};
    std::memcpy(destination + materialFrameOffset(RenderMeshLayer::World, true, stride), &world, sizeof(world));
}

} // namespace novacore::render::detail
