#include "GpuWorldBoxes.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "WorldBoxBatch.hpp"
#include "../../VulkanShaderInterfaces.hpp"
#include "../../pipelines/VulkanPipelineBuilders.hpp"
#include "../../resources/VulkanTransferResult.hpp"
#include "../../pipelines/ShaderModule.hpp"
#include "../shadows/VulkanDirectionalShadowMap.hpp"
#include "../../materials/VulkanMaterialTextures.hpp"
#include "novacore/core/Log.hpp"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <vector>

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
#endif

namespace novacore::render::detail {
namespace {
constexpr VkDeviceSize boxBytes = kWorldBoxCapacity * sizeof(WorldBoxInstance);
constexpr auto maxGroups = worldBoxGroupCount(kWorldBoxCapacity);
constexpr VkDeviceSize commandBytes = maxGroups * sizeof(VkDrawIndirectCommand);
static_assert(sizeof(VkDrawIndirectCommand) == 16);

bool supported(const VulkanDeviceContext& context) {
    const auto physical = context.physicalDevice();
    std::uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, families.data());
    if (context.graphicsFamily() >= count ||
        !(families[context.graphicsFamily()].queueFlags & VK_QUEUE_COMPUTE_BIT)) return false;
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physical, &properties);
    const auto& limits = properties.limits;
    return limits.maxStorageBufferRange >= boxBytes && limits.maxPerStageDescriptorStorageBuffers >= 3 &&
        limits.maxDescriptorSetStorageBuffers >= 3 && limits.maxComputeWorkGroupCount[0] >= maxGroups &&
        limits.maxComputeWorkGroupInvocations >= kWorldBoxGroupSize &&
        limits.maxComputeWorkGroupSize[0] >= kWorldBoxGroupSize &&
        limits.maxPushConstantsSize >= sizeof(WorldBoxCullConstants);
}
} // namespace

bool GpuWorldBoxes::createBuffers(VulkanDeviceContext& context, FrameBuffers& buffers) {
    const auto device = context.device();
    constexpr auto storage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    constexpr auto host = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    constexpr auto local = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    if (!createGpuBuffer(context, boxBytes, storage, host, buffers.candidates) ||
        !createGpuBuffer(context, boxBytes, storage | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, local, buffers.visible) ||
        !createGpuBuffer(context, commandBytes, storage | VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT, local, buffers.indirect))
        return false;
    void* mapping = nullptr;
    if (!bufferOperationOk(context, vkMapMemory(device, buffers.candidates.memory, 0, boxBytes, 0, &mapping),
                           "vkMapMemory(world boxes)")) return false;
    buffers.candidates.persistentMapping = mapping;

    VkDescriptorSetAllocateInfo alloc{};
    alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    alloc.descriptorPool = pool_;
    alloc.descriptorSetCount = 1;
    alloc.pSetLayouts = &setLayout_;
    if (!bufferOperationOk(context, vkAllocateDescriptorSets(device, &alloc, &buffers.set),
                           "vkAllocateDescriptorSets(world boxes)")) return false;
    const VkDescriptorBufferInfo descriptors[]{
        {buffers.candidates.buffer, 0, boxBytes},
        {buffers.visible.buffer, 0, boxBytes},
        {buffers.indirect.buffer, 0, commandBytes}};
    std::array<VkWriteDescriptorSet, 3> writes{};
    for (std::uint32_t i = 0; i < writes.size(); ++i) {
        writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        writes[i].dstSet = buffers.set;
        writes[i].dstBinding = i;
        writes[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        writes[i].descriptorCount = 1;
        writes[i].pBufferInfo = &descriptors[i];
    }
    vkUpdateDescriptorSets(device, static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
    return true;
}

bool GpuWorldBoxes::create(VulkanDeviceContext& context) {
    if (!supported(context)) return false;
    const auto device = context.device();
    std::array<VkDescriptorSetLayoutBinding, 3> bindings{};
    for (std::uint32_t i = 0; i < bindings.size(); ++i) {
        bindings[i] = {i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr};
    }
    VkDescriptorSetLayoutCreateInfo descriptors{};
    descriptors.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    descriptors.bindingCount = static_cast<std::uint32_t>(bindings.size());
    descriptors.pBindings = bindings.data();
    if (!bufferOperationOk(context, vkCreateDescriptorSetLayout(device, &descriptors, nullptr, &setLayout_),
                           "vkCreateDescriptorSetLayout(world boxes)")) return false;

    constexpr VkPushConstantRange range{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(WorldBoxCullConstants)};
    VkPipelineLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout.setLayoutCount = 1;
    layout.pSetLayouts = &setLayout_;
    layout.pushConstantRangeCount = 1;
    layout.pPushConstantRanges = &range;
    if (!bufferOperationOk(context, vkCreatePipelineLayout(device, &layout, nullptr, &computeLayout_),
                           "vkCreatePipelineLayout(world boxes)")) return false;

    const auto path = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR) / "world_box_cull.comp.spv";
    const auto shader = createShaderModule(device, readBinaryFile(path));
    if (!shader) return false;
    VkComputePipelineCreateInfo pipeline{};
    pipeline.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    pipeline.layout = computeLayout_;
    pipeline.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    pipeline.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    pipeline.stage.module = shader;
    pipeline.stage.pName = "main";
    const auto result = vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &pipeline, nullptr, &compute_);
    vkDestroyShaderModule(device, shader, nullptr);
    if (!bufferOperationOk(context, result, "vkCreateComputePipelines(world boxes)")) return false;

    constexpr VkDescriptorPoolSize size{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, kDynamicMeshFrameCount * 3};
    VkDescriptorPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool.maxSets = kDynamicMeshFrameCount;
    pool.poolSizeCount = 1;
    pool.pPoolSizes = &size;
    if (!bufferOperationOk(context, vkCreateDescriptorPool(device, &pool, nullptr, &pool_),
                           "vkCreateDescriptorPool(world boxes)")) return false;
    for (auto& buffers : frames_) {
        if (!createBuffers(context, buffers)) return false;
    }
    return true;
}

