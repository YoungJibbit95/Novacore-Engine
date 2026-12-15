#include "GpuMeshDraws.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../resources/CreateDeviceObject.hpp"
#include "../../resources/VulkanTransferResult.hpp"
#include "../../../ShaderModule.hpp"
#include "novacore/core/Log.hpp"

#include <cstring>
#include <filesystem>
#include <vector>

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
#endif

namespace novacore::render::detail {
namespace {
constexpr VkDeviceSize candidateBytes = sizeof(MeshCullHeader) + kMeshCommandCapacity * sizeof(MeshCullCandidate);
constexpr VkDeviceSize commandBytes = kMeshCommandCapacity * sizeof(VkDrawIndexedIndirectCommand);
constexpr VkDeviceSize diagnosticBytes = kMeshCommandCapacity * sizeof(std::uint32_t);
static_assert(sizeof(VkDrawIndexedIndirectCommand) == 20 && sizeof(VkDispatchIndirectCommand) == 12);

std::uint32_t supportedDrawCount(const VulkanDeviceContext& context) {
    const auto physical = context.physicalDevice();
    VkPhysicalDeviceFeatures features{};
    vkGetPhysicalDeviceFeatures(physical, &features);
    // Dynamic color draws use firstInstance = 1 for history rejection.
    if (!features.drawIndirectFirstInstance) return 0;
    std::uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, families.data());
    if (context.graphicsFamily() >= count ||
        !(families[context.graphicsFamily()].queueFlags & VK_QUEUE_COMPUTE_BIT)) return 0;
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physical, &properties);
    const auto& limits = properties.limits;
    if (limits.maxStorageBufferRange < candidateBytes || limits.maxPerStageDescriptorStorageBuffers < 3 ||
        limits.maxDescriptorSetStorageBuffers < 3 || limits.maxComputeWorkGroupInvocations < kMeshCullGroupSize ||
        limits.maxComputeWorkGroupSize[0] < kMeshCullGroupSize ||
        limits.maxComputeWorkGroupCount[0] < meshCullHeader(kMeshCommandCapacity).x) return 0;
    return features.multiDrawIndirect ? limits.maxDrawIndirectCount : 1U;
}
} // namespace

