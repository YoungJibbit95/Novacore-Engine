#pragma once

#include "../../VulkanShaderInterfaces.hpp"
#include "../../../camera/CameraMath.hpp"
#include "../../../environment/SkyEnvironment.hpp"

namespace novacore::render::detail {

[[nodiscard]] inline SkyPushConstants pushConstantsForSky(
    const RenderSky& sky,
    const RenderCamera3D& camera,
    const RenderWorldLighting& lighting,
    std::uint32_t width, std::uint32_t height) {
    // Match the packed mesh-light fallback when a direction is not normalizable.
    const auto sun = std::isfinite(lighting.sunDirection.lengthSquared())
        ? detail::normalizedRenderDirection(lighting.sunDirection) : math::Vec3{0, 0, 1};
    const auto rays = detail::skyRayBasis(camera, width, height);
    const auto atmosphere = solarAtmosphereParameters(sky);
    SkyPushConstants result{
        sky.zenithColor,
        sky.horizonColor,
        sky.groundColor,
        {
            std::clamp(sky.horizonHeight, 0.05F, 0.95F),
            std::clamp(sky.gradientPower, 0.20F, 5.0F),
            std::clamp(sky.exposure, 0.0F, 4.0F),
            std::clamp(sky.sunIntensity, 0.0F, 8.0F),
        },
        {
            sun.x,
            sun.y,
            sun.z,
            detail::renderDegreesToRadians(std::clamp(sky.sunAngularRadiusDegrees, 0.05F, 12.0F)),
        },
        {rays.forward.x, rays.forward.y, rays.forward.z, std::clamp(sky.hazeStrength, 0.0F, 1.0F)},
        {rays.right.x, rays.right.y, rays.right.z, std::clamp(sky.cloudStrength, 0.0F, 1.0F)},
        {rays.down.x, rays.down.y, rays.down.z, atmosphere[0]},
    };
    if (atmosphere[0] >= 0.0F) {
        // Sky output is opaque. Reuse the three unused alpha channels to
        // transmit linear key radiance within Vulkan's 128-byte guarantee.
        const auto key = finiteVec3(lighting.keyRadiance) ? lighting.keyRadiance : math::Vec3{};
        result.zenithColor[3] = std::clamp(key.x, 0.0F, 64.0F);
        result.horizonColor[3] = std::clamp(key.y, 0.0F, 64.0F);
        result.groundColor[3] = std::clamp(key.z, 0.0F, 64.0F);
        result.rayRightCloud[3] = atmosphere[1];
        result.rayForwardHaze[3] = atmosphere[2];
        result.parameters[2] = atmosphere[3];
        if (!std::isfinite(sky.sunIntensity)) result.parameters[3] = 0;
        if (!std::isfinite(sky.sunAngularRadiusDegrees)) result.sunDirectionSize[3] = renderDegreesToRadians(.27F);
    }
    return result;
}

} // namespace novacore::render::detail
