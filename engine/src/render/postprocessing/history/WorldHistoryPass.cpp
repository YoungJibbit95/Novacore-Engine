#include "WorldHistoryPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../vulkan/pipelines/ShaderModule.hpp"
#include "../../vulkan/resources/CreateDeviceObject.hpp"
#include "../../vulkan/resources/VulkanMemoryType.hpp"
#include "novacore/core/Log.hpp"
#include <filesystem>

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
#endif

namespace novacore::render::detail {
namespace {
constexpr auto colorFormat = VK_FORMAT_R16G16B16A16_SFLOAT;
constexpr auto sampled = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
constexpr auto attachment = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
constexpr auto depthRead = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
constexpr auto depthAttachment = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
constexpr auto transferSrc = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
constexpr auto transferDst = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
constexpr auto compute = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
constexpr auto copy = VK_PIPELINE_STAGE_TRANSFER_BIT;
constexpr auto colorStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
constexpr auto depthStage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
constexpr auto depthAccess = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
constexpr auto colorAccess = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

VkImageMemoryBarrier transition(VkImage image, VkImageLayout before, VkImageLayout after,
                                VkAccessFlags src, VkAccessFlags dst, bool depth = false) {
    VkImageMemoryBarrier b{};
    b.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    b.image = image;
    b.subresourceRange = {static_cast<VkImageAspectFlags>(depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT), 0, 1, 0, 1};
    b.oldLayout = before;
    b.newLayout = after;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.srcAccessMask = src;
    b.dstAccessMask = dst;
    return b;
}

template<std::size_t N>
void synchronize(VkCommandBuffer cmd, VkPipelineStageFlags src, VkPipelineStageFlags dst,
                 const std::array<VkImageMemoryBarrier, N>& barriers) {
    vkCmdPipelineBarrier(cmd, src, dst, 0, 0, nullptr, 0, nullptr, static_cast<std::uint32_t>(N), barriers.data());
}
} // namespace

bool WorldHistoryPass::createImage(VulkanDeviceContext& context, Buffer& buffer, VkExtent2D extent) {
    const auto device = context.device();
    VkImageCreateInfo image{};
    image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image.imageType = VK_IMAGE_TYPE_2D;
    image.format = colorFormat;
    image.extent = {extent.width, extent.height, 1};
    image.mipLevels = image.arrayLayers = 1;
    image.samples = VK_SAMPLE_COUNT_1_BIT;
    image.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    VkImageFormatProperties support{};
    if (vkGetPhysicalDeviceImageFormatProperties(context.physicalDevice(), image.format, image.imageType,
            image.tiling, image.usage, 0, &support) != VK_SUCCESS || support.maxExtent.width < extent.width ||
        support.maxExtent.height < extent.height || !(support.sampleCounts & image.samples)) return false;
    if (createDeviceObject(device, image, buffer.image, vkCreateImage) != VK_SUCCESS) return false;
    VkMemoryRequirements requirements{};
    vkGetImageMemoryRequirements(device, buffer.image, &requirements);
    const auto memoryType = findVulkanMemoryType(context.physicalDevice(), requirements.memoryTypeBits,
                                                  VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (!memoryType) return false;
    VkMemoryAllocateInfo allocation{};
    allocation.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation.allocationSize = requirements.size;
    allocation.memoryTypeIndex = *memoryType;
    if (createDeviceObject(device, allocation, buffer.memory, vkAllocateMemory) != VK_SUCCESS ||
        vkBindImageMemory(device, buffer.image, buffer.memory, 0) != VK_SUCCESS) return false;
    VkImageViewCreateInfo view{};
    view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view.image = buffer.image;
    view.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view.format = colorFormat;
    view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    return createDeviceObject(device, view, buffer.view, vkCreateImageView) == VK_SUCCESS;
}

bool WorldHistoryPass::createBindings(VkDevice device, const VulkanRenderTargets& targets) {
    VkSamplerCreateInfo point{};
    point.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    point.addressModeU = point.addressModeV = point.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (createDeviceObject(device, point, point_, vkCreateSampler) != VK_SUCCESS) return false;
    constexpr auto sampler = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    constexpr auto storage = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
    std::array<VkDescriptorSetLayoutBinding, 4> slots{};
    for (std::uint32_t i = 0; i < slots.size(); ++i)
        slots[i] = {i, i == 3 ? storage : sampler, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr};
    VkDescriptorSetLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout.bindingCount = static_cast<std::uint32_t>(slots.size());
    layout.pBindings = slots.data();
    if (createDeviceObject(device, layout, binding_, vkCreateDescriptorSetLayout) != VK_SUCCESS) return false;
    const VkDescriptorPoolSize sizes[]{{sampler, 6}, {storage, 2}};
    VkDescriptorPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool.poolSizeCount = pool.maxSets = 2;
    pool.pPoolSizes = sizes;
    if (createDeviceObject(device, pool, pool_, vkCreateDescriptorPool) != VK_SUCCESS) return false;

    for (std::size_t i = 0; i < buffers_.size(); ++i) {
        VkDescriptorSetAllocateInfo alloc{};
        alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        alloc.descriptorPool = pool_;
        alloc.descriptorSetCount = 1;
        alloc.pSetLayouts = &binding_;
        if (vkAllocateDescriptorSets(device, &alloc, &buffers_[i].set) != VK_SUCCESS) return false;
        const VkDescriptorImageInfo images[]{
            {targets.hdrSampler(), targets.hdrView(), sampled},
            {point_, targets.sampledDepth(), depthRead},
            {targets.hdrSampler(), buffers_[1 - i].view, sampled},
            {VK_NULL_HANDLE, buffers_[i].view, VK_IMAGE_LAYOUT_GENERAL}};
        std::array<VkWriteDescriptorSet, 4> updates{};
        for (std::uint32_t j = 0; j < updates.size(); ++j) {
            auto& write = updates[j];
            write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            write.dstSet = buffers_[i].set;
            write.dstBinding = j;
            write.descriptorType = slots[j].descriptorType;
            write.descriptorCount = 1;
            write.pImageInfo = &images[j];
        }
        vkUpdateDescriptorSets(device, static_cast<std::uint32_t>(updates.size()), updates.data(), 0, nullptr);
    }
    return true;
}

bool WorldHistoryPass::create(VulkanDeviceContext& context, const VulkanRenderTargets& targets,
                              PipelineBuildCounters& counters) {
    std::uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice(), &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice(), &count, families.data());
    if (context.graphicsFamily() >= count || !(families[context.graphicsFamily()].queueFlags & VK_QUEUE_COMPUTE_BIT) ||
        !targets.sampledDepth() || !targets.occlusionResume()) return false;
    VkFormatProperties format{};
    vkGetPhysicalDeviceFormatProperties(context.physicalDevice(), colorFormat, &format);
    if (!(format.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT)) return false;
    const auto code = readBinaryFile(std::filesystem::path(NOVACORE_SHADER_BINARY_DIR) / "world_history.comp.spv");
    if (code.empty()) return false;
    const auto device = context.device();
    for (auto& buffer : buffers_) if (!createImage(context, buffer, targets.worldExtent())) return false;
    if (!createBindings(device, targets)) return false;
    VkPushConstantRange range{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(WorldHistoryParams)};
    VkPipelineLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout.setLayoutCount = layout.pushConstantRangeCount = 1;
    layout.pSetLayouts = &binding_;
    layout.pPushConstantRanges = &range;
    if (createDeviceObject(device, layout, layout_, vkCreatePipelineLayout) != VK_SUCCESS) return false;
    const auto module = createShaderModule(device, code);
    if (!module) return false;
    VkComputePipelineCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    info.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    info.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    info.stage.module = module;
    info.stage.pName = "main";
    info.layout = layout_;
    ++counters.attempts;
    const auto success = vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &info, nullptr, &pipeline_) == VK_SUCCESS;
    vkDestroyShaderModule(device, module, nullptr);
    if (success) ++counters.successes;
    else ++counters.failures;
    return success;
}

