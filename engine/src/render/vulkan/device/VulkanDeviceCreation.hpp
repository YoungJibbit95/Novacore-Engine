#pragma once

#include <vulkan/vulkan_core.h>

namespace novacore::render::detail {

struct DeviceCreation {
    VkResult result;
    VkDevice device;
    bool retriedLoss;
    bool presentTiming;
};

// Only valid at startup, before any device children exist. The two independent
// retries each consume their budget once, even when both errors occur.
template<class Create, class BeforeRetry>
[[nodiscard]] DeviceCreation createStartupDevice(
    VkPhysicalDevice physical,
    const VkDeviceCreateInfo& required,
    const VkDeviceCreateInfo* withTiming,
    Create create,
    BeforeRetry beforeRetry) {
    bool retriedLoss = false;
    for (;;) {
        // Failed Vulkan calls may leave undefined outputs. Never expose them
        // to the next attempt or to backend shutdown.
        VkDevice candidate = VK_NULL_HANDLE;
        const auto result = create(physical, withTiming ? withTiming : &required, nullptr, &candidate);
        if (result == VK_SUCCESS) {
            if (candidate == VK_NULL_HANDLE) {
                return {VK_ERROR_INITIALIZATION_FAILED, VK_NULL_HANDLE, retriedLoss, false};
            }
            return {result, candidate, retriedLoss, withTiming != nullptr};
        }
        if (result == VK_ERROR_DEVICE_LOST && !retriedLoss) {
            retriedLoss = true;
        } else if (withTiming &&
                   (result == VK_ERROR_EXTENSION_NOT_PRESENT || result == VK_ERROR_FEATURE_NOT_PRESENT)) {
            withTiming = nullptr;
        } else {
            return {result, VK_NULL_HANDLE, retriedLoss, false};
        }
        beforeRetry(result);
    }
}

} // namespace novacore::render::detail
