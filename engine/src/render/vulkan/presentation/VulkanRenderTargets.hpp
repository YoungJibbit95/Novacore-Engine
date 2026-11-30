#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../device/VulkanDeviceContext.hpp"
#include <span>
#include <vector>

namespace novacore::render::detail {

// Owns render passes, the existing shared depth attachment and framebuffers.
// Borrow the presentation color views; they must outlive these framebuffers.
// The coordinator destroys compatible graphics pipelines before retiring passes.
class VulkanRenderTargets final {
public:
    VulkanRenderTargets() = default;
    VulkanRenderTargets(const VulkanRenderTargets&) = delete;
    VulkanRenderTargets& operator=(const VulkanRenderTargets&) = delete;
    [[nodiscard]] bool create(VulkanDeviceContext& deviceContext, VkFormat colorFormat,
                              VkExtent2D extent, std::span<const VkImageView> colorViews);
    [[nodiscard]] bool createOverlayPass(VulkanDeviceContext& deviceContext, VkFormat colorFormat);
    void destroyOverlayPass(VulkanDeviceContext& deviceContext);
    void destroy(VulkanDeviceContext& deviceContext);
    [[nodiscard]] VkRenderPass worldPass() const { return renderPass; }
    [[nodiscard]] VkRenderPass hudPass() const { return overlayPass; }
    [[nodiscard]] VkFramebuffer framebuffer(std::size_t index) const { return framebuffers[index]; }

private:
    [[nodiscard]] bool createRenderPass(VulkanDeviceContext& deviceContext, VkFormat swapchainFormat, bool overlay);
    [[nodiscard]] bool createDepthResources(VulkanDeviceContext& deviceContext, VkExtent2D swapchainExtent);
    [[nodiscard]] bool createFramebuffers(VulkanDeviceContext& deviceContext, VkExtent2D swapchainExtent,
                                          std::span<const VkImageView> swapchainImageViews);
    VkRenderPass renderPass = VK_NULL_HANDLE;
    VkRenderPass overlayPass = VK_NULL_HANDLE;
    VkFormat depthFormat = VK_FORMAT_D32_SFLOAT;
    VkImage depthImage = VK_NULL_HANDLE;
    VkDeviceMemory depthMemory = VK_NULL_HANDLE;
    VkImageView depthImageView = VK_NULL_HANDLE;
    std::vector<VkFramebuffer> framebuffers;
};
} // namespace novacore::render::detail
#endif
