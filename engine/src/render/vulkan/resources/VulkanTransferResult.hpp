#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../device/VulkanDeviceContext.hpp"
#include "TransferCompletion.hpp"
#include <cstdio>

namespace novacore::render::detail {

// No throwing logging or allocation after a submission may be pending.
inline void logTransferFailure(const char* operation, VkResult result) noexcept {
    std::fprintf(stderr, "%s returned %d\n", operation, static_cast<int>(result));
}
inline bool bufferOperationOk(VulkanDeviceContext& context, VkResult result, const char* operation) noexcept {
    if (result == VK_SUCCESS) return true;
    if (result == VK_ERROR_DEVICE_LOST) context.markDeviceLost();
    logTransferFailure(operation, result);
    return false;
}

[[nodiscard]] inline TransferSubmission classifySubmission(VkResult result) noexcept {
    switch (result) {
    case VK_SUCCESS: return TransferSubmission::Accepted;
    case VK_ERROR_OUT_OF_HOST_MEMORY:
    case VK_ERROR_OUT_OF_DEVICE_MEMORY:
        // Vulkan guarantees these submission failures leave referenced state unchanged.
        return TransferSubmission::Rejected;
    case VK_ERROR_DEVICE_LOST: return TransferSubmission::DeviceLost;
    default: return TransferSubmission::Unknown;
    }
}

[[nodiscard]] inline TransferWait classifyWait(VkResult result) noexcept {
    if (result == VK_SUCCESS) return TransferWait::Complete;
    if (result == VK_ERROR_DEVICE_LOST) return TransferWait::DeviceLost;
    return TransferWait::Unknown;
}

} // namespace novacore::render::detail
#endif
