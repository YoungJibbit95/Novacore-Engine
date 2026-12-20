#include "SkinningPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../device/VulkanDeviceContext.hpp"
#include "../../resources/mesh/GpuSkinningData.hpp"
#include <algorithm>
#include <cstring>
namespace novacore::render::detail {
void recordGpuSkinning(VulkanDeviceContext& deviceContext, VkCommandBuffer command,
    const SkinningPipeline& skinning, GpuMeshResourceMap& gpuMeshes, std::vector<MeshResourceHandle>& pendingGpuSkinning,
    std::uint32_t currentFrame, std::size_t& lastGpuSkinningDispatchCount, std::size_t& lastGpuSkinnedVertexCount) {
    lastGpuSkinningDispatchCount = 0;
    lastGpuSkinnedVertexCount = 0;
    if (pendingGpuSkinning.empty()) return;

    const auto slotBit = 1U << currentFrame;
    std::erase_if(pendingGpuSkinning, [&](MeshResourceHandle handle) {
        const auto found = gpuMeshes.find(resourceKey(handle));
        if (found == gpuMeshes.end() || !found->second.skinning) return true;
        auto& skin = *found->second.skinning;
        if (!(skin.pendingSlots & slotBit)) return false;
        const auto& target = skin.paletteBuffers[currentFrame];
        std::memcpy(target.persistentMapping, skin.palette.data(), static_cast<std::size_t>(target.size));
        if (!lastGpuSkinningDispatchCount) {
            deviceContext.beginDebugRegion(command, "Mesh Skinning", {0.32F, 0.65F, 0.40F, 1.0F});
            vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_COMPUTE, skinning.pipeline());
        }
        for (const auto& primitive : skin.primitives) {
            if (!primitive.vertexCount) continue;
            vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_COMPUTE, skinning.layout(), 0, 1,
                                    &primitive.descriptors[currentFrame], 0, nullptr);
            vkCmdPushConstants(command, skinning.layout(), VK_SHADER_STAGE_COMPUTE_BIT, 0,
                               sizeof(primitive.vertexCount), &primitive.vertexCount);
            constexpr auto group = detail::kSkinningWorkgroupSize;
            vkCmdDispatch(command, (primitive.vertexCount + group - 1) / group, 1, 1);
            ++lastGpuSkinningDispatchCount;
            lastGpuSkinnedVertexCount += primitive.vertexCount;
        }
        skin.computedSlots[currentFrame] = true;
        skin.pendingSlots &= ~slotBit;
        return !skin.pendingSlots;
    });
    if (lastGpuSkinningDispatchCount) {
        const VkMemoryBarrier barrier{VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr,
                                      VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT};
        vkCmdPipelineBarrier(command, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
                             0, 1, &barrier, 0, nullptr, 0, nullptr);
        deviceContext.endDebugRegion(command);
    }
}

} // namespace novacore::render::detail
#endif
