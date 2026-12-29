#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../../lighting/DirectionalShadowMath.hpp"
#include <memory>
#include <vulkan/vulkan.h>

namespace novacore::render {

// Owns only the directional depth pass. The backend retains submission, fences,
// world receiver pipelines, UI and swapchain ownership.
class VulkanDirectionalShadowMap final {
  public:
    VulkanDirectionalShadowMap();
    ~VulkanDirectionalShadowMap();
    bool create(VkPhysicalDevice physical, VkDevice device, std::uint32_t slots, bool computeReceiver = false);
    void shutdown(); // caller waits for device idle
    // Called after the slot fence. Resolution changes wait for device idle before
    // replacing every slot's image/descriptor resources.
    bool prepare(std::uint32_t slot, const RenderFrameInfo& frame, VkExtent2D extent);
    [[nodiscard]] VkDescriptorSetLayout receiverLayout() const;
    // Cascade 0 always spans the full receiver distance. Cascade 1 refines the near field.
    [[nodiscard]] const detail::DirectionalShadowCamera& lightCamera(std::uint32_t cascade = 0) const;
    [[nodiscard]] std::uint32_t resolution() const;
    [[nodiscard]] std::uint32_t cascadeCount() const;
    [[nodiscard]] std::uint64_t depthBytes() const;
    void begin(VkCommandBuffer command, std::uint32_t slot, std::uint32_t cascade);
    void bindMesh(VkCommandBuffer command, const detail::Mat4& lightFromLocal, VkBuffer vertices,
                  VkBuffer indices, VkIndexType type);
    [[nodiscard]] bool supportsMeshInstances() const;
    void bindMeshInstances(VkCommandBuffer command, VkBuffer vertices, VkBuffer indices, VkIndexType type,
                           VkBuffer instances);
    void drawBox(VkCommandBuffer command, const RenderBox3D& box, const detail::Mat4& lightFromWorld);
    void end(VkCommandBuffer command);
    void bindHistory(VkCommandBuffer command, VkPipelineLayout layout, std::uint32_t slot) const;
    void bindReceiver(VkCommandBuffer command, VkPipelineLayout layout, std::uint32_t slot, bool receives) const;

  private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace novacore::render
#endif
