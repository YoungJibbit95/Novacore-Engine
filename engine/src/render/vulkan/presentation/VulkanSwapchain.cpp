#include "VulkanSwapchain.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "PresentationPolicy.hpp"
#include "../device/VulkanDeviceCapabilities.hpp"
#include "../resources/CreateDeviceObject.hpp"
#include "../VulkanObjectHandle.hpp"
#include "VulkanPresentTiming.hpp"
#include "../diagnostics/VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"
#include "novacore/platform/Window.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>
#include <string>

namespace novacore::render::detail {
namespace {
[[nodiscard]] VkSurfaceFormatKHR chooseSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& formats) {
    for (const auto& format : formats) {
        if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            return format;
        }
    }

    for (const auto& format : formats) {
        if (format.format == VK_FORMAT_B8G8R8A8_UNORM && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            return format;
        }
    }

    return formats.front();
}

[[nodiscard]] const char* presentModeName(VkPresentModeKHR mode) {
    switch (mode) {
    case VK_PRESENT_MODE_IMMEDIATE_KHR: return "immediate";
    case VK_PRESENT_MODE_MAILBOX_KHR: return "mailbox";
    default: return "fifo";
    }
}

[[nodiscard]] VkExtent2D chooseExtent(const VkSurfaceCapabilitiesKHR& capabilities, int width, int height) {
    if (capabilities.currentExtent.width != std::numeric_limits<std::uint32_t>::max()) {
        VkExtent2D extent = capabilities.currentExtent;
        extent.width = std::max(1U, extent.width);
        extent.height = std::max(1U, extent.height);
        return extent;
    }

    VkExtent2D extent{
        static_cast<std::uint32_t>(std::max(1, width)),
        static_cast<std::uint32_t>(std::max(1, height)),
    };
    extent.width = std::clamp(extent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
    extent.height = std::clamp(extent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);
    return extent;
}
} // namespace

