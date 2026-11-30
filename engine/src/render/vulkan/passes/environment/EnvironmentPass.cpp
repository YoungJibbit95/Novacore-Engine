#include "EnvironmentPass.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../VulkanShaderInterfaces.hpp"
#include "../../device/VulkanDeviceContext.hpp"
#include "../../../CameraMath.hpp"
#include "novacore/core/Log.hpp"

#include <algorithm>
#include <cstdint>
#include <string>

namespace novacore::render::detail {
namespace {
[[nodiscard]] SkyPushConstants pushConstantsForSky(
    const RenderSky& sky,
    const RenderCamera3D& camera,
    const RenderWorldLighting& lighting,
    VkExtent2D extent) {
    const auto sun = detail::normalizedRenderDirection(lighting.sunDirection);
    const auto rays = detail::skyRayBasis(camera, extent.width, extent.height);
    return SkyPushConstants{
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
        {rays.down.x, rays.down.y, rays.down.z, 0.0F},
    };
}

[[nodiscard]] TranslucentQuadPushConstants pushConstantsForContactShadow(
    const Mat4& viewProjection,
    const RenderContactShadow3D& shadow,
    const RenderWorldLighting& lighting) {
    const auto sun = detail::normalizedRenderDirection(lighting.sunDirection);
    const float projectionDistance = std::max(shadow.casterHeight, 0.0F) / std::max(sun.y, 0.12F);
    return TranslucentQuadPushConstants{
        viewProjection.value,
        {
            shadow.casterPosition.x - sun.x * projectionDistance,
            shadow.receiverHeight,
            shadow.casterPosition.z - sun.z * projectionDistance,
            std::clamp(shadow.softness * lighting.contactShadowSoftness, 0.05F, 1.0F),
        },
        {std::max(shadow.radius.x, 0.02F), 0.0F, 0.0F, 0.0F},
        {0.0F, 0.0F, std::max(shadow.radius.y, 0.02F), 0.0F},
        {
            0.008F, 0.012F, 0.016F,
            std::clamp(shadow.opacity * lighting.contactShadowOpacity, 0.0F, 1.0F),
        },
    };
}

} // namespace

void recordSky(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer, VkExtent2D extent,
               VkPipeline skyPipeline, VkPipelineLayout skyPipelineLayout, const RenderSky& sky,
               const RenderCamera3D& camera, const RenderWorldLighting& lighting, bool& loggedSkySubmission) {
    if (!skyPipeline || !sky.enabled) return;
    if (!loggedSkySubmission) {
        core::logInfo("render", "Vulkan sky draw submission active");
        loggedSkySubmission = true;
    }
    deviceContext.beginDebugRegion(commandBuffer, "Sky", {0.08F, 0.32F, 0.92F, 1.0F});
    const auto constants = pushConstantsForSky(sky, camera, lighting, extent);
    vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, skyPipeline);
    vkCmdPushConstants(
        commandBuffer,
        skyPipelineLayout,
        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0,
        static_cast<std::uint32_t>(sizeof(SkyPushConstants)),
        &constants);
    vkCmdDraw(commandBuffer, 3, 1, 0, 0);
    deviceContext.endDebugRegion(commandBuffer);
}

namespace {
void drawTranslucentQuad(VkCommandBuffer commandBuffer, VkPipelineLayout contactShadowPipelineLayout,
                         const TranslucentQuadPushConstants& constants) {
    vkCmdPushConstants(
        commandBuffer,
        contactShadowPipelineLayout,
        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0,
        static_cast<std::uint32_t>(sizeof(TranslucentQuadPushConstants)),
        &constants);
    vkCmdDraw(commandBuffer, 6, 1, 0, 0);
}

} // namespace

void recordContactShadows(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer, VkExtent2D extent,
                          VkPipeline contactShadowPipeline, VkPipelineLayout contactShadowPipelineLayout,
                          const RenderCamera3D& camera, const RenderWorldLighting& lighting,
                          std::span<const RenderContactShadow3D> shadows, bool& loggedContactShadowSubmission) {
    if (!contactShadowPipeline || !camera.enabled ||
        !lighting.contactShadowsEnabled || shadows.empty()) return;
    if (!loggedContactShadowSubmission) {
        core::logInfo(
            "render",
            "Vulkan contact shadow submission active: shadows=" + std::to_string(shadows.size()));
        loggedContactShadowSubmission = true;
    }
    deviceContext.beginDebugRegion(commandBuffer, "Contact Shadows", {0.28F, 0.24F, 0.36F, 1.0F});
    const auto viewProjection = cameraViewProjection(camera, extent.width, extent.height);
    vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, contactShadowPipeline);
    for (const auto& shadow : shadows) {
        drawTranslucentQuad(commandBuffer, contactShadowPipelineLayout, pushConstantsForContactShadow(viewProjection, shadow, lighting));
    }
    deviceContext.endDebugRegion(commandBuffer);
}

void recordLightImpulses(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer, VkExtent2D extent,
                         VkPipeline contactShadowPipeline, VkPipelineLayout contactShadowPipelineLayout,
                         const RenderCamera3D& camera, std::span<const RenderLightImpulse3D> impulses,
                         RenderMeshLayer layer) {
    if (!contactShadowPipeline || !camera.enabled || impulses.empty()) return;
    const auto first = std::ranges::find(impulses, layer, &RenderLightImpulse3D::layer);
    if (first == impulses.end()) return;
    const auto basis = detail::cameraFrame(camera);
    const auto projection = detail::cameraProjection(camera, extent.width, extent.height);
    const auto viewProjection = cameraViewProjection(camera, extent.width, extent.height);
    bool drewImpulse = false;
    for (auto current = first; current != impulses.end(); ++current) {
        const auto& impulse = *current;
        if (impulse.layer != layer || !(impulse.emission[3] > 0.0F) ||
            !(impulse.halfExtents.x > 0.0F && impulse.halfExtents.y > 0.0F)) continue;
        const auto toCenter = impulse.center - camera.position;
        const float depth = toCenter.x * basis.forward.x + toCenter.y * basis.forward.y +
                            toCenter.z * basis.forward.z;
        if (!(depth > projection.nearPlane && depth < projection.farPlane)) continue;
        // Bound screen coverage even if a socket gets pushed almost to the near plane.
        const float maxHalfExtent = depth * 0.065F * std::min(projection.horizontalRayScale, projection.verticalRayScale);
        const auto right = basis.right * std::min(impulse.halfExtents.x, maxHalfExtent);
        const auto up = basis.up * std::min(impulse.halfExtents.y, maxHalfExtent);
        if (!drewImpulse) {
            deviceContext.beginDebugRegion(commandBuffer, "Light Impulses", {0.94F, 0.58F, 0.20F, 1.0F});
            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, contactShadowPipeline);
            drewImpulse = true;
        }
        drawTranslucentQuad(commandBuffer, contactShadowPipelineLayout, {
            viewProjection.value,
            {impulse.center.x, impulse.center.y, impulse.center.z, -1.0F},
            {right.x, right.y, right.z, 0.0F},
            {up.x, up.y, up.z, 0.0F},
            impulse.emission,
        });
    }
    if (drewImpulse) deviceContext.endDebugRegion(commandBuffer);
}

} // namespace novacore::render::detail
#endif
