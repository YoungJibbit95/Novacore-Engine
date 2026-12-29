#include "AdaptiveHdrPass.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "HdrResolvePass.hpp"
#include "../../vulkan/resources/CreateDeviceObject.hpp"
#include "../../vulkan/resources/VulkanMemoryType.hpp"
#include "novacore/core/Log.hpp"

namespace novacore::render::detail {

void AdaptiveHdrPass::prepare(VulkanDeviceContext& context, PipelineBuildTarget display, VkExtent2D extent,
                              VkImageView world, VkSampler sampler, const RenderFrameInfo& frame,
                              std::uint32_t bloomFlags) {
    requested_ = adaptiveHdrFlags(frame, bloomFlags);
    pending_ = {frame.camera3D, frame.exposureScene, false, frame.resetExposure || frame.resetTemporalHistory};
    if (!requested_ || attempted_) return;
    if (!create(context, display, extent, world, sampler)) {
        destroy(context.device());
        core::logWarning("render", "HDR metering or pyramid unavailable, keeping original HDR resolve");
    }
    attempted_ = true;
}

bool AdaptiveHdrPass::create(VulkanDeviceContext& context, PipelineBuildTarget display, VkExtent2D extent,
                             VkImageView world, VkSampler sampler) {
    if (std::min(extent.width, extent.height) < (1U << hdrLevels)) return false;
    VkAttachmentDescription color{};
    color.format = HdrResolvePass::format;
    color.samples = VK_SAMPLE_COUNT_1_BIT;
    color.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    color.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    color.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    color.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    color.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    color.finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    VkAttachmentReference output{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &output;
    // Order last frame's sampling before overwriting a mip or exposure slot.
    // The following level can read across tile boundaries, so no BY_REGION.
    VkSubpassDependency deps[]{
        {VK_SUBPASS_EXTERNAL, 0, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
         VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
         VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, 0},
        {0, VK_SUBPASS_EXTERNAL, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
         VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT, 0}};
    VkRenderPassCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    info.attachmentCount = info.subpassCount = 1;
    info.pAttachments = &color;
    info.pSubpasses = &subpass;
    info.dependencyCount = 2;
    info.pDependencies = deps;
    if (createDeviceObject(context.device(), info, pass_, vkCreateRenderPass) != VK_SUCCESS) return false;
    const VkExtent2D half{extent.width / 2, extent.height / 2};
    if (!createTargets(context, pyramid_, half, hdrLevels, targets_.data())) return false;
    for (unsigned i = 0; i < 2; ++i)
        if (!createTargets(context, exposure_[i], {1,1}, 1, &targets_[hdrLevels+i])) return false;
    if (!createSets(context.device(), world, sampler)) return false;
    return createFullscreenPipeline(display.forPass(pass_, half), FullscreenPass::HdrReduce, binding_,
                                    reduce_.layout, reduce_.handle) &&
           createFullscreenPipeline(display.forPass(pass_, {1,1}), FullscreenPass::HdrExposure, binding_,
                                    meter_.layout, meter_.handle) &&
           createFullscreenPipeline(display, FullscreenPass::HdrComposite, binding_, composite_.layout, composite_.handle);
}

bool AdaptiveHdrPass::createTargets(VulkanDeviceContext& context, Image& image, VkExtent2D extent,
                                    unsigned count, Target* targets) {
    const auto device = context.device();
    VkImageCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    info.imageType = VK_IMAGE_TYPE_2D;
    info.format = HdrResolvePass::format;
    info.extent = {extent.width, extent.height, 1};
    info.mipLevels = count;
    info.arrayLayers = 1;
    info.samples = VK_SAMPLE_COUNT_1_BIT;
    info.tiling = VK_IMAGE_TILING_OPTIMAL;
    info.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    if (createDeviceObject(device, info, image.handle, vkCreateImage) != VK_SUCCESS) return false;
    VkMemoryRequirements requirements{};
    vkGetImageMemoryRequirements(device, image.handle, &requirements);
    const auto type = findVulkanMemoryType(context.physicalDevice(), requirements.memoryTypeBits,
                                           VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (!type) return false;
    VkMemoryAllocateInfo memory{};
    memory.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    memory.allocationSize = requirements.size;
    memory.memoryTypeIndex = *type;
    if (createDeviceObject(device, memory, image.memory, vkAllocateMemory) != VK_SUCCESS ||
        vkBindImageMemory(device, image.handle, image.memory, 0) != VK_SUCCESS) return false;
    bytes_ += requirements.size;
    for (unsigned i = 0; i < count; ++i) {
        auto& target = targets[i];
        target.extent = {extent.width >> i, extent.height >> i};
        VkImageViewCreateInfo view{};
        view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        view.image = image.handle;
        view.viewType = VK_IMAGE_VIEW_TYPE_2D;
        view.format = info.format;
        view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, i, 1, 0, 1};
        if (createDeviceObject(device, view, target.view, vkCreateImageView) != VK_SUCCESS) return false;
        VkFramebufferCreateInfo fb{};
        fb.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        fb.renderPass = pass_;
        fb.attachmentCount = fb.layers = 1;
        fb.pAttachments = &target.view;
        fb.width = target.extent.width;
        fb.height = target.extent.height;
        if (createDeviceObject(device, fb, target.framebuffer, vkCreateFramebuffer) != VK_SUCCESS) return false;
    }
    return true;
}

bool AdaptiveHdrPass::createSets(VkDevice device, VkImageView world, VkSampler sampler) {
    constexpr auto type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    std::array<VkDescriptorSetLayoutBinding, slots> bindings{};
    for (unsigned i = 0; i < slots; ++i)
        bindings[i] = {i, type, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
    VkDescriptorSetLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout.bindingCount = slots;
    layout.pBindings = bindings.data();
    if (createDeviceObject(device, layout, binding_, vkCreateDescriptorSetLayout) != VK_SUCCESS) return false;
    constexpr unsigned count = compositeBase + 3;
    VkDescriptorPoolSize size{type, slots * count};
    VkDescriptorPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool.poolSizeCount = 1;
    pool.maxSets = count;
    pool.pPoolSizes = &size;
    if (createDeviceObject(device, pool, pool_, vkCreateDescriptorPool) != VK_SUCCESS) return false;
    std::array<VkDescriptorSetLayout, count> layouts;
    layouts.fill(binding_);
    VkDescriptorSetAllocateInfo alloc{};
    alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    alloc.descriptorPool = pool_;
    alloc.descriptorSetCount = count;
    alloc.pSetLayouts = layouts.data();
    if (vkAllocateDescriptorSets(device, &alloc, sets_.data()) != VK_SUCCESS) return false;
    // Bind only initialized images. The reset and bloom-only sets use the
    // valid scene view as a dummy, never the uninitialized feedback slot.
    for (unsigned i = 0; i < count; ++i) {
        std::array<VkDescriptorImageInfo, slots> inputs;
        inputs.fill({sampler, world, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL});
        if (i < exposureBase) {
            if (i) inputs[0].imageView = targets_[i-1].view;
        } else if (i < compositeBase) {
            inputs[0].imageView = targets_[hdrLevels-1].view;
            if (i - exposureBase < 2) inputs[1].imageView = targets_[hdrLevels + i - exposureBase].view;
        } else {
            for (unsigned j = 0; j < hdrLevels; ++j) inputs[j+1].imageView = targets_[j].view;
            if (i - compositeBase < 2) inputs.back().imageView = targets_[hdrLevels + i - compositeBase].view;
        }
        VkWriteDescriptorSet update{};
        update.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        update.dstSet = sets_[i];
        update.descriptorType = type;
        update.descriptorCount = slots; // consecutive bindings have identical type, stages and immutable samplers
        update.pImageInfo = inputs.data();
        vkUpdateDescriptorSets(device, 1, &update, 0, nullptr);
    }
    return true;
}

bool AdaptiveHdrPass::record(VkCommandBuffer cmd, const VkRenderPassBeginInfo& display,
                             HdrResolveSettings settings) {
    active_ = composite_.handle && !(settings.flags & HdrResolveSettings::inspect) ? requested_ : 0U;
    if (!active_) return false;
    settings.flags |= active_;
    time_ = Clock::now();
    const float dt = std::chrono::duration<float>(time_ - last_).count();
    const auto draw = [&](const Pipeline& pipeline, unsigned set, const auto& constants) {
        static_assert(sizeof(constants) == 8);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.handle);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.layout, 0, 1, &sets_[set], 0, nullptr);
        vkCmdPushConstants(cmd, pipeline.layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(constants), &constants);
        vkCmdDraw(cmd, 3, 1, 0, 0);
    };
    const auto begin = [&](const Target& target) {
        VkRenderPassBeginInfo info{};
        info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        info.renderPass = pass_;
        info.framebuffer = target.framebuffer;
        info.renderArea.extent = target.extent;
        vkCmdBeginRenderPass(cmd, &info, VK_SUBPASS_CONTENTS_INLINE);
    };
    for (unsigned i = 0; i < hdrLevels; ++i) {
        const auto& target = targets_[i];
        begin(target);
        VkViewport view{0, 0, float(target.extent.width), float(target.extent.height), 0, 1};
        VkRect2D rect{{0,0}, target.extent};
        vkCmdSetViewport(cmd, 0, 1, &view);
        vkCmdSetScissor(cmd, 0, 1, &rect);
        draw(reduce_, i, HdrResolveSettings{i == 0 ? 1U : 0U, settings.flags});
        vkCmdEndRenderPass(cmd);
    }
    unsigned exposure = 2;
    if (active_ & hdrMeter) {
        pending_.valid = true;
        const float seconds = exposureStep(previous_, pending_, dt);
        struct MeterSettings { float seconds; std::uint32_t unused; };
        begin(targets_[hdrLevels + write_]);
        draw(meter_, exposureBase + (seconds < 0.F ? 2 : 1 - write_), MeterSettings{seconds, 0});
        vkCmdEndRenderPass(cmd);
        exposure = write_;
    }
    vkCmdBeginRenderPass(cmd, &display, VK_SUBPASS_CONTENTS_INLINE);
    draw(composite_, compositeBase + exposure, settings);
    return true; // Display pass stays open for FXAA and UI.
}

void AdaptiveHdrPass::submitted() {
    previous_ = pending_;
    if (pending_.valid) {
        last_ = time_;
        write_ ^= 1U;
    }
}

void AdaptiveHdrPass::destroy(VkDevice device) {
    for (auto* p : {&reduce_, &meter_, &composite_}) {
        vkDestroyPipeline(device, p->handle, nullptr);
        vkDestroyPipelineLayout(device, p->layout, nullptr);
        *p = {};
    }
    vkDestroyDescriptorPool(device, pool_, nullptr);
    vkDestroyDescriptorSetLayout(device, binding_, nullptr);
    for (auto& target : targets_) {
        vkDestroyFramebuffer(device, target.framebuffer, nullptr);
        vkDestroyImageView(device, target.view, nullptr);
        target = {};
    }
    for (auto* image : {&pyramid_, &exposure_[0], &exposure_[1]}) {
        vkDestroyImage(device, image->handle, nullptr);
        vkFreeMemory(device, image->memory, nullptr);
        *image = {};
    }
    vkDestroyRenderPass(device, pass_, nullptr);
    pass_ = VK_NULL_HANDLE;
    pool_ = VK_NULL_HANDLE;
    binding_ = VK_NULL_HANDLE;
    sets_ = {};
    previous_ = pending_ = {};
    last_ = time_ = {};
    write_ = requested_ = active_ = 0;
    bytes_ = 0;
    attempted_ = false;
}

} // namespace novacore::render::detail
#endif