bool VulkanSwapchain::createHandle(VulkanDeviceContext& deviceContext, platform::Window& window,
                                   VulkanPresentTiming* presentTiming) {
#if !defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    (void)presentTiming;
#endif
    const auto support = querySwapchainSupport(deviceContext.physicalDevice(), deviceContext.surface());
    if (!support.usable()) {
        core::logWarning("render", "Selected Vulkan device lost swapchain support during creation");
        return false;
    }

    const auto surfaceFormat = chooseSurfaceFormat(support.formats);
    const char* preference = SDL_getenv("NOVACORE_PRESENT_MODE");
    const auto supports = [&](VkPresentModeKHR mode) {
        return std::ranges::find(support.presentModes, mode) != support.presentModes.end();
    };
    const bool mailbox = supports(VK_PRESENT_MODE_MAILBOX_KHR);
    const bool immediate = supports(VK_PRESENT_MODE_IMMEDIATE_KHR);
    const auto policy = choosePresentation(preference ? preference : "", mailbox, immediate,
                                           support.capabilities.minImageCount, support.capabilities.maxImageCount);
    const auto presentMode = policy.mode;
    const auto extent = chooseExtent(support.capabilities, window.width(), window.height());

    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = deviceContext.surface();
    createInfo.minImageCount = policy.images;
    createInfo.imageFormat = surfaceFormat.format;
    createInfo.imageColorSpace = surfaceFormat.colorSpace;
    createInfo.imageExtent = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    canReadSceneColor = (support.capabilities.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT) != 0;
    if (canReadSceneColor) createInfo.imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;

    const std::array<std::uint32_t, 2> queueFamilyIndices{deviceContext.graphicsFamily(), deviceContext.presentFamily()};
    if (deviceContext.graphicsFamily() != deviceContext.presentFamily()) {
        createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = static_cast<std::uint32_t>(queueFamilyIndices.size());
        createInfo.pQueueFamilyIndices = queueFamilyIndices.data();
    } else {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    createInfo.preTransform = support.capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = presentMode;
    createInfo.clipped = VK_TRUE;
    createInfo.oldSwapchain = VK_NULL_HANDLE;

#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    if (presentTiming) createInfo.flags = presentTiming->swapchainFlags(deviceContext.instance(), deviceContext.physicalDevice(), deviceContext.surface(), presentMode);
#endif
    for (;;) {
        const auto result = createDeviceObject(deviceContext.device(), createInfo, swapchain, vkCreateSwapchainKHR);
        const auto retry = retrySwapchain(result, createInfo, policy.normalImages);
        if (retry == SwapchainRetry::Stop) {
            if (!vkOk(result, "vkCreateSwapchainKHR")) return false;
            break;
        }
        core::logWarning("render", retry == SwapchainRetry::NormalImages
            ? "Fourth mailbox image allocation failed, retrying normal image count"
            : "Present timing swapchain creation failed, retrying without capture flags");
    }
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    if (presentTiming) presentTiming->beginSwapchain(deviceContext.device(), swapchain, createInfo.flags);
#endif
    deviceContext.setObjectName(vulkanObjectHandle(swapchain), VK_OBJECT_TYPE_SWAPCHAIN_KHR, "NovaCore Swapchain");

    if (!querySwapchainImages(deviceContext)) {
        return false;
    }
    const auto actualImageCount = swapchainImages.size();

    swapchainFormat = surfaceFormat.format;
    swapchainExtent = extent;
    checkedDrawableRevision = window.drawableRevision();
    imageLayouts.assign(actualImageCount, VK_IMAGE_LAYOUT_UNDEFINED);

    core::logInfo(
        "render",
        "Vulkan swapchain created: " + std::to_string(extent.width) + "x" + std::to_string(extent.height) +
            " images=" + std::to_string(actualImageCount) +
            " present=" + presentModeName(presentMode) +
            " requested=" + policy.requested +
            " min_images=" + std::to_string(createInfo.minImageCount) +
            " supports_mailbox=" + std::to_string(mailbox) +
            " supports_immediate=" + std::to_string(immediate));
    return true;
}

void PresentStalls::writeAndReset() {
    if (!count) return;
    std::printf("PRESENT_STALLS count=%llu stored=%zu\n", static_cast<unsigned long long>(count), stored);
    for (std::size_t i = 0; i < stored; ++i) {
        const auto& sample = samples[i];
        const auto label = [](VkResult status) {
            return status == VK_SUCCESS ? "signaled" : status == VK_NOT_READY ? "pending" : "error";
        };
        std::printf("PRESENT_STALL submitted=%llu image=%u present_ms=%.4f graphics_fence=%s result=%d before=%s\n",
            static_cast<unsigned long long>(sample.submitted), static_cast<unsigned>(sample.image), sample.ms,
            label(sample.fence), static_cast<int>(sample.fence), sample.before ? label(*sample.before) : "unmeasured");
    }
    count = stored = 0;
}

bool VulkanSwapchain::createImageResources(VulkanDeviceContext& deviceContext) {
    return createPresentSemaphores(deviceContext) && createImageViews(deviceContext);
}

std::optional<VkExtent2D> VulkanSwapchain::desiredExtent(VulkanDeviceContext& deviceContext,
                                                       platform::Window* ownerWindow) {
    if (ownerWindow == nullptr || deviceContext.physicalDevice() == VK_NULL_HANDLE || deviceContext.surface() == VK_NULL_HANDLE) {
        return std::nullopt;
    }

    // SDL reports size/DPI/display changes. Acquire and present also report
    // changes initiated by the window system independently of SDL events.
    if (checkedDrawableRevision == ownerWindow->drawableRevision()) return swapchainExtent;
    VkSurfaceCapabilitiesKHR capabilities{};
    if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(deviceContext.physicalDevice(), deviceContext.surface(), &capabilities) != VK_SUCCESS) {
        return std::nullopt;
    }
    const auto extent = chooseExtent(capabilities, ownerWindow->width(), ownerWindow->height());
    if (extent.width == swapchainExtent.width && extent.height == swapchainExtent.height) {
        checkedDrawableRevision = ownerWindow->drawableRevision();
    }
    return extent;
}