bool GpuWorldBoxes::dispatch(VulkanDeviceContext& context, PipelineBuildTarget build, VkCommandBuffer command,
        std::uint32_t slot, const RenderFrameInfo& frame, const Mat4& viewProjection,
        const VulkanMaterialTextures& textures, const VulkanDirectionalShadowMap* shadows) {
    const auto groups = worldBoxGroupCount(frame.worldBoxes.size());
    if (!groups || slot >= frames_.size() || context.deviceLost()) return false;
    if (!attempted_) {
        if (!create(context)) {
            destroy(context);
            core::logWarning("render", "GPU world box culling unavailable, retaining direct draws");
        }
        attempted_ = true;
    }
    if (!compute_) return false;
    auto& graphics = shadows ? shadowed_ : lit_;
    if (!graphics.attempted) {
        graphics.attempted = true;
        const std::array layouts{shadows ? shadows->receiverLayout() : textures.emptyLayout(), textures.frameLayout()};
        if (!createWorldBoxPipeline(build, shadows != nullptr, layouts, graphics.layout, graphics.pipeline, true)) {
            graphics.pipeline = VK_NULL_HANDLE;
            graphics.layout = VK_NULL_HANDLE;
        }
    }
    if (!graphics.pipeline) return false;

    const auto& buffers = frames_[slot];
    auto* out = static_cast<std::byte*>(buffers.candidates.persistentMapping);
    for (const auto& box : frame.worldBoxes) {
        const auto instance = worldBoxInstance(box);
        std::memcpy(out, &instance, sizeof(instance));
        out += sizeof(instance);
    }
    const auto constants = worldBoxCullConstants(viewProjection,
        static_cast<std::uint32_t>(frame.worldBoxes.size()), frame.worldBoxFrustumCulling);
    vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_COMPUTE, compute_);
    vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_COMPUTE, computeLayout_, 0, 1, &buffers.set, 0, nullptr);
    vkCmdPushConstants(command, computeLayout_, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(constants), &constants);
    vkCmdDispatch(command, groups, 1, 1);
    VkMemoryBarrier ready{};
    ready.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    ready.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
    ready.dstAccessMask = VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_INDIRECT_COMMAND_READ_BIT;
    vkCmdPipelineBarrier(command, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
        VK_PIPELINE_STAGE_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT, 0,
        1, &ready, 0, nullptr, 0, nullptr);
    return true;
}

std::size_t GpuWorldBoxes::draw(VkCommandBuffer command, std::uint32_t slot, const RenderFrameInfo& frame,
        const Mat4& viewProjection, const VulkanMaterialTextures& textures,
        const VulkanDirectionalShadowMap* shadows) const {
    const auto& graphics = shadows ? shadowed_ : lit_;
    const auto& buffers = frames_[slot];
    vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_GRAPHICS, graphics.pipeline);
    textures.bindFrame(command, graphics.layout, slot, RenderMeshLayer::World);
    if (shadows) shadows->bindReceiver(command, graphics.layout, slot, true);
    const auto sun = normalizedRenderDirection(frame.lighting.sunDirection);
    const WorldBoxPushConstants constants{viewProjection.value, {}, {}, {},
        {sun.x, sun.y, sun.z, std::clamp(frame.lighting.ambientIntensity, 0.02F, 0.95F)}};
    vkCmdPushConstants(command, graphics.layout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0, sizeof(constants), &constants);
    const auto groups = worldBoxGroupCount(frame.worldBoxes.size());
    for (std::uint32_t i = 0; i < groups; ++i) {
        const VkDeviceSize offset = sizeof(WorldBoxInstance) * kWorldBoxGroupSize * i;
        vkCmdBindVertexBuffers(command, 0, 1, &buffers.visible.buffer, &offset);
        vkCmdDrawIndirect(command, buffers.indirect.buffer, sizeof(VkDrawIndirectCommand) * i,
                          1, sizeof(VkDrawIndirectCommand));
    }
    return groups;
}

void GpuWorldBoxes::destroy(VulkanDeviceContext& context) {
    const auto device = context.device();
    for (auto* graphics : {&lit_, &shadowed_}) {
        if (graphics->pipeline) vkDestroyPipeline(device, graphics->pipeline, nullptr);
        if (graphics->layout) vkDestroyPipelineLayout(device, graphics->layout, nullptr);
        *graphics = {};
    }
    if (compute_) vkDestroyPipeline(device, compute_, nullptr);
    if (computeLayout_) vkDestroyPipelineLayout(device, computeLayout_, nullptr);
    if (pool_) vkDestroyDescriptorPool(device, pool_, nullptr);
    if (setLayout_) vkDestroyDescriptorSetLayout(device, setLayout_, nullptr);
    for (auto& buffers : frames_) {
        destroyGpuBuffer(context, buffers.indirect);
        destroyGpuBuffer(context, buffers.visible);
        destroyGpuBuffer(context, buffers.candidates);
        buffers.set = VK_NULL_HANDLE;
    }
    compute_ = VK_NULL_HANDLE;
    computeLayout_ = VK_NULL_HANDLE;
    pool_ = VK_NULL_HANDLE;
    setLayout_ = VK_NULL_HANDLE;
    attempted_ = false;
}

} // namespace novacore::render::detail
#endif
