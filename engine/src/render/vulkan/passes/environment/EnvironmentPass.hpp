#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "novacore/render/Renderer.hpp"
#include <vulkan/vulkan.h>
#include <span>

namespace novacore::render::detail {
class VulkanDeviceContext;

// Borrowed compatible pipelines and inputs; caller owns pass scope and order.
// Sky, projected contact shadows and camera-facing light impulses record only.
void recordSky(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer, VkExtent2D extent,
               VkPipeline pipeline, VkPipelineLayout layout, const RenderSky& sky,
               const RenderCamera3D& camera, const RenderWorldLighting& lighting, bool& loggedSkySubmission);
void recordContactShadows(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer, VkExtent2D extent,
                          VkPipeline pipeline, VkPipelineLayout layout,
                          const RenderCamera3D& camera, const RenderWorldLighting& lighting,
                          std::span<const RenderContactShadow3D> shadows, bool& loggedContactShadowSubmission);
void recordLightImpulses(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer, VkExtent2D extent,
                         VkPipeline pipeline, VkPipelineLayout layout, const RenderCamera3D& camera,
                         std::span<const RenderLightImpulse3D> impulses, RenderMeshLayer layer);
} // namespace novacore::render::detail
#endif
