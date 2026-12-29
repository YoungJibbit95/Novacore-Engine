#include "WorldHistoryPass.hpp"
#include "../../vulkan/passes/shadows/VulkanDirectionalShadowMap.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../vulkan/pipelines/ShaderModule.hpp"
#include "../../vulkan/rayquery/RayContactPass.hpp"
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

#include "PoseHistory.inl"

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
    if (poseProgram_) image.usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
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
    bytes_ += requirements.size;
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
    const bool diagnostic = view_ != RenderHistoryView::Off;
    const auto count = diagnostic ? 5U : 4U;
    std::array<VkDescriptorSetLayoutBinding, 5> slots{};
    for (std::uint32_t i = 0; i < slots.size(); ++i)
        slots[i] = {i, i >= 3 ? storage : sampler, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr};
    VkDescriptorSetLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout.bindingCount = count;
    layout.pBindings = slots.data();
    if (createDeviceObject(device, layout, binding_, vkCreateDescriptorSetLayout) != VK_SUCCESS) return false;
    const VkDescriptorPoolSize sizes[]{{sampler, 6}, {storage, diagnostic ? 4U : 2U}};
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
            {VK_NULL_HANDLE, buffers_[i].view, VK_IMAGE_LAYOUT_GENERAL},
            {VK_NULL_HANDLE, diagnostic_.view, VK_IMAGE_LAYOUT_GENERAL}};
        std::array<VkWriteDescriptorSet, 5> updates{};
        for (std::uint32_t j = 0; j < count; ++j) {
            auto& write = updates[j];
            write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            write.dstSet = buffers_[i].set;
            write.dstBinding = j;
            write.descriptorType = slots[j].descriptorType;
            write.descriptorCount = 1;
            write.pImageInfo = &images[j];
        }
        vkUpdateDescriptorSets(device, count, updates.data(), 0, nullptr);
    }
    return true;
}

bool WorldHistoryPass::supportsCompute(VulkanDeviceContext& context) {
    std::uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice(), &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice(), &count, families.data());
    return context.graphicsFamily() < count && (families[context.graphicsFamily()].queueFlags & VK_QUEUE_COMPUTE_BIT);
}

bool WorldHistoryPass::create(VulkanDeviceContext& context, const VulkanRenderTargets& targets,
                              PipelineBuildCounters& counters) {
    if (!supportsCompute(context) ||
        !targets.sampledDepth() || !targets.occlusionResume()) return false;
    VkFormatProperties format{};
    vkGetPhysicalDeviceFormatProperties(context.physicalDevice(), colorFormat, &format);
    if (!(format.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT)) return false;
    const auto device = context.device();
    for (auto& buffer : buffers_) if (!createImage(context, buffer, targets.worldExtent())) return false;
    if (view_ != RenderHistoryView::Off && !createImage(context, diagnostic_, targets.worldExtent())) return false;
    if (poseProgram_) {
        poses_ = std::make_unique<PoseHistory>();
        if (!poses_->create(context, targets, counters, {buffers_[0].view, buffers_[1].view})) return false;
        bytes_ += poses_->bytes();
    }
    return createBindings(device, targets) && createProgram(device, counters, main_);
}

bool WorldHistoryPass::createProgram(VkDevice device, PipelineBuildCounters& counters, Program& program,
                                     VkDescriptorSetLayout shadow, unsigned contacts,
                                     VkDescriptorSetLayout rayLayout, bool rayDebug) {
    const bool debug = view_ != RenderHistoryView::Off;
    const bool mist = contacts ? mistActive_ : shadow != VK_NULL_HANDLE;
    const auto filename = std::string(poseProgram_ ? "world_history_pose" : "world_history") +
                          (contacts ? "_contact" : "") + (rayLayout ? "_ray" : "") + (mist ? "_mist" : "") +
                          (debug ? "_debug" : "") + ".comp.spv";
    const auto code = readBinaryFile(std::filesystem::path(NOVACORE_SHADER_BINARY_DIR) / filename);
    if (code.empty()) return false;
    const auto size = sizeof(params_) + (mist ? sizeof(mistLight_) : 0U);
    static_assert(sizeof(params_) + sizeof(mistLight_) == 128);
    VkPushConstantRange range{VK_SHADER_STAGE_COMPUTE_BIT, 0, static_cast<std::uint32_t>(size)};
    const std::array layouts{binding_, shadow, rayLayout};
    VkPipelineLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout.pushConstantRangeCount = 1;
    layout.setLayoutCount = rayLayout ? 3U : shadow ? 2U : 1U;
    layout.pSetLayouts = layouts.data();
    layout.pPushConstantRanges = &range;
    if (createDeviceObject(device, layout, program.layout, vkCreatePipelineLayout) != VK_SUCCESS) return false;
    const auto module = createShaderModule(device, code);
    if (!module) return false;
    VkComputePipelineCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    info.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    info.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    info.stage.module = module;
    info.stage.pName = "main";
    const std::uint32_t values[]{contacts ? contacts : static_cast<std::uint32_t>(view_), unsigned(rayDebug)};
    const VkSpecializationMapEntry entries[]{{contacts ? 1U : 0U, 0, sizeof(values[0])},
                                             {2U, sizeof(values[0]), sizeof(values[1])}};
    const VkSpecializationInfo specialization{rayLayout ? 2U : 1U, entries,
        rayLayout ? sizeof(values) : sizeof(values[0]), values};
    if (debug || contacts) info.stage.pSpecializationInfo = &specialization;
    info.layout = program.layout;
    ++counters.attempts;
    VkPipeline pipeline{};
    const auto success = vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &info, nullptr, &pipeline) == VK_SUCCESS;
    if (success) program.pipeline = pipeline;
    vkDestroyShaderModule(device, module, nullptr);
    if (success) ++counters.successes;
    else ++counters.failures;
    return success;
}

