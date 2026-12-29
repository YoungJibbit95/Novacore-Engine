#include "WorldBoxPass.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "WorldBoxBatch.hpp"
#include "../../../visibility/CameraCulling.hpp"
#include "../shadows/VulkanDirectionalShadowMap.hpp"
#include "../../materials/VulkanMaterialTextures.hpp"
#include "../../VulkanShaderInterfaces.hpp"
#include <algorithm>
#include <array>

namespace novacore::render::detail {

std::size_t recordWorldBoxes(VkCommandBuffer command, const Mat4& viewProjection, VkPipeline pipeline,
    VkPipelineLayout layout, std::uint32_t frameSlot, const RenderFrameInfo& frame,
    const VulkanMaterialTextures& textures, const VulkanDirectionalShadowMap* shadows) {
    const auto frustum = frame.worldBoxFrustumCulling ? cameraFrustum(viewProjection) : CameraFrustum{};
    const auto sun = normalizedRenderDirection(frame.lighting.sunDirection);
    const std::array lighting{sun.x, sun.y, sun.z, std::clamp(frame.lighting.ambientIntensity, 0.02F, 0.95F)};
    std::size_t draws = 0;
    for (const auto& box : frame.worldBoxes) {
        const auto bounds = worldBoxCameraBounds(box.center, box.halfExtents);
        if (frame.worldBoxFrustumCulling && frustum.classify(bounds) == FrustumRelation::Outside) continue;

        if (draws == 0) {
            vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            textures.bindFrame(command, layout, frameSlot, RenderMeshLayer::World);
        }
        if (shadows) shadows->bindReceiver(command, layout, frameSlot, box.receivesShadow);
        const WorldBoxPushConstants constants{
            viewProjection.value, {box.center.x, box.center.y, box.center.z, 0.0F},
            worldBoxExtent(bounds.extent, box), box.color, lighting};
        vkCmdPushConstants(command, layout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0, sizeof(constants), &constants);
        vkCmdDraw(command, 36, 1, 0, 0);
        ++draws;
    }
    return draws;
}

} // namespace novacore::render::detail
#endif