bool GpuMeshDraws::createBuffers(VulkanDeviceContext& context, Frame& frame) {
    const auto device = context.device();
    constexpr auto storage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    constexpr auto indirect = storage | VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT;
    constexpr auto host = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    if (!createGpuBuffer(context, candidateBytes, indirect, host, frame.candidates) ||
        !createGpuBuffer(context, commandBytes, indirect, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, frame.commands) ||
        (!createGpuBuffer(context, diagnosticBytes, storage, host | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, frame.diagnostics) &&
         !createGpuBuffer(context, diagnosticBytes, storage, host, frame.diagnostics))) return false;
    for (auto* buffer : {&frame.candidates, &frame.diagnostics}) {
        void* mapping = nullptr;
        if (!bufferOperationOk(context, vkMapMemory(device, buffer->memory, 0, buffer->size, 0, &mapping),
                               "vkMapMemory(mesh culling)")) return false;
        buffer->persistentMapping = mapping;
    }

    VkDescriptorSetAllocateInfo alloc{};
    alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    alloc.descriptorPool = pool_;
    alloc.descriptorSetCount = 1;
    alloc.pSetLayouts = &setLayout_;
    if (!bufferOperationOk(context, vkAllocateDescriptorSets(device, &alloc, &frame.set),
                           "vkAllocateDescriptorSets(mesh culling)")) return false;
    const VkDescriptorBufferInfo descriptors[]{
        {frame.candidates.buffer, 0, candidateBytes},
        {frame.commands.buffer, 0, commandBytes},
        {frame.diagnostics.buffer, 0, diagnosticBytes}};
    std::array<VkWriteDescriptorSet, 3> writes{};
    for (std::uint32_t i = 0; i < writes.size(); ++i) {
        writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        writes[i].dstSet = frame.set;
        writes[i].dstBinding = i;
        writes[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        writes[i].descriptorCount = 1;
        writes[i].pBufferInfo = &descriptors[i];
    }
    vkUpdateDescriptorSets(device, static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
    return true;
}

bool GpuMeshDraws::create(VulkanDeviceContext& context) {
    maxDrawCount_ = supportedDrawCount(context);
    if (!maxDrawCount_) return false;
    const auto device = context.device();
    std::array<VkDescriptorSetLayoutBinding, 3> bindings{};
    for (std::uint32_t i = 0; i < bindings.size(); ++i) {
        bindings[i] = {i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr};
    }
    VkDescriptorSetLayoutCreateInfo descriptors{};
    descriptors.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    descriptors.bindingCount = static_cast<std::uint32_t>(bindings.size());
    descriptors.pBindings = bindings.data();
    if (!bufferOperationOk(context, createDeviceObject(device, descriptors, setLayout_, vkCreateDescriptorSetLayout),
                           "vkCreateDescriptorSetLayout(mesh culling)")) return false;

    constexpr VkPushConstantRange range{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(std::uint32_t)};
    VkPipelineLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout.setLayoutCount = 1;
    layout.pSetLayouts = &setLayout_;
    layout.pushConstantRangeCount = 1;
    layout.pPushConstantRanges = &range;
    if (!bufferOperationOk(context, createDeviceObject(device, layout, layout_, vkCreatePipelineLayout),
                           "vkCreatePipelineLayout(mesh culling)")) return false;

    const auto path = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR) / "mesh_cull.comp.spv";
    const auto shader = createShaderModule(device, readBinaryFile(path));
    if (!shader) return false;
    VkComputePipelineCreateInfo pipeline{};
    pipeline.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    pipeline.layout = layout_;
    pipeline.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    pipeline.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    pipeline.stage.module = shader;
    pipeline.stage.pName = "main";
    const auto result = vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &pipeline, nullptr, &compute_);
    vkDestroyShaderModule(device, shader, nullptr);
    if (!bufferOperationOk(context, result, "vkCreateComputePipelines(mesh culling)")) return false;

    constexpr VkDescriptorPoolSize size{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, kDynamicMeshFrameCount * 3};
    VkDescriptorPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool.maxSets = kDynamicMeshFrameCount;
    pool.poolSizeCount = 1;
    pool.pPoolSizes = &size;
    if (!bufferOperationOk(context, createDeviceObject(device, pool, pool_, vkCreateDescriptorPool),
                           "vkCreateDescriptorPool(mesh culling)")) return false;
    for (auto& frame : frames_) {
        if (!createBuffers(context, frame)) return false;
    }
    return true;
}

bool GpuMeshDraws::begin(VulkanDeviceContext& context, VkCommandBuffer command, std::uint32_t slot, bool profile) {
    if (context.deviceLost() || slot >= frames_.size()) return false;
    if (!attempted_) {
        if (!create(context)) {
            destroy(context);
            core::logWarning("render", "GPU mesh culling unavailable, retaining direct draws");
        }
        attempted_ = true;
    }
    if (!compute_) return false;
    active_ = &frames_[slot];
    count_ = 0;
    profile_ = profile;
    const std::uint32_t settings = profile ? 1U : 0U;
    vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_COMPUTE, compute_);
    vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_COMPUTE, layout_, 0, 1, &active_->set, 0, nullptr);
    vkCmdPushConstants(command, layout_, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(settings), &settings);
    vkCmdDispatchIndirect(command, active_->candidates.buffer, 0);

    VkMemoryBarrier ready{};
    ready.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    ready.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
    ready.dstAccessMask = VK_ACCESS_INDIRECT_COMMAND_READ_BIT;
    VkPipelineStageFlags stages = VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT;
    if (profile) {
        ready.dstAccessMask |= VK_ACCESS_HOST_READ_BIT;
        stages |= VK_PIPELINE_STAGE_HOST_BIT;
    }
    vkCmdPipelineBarrier(command, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, stages, 0, 1, &ready, 0, nullptr, 0, nullptr);
    return true;
}