bool WorldHistoryPass::prepareRayProgram(VulkanDeviceContext& context, const VulkanRenderTargets& targets,
    PipelineBuildCounters& counters, const VulkanDirectionalShadowMap& shadow, RayContactPass& rays, unsigned mode) {
    if (!enabled_ || !activeContacts_ || inspecting() || (mode != 1 && mode != 2) ||
        !rays.ensure(context, targets, counters)) return false;
    const auto index = contactProgram(activeContacts_, mistActive_) + (mode == 2 ? 4U : 0U);
    auto& program = rayPrograms_[index];
    if (!attemptedRay_[index]) {
        attemptedRay_[index] = true;
        if (!createProgram(context.device(), counters, program, shadow.receiverLayout(),
                           activeContacts_, rays.receiverLayout(), mode == 2))
            core::logWarning("render", "Ray receiver unavailable, preserving raster contacts");
    }
    if (!program.pipeline) return false;
    requestedRayMode_ = mode;
    rays_ = &rays;
    rayProgram_ = &program;
    return true;
}

void WorldHistoryPass::selectRayProgram(bool sceneReady) {
    const auto prior = rayMode_;
    rayMode_ = sceneReady ? requestedRayMode_ : 0;
    if (!enabled_ || prior == rayMode_) return;
    // A missing scene, debug mask or first successful build changes what the
    // history contains. Keep jitter, but reject all prior color and pose data.
    if (temporal_ && params_.sampling[2] > 0) ++resets_;
    params_.sampling[2] = 0;
    params_.lighting[2] = 0;
    if (poses()) {
        const auto i = sequence_ % 2;
        poses_->begin(i, buffers_[i].image, false, sequence_, view_, current_.jitter);
    }
}

