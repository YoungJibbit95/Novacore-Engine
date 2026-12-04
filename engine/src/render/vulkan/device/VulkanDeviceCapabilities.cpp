#include "VulkanDeviceCapabilities.hpp"
#include "VulkanEnumeration.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../../VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"

#include <algorithm>
#include <cstring>
#include <utility>

namespace novacore::render::detail {

namespace {

template <typename Item, typename Query>
[[nodiscard]] std::optional<std::vector<Item>> enumerateChecked(std::string_view label, Query&& query) {
    bool failed = false;
    auto result = enumerateVulkanItems<Item>([&](std::uint32_t* count, Item* items) {
        const VkResult status = query(count, items);
        if (status == VK_SUCCESS) return EnumerationStatus::Complete;
        if (status == VK_INCOMPLETE) return EnumerationStatus::Incomplete;
        (void)vkOk(status, label);
        failed = true;
        return EnumerationStatus::Failed;
    });
    if (!result && !failed) {
        core::logWarning("render", std::string(label) + " did not return a complete valid snapshot");
    }
    return result;
}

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
    if (familyCount == 0) return {};
    std::vector<VkQueueFamilyProperties> families(familyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &familyCount, families.data());
    if (familyCount > families.size()) return {};

    QueueFamilySelection selection{};
    for (std::uint32_t index = 0; index < familyCount; ++index) {
        if ((families[index].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0) {
            selection.graphics = index;
        }

        VkBool32 supportsPresent = VK_FALSE;
        if (!vkOk(vkGetPhysicalDeviceSurfaceSupportKHR(device, index, surface, &supportsPresent),
                  "vkGetPhysicalDeviceSurfaceSupportKHR")) {
            return {};
        }
        if (supportsPresent == VK_TRUE) {
            selection.present = index;
        }

        if (selection.complete()) {
            break;
        }
    }
    return selection;
}

[[nodiscard]] auto deviceExtensions(VkPhysicalDevice device) {
    return enumerateChecked<VkExtensionProperties>("vkEnumerateDeviceExtensionProperties",
        [device](std::uint32_t* count, VkExtensionProperties* items) {
            return vkEnumerateDeviceExtensionProperties(device, nullptr, count, items);
        });
}

[[nodiscard]] bool advertises(const std::vector<VkExtensionProperties>& extensions, std::string_view name) {
    return std::ranges::any_of(extensions, [name](const auto& extension) { return name == extension.extensionName; });
}

[[nodiscard]] bool hasRequiredDeviceExtensions(VkPhysicalDevice device) {
    const auto extensions = deviceExtensions(device);
    return extensions && advertises(*extensions, VK_KHR_SWAPCHAIN_EXTENSION_NAME);
}

} // namespace

std::string rayTracingFeatureSummary(VkPhysicalDevice device) {
    const auto extensions = deviceExtensions(device);
    if (!extensions) return "Ray tracing device features: query unavailable";
    VkPhysicalDeviceFeatures2 features{};
    features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    VkPhysicalDeviceAccelerationStructureFeaturesKHR acceleration{};
    acceleration.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR;
    VkPhysicalDeviceRayTracingPipelineFeaturesKHR pipeline{};
    pipeline.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR;
    if (advertises(*extensions, VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME)) features.pNext = &acceleration;
    if (advertises(*extensions, VK_KHR_RAY_TRACING_PIPELINE_EXTENSION_NAME)) {
        pipeline.pNext = features.pNext;
        features.pNext = &pipeline;
    }
    if (features.pNext) vkGetPhysicalDeviceFeatures2(device, &features);
    const auto status = [](VkBool32 supported) { return supported ? "supported" : "unavailable"; };
    return std::string("KHR acceleration structure: ") + status(acceleration.accelerationStructure) +
           "\nKHR ray tracing pipeline: " + status(pipeline.rayTracingPipeline);
}

[[nodiscard]] bool hasInstanceExtension(std::string_view name) {
    const auto extensions = enumerateChecked<VkExtensionProperties>("vkEnumerateInstanceExtensionProperties",
        [](std::uint32_t* count, VkExtensionProperties* items) {
            return vkEnumerateInstanceExtensionProperties(nullptr, count, items);
        });
    if (!extensions) return false;

    return std::ranges::any_of(
        *extensions,
        [name](const VkExtensionProperties& extension) {
            return name == extension.extensionName;
        });
}

[[nodiscard]] SwapchainSupport querySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface) {
    SwapchainSupport support{};
    if (!vkOk(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &support.capabilities),
              "vkGetPhysicalDeviceSurfaceCapabilitiesKHR")) return {};

    auto formats = enumerateChecked<VkSurfaceFormatKHR>("vkGetPhysicalDeviceSurfaceFormatsKHR",
        [device, surface](std::uint32_t* count, VkSurfaceFormatKHR* items) {
            return vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, count, items);
        });
    if (!formats) return {};

    auto modes = enumerateChecked<VkPresentModeKHR>("vkGetPhysicalDeviceSurfacePresentModesKHR",
        [device, surface](std::uint32_t* count, VkPresentModeKHR* items) {
            return vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, count, items);
        });
    if (!modes) return {};

    support.formats = std::move(*formats);
    support.presentModes = std::move(*modes);
    return support;
}

[[nodiscard]] std::optional<PhysicalDeviceSelection> selectPhysicalDevice(
    VkInstance instance, VkSurfaceKHR surface) {
    const auto devices = enumerateChecked<VkPhysicalDevice>("vkEnumeratePhysicalDevices",
        [instance](std::uint32_t* count, VkPhysicalDevice* items) {
            return vkEnumeratePhysicalDevices(instance, count, items);
        });
    if (!devices) return std::nullopt;
    if (devices->empty()) {
        core::logWarning("render", "No Vulkan physical devices found");
        return std::nullopt;
    }

    int bestScore = -1;
    VkPhysicalDevice bestDevice = VK_NULL_HANDLE;
    QueueFamilySelection bestQueues{};
    std::string bestName;
    std::string bestType;

    for (const auto candidate : *devices) {
        if (candidate == VK_NULL_HANDLE) continue;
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
