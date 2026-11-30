#pragma once

#if NOVACORE_HAS_VULKAN

#include <vulkan/vulkan.h>

#include <string>
#include <string_view>

namespace novacore::render {

// Returns a human-readable name for a Vulkan result code. Used for diagnostics
// and error logging without leaking Vulkan internals into public APIs.
[[nodiscard]] std::string vkResultName(VkResult result);

// Logs a warning when a Vulkan call fails and returns false. Returns true on
// success. Keeps Vulkan error handling in one diagnostic unit.
[[nodiscard]] bool vkOk(VkResult result, std::string_view label);

} // namespace novacore::render

#endif // NOVACORE_HAS_VULKAN