void WorldHistoryPass::prepare(VulkanDeviceContext& context, const VulkanRenderTargets& targets,
                               PipelineBuildCounters& counters, const RenderFrameInfo& frame,
                               HistoryOptions options, const VulkanDirectionalShadowMap* shadow, VkExtent2D outputExtent) {
    const bool hadMist = mistActive_;
    requestedRayMode_ = 0;
    rayProgram_ = nullptr;
    rays_ = nullptr;
    const unsigned priorContacts = activeContacts_;
    activeContacts_ = 0;
    const auto requested = requestedContacts(frame, options, shadow != nullptr);
    mistActive_ = false;
    groups_ = 0;
    enabled_ = temporal_ = false;
    if (!targets.linearHdr() || (!wantsWorldHistory(frame) && !requested)) {
        previous_.valid = false;
        return;
    }
    if (!attempted_) {
        view_ = options.view;
        poseProgram_ = options.pose && options.filter;
        if (!create(context, targets, counters)) {
            const auto retryView = view_;
            const bool retry = poseProgram_ || view_ != RenderHistoryView::Off;
            destroy(context.device());
            if (options.pose && options.filter) view_ = retryView;
            if (retry) core::logWarning("render", "History variant unavailable, retrying base resolve");
            if (!retry || !create(context, targets, counters)) {
                const bool normal = view_ != RenderHistoryView::Off;
                destroy(context.device());
                if (!normal || !create(context, targets, counters)) {
                    destroy(context.device());
                    core::logWarning("render", "HDR screen effects unavailable, keeping current scene lighting");
                }
            }
        }
        attempted_ = true;
    }
    if (!main_.pipeline) return;
    const float density = localMistDensity(frame, options, shadow != nullptr);
    if (density > 0) {
        if (!attemptedMist_) {
            attemptedMist_ = true;
            if (!createProgram(context.device(), counters, mist_, shadow->receiverLayout()))
                core::logWarning("render", "Local mist unavailable, using the existing height fog");
        }
        mistActive_ = mist_.pipeline != VK_NULL_HANDLE;
        const auto& key = frame.lighting.keyRadiance;
        mistLight_ = {key.x, key.y, key.z, frame.lighting.heightFog.referenceHeight};
    }
    if (requested) {
        const auto i = contactProgram(requested, mistActive_);
        if (!attemptedContact_[i]) {
            attemptedContact_[i] = true;
            if (!createProgram(context.device(), counters, contact_[i], shadow->receiverLayout(), requested))
                core::logWarning("render", "Sun contact shader unavailable, preserving directional lighting");
        }
        if (contact_[i].pipeline) activeContacts_ = requested;
    }
    if (!activeContacts_ && !wantsWorldHistory(frame)) {
        previous_.valid = false;
        return;
    }
    const unsigned cascades = shadow ? shadow->cascadeCount() : 0;
    if (hadMist != mistActive_ || priorContacts != activeContacts_ || cascades != activeCascades_)
        previous_.valid = false;
    activeCascades_ = cascades;
    // The camera can be perfectly stationary when a new field arrives or
    // when an edited map replaces it. Compare ownership even after expiry.
    const bool lit = localIrradianceRequested(frame);
    const std::shared_ptr<const LocalIrradianceField> empty;
    const auto& field = lit ? frame.localIrradiance : empty;
    if (irradianceHistory_.owner_before(field) || field.owner_before(irradianceHistory_)) {
        previous_.valid = false;
        irradianceHistory_ = field;
    }
    const auto extent = targets.worldExtent();
    const bool supportsNative = supportsNativeHistory(poseProgram_, options.filter, extent.width, extent.height,
                                                      outputExtent.width, outputExtent.height);
    params_ = historyParams(frame, previous_, extent.width, extent.height, sequence_, supportsNative);
    params_.lighting[3] = mistActive_ ? density : (options.filter ? 1.F : 0.F);
    temporal_ = frame.temporalResolve;
    if (temporal_ && params_.sampling[2] == 0) ++resets_;
    current_ = {frame.camera3D, {params_.sampling[0], params_.sampling[1]}, temporal_,
                supportsNative && frame.nativeReconstruction};
    enabled_ = true;
    if (poses()) {
        const auto i = sequence_ % 2;
        poses_->begin(i, buffers_[i].image, params_.sampling[2] > 0, sequence_, view_, current_.jitter);
    }
}

Mat4 WorldHistoryPass::projection(Mat4 original) const {
    return temporal_ ? jitterProjection(original, current_.jitter) : original;
}

void WorldHistoryPass::record(VkCommandBuffer cmd, const VulkanRenderTargets& targets, VkRenderPassBeginInfo world,
                              const VulkanDirectionalShadowMap& shadow, std::uint32_t slot) {
    if (!enabled_) return;
    vkCmdEndRenderPass(cmd);
    const auto index = sequence_ % 2;
    const auto& output = buffers_[index];
    const auto& prior = buffers_[1 - index];
    // Both history buffers finish sampled. The write destination must also
    // wait for the previous frame's read on the same graphics queue.
    if (!initialized_) {
        synchronize(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, compute | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, std::array{
            transition(prior.image, VK_IMAGE_LAYOUT_UNDEFINED, sampled, 0, VK_ACCESS_SHADER_READ_BIT)});
        initialized_ = true;
    }
    synchronize(cmd, colorStage | depthStage | compute | copy | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, compute, std::array{
        transition(targets.hdrImage(), attachment, sampled, colorAccess, VK_ACCESS_SHADER_READ_BIT),
        transition(targets.depth(), depthAttachment, depthRead, depthAccess, VK_ACCESS_SHADER_READ_BIT, true),
        transition(output.image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL,
                   VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_SHADER_WRITE_BIT)});
    if (rayMode_) rays_->record(cmd, slot);
    const auto& program = rayMode_ ? *rayProgram_ : activeContacts_ ? contact_[contactProgram(activeContacts_, mistActive_)] :
                                          (mistActive_ ? mist_ : main_);
    if (inspecting()) {
        // Diagnostic colour is copied to HDR but never fed back as history.
        synchronize(cmd, copy, compute, std::array{
            transition(diagnostic_.image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL,
                       0, VK_ACCESS_SHADER_WRITE_BIT)});
    }
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, program.pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, program.layout, 0, 1, &output.set, 0, nullptr);
    vkCmdPushConstants(cmd, program.layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(params_), &params_);
    if (mistActive_ || activeContacts_) shadow.bindHistory(cmd, program.layout, slot);
    if (rayMode_) {
        const auto set = rays_->receiver();
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, program.layout, 2, 1, &set, 0, nullptr);
    }
    if (mistActive_) {
        vkCmdPushConstants(cmd, program.layout, VK_SHADER_STAGE_COMPUTE_BIT, sizeof(params_), sizeof(mistLight_), mistLight_.data());
    }
    const auto extent = world.renderArea.extent;
    const auto x = (extent.width + 7) / 8, y = (extent.height + 7) / 8;
    groups_ = x * y;
    vkCmdDispatch(cmd, x, y, 1);
    const auto display = inspecting() ? diagnostic_.image : output.image;
    if (inspecting()) synchronize(cmd, compute, compute | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, std::array{
        transition(output.image, VK_IMAGE_LAYOUT_GENERAL, sampled, VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT)});
    synchronize(cmd, compute, copy | depthStage, std::array{
        transition(targets.depth(), depthRead, depthAttachment, VK_ACCESS_SHADER_READ_BIT, depthAccess, true),
        transition(display, VK_IMAGE_LAYOUT_GENERAL, transferSrc, VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT),
        transition(targets.hdrImage(), sampled, transferDst, VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_TRANSFER_WRITE_BIT)});
    VkImageCopy region{};
    region.srcSubresource = region.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    region.extent = {extent.width, extent.height, 1};
    vkCmdCopyImage(cmd, display, transferSrc, targets.hdrImage(), transferDst, 1, &region);
    synchronize(cmd, copy, compute | colorStage | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, std::array{
        transition(display, transferSrc, sampled, VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_SHADER_READ_BIT),
        transition(targets.hdrImage(), transferDst, attachment, VK_ACCESS_TRANSFER_WRITE_BIT, colorAccess)});
    world.clearValueCount = 0;
    world.pClearValues = nullptr;
    world.renderPass = targets.occlusionResume();
    vkCmdBeginRenderPass(cmd, &world, VK_SUBPASS_CONTENTS_INLINE);
    if (poses()) poses_->resolve(cmd, RenderMeshLayer::World);
    previous_ = current_;
    if (rayDebug()) previous_.valid = false;
    ++sequence_;
}