bool VulkanSwapchain::querySwapchainImages(VulkanDeviceContext& deviceContext) {
    for (int attempt = 0; attempt < 3; ++attempt) {
        std::uint32_t count = 0;
        if (!vkOk(vkGetSwapchainImagesKHR(deviceContext.device(), swapchain, &count, nullptr), "vkGetSwapchainImagesKHR(count)") ||
            count == 0) {
            break;
        }
        swapchainImages.resize(count);
        const auto result = vkGetSwapchainImagesKHR(deviceContext.device(), swapchain, &count, swapchainImages.data());
        if (result == VK_INCOMPLETE) {
            continue;
        }
        if (vkOk(result, "vkGetSwapchainImagesKHR(images)") && count != 0) {
            swapchainImages.resize(count);
            return true;
        }
        break;
    }
    core::logWarning("render", "Unable to enumerate a complete Vulkan swapchain image list");
    return false;
}

bool VulkanSwapchain::createPresentSemaphores(VulkanDeviceContext& deviceContext) {
    VkSemaphoreCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    const auto create = [&]() -> VkSemaphore {
        VkSemaphore semaphore = VK_NULL_HANDLE;
        return vkOk(vkCreateSemaphore(deviceContext.device(), &info, nullptr, &semaphore), "vkCreateSemaphore(present)")
            ? semaphore : VK_NULL_HANDLE;
    };
    if (!renderFinished.create(swapchainImages.size(), create,
                              [&](VkSemaphore semaphore) { vkDestroySemaphore(deviceContext.device(), semaphore, nullptr); })) {
        return false;
    }
    for (std::size_t image = 0; image < swapchainImages.size(); ++image) {
        deviceContext.setObjectName(vulkanObjectHandle(renderFinished.forImage(image)), VK_OBJECT_TYPE_SEMAPHORE,
                      "NovaCore Present Wait Semaphore " + std::to_string(image));
    }
    return true;
}

bool VulkanSwapchain::createImageViews(VulkanDeviceContext& deviceContext) {
    swapchainImageViews.resize(swapchainImages.size());
    for (std::size_t index = 0; index < swapchainImages.size(); ++index) {
        VkImageViewCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        createInfo.image = swapchainImages[index];
        createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        createInfo.format = swapchainFormat;
        createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        createInfo.subresourceRange.baseMipLevel = 0;
        createInfo.subresourceRange.levelCount = 1;
        createInfo.subresourceRange.baseArrayLayer = 0;
        createInfo.subresourceRange.layerCount = 1;

        if (!vkOk(vkCreateImageView(deviceContext.device(), &createInfo, nullptr, &swapchainImageViews[index]), "vkCreateImageView")) {
            return false;
        }
        deviceContext.setObjectName(
            vulkanObjectHandle(swapchainImageViews[index]),
            VK_OBJECT_TYPE_IMAGE_VIEW,
            "NovaCore Swapchain ImageView " + std::to_string(index));
    }
    return true;
}

void VulkanSwapchain::destroy(VulkanDeviceContext& deviceContext, VulkanPresentTiming* presentTiming) {
#if !defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    (void)presentTiming;
#endif
    for (auto imageView : swapchainImageViews) {
        if (imageView != VK_NULL_HANDLE) {
            vkDestroyImageView(deviceContext.device(), imageView, nullptr);
        }
    }
    swapchainImageViews.clear();
    renderFinished.clear([&](VkSemaphore semaphore) { vkDestroySemaphore(deviceContext.device(), semaphore, nullptr); });
    swapchainImages.clear();
    imageLayouts.clear();

    if (swapchain != VK_NULL_HANDLE) {
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
        if (presentTiming) presentTiming->endSwapchain(deviceContext.device(), swapchain);
#endif
        vkDestroySwapchainKHR(deviceContext.device(), swapchain, nullptr);
        swapchain = VK_NULL_HANDLE;
    }
}
} // namespace novacore::render::detail
#endif
