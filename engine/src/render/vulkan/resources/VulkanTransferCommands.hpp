#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include <vulkan/vulkan.h>
#include <cstdint>

namespace novacore::render::detail {
class VulkanDeviceContext;

struct TransferCommandCounters final {
    std::uint64_t commandAllocations = 0;
    std::uint64_t submissions = 0;
    std::uint64_t fenceWaits = 0;
    std::uint64_t queueIdleFallbacks = 0;
};

// One reusable command/fence, borrowed RESET_COMMAND_BUFFER pool and graphics
// queue. All methods run on the renderer's exclusive submission thread.
// copy() returns only after safe retirement; destroy() precedes pool teardown.
class VulkanTransferCommands final {
public:
    VulkanTransferCommands() = default;
    VulkanTransferCommands(const VulkanTransferCommands&) = delete;
    VulkanTransferCommands& operator=(const VulkanTransferCommands&) = delete;
    [[nodiscard]] bool copy(VulkanDeviceContext& context, VkCommandPool pool,
        VkBuffer source, VkBuffer destination, VkDeviceSize size,
        VkPipelineStageFlags consumerStages, VkAccessFlags consumerAccess);
    void destroy(VulkanDeviceContext& context) noexcept;
    [[nodiscard]] TransferCommandCounters counters() const noexcept { return counters_; }

private:
    [[nodiscard]] bool ensure(VulkanDeviceContext& context, VkCommandPool pool);
    VkCommandPool pool_ = VK_NULL_HANDLE;
    VkCommandBuffer command_ = VK_NULL_HANDLE;
    VkFence fence_ = VK_NULL_HANDLE;
    TransferCommandCounters counters_{};
};

} // namespace novacore::render::detail
#endif