void WorldHistoryPass::prepare(VulkanDeviceContext& context, const VulkanRenderTargets& targets,
                               PipelineBuildCounters& counters, const RenderFrameInfo& frame) {
    enabled_ = temporal_ = false;
    if (!targets.linearHdr() || !wantsWorldHistory(frame)) {
        previous_.valid = false;
        return;
    }
    if (!attempted_) {
        if (!create(context, targets, counters)) {
            destroy(context.device());
            core::logWarning("render", "HDR screen effects unavailable, keeping current scene lighting");
        }
        attempted_ = true;
    }
    if (!pipeline_) return;
    const auto extent = targets.worldExtent();
    params_ = historyParams(frame, previous_, extent.width, extent.height, sequence_);
    temporal_ = frame.temporalResolve;
    current_ = {frame.camera3D, {params_.sampling[0], params_.sampling[1]}, temporal_};
    enabled_ = true;
}

Mat4 WorldHistoryPass::projection(Mat4 original) const {
    return temporal_ ? jitterProjection(original, current_.jitter) : original;
}

void WorldHistoryPass::record(VkCommandBuffer cmd, const VulkanRenderTargets& targets, VkRenderPassBeginInfo world) {
    if (!enabled_) return;
    vkCmdEndRenderPass(cmd);
    const auto index = sequence_ % 2;
    const auto& output = buffers_[index];
    const auto& prior = buffers_[1 - index];
    // Both history buffers finish sampled. The write destination must also
    // wait for the previous frame's read on the same graphics queue.
    if (!initialized_) {
        synchronize(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, compute, std::array{
            transition(prior.image, VK_IMAGE_LAYOUT_UNDEFINED, sampled, 0, VK_ACCESS_SHADER_READ_BIT)});
        initialized_ = true;
    }
    synchronize(cmd, colorStage | depthStage | compute | copy, compute, std::array{
        transition(targets.hdrImage(), attachment, sampled, colorAccess, VK_ACCESS_SHADER_READ_BIT),
        transition(targets.depth(), depthAttachment, depthRead, depthAccess, VK_ACCESS_SHADER_READ_BIT, true),
        transition(output.image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL,
                   VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_SHADER_WRITE_BIT)});
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline_);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, layout_, 0, 1, &output.set, 0, nullptr);
    vkCmdPushConstants(cmd, layout_, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(params_), &params_);
    const auto extent = world.renderArea.extent;
    vkCmdDispatch(cmd, (extent.width + 7) / 8, (extent.height + 7) / 8, 1);
    synchronize(cmd, compute, copy | depthStage, std::array{
        transition(targets.depth(), depthRead, depthAttachment, VK_ACCESS_SHADER_READ_BIT, depthAccess, true),
        transition(output.image, VK_IMAGE_LAYOUT_GENERAL, transferSrc, VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT),
        transition(targets.hdrImage(), sampled, transferDst, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_TRANSFER_WRITE_BIT)});
    VkImageCopy region{};
    region.srcSubresource = region.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    region.extent = {extent.width, extent.height, 1};
    vkCmdCopyImage(cmd, output.image, transferSrc, targets.hdrImage(), transferDst, 1, &region);
    synchronize(cmd, copy, compute | colorStage, std::array{
        transition(output.image, transferSrc, sampled, VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_SHADER_READ_BIT),
        transition(targets.hdrImage(), transferDst, attachment, VK_ACCESS_TRANSFER_WRITE_BIT, colorAccess)});
    world.clearValueCount = 0;
    world.pClearValues = nullptr;
    world.renderPass = targets.occlusionResume();
    vkCmdBeginRenderPass(cmd, &world, VK_SUBPASS_CONTENTS_INLINE);
    previous_ = current_;
    ++sequence_;
}

