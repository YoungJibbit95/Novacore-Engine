#include "VulkanTransferCommands.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "VulkanTransferResult.hpp"
#include <cstdint>
#include <exception>
#include <limits>

namespace novacore::render::detail {

bool VulkanTransferCommands::ensure(VulkanDeviceContext& context, VkCommandPool pool) {
    if (context.deviceLost() || pool == VK_NULL_HANDLE) return false;
    if (command_ != VK_NULL_HANDLE && fence_ != VK_NULL_HANDLE) return pool_ == pool;
    VkCommandBufferAllocateInfo allocate{};
    allocate.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate.commandPool = pool;
    allocate.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocate.commandBufferCount = 1;
    VkCommandBuffer command = VK_NULL_HANDLE;
    if (!bufferOperationOk(context, vkAllocateCommandBuffers(context.device(), &allocate, &command),
                           "vkAllocateCommandBuffers(transfer)")) return false;
    VkFenceCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    VkFence fence = VK_NULL_HANDLE;
    if (!bufferOperationOk(context, vkCreateFence(context.device(), &info, nullptr, &fence),
                           "vkCreateFence(transfer)")) {
        vkFreeCommandBuffers(context.device(), pool, 1, &command);
        return false;
    }
    pool_ = pool;
    command_ = command;
    fence_ = fence;
    ++counters_.commandAllocations;
    return true;
}

bool VulkanTransferCommands::copy(VulkanDeviceContext& context, VkCommandPool pool,
    VkBuffer source, VkBuffer destination, VkDeviceSize size,
    VkPipelineStageFlags consumerStages, VkAccessFlags consumerAccess) {
    if (!size || source == VK_NULL_HANDLE || destination == VK_NULL_HANDLE ||
        !ensure(context, pool)) return false;

    // A previous invocation either established completion, rejected submission,
    // reported device loss, or terminated without unwinding.
    if (!bufferOperationOk(context, vkResetCommandBuffer(command_, 0), "vkResetCommandBuffer(transfer)")) return false;
    VkCommandBufferBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    if (!bufferOperationOk(context, vkBeginCommandBuffer(command_, &begin), "vkBeginCommandBuffer(transfer)")) return false;

    VkBufferCopy region{};
    region.size = size;
    vkCmdCopyBuffer(command_, source, destination, 1, &region);
    if (consumerStages && consumerAccess) {
        VkBufferMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier.dstAccessMask = consumerAccess;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.buffer = destination;
        barrier.size = size;
        vkCmdPipelineBarrier(command_, VK_PIPELINE_STAGE_TRANSFER_BIT, consumerStages,
                             0, 0, nullptr, 1, &barrier, 0, nullptr);
    }
    if (!bufferOperationOk(context, vkEndCommandBuffer(command_), "vkEndCommandBuffer(transfer)") ||
        !bufferOperationOk(context, vkResetFences(context.device(), 1, &fence_), "vkResetFences(transfer)")) return false;

    VkSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit.commandBufferCount = 1;
    submit.pCommandBuffers = &command_;
    const auto submitted = vkQueueSubmit(context.graphicsQueue(), 1, &submit, fence_);
    const auto submission = classifySubmission(submitted);
    if (submission == TransferSubmission::Accepted) ++counters_.submissions;
    else logTransferFailure("vkQueueSubmit(transfer)", submitted);

    int waitAttempt = 0;
    const auto outcome = resolveTransferSubmission(submission, [&]() noexcept {
        // Never wait indefinitely on the fence of an ambiguous submission.
        // After two unexpected fence results, idle is the conservative fallback.
        VkResult result;
        if (submission == TransferSubmission::Accepted && waitAttempt++ < 2) {
            ++counters_.fenceWaits;
            result = vkWaitForFences(context.device(), 1, &fence_, VK_TRUE,
                                     std::numeric_limits<std::uint64_t>::max());
            if (result != VK_SUCCESS) logTransferFailure("vkWaitForFences(transfer)", result);
        } else {
            ++counters_.queueIdleFallbacks;
            result = vkQueueWaitIdle(context.graphicsQueue());
            if (result != VK_SUCCESS) logTransferFailure("vkQueueWaitIdle(transfer recovery)", result);
        }
        return classifyWait(result);
    });
    if (!transferMayRetire(outcome)) {
        std::fputs("Fatal: buffer transfer completion unconfirmed; retaining resources and terminating.\n", stderr);
        std::terminate();
    }
    if (outcome == TransferOutcome::DeviceLost) context.markDeviceLost();
    return transferMayPublish(outcome);
}

void VulkanTransferCommands::destroy(VulkanDeviceContext& context) noexcept {
    if (command_ != VK_NULL_HANDLE) vkFreeCommandBuffers(context.device(), pool_, 1, &command_);
    if (fence_ != VK_NULL_HANDLE) vkDestroyFence(context.device(), fence_, nullptr);
    command_ = VK_NULL_HANDLE;
    fence_ = VK_NULL_HANDLE;
    pool_ = VK_NULL_HANDLE;
    counters_ = {};
}
} // namespace novacore::render::detail
#endif
