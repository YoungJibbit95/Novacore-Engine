#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include <vulkan/vulkan.h>

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace novacore::platform { class Window; }

namespace novacore::render::detail {

class VulkanPresentTiming;

// Owns the instance, SDL-created surface and logical device. Physical device
// and queues are borrowed Vulkan handles. The backend owns the window and all
// device children (swapchain, command pools, synchronization and GPU resources).
// It must retire children and wait for GPU completion before calling shutdown.
// Initialization may leave partial handles for the same ordered shutdown path.
class VulkanDeviceContext final {
public:
    VulkanDeviceContext() = default;
    ~VulkanDeviceContext();
    VulkanDeviceContext(const VulkanDeviceContext&) = delete;
    VulkanDeviceContext& operator=(const VulkanDeviceContext&) = delete;

    [[nodiscard]] bool initialize(platform::Window& window, VulkanPresentTiming* presentTiming = nullptr,
                                  bool requestRayQueries = false);
    void shutdown();

    [[nodiscard]] VkInstance instance() const { return instance_; }
    [[nodiscard]] VkSurfaceKHR surface() const { return surface_; }
    [[nodiscard]] VkPhysicalDevice physicalDevice() const { return physicalDevice_; }
    [[nodiscard]] VkDevice device() const { return device_; }
    [[nodiscard]] bool deviceLost() const noexcept { return deviceLost_; }
    void markDeviceLost() noexcept { deviceLost_ = true; }
    [[nodiscard]] bool materialSamplerAnisotropyEnabled() const { return materialSamplerAnisotropyEnabled_; }
    [[nodiscard]] bool materialBlockCompressionEnabled() const { return materialBlockCompressionEnabled_; }
    // True only when the logical device enabled all features and exposes the AS build commands.
    [[nodiscard]] bool rayQueriesEnabled() const noexcept { return rayQueriesEnabled_; }
    [[nodiscard]] PFN_vkCmdDrawIndexedIndirectCountKHR drawIndexedIndirectCount() const { return drawIndexedIndirectCount_; }
    [[nodiscard]] VkQueue graphicsQueue() const { return graphicsQueue_; }
    [[nodiscard]] VkQueue presentQueue() const { return presentQueue_; }
    [[nodiscard]] std::uint32_t graphicsFamily() const { return graphicsFamily_; }
    [[nodiscard]] std::uint32_t presentFamily() const { return presentFamily_; }
    [[nodiscard]] std::string_view deviceName() const { return selectedDeviceName_; }

    [[nodiscard]] bool debugLabelsAvailable() const { return debugLabelsAvailable_; }
    [[nodiscard]] std::uint64_t debugObjectNameCount() const { return debugObjectNameCount_; }
    [[nodiscard]] std::uint64_t debugRegionCount() const { return debugRegionCount_; }
    void setObjectName(std::uint64_t handle, VkObjectType type, std::string_view name);
    void beginDebugRegion(VkCommandBuffer commandBuffer, std::string_view name, std::array<float, 4> color);
    void endDebugRegion(VkCommandBuffer commandBuffer) const;

private:
    [[nodiscard]] bool createInstance(VulkanPresentTiming* presentTiming);
    [[nodiscard]] bool createSurface(platform::Window& window);
    [[nodiscard]] bool createLogicalDevice(VulkanPresentTiming* presentTiming, bool tryRayQueries);
    void loadDebugUtils();

    VkInstance instance_ = VK_NULL_HANDLE;
    VkSurfaceKHR surface_ = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice_ = VK_NULL_HANDLE;
    bool materialSamplerAnisotropyEnabled_ = false;
    bool materialBlockCompressionEnabled_ = false;
    bool rayQueriesEnabled_ = false;
    PFN_vkCmdDrawIndexedIndirectCountKHR drawIndexedIndirectCount_ = nullptr;
    VkDevice device_ = VK_NULL_HANDLE;
    bool deviceLost_ = false;
    VkQueue graphicsQueue_ = VK_NULL_HANDLE;
    VkQueue presentQueue_ = VK_NULL_HANDLE;
    std::uint32_t graphicsFamily_ = 0;
    std::uint32_t presentFamily_ = 0;
    bool debugUtilsRequested_ = false;
    bool debugLabelsAvailable_ = false;
    PFN_vkSetDebugUtilsObjectNameEXT setDebugUtilsObjectName_ = nullptr;
    PFN_vkCmdBeginDebugUtilsLabelEXT cmdBeginDebugUtilsLabel_ = nullptr;
    PFN_vkCmdEndDebugUtilsLabelEXT cmdEndDebugUtilsLabel_ = nullptr;
    std::uint64_t debugObjectNameCount_ = 0;
    std::uint64_t debugRegionCount_ = 0;
    std::string selectedDeviceName_ = "none";
};

} // namespace novacore::render::detail

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
