#include "SkinningPipeline.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../resources/mesh/GpuSkinningData.hpp"
#include "ShaderModule.hpp"
#include "../diagnostics/VulkanDiagnostics.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <vector>

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
#endif

namespace novacore::render::detail {

[[nodiscard]] bool SkinningPipeline::ensure(VulkanDeviceContext& deviceContext) {
    if (triedSkinning) return skinningPipeline != VK_NULL_HANDLE;
    triedSkinning = true;
    std::uint32_t familyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(deviceContext.physicalDevice(), &familyCount, nullptr);
    std::vector<VkQueueFamilyProperties> families(familyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(deviceContext.physicalDevice(), &familyCount, families.data());
    if (deviceContext.graphicsFamily() >= familyCount || !(families[deviceContext.graphicsFamily()].queueFlags & VK_QUEUE_COMPUTE_BIT)) return false;

    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(deviceContext.physicalDevice(), &properties);
    const auto& limits = properties.limits;
    if (limits.maxPerStageDescriptorStorageBuffers < 3 || limits.maxDescriptorSetStorageBuffers < 3 ||
        limits.maxComputeWorkGroupInvocations < detail::kSkinningWorkgroupSize ||
        limits.maxComputeWorkGroupSize[0] < detail::kSkinningWorkgroupSize) return false;
    skinningMaxBufferRange = limits.maxStorageBufferRange;
    skinningMaxWorkgroups = limits.maxComputeWorkGroupCount[0];
    VkPhysicalDeviceMemoryProperties memory{};
    vkGetPhysicalDeviceMemoryProperties(deviceContext.physicalDevice(), &memory);
    VkDeviceSize deviceLocalHeap = 0;
    for (std::uint32_t i = 0; i < memory.memoryHeapCount; ++i) {
        if (memory.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) {
            deviceLocalHeap = std::max(deviceLocalHeap, memory.memoryHeaps[i].size);
        }
    }
    constexpr VkDeviceSize maxBudget = 192ULL * 1024 * 1024;
    gpuSkinningBudgetBytes = std::min(maxBudget, deviceLocalHeap / 32);
    if (gpuSkinningBudgetBytes == 0) return false;

    const auto shaderFile = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR) / "skin_mesh.comp.spv";
    const auto shader = createShaderModule(deviceContext.device(), readBinaryFile(shaderFile));
    if (!shader) return false;

    std::array<VkDescriptorSetLayoutBinding, 3> bindings{};
    for (std::uint32_t i = 0; i < bindings.size(); ++i) {
        bindings[i].binding = i;
        bindings[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        bindings[i].descriptorCount = 1;
        bindings[i].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
    }
    VkDescriptorSetLayoutCreateInfo descriptorInfo{};
    descriptorInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    descriptorInfo.bindingCount = static_cast<std::uint32_t>(bindings.size());
    descriptorInfo.pBindings = bindings.data();
    const VkPushConstantRange pushConstants{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(std::uint32_t)};
    VkPipelineLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layoutInfo.setLayoutCount = 1;
    layoutInfo.pSetLayouts = &skinningDescriptors;
    layoutInfo.pushConstantRangeCount = 1;
    layoutInfo.pPushConstantRanges = &pushConstants;

    VkComputePipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    pipelineInfo.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    pipelineInfo.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    pipelineInfo.stage.module = shader;
    pipelineInfo.stage.pName = "main";
    const bool created = vkOk(vkCreateDescriptorSetLayout(deviceContext.device(), &descriptorInfo, nullptr, &skinningDescriptors),
                              "vkCreateDescriptorSetLayout(skinning)") &&
        vkOk(vkCreatePipelineLayout(deviceContext.device(), &layoutInfo, nullptr, &skinningLayout), "vkCreatePipelineLayout(skinning)") &&
        ([&] {
            pipelineInfo.layout = skinningLayout;
            return vkOk(vkCreateComputePipelines(deviceContext.device(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &skinningPipeline),
                        "vkCreateComputePipelines(skinning)");
        })();
    vkDestroyShaderModule(deviceContext.device(), shader, nullptr);
    if (!created) destroy(deviceContext);
    return created;
}

void SkinningPipeline::destroy(VulkanDeviceContext& deviceContext) {
    if (skinningPipeline) vkDestroyPipeline(deviceContext.device(), skinningPipeline, nullptr);
    if (skinningLayout) vkDestroyPipelineLayout(deviceContext.device(), skinningLayout, nullptr);
    if (skinningDescriptors) vkDestroyDescriptorSetLayout(deviceContext.device(), skinningDescriptors, nullptr);
    skinningPipeline = VK_NULL_HANDLE;
    skinningLayout = VK_NULL_HANDLE;
    skinningDescriptors = VK_NULL_HANDLE;
}
} // namespace novacore::render::detail
#endif
