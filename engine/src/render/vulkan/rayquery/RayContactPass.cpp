#include "RayContactPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../pipelines/ShaderModule.hpp"
#include "../resources/CreateDeviceObject.hpp"
#include "../resources/VulkanMemoryType.hpp"
#include "novacore/core/Log.hpp"

#include <cmath>
#include <filesystem>
#include <utility>
#include <vector>

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
#endif

namespace novacore::render::detail {
namespace {
constexpr auto format = VK_FORMAT_R32_SFLOAT;
constexpr auto general = VK_IMAGE_LAYOUT_GENERAL;
constexpr auto compute = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
constexpr auto sampled = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
constexpr auto storage = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
constexpr auto acceleration = VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR;
constexpr VkImageSubresourceRange range{VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};

// Reuse on the same queue, including across command buffers. A discarded
// destination must still wait for the previous frame's filter/history reads.
VkImageMemoryBarrier barrier(VkImage image, bool discard) {
    VkImageMemoryBarrier b{};
    b.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    b.srcAccessMask = discard ? VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT : VK_ACCESS_SHADER_WRITE_BIT;
    b.dstAccessMask = discard ? VK_ACCESS_SHADER_WRITE_BIT : VK_ACCESS_SHADER_READ_BIT;
    b.oldLayout = discard ? VK_IMAGE_LAYOUT_UNDEFINED : general;
    b.newLayout = general;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = image;
    b.subresourceRange = range;
    return b;
}
} // namespace

bool RayContactPass::ensure(VulkanDeviceContext& context, const VulkanRenderTargets& targets,
                            PipelineBuildCounters& counters) {
    if (!context.rayQueriesEnabled()) return false;
    if (attempted_) return filter_ != VK_NULL_HANDLE;
    if (!create(context, targets, counters)) {
        destroy(context.device());
        core::logWarning("render", "Ray contact images or shaders unavailable, keeping raster contacts");
    }
    attempted_ = true;
    return filter_ != VK_NULL_HANDLE;
}

bool RayContactPass::createImage(VulkanDeviceContext& context, Image& dest) {
    const auto device = context.device();
    VkImageCreateInfo image{};
    image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image.imageType = VK_IMAGE_TYPE_2D;
    image.format = format;
    image.extent = {extent_.width, extent_.height, 1};
    image.mipLevels = image.arrayLayers = 1;
    image.samples = VK_SAMPLE_COUNT_1_BIT;
    image.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    if (createDeviceObject(device, image, dest.handle, vkCreateImage) != VK_SUCCESS) return false;
    VkMemoryRequirements requirements{};
    vkGetImageMemoryRequirements(device, dest.handle, &requirements);
    auto type = findVulkanMemoryType(context.physicalDevice(), requirements.memoryTypeBits,
                                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (!type) return false;
    VkMemoryAllocateInfo allocation{};
    allocation.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation.memoryTypeIndex = *type;
    allocation.allocationSize = requirements.size;
    if (createDeviceObject(device, allocation, dest.memory, vkAllocateMemory) != VK_SUCCESS ||
        vkBindImageMemory(device, dest.handle, dest.memory, 0) != VK_SUCCESS) return false;
    imageBytes_ += requirements.size;
    VkImageViewCreateInfo view{};
    view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view.image = dest.handle;
    view.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view.format = format;
    view.subresourceRange = range;
    return createDeviceObject(device, view, dest.view, vkCreateImageView) == VK_SUCCESS;
}

bool RayContactPass::createProgram(VkDevice device, PipelineBuildCounters& counters,
                                  const char* file, VkPipeline& target) {
    const auto code = readBinaryFile(std::filesystem::path(NOVACORE_SHADER_BINARY_DIR) / file);
    if (code.empty()) return false;
    const auto module = createShaderModule(device, code);
    if (!module) return false;
    VkComputePipelineCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    info.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    info.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    info.stage.module = module;
    info.stage.pName = "main";
    info.layout = pipelineLayout_;
    ++counters.attempts;
    VkPipeline pipeline{};
    const auto result = vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &info, nullptr, &pipeline);
    vkDestroyShaderModule(device, module, nullptr);
    if (result != VK_SUCCESS) {
        ++counters.failures;
        return false;
    }
    target = pipeline;
    ++counters.successes;
    return true;
}

bool RayContactPass::create(VulkanDeviceContext& context, const VulkanRenderTargets& targets,
                            PipelineBuildCounters& counters) {
    extent_ = targets.worldExtent();
    VkImageFormatProperties support{};
    if (!extent_.width || !extent_.height || !targets.sampledDepth() || !targets.hdrView() ||
        vkGetPhysicalDeviceImageFormatProperties(context.physicalDevice(), format, VK_IMAGE_TYPE_2D,
            VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT, 0, &support) != VK_SUCCESS ||
        extent_.width > support.maxExtent.width || extent_.height > support.maxExtent.height) return false;
    const auto device = context.device();
    if (!createImage(context, raw_) || !createImage(context, filtered_)) return false;
    VkSamplerCreateInfo point{};
    point.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    point.addressModeU = point.addressModeV = point.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (createDeviceObject(device, point, point_, vkCreateSampler) != VK_SUCCESS) return false;

    const std::array types{sampled, sampled, acceleration, storage, storage};
    std::array<VkDescriptorSetLayoutBinding, types.size()> bindings{};
    for (std::uint32_t i = 0; i < bindings.size(); ++i)
        bindings[i] = {i, types[i], 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr};
    VkDescriptorSetLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout.bindingCount = static_cast<std::uint32_t>(bindings.size());
    layout.pBindings = bindings.data();
    if (createDeviceObject(device, layout, layout_, vkCreateDescriptorSetLayout) != VK_SUCCESS) return false;
    layout.bindingCount = 1;
    if (createDeviceObject(device, layout, receiverLayout_, vkCreateDescriptorSetLayout) != VK_SUCCESS) return false;

    constexpr auto count = kDynamicMeshFrameCount;
    const VkDescriptorPoolSize sizes[]{{sampled, 2 * count + 1}, {storage, 2 * count}, {acceleration, count}};
    VkDescriptorPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool.poolSizeCount = 3;
    pool.maxSets = count + 1;
    pool.pPoolSizes = sizes;
    if (createDeviceObject(device, pool, pool_, vkCreateDescriptorPool) != VK_SUCCESS) return false;
    const VkDescriptorImageInfo images[]{
        {point_, targets.hdrView(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
        {point_, targets.sampledDepth(), VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL},
        {}, {VK_NULL_HANDLE, raw_.view, general}, {VK_NULL_HANDLE, filtered_.view, general},
        {point_, filtered_.view, general}};
    VkDescriptorSetAllocateInfo alloc{};
    alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    alloc.descriptorPool = pool_;
    alloc.descriptorSetCount = 1;
    for (std::uint32_t i = 0; i <= count; ++i) {
        auto& set = i == count ? receiver_ : sets_[i];
        alloc.pSetLayouts = i == count ? &receiverLayout_ : &layout_;
        if (vkAllocateDescriptorSets(device, &alloc, &set) != VK_SUCCESS) return false;
        for (std::uint32_t j = 0; j < (i == count ? 1U : types.size()); ++j) {
            if (types[j] == acceleration) continue; // Updated only on a retired slot.
            VkWriteDescriptorSet write{};
            write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            write.dstSet = set;
            write.dstBinding = j;
            write.descriptorCount = 1;
            write.descriptorType = types[j];
            write.pImageInfo = &images[i == count ? 5 : j];
            vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
        }
    }

    VkPushConstantRange constants{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(Parameters)};
    VkPipelineLayoutCreateInfo pipe{};
    pipe.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipe.setLayoutCount = 1;
    pipe.pSetLayouts = &layout_;
    pipe.pushConstantRangeCount = 1;
    pipe.pPushConstantRanges = &constants;
    if (createDeviceObject(device, pipe, pipelineLayout_, vkCreatePipelineLayout) != VK_SUCCESS ||
        !createProgram(device, counters, "ray_contact.comp.spv", trace_) ||
        !createProgram(device, counters, "ray_contact_filter.comp.spv", filter_)) return false;
    createTimers(context);
    return true;
}

bool RayContactPass::prepare(VulkanDeviceContext& context, const RenderFrameInfo& frame,
    const GpuMeshResourceMap& meshes, std::uint32_t slot, std::array<float, 2> jitter, unsigned quality) {
    const auto& camera = frame.camera3D;
    auto sun = frame.lighting.sunDirection;
    const float length = sun.lengthSquared();
    if (!filter_ || slot >= sets_.size() || !(length > 1e-8F) || !std::isfinite(length) ||
        !std::isfinite(camera.position.lengthSquared())) return false;
    sun = sun * (1.F / std::sqrt(length));
    const auto basis = cameraFrame(camera);
    const auto p = cameraProjection(camera, extent_.width, extent_.height);
    const auto pack = [](math::Vec3 v) -> std::array<float, 4> { return {v.x, v.y, v.z, 0}; };
    params_ = {pack(camera.position), pack(basis.right), pack(basis.up * -1.F), pack(basis.forward),
               {p.horizontalRayScale, p.verticalRayScale, p.nearPlane, p.farPlane},
               {jitter[0], jitter[1], quality == 2 ? 1.4F : 0.8F, static_cast<float>(quality)}, pack(sun)};
    if (!scene_.prepare(context, frame, meshes, slot)) return false;
    const auto tlas = scene_.tlas(slot);
    VkWriteDescriptorSetAccelerationStructureKHR as{};
    as.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR;
    as.accelerationStructureCount = 1;
    as.pAccelerationStructures = &tlas;
    VkWriteDescriptorSet write{};
    write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    write.pNext = &as;
    write.dstSet = sets_[slot];
    write.dstBinding = 2;
    write.descriptorCount = 1;
    write.descriptorType = acceleration;
    vkUpdateDescriptorSets(context.device(), 1, &write, 0, nullptr);
    active_ = true;
    return true;
}

void RayContactPass::createTimers(VulkanDeviceContext& context) {
    std::uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice(), &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice(), &count, families.data());
    if (context.graphicsFamily() >= count) return;
    const auto bits = families[context.graphicsFamily()].timestampValidBits;
    if (!bits) return;
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(context.physicalDevice(), &properties);
    timestampMask_ = bits == 64 ? ~std::uint64_t{} : (std::uint64_t{1} << bits) - 1;
    msPerTick_ = static_cast<double>(properties.limits.timestampPeriod) / 1'000'000.0;
    VkQueryPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
    pool.queryType = VK_QUERY_TYPE_TIMESTAMP;
    pool.queryCount = Count * kDynamicMeshFrameCount;
    // Timestamp support is optional. Do not lose the effect if this fails.
    (void)createDeviceObject(context.device(), pool, queries_, vkCreateQueryPool);
}

void RayContactPass::record(VkCommandBuffer cmd, std::uint32_t slot) {
    const auto first = Count * slot;
    const auto stamp = [&](Stamp index) {
        if (queries_) vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, queries_, first + index);
    };
    if (queries_) vkCmdResetQueryPool(cmd, queries_, first, Count);
    stamp(Start);
    scene_.recordBlas(cmd, slot);
    stamp(AfterBlas);
    scene_.recordTlas(cmd, slot);
    stamp(AfterTlas);

    const std::array writes{barrier(raw_.handle, true), barrier(filtered_.handle, true)};
    vkCmdPipelineBarrier(cmd, compute, compute, 0, 0, nullptr, 0, nullptr, 2, writes.data());
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipelineLayout_, 0, 1, &sets_[slot], 0, nullptr);
    vkCmdPushConstants(cmd, pipelineLayout_, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(params_), &params_);
    const auto dispatch = [&](VkPipeline pipeline, VkImage destination) {
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
        vkCmdDispatch(cmd, (extent_.width + 7) / 8, (extent_.height + 7) / 8, 1);
        const auto read = barrier(destination, false);
        vkCmdPipelineBarrier(cmd, compute, compute, 0, 0, nullptr, 0, nullptr, 1, &read);
    };
    dispatch(trace_, raw_.handle);
    stamp(AfterTrace);
    dispatch(filter_, filtered_.handle);
    stamp(AfterFilter);
}