void WorldHistoryPass::report(RenderBackendFrameStats& stats) const {
    stats.rayContactMode = rayMode_;
    stats.historyView = inspecting() ? view_ : RenderHistoryView::Off;
    stats.localMistActive = usingMist();
    stats.historyDispatchGroups = groups_;
    stats.historyResetCount = resets_;
    stats.historyDeviceBytes = bytes_;
    // The visibility diagnostic exits before any lighting or temporal resolve.
    stats.temporalResolveActive = temporal_ && !rayDebug();
    stats.temporalHistoryValid = stats.temporalResolveActive && params_.sampling[2] > 0;
    stats.screenReflectionsActive = enabled_ && !rayDebug() && params_.lighting[0] > 0;
    stats.indirectLightingActive = enabled_ && !rayDebug() && params_.lighting[1] > 0;
}

void WorldHistoryPass::destroy(VkDevice device) {
    if (poses_) poses_->destroy();
    poses_.reset();
    poseProgram_ = false;
    activeCascades_ = 0;
    irradianceHistory_.reset();
    activeContacts_ = 0;
    attemptedContact_ = {};
    for (auto& program : rayPrograms_) {
        vkDestroyPipeline(device, program.pipeline, nullptr);
        vkDestroyPipelineLayout(device, program.layout, nullptr);
        program = {};
    }
    attemptedRay_ = {};
    rays_ = nullptr;
    rayProgram_ = nullptr;
    requestedRayMode_ = rayMode_ = 0;
    for (auto* program : {&main_, &mist_, &contact_[0], &contact_[1], &contact_[2], &contact_[3]}) {
        vkDestroyPipeline(device, program->pipeline, nullptr);
        vkDestroyPipelineLayout(device, program->layout, nullptr);
        *program = {};
    }
    vkDestroyDescriptorPool(device, pool_, nullptr);
    vkDestroyDescriptorSetLayout(device, binding_, nullptr);
    vkDestroySampler(device, point_, nullptr);
    for (auto* owned : {&buffers_[0], &buffers_[1], &diagnostic_}) {
        auto& buffer = *owned;
        vkDestroyImageView(device, buffer.view, nullptr);
        vkDestroyImage(device, buffer.image, nullptr);
        vkFreeMemory(device, buffer.memory, nullptr);
        buffer = {};
    }
    view_ = RenderHistoryView::Off;
    attemptedMist_ = mistActive_ = false;
    bytes_ = groups_ = resets_ = 0;
    pool_ = VK_NULL_HANDLE;
    binding_ = VK_NULL_HANDLE;
    point_ = VK_NULL_HANDLE;
    attempted_ = enabled_ = temporal_ = initialized_ = false;
    previous_ = {};
    sequence_ = 0;
}
} // namespace novacore::render::detail
#endif
