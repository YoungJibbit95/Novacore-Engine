#include "VulkanDeviceCapabilities.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../../VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"

#include <algorithm>
#include <cstring>
#include <utility>

namespace novacore::render::detail {

namespace {

struct QueueFamilySelection final {
    std::optional<std::uint32_t> graphics;
    std::optional<std::uint32_t> present;

    [[nodiscard]] bool complete() const {
        return graphics.has_value() && present.has_value();
    }
};

[[nodiscard]] std::string deviceTypeName(VkPhysicalDeviceType type) {
    switch (type) {
    case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: return "integrated";
    case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: return "discrete";
    case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: return "virtual";
    case VK_PHYSICAL_DEVICE_TYPE_CPU: return "cpu";
    default: return "other";
    }
}

[[nodiscard]] QueueFamilySelection findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface) {
    std::uint32_t familyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &familyCount, nullptr);
    std::vector<VkQueueFamilyProperties> families(familyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &familyCount, families.data());

    QueueFamilySelection selection{};
    for (std::uint32_t index = 0; index < familyCount; ++index) {
        if ((families[index].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0) {
            selection.graphics = index;
        }

        VkBool32 supportsPresent = VK_FALSE;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, index, surface, &supportsPresent);
        if (supportsPresent == VK_TRUE) {
            selection.present = index;
        }

        if (selection.complete()) {
            break;
        }
    }
    return selection;
}

[[nodiscard]] bool hasRequiredDeviceExtensions(VkPhysicalDevice device) {
    std::uint32_t extensionCount = 0;
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);
    std::vector<VkExtensionProperties> extensions(extensionCount);
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, extensions.data());

    for (const auto& extension : extensions) {
        if (std::strcmp(extension.extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0) {
            return true;
        }
    }
    return false;
}

} // namespace

[[nodiscard]] bool hasInstanceExtension(std::string_view name) {
    std::uint32_t extensionCount = 0;
    if (vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr) != VK_SUCCESS || extensionCount == 0) {
        return false;
    }

    std::vector<VkExtensionProperties> extensions(extensionCount);
    if (vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data()) != VK_SUCCESS) {
        return false;
    }

    return std::ranges::any_of(
        extensions,
        [name](const VkExtensionProperties& extension) {
            return name == extension.extensionName;
        });
}

[[nodiscard]] SwapchainSupport querySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface) {
    SwapchainSupport support{};
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &support.capabilities);

    std::uint32_t formatCount = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);
    support.formats.resize(formatCount);
    if (formatCount > 0) {
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, support.formats.data());
    }

    std::uint32_t presentModeCount = 0;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, nullptr);
    support.presentModes.resize(presentModeCount);
    if (presentModeCount > 0) {
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, support.presentModes.data());
    }
    return support;
}

[[nodiscard]] std::optional<PhysicalDeviceSelection> selectPhysicalDevice(
    VkInstance instance, VkSurfaceKHR surface) {
    std::uint32_t deviceCount = 0;
    if (!vkOk(vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr), "vkEnumeratePhysicalDevices")) {
        return std::nullopt;
    }
    if (deviceCount == 0) {
        core::logWarning("render", "No Vulkan physical devices found");
        return std::nullopt;
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

    int bestScore = -1;
    VkPhysicalDevice bestDevice = VK_NULL_HANDLE;
    QueueFamilySelection bestQueues{};
    std::string bestName;
    std::string bestType;

    for (const auto candidate : devices) {
        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(candidate, &properties);

        const auto queues = findQueueFamilies(candidate, surface);
        const bool extensionsOk = hasRequiredDeviceExtensions(candidate);
        const auto swapSupport = extensionsOk ? querySwapchainSupport(candidate, surface) : SwapchainSupport{};
        if (!queues.complete() || !extensionsOk || !swapSupport.usable()) {
            continue;
        }

        int score = 10;
        if (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
            score += 1000;
        } else if (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) {
            score += 500;
        }
        score += static_cast<int>(properties.limits.maxImageDimension2D / 1024U);

        if (score > bestScore) {
            bestScore = score;
            bestDevice = candidate;
            bestQueues = queues;
            bestName = properties.deviceName;
            bestType = deviceTypeName(properties.deviceType);
        }
    }

    if (bestDevice == VK_NULL_HANDLE || !bestQueues.complete()) {
        core::logWarning("render", "No suitable Vulkan physical device supports graphics, present and swapchain");
        return std::nullopt;
    }

    return PhysicalDeviceSelection{
        bestDevice, *bestQueues.graphics, *bestQueues.present,
        std::move(bestName), std::move(bestType)};
}

} // namespace novacore::render::detail

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
