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
    std::size_t written = 0;
    const auto count = std::min<std::size_t>(lighting.pointLightCount, lighting.pointLights.size());
    for (std::size_t i = 0; i < count; ++i) {
        const auto& light = lighting.pointLights[i];
        if (!finiteVec3(light.position) || !std::isfinite(light.radius) || light.radius <= 0 ||
            !std::isfinite(light.intensity) || light.intensity <= 0 || !finiteVec3(light.color)) continue;
        frame.positionRadius[written] = {light.position.x, light.position.y, light.position.z,
                                        std::min(light.radius, 10000.F)};
        frame.pointRadiance[written] = radiance(light.color, std::min(light.intensity, 10000.F));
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

void writeMaterialFrame(std::byte* destination, std::uint32_t stride, const RenderFrameInfo& frame,
                        std::uint32_t width, std::uint32_t height, bool encode, bool environmentPrepared,
                        bool skyAvailable, std::array<float, 2> worldJitter, std::uint32_t outputHeight,
                        std::optional<float> reflectionHeight) {
    // Frame slots are world, viewmodel and unfogged world (distant sky geometry).
    auto world = materialFrameUniforms(frame.camera3D, width, height, encode);
    // World clip coordinates include temporal jitter. Viewmodel coordinates do not.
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
    if (reflectionHeight && environmentPrepared && std::isfinite(*reflectionHeight)) {
        world.eye[3] = *reflectionHeight;
        world.inspection[3] = 1;
    }
    std::memcpy(destination, &world, sizeof(world));
    world.eye[3] = 0;
    world.inspection[3] = 0;

    auto viewModel = materialFrameUniforms(viewModelCamera(frame.camera3D), width, height, encode);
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