void WorldHistoryPass::report(RenderBackendFrameStats& stats) const {
    stats.temporalResolveActive = temporal_;
    stats.temporalHistoryValid = temporal_ && params_.sampling[2] > 0;
    stats.screenReflectionsActive = enabled_ && params_.lighting[0] > 0;
    stats.indirectLightingActive = enabled_ && params_.lighting[1] > 0;
}

void WorldHistoryPass::destroy(VkDevice device) {
    vkDestroyPipeline(device, pipeline_, nullptr);
    vkDestroyPipelineLayout(device, layout_, nullptr);
    vkDestroyDescriptorPool(device, pool_, nullptr);
    vkDestroyDescriptorSetLayout(device, binding_, nullptr);
    vkDestroySampler(device, point_, nullptr);
    for (auto& buffer : buffers_) {
        vkDestroyImageView(device, buffer.view, nullptr);
        vkDestroyImage(device, buffer.image, nullptr);
        vkFreeMemory(device, buffer.memory, nullptr);
        buffer = {};
    }
    pipeline_ = VK_NULL_HANDLE;
    layout_ = VK_NULL_HANDLE;
    pool_ = VK_NULL_HANDLE;
    binding_ = VK_NULL_HANDLE;
    point_ = VK_NULL_HANDLE;
    attempted_ = enabled_ = temporal_ = initialized_ = false;
    previous_ = {};
    sequence_ = 0;
}
} // namespace novacore::render::detail
#endif
