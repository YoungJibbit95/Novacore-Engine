#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../device/VulkanDeviceContext.hpp"

namespace novacore::render::detail {

// Owns the compute pipeline, descriptor layout and capability limits.
// The backend retains mesh/palette buffers, descriptor sets and dispatch order.
// destroy() requires completion and release of dependent resources.
class SkinningPipeline final {
public:
    SkinningPipeline() = default;
    SkinningPipeline(const SkinningPipeline&) = delete;
    SkinningPipeline& operator=(const SkinningPipeline&) = delete;
    [[nodiscard]] bool ensure(VulkanDeviceContext& deviceContext);
    void destroy(VulkanDeviceContext& deviceContext);
    void resetAttempt() { triedSkinning = false; gpuSkinningBudgetBytes = 0; }
    [[nodiscard]] VkDescriptorSetLayout descriptors() const { return skinningDescriptors; }
    [[nodiscard]] VkPipelineLayout layout() const { return skinningLayout; }
    [[nodiscard]] VkPipeline pipeline() const { return skinningPipeline; }
    [[nodiscard]] VkDeviceSize budgetBytes() const { return gpuSkinningBudgetBytes; }
    [[nodiscard]] std::uint32_t maxBufferRange() const { return skinningMaxBufferRange; }
    [[nodiscard]] std::uint32_t maxWorkgroups() const { return skinningMaxWorkgroups; }
private:
    VkDescriptorSetLayout skinningDescriptors = VK_NULL_HANDLE;
    VkPipelineLayout skinningLayout = VK_NULL_HANDLE;
    VkPipeline skinningPipeline = VK_NULL_HANDLE;
    bool triedSkinning = false;
    VkDeviceSize gpuSkinningBudgetBytes = 0;
    std::uint32_t skinningMaxBufferRange = 0;
    std::uint32_t skinningMaxWorkgroups = 0;
};
} // namespace novacore::render::detail
#endif
