#include "VulkanDeviceCapabilities.hpp"
#include "VulkanEnumeration.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../diagnostics/VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"

#include <algorithm>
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
    std::optional<std::uint32_t> graphicsCompute;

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
    // Keep the original raster choice. AS builds additionally need compute
    // support on the queue used for graphics command buffers.
    constexpr auto combined = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    for (std::uint32_t index = 0; index < familyCount; ++index) {
        if ((families[index].queueFlags & combined) == combined) {
            selection.graphicsCompute = index;
            break;
        }
    }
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

struct RayFeatures {
    bool acceleration;
    bool pipeline;
    bool address;
    bool query;
};

[[nodiscard]] RayFeatures queryRayFeatures(
    VkPhysicalDevice device, std::uint32_t api, const std::vector<VkExtensionProperties>& extensions) {
    if (api < VK_API_VERSION_1_1) return {};
    VkPhysicalDeviceFeatures2 features{};
    features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    VkPhysicalDeviceAccelerationStructureFeaturesKHR acceleration{};
    acceleration.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR;
    VkPhysicalDeviceRayTracingPipelineFeaturesKHR pipeline{};
    pipeline.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR;
    VkPhysicalDeviceBufferDeviceAddressFeatures address{};
    address.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES;
    VkPhysicalDeviceRayQueryFeaturesKHR query{};
    query.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR;
    const auto append = [&](auto& item) {
        item.pNext = features.pNext;
        features.pNext = &item;
    };
    if (advertises(extensions, VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME)) append(acceleration);
    if (advertises(extensions, VK_KHR_RAY_TRACING_PIPELINE_EXTENSION_NAME)) append(pipeline);
    if (api >= VK_API_VERSION_1_2) append(address);
    if (advertises(extensions, VK_KHR_RAY_QUERY_EXTENSION_NAME)) append(query);
    if (features.pNext) vkGetPhysicalDeviceFeatures2(device, &features);
    return {acceleration.accelerationStructure != VK_FALSE, pipeline.rayTracingPipeline != VK_FALSE,
            address.bufferDeviceAddress != VK_FALSE, query.rayQuery != VK_FALSE};
}

} // namespace

bool hasDeviceExtension(VkPhysicalDevice device, std::string_view name) {
    const auto extensions = deviceExtensions(device);
    return extensions && advertises(*extensions, name);
}

std::string rayTracingFeatureSummary(VkPhysicalDevice device) {
    const auto extensions = deviceExtensions(device);
    if (!extensions) return "Ray tracing device features: query unavailable";
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(device, &properties);
    const auto features = queryRayFeatures(device, properties.apiVersion, *extensions);
    const auto status = [](bool supported) { return supported ? "supported" : "unavailable"; };
    return std::string("KHR acceleration structure: ") + status(features.acceleration) +
           "\nKHR ray tracing pipeline: " + status(features.pipeline) +
           "\nKHR ray query: " + status(features.query) +
           "\nCore buffer device address: " + status(features.address);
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
    VkInstance instance, VkSurfaceKHR surface, bool requestRayQueries) {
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
    bool bestRayQueries = false;

    for (const auto candidate : *devices) {
        if (candidate == VK_NULL_HANDLE) continue;
        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(candidate, &properties);

        auto queues = findQueueFamilies(candidate, surface);
        const auto extensions = deviceExtensions(candidate);
        const bool extensionsOk = extensions && advertises(*extensions, VK_KHR_SWAPCHAIN_EXTENSION_NAME);
        const auto swapSupport = extensionsOk ? querySwapchainSupport(candidate, surface) : SwapchainSupport{};
        if (!queues.complete() || !extensionsOk || !swapSupport.usable()) {
            continue;
        }

        bool rayQueries = false;
        if (requestRayQueries && queues.graphicsCompute && properties.apiVersion >= VK_API_VERSION_1_2 &&
            std::ranges::all_of(rayQueryExtensions, [&](const char* name) { return advertises(*extensions, name); })) {
            const auto features = queryRayFeatures(candidate, properties.apiVersion, *extensions);
            rayQueries = features.address && features.acceleration && features.query;
            if (rayQueries) queues.graphics = queues.graphicsCompute;
        }

        int score = 10;
        if (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
            score += 1000;
        } else if (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) {
            score += 500;
        }
        score += static_cast<int>(properties.limits.maxImageDimension2D / 1024U);
        if (rayQueries) score += 100;

        if (score > bestScore) {
            bestScore = score;
            bestDevice = candidate;
            bestQueues = queues;
            bestName = properties.deviceName;
            bestType = deviceTypeName(properties.deviceType);
            bestRayQueries = rayQueries;
        }
    }

    if (bestDevice == VK_NULL_HANDLE || !bestQueues.complete()) {
        core::logWarning("render", "No suitable Vulkan physical device supports graphics, present and swapchain");
        return std::nullopt;
    }

    return PhysicalDeviceSelection{
        bestDevice, *bestQueues.graphics, *bestQueues.present,
        std::move(bestName), std::move(bestType), bestRayQueries};
}

} // namespace novacore::render::detail

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
