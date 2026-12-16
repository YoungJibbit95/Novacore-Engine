#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include <vulkan/vulkan.h>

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
};

[[nodiscard]] bool hasInstanceExtension(std::string_view name);
[[nodiscard]] bool hasDeviceExtension(VkPhysicalDevice device, std::string_view name);
[[nodiscard]] std::string rayTracingFeatureSummary(VkPhysicalDevice device);
[[nodiscard]] SwapchainSupport querySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface);

// Returns the existing highest-scoring eligible device; does not create or own
// an instance, surface, logical device or queue. Failure leaves backend state untouched.
[[nodiscard]] std::optional<PhysicalDeviceSelection> selectPhysicalDevice(
    VkInstance instance, VkSurfaceKHR surface);

} // namespace novacore::render::detail

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
