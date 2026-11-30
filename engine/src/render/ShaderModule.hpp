#pragma once

#if NOVACORE_HAS_VULKAN

#include <vulkan/vulkan.h>

#include <filesystem>
#include <string>
#include <vector>

namespace novacore::render {

// Reads a complete binary file (e.g. a compiled SPIR-V shader) into a byte
// vector. Returns an empty vector and logs a warning if the file cannot be
// opened or is empty.
[[nodiscard]] std::vector<char> readBinaryFile(const std::filesystem::path& path);

// Creates a Vulkan shader module from SPIR-V bytecode. Returns VK_NULL_HANDLE
// if the bytecode is invalid or module creation fails.
[[nodiscard]] VkShaderModule createShaderModule(VkDevice device,
    const std::vector<char>& bytes);

} // namespace novacore::render

#endif // NOVACORE_HAS_VULKAN
