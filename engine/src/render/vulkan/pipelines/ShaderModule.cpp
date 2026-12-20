#include "ShaderModule.hpp"
#include "../diagnostics/VulkanDiagnostics.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "novacore/core/Log.hpp"

#include <cstring>
#include <fstream>

namespace novacore::render {

[[nodiscard]] std::vector<char> readBinaryFile(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::ate | std::ios::binary);
    if (!file) {
        core::logWarning("render", "Failed to open shader binary: " + path.generic_string());
        return {};
    }

    const auto size = static_cast<std::size_t>(file.tellg());
    if (size == 0) {
        core::logWarning("render", "Shader binary is empty: " + path.generic_string());
        return {};
    }

    std::vector<char> buffer(size);
    file.seekg(0);
    file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
    return buffer;
}

[[nodiscard]] VkShaderModule createShaderModule(VkDevice device,
    const std::vector<char>& bytes) {
    if (bytes.empty() || (bytes.size() % sizeof(std::uint32_t)) != 0) {
        core::logWarning("render", "Invalid SPIR-V bytecode size");
        return VK_NULL_HANDLE;
    }

    VkShaderModuleCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = bytes.size();
    createInfo.pCode = reinterpret_cast<const std::uint32_t*>(bytes.data());

    VkShaderModule module = VK_NULL_HANDLE;
    if (!vkOk(vkCreateShaderModule(device, &createInfo, nullptr, &module), "vkCreateShaderModule")) {
        return VK_NULL_HANDLE;
    }
    return module;
}

} // namespace novacore::render

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
