#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include <vulkan/vulkan.h>

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::render::detail {

// Non-owning capability snapshot. The backend retains all Vulkan lifetimes.
struct SwapchainSupport final {
    VkSurfaceCapabilitiesKHR capabilities{};
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;

    [[nodiscard]] bool usable() const {
        return !formats.empty() && !presentModes.empty();
    }
};

struct PhysicalDeviceSelection final {
    VkPhysicalDevice device = VK_NULL_HANDLE;
    std::uint32_t graphicsFamily = 0;
    std::uint32_t presentFamily = 0;
    std::string name;
    std::string type;
    bool rayQueries = false;
};

// Vulkan 1.2 provides SPIR-V 1.4, descriptor indexing and buffer device address
// in core. Inline queries do not require a separate ray tracing pipeline.
inline constexpr std::array rayQueryExtensions{
    VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME,
    VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME,
    VK_KHR_RAY_QUERY_EXTENSION_NAME,
};

[[nodiscard]] bool hasInstanceExtension(std::string_view name);
[[nodiscard]] bool hasDeviceExtension(VkPhysicalDevice device, std::string_view name);
[[nodiscard]] std::string rayTracingFeatureSummary(VkPhysicalDevice device);
[[nodiscard]] SwapchainSupport querySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface);

// Prefer ray-query support within the same GPU class when requested. Does not own
// an instance, surface, logical device or queue. Failure leaves backend state untouched.
[[nodiscard]] std::optional<PhysicalDeviceSelection> selectPhysicalDevice(
    VkInstance instance, VkSurfaceKHR surface, bool requestRayQueries = false);

} // namespace novacore::render::detail

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
