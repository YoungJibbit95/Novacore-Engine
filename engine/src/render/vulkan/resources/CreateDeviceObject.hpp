#pragma once

#include <vulkan/vulkan.h>

namespace novacore::render::detail {

// Single-object create calls may overwrite the output even on error. Keep it
// private until success so a partially prepared pass can always be retired.
// The caller supplies an empty destination and owns the published handle.
template <class Info, class Handle, class Create>
[[nodiscard]] VkResult createDeviceObject(VkDevice device, const Info& info, Handle& destination, Create create) {
    Handle pending = VK_NULL_HANDLE;
    const auto result = create(device, &info, nullptr, &pending);
    if (result == VK_SUCCESS) destination = pending;
    return result;
}
} // namespace novacore::render::detail