MeshIndirectSpan GpuMeshDraws::append(const Mat4& clip, const CameraBounds& bounds, std::uint32_t indexCount,
        std::span<const BoundedMeshIndexRange> ranges, std::uint32_t firstInstance) {
    const auto size = ranges.empty() ? 1U : ranges.size();
    if (!active_ || size > maxDrawCount_ || !meshBatchFits(count_, size)) return {};
    const MeshIndirectSpan span{active_->commands.buffer, sizeof(VkDrawIndexedIndirectCommand) * count_,
                                static_cast<std::uint32_t>(size)};
    auto* out = static_cast<std::byte*>(active_->candidates.persistentMapping)
        + sizeof(MeshCullHeader) + sizeof(MeshCullCandidate) * count_;
    if (ranges.empty()) {
        const auto candidate = meshCullCandidate(clip, bounds, {0, indexCount}, firstInstance);
        std::memcpy(out, &candidate, sizeof(candidate));
    } else {
        for (const auto& range : ranges) {
            const auto candidate = meshCullCandidate(clip, range.bounds, range.indices, firstInstance);
            std::memcpy(out, &candidate, sizeof(candidate));
            out += sizeof(candidate);
        }
    }
    count_ += span.count;
    return span;
}

void GpuMeshDraws::finish() {
    // All writes target the coherent, fence-retired slot, before vkQueueSubmit.
    // Zero candidates dispatch zero workgroups, including after a busy frame.
    const auto header = meshCullHeader(count_);
    std::memcpy(active_->candidates.persistentMapping, &header, sizeof(header));
    active_->profiledCount = profile_ ? count_ : 0;
    active_ = nullptr;
}

void GpuMeshDraws::submitted(std::uint32_t slot, std::uint64_t submittedFrame) {
    auto& frame = frames_[slot];
    if (frame.profiledCount) frame.submittedFrame = submittedFrame;
}

void GpuMeshDraws::retire(std::uint32_t slot) {
    latest_ = {};
    auto& frame = frames_[slot];
    if (frame.submittedFrame) {
        latest_ = {frame.submittedFrame, 0, 0};
        const auto* counts = static_cast<const std::byte*>(frame.diagnostics.persistentMapping);
        for (std::uint32_t i = 0; i < frame.profiledCount; ++i) {
            std::uint32_t rejected;
            std::memcpy(&rejected, counts + sizeof(rejected) * i, sizeof(rejected));
            latest_.rejectedDraws += rejected != 0;
            latest_.rejectedIndices += rejected;
        }
    }
    frame.profiledCount = 0;
    frame.submittedFrame = 0;
}

void GpuMeshDraws::destroy(VulkanDeviceContext& context) {
    const auto device = context.device();
    if (compute_) vkDestroyPipeline(device, compute_, nullptr);
    if (layout_) vkDestroyPipelineLayout(device, layout_, nullptr);
    if (pool_) vkDestroyDescriptorPool(device, pool_, nullptr);
    if (setLayout_) vkDestroyDescriptorSetLayout(device, setLayout_, nullptr);
    for (auto& frame : frames_) {
        destroyGpuBuffer(context, frame.diagnostics);
        destroyGpuBuffer(context, frame.commands);
        destroyGpuBuffer(context, frame.candidates);
        frame = {};
    }
    compute_ = VK_NULL_HANDLE;
    layout_ = VK_NULL_HANDLE;
    pool_ = VK_NULL_HANDLE;
    setLayout_ = VK_NULL_HANDLE;
    attempted_ = false;
    active_ = nullptr;
    latest_ = {};
}

} // namespace novacore::render::detail
#endif
