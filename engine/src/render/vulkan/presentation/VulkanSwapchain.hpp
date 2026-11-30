#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../device/VulkanDeviceContext.hpp"
#include "../../SwapchainPresentSemaphores.hpp"

#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace novacore::render::detail {

class VulkanPresentTiming;

// Owns the swapchain handle, its borrowed images, image views, layout tracking
// and presentation wait semaphores (indexed by image, never by frame slot).
// The backend owns acquire semaphores/fences, submission order and GPU idle.
// Framebuffers/pipelines referencing these images must be retired first.
class VulkanSwapchain final {
public:
    VulkanSwapchain() = default;
    VulkanSwapchain(const VulkanSwapchain&) = delete;
    VulkanSwapchain& operator=(const VulkanSwapchain&) = delete;
    [[nodiscard]] bool createHandle(VulkanDeviceContext& deviceContext, platform::Window& window,
                                    VulkanPresentTiming* presentTiming);
    [[nodiscard]] bool createImageResources(VulkanDeviceContext& deviceContext);
    [[nodiscard]] std::optional<VkExtent2D> desiredExtent(VulkanDeviceContext& deviceContext,
                                                        platform::Window* ownerWindow);
    void destroy(VulkanDeviceContext& deviceContext, VulkanPresentTiming* presentTiming);

    [[nodiscard]] VkSwapchainKHR handle() const { return swapchain; }
    [[nodiscard]] VkFormat format() const { return swapchainFormat; }
    [[nodiscard]] VkExtent2D extent() const { return swapchainExtent; }
    [[nodiscard]] bool readableSceneColor() const { return canReadSceneColor; }
    [[nodiscard]] VkImage image(std::size_t index) const { return swapchainImages[index]; }
    [[nodiscard]] std::span<const VkImageView> views() const { return swapchainImageViews; }
    [[nodiscard]] VkSemaphore presentSemaphore(std::size_t index) const { return renderFinished.forImage(index); }
    void setImageLayout(std::size_t index, VkImageLayout layout) { imageLayouts[index] = layout; }

private:
    [[nodiscard]] bool querySwapchainImages(VulkanDeviceContext& deviceContext);
    [[nodiscard]] bool createPresentSemaphores(VulkanDeviceContext& deviceContext);
    [[nodiscard]] bool createImageViews(VulkanDeviceContext& deviceContext);
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkFormat swapchainFormat = VK_FORMAT_UNDEFINED;
    VkExtent2D swapchainExtent{};
    std::uint64_t checkedDrawableRevision = 0;
    std::vector<VkImage> swapchainImages;
    std::vector<VkImageView> swapchainImageViews;
    std::vector<VkImageLayout> imageLayouts;
    bool canReadSceneColor = false;
    detail::SwapchainPresentSemaphores<VkSemaphore> renderFinished;
};
} // namespace novacore::render::detail
#endif