void RayContactPass::submitted(std::uint32_t slot, std::uint64_t submission) {
    serials_[slot] = active_ && queries_ ? submission : 0;
}

void RayContactPass::retire(VkDevice device, std::uint32_t slot, bool requested, RenderGpuTimings& timing) {
    active_ = false;
    scene_.retire(slot, requested);
    const auto id = std::exchange(serials_[slot], 0);
    if (!id || id != timing.submittedFrame || !queries_) return;
    std::array<std::uint64_t, Count> ticks{};
    if (vkGetQueryPoolResults(device, queries_, Count * slot, Count, sizeof(ticks), ticks.data(),
                              sizeof(ticks[0]), VK_QUERY_RESULT_64_BIT) != VK_SUCCESS) return;
    const auto elapsed = [&](Stamp from, Stamp to) {
        return static_cast<double>((ticks[to] - ticks[from]) & timestampMask_) * msPerTick_;
    };
    timing.rayBlasMs = elapsed(Start, AfterBlas);
    timing.rayTlasMs = elapsed(AfterBlas, AfterTlas);
    timing.rayTraceMs = elapsed(AfterTlas, AfterTrace);
    timing.rayFilterMs = elapsed(AfterTrace, AfterFilter);
    timing.rayTimingValid = true;
}

void RayContactPass::report(RenderBackendFrameStats& stats) const {
    stats.rayContactInstances = active_ ? scene_.instanceCount() : 0;
    stats.raySceneBytes = scene_.residentBytes();
    stats.rayContactImageBytes = imageBytes_;
}

void RayContactPass::destroy(VkDevice device) {
    scene_.destroy(device);
    vkDestroyQueryPool(device, std::exchange(queries_, {}), nullptr);
    vkDestroyPipeline(device, std::exchange(trace_, {}), nullptr);
    vkDestroyPipeline(device, std::exchange(filter_, {}), nullptr);
    vkDestroyPipelineLayout(device, std::exchange(pipelineLayout_, {}), nullptr);
    vkDestroyDescriptorPool(device, std::exchange(pool_, {}), nullptr);
    vkDestroyDescriptorSetLayout(device, std::exchange(receiverLayout_, {}), nullptr);
    vkDestroyDescriptorSetLayout(device, std::exchange(layout_, {}), nullptr);
    vkDestroySampler(device, std::exchange(point_, {}), nullptr);
    for (auto* image : {&raw_, &filtered_}) {
        vkDestroyImageView(device, image->view, nullptr);
        vkDestroyImage(device, image->handle, nullptr);
        vkFreeMemory(device, image->memory, nullptr);
        *image = {};
    }
    sets_ = {};
    receiver_ = VK_NULL_HANDLE;
    serials_ = {};
    imageBytes_ = 0;
    attempted_ = active_ = false;
}
} // namespace novacore::render::detail
#endif
