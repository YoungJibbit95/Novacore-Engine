// Included once by WorldHistoryPass.cpp. Reuse its image barriers and the
// HDR continuation pass, including the depth attachment kept by that pass.
bool PoseHistory::create(VulkanDeviceContext& context, const VulkanRenderTargets& targets,
                         PipelineBuildCounters& counters, std::array<VkImageView, 2> views) {
    context_ = &context;
    targets_ = &targets;
    const auto device = context.device();
    const auto extent = targets.worldExtent();
    constexpr auto sampler = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    const VkDescriptorSetLayoutBinding bindings[]{
        {0, sampler, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
        {1, sampler, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr}};
    VkDescriptorSetLayoutCreateInfo binding{};
    binding.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    binding.bindingCount = 2;
    binding.pBindings = bindings;
    if (vkCreateDescriptorSetLayout(device, &binding, nullptr, &binding_) != VK_SUCCESS) return false;
    VkDescriptorPoolSize size{sampler, 8};
    VkDescriptorPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool.poolSizeCount = 1;
    pool.pPoolSizes = &size;
    pool.maxSets = 4;
    if (vkCreateDescriptorPool(device, &pool, nullptr, &pool_) != VK_SUCCESS) return false;
    for (unsigned i = 0; i < 2; ++i) {
        const VkImageView layers[]{views[i], targets.sampledDepth()};
        VkFramebufferCreateInfo frame{};
        frame.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        frame.renderPass = targets.occlusionResume();
        frame.width = extent.width;
        frame.height = extent.height;
        frame.layers = 1;
        frame.attachmentCount = 2;
        frame.pAttachments = layers;
        if (vkCreateFramebuffer(device, &frame, nullptr, &frames_[i]) != VK_SUCCESS) return false;
        for (unsigned show = 0; show < 2; ++show) {
            VkDescriptorSetAllocateInfo alloc{};
            alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
            alloc.descriptorPool = pool_;
            alloc.descriptorSetCount = 1;
            alloc.pSetLayouts = &binding_;
            auto& set = sets_[2*i + show];
            if (vkAllocateDescriptorSets(device, &alloc, &set) != VK_SUCCESS) return false;
            const VkDescriptorImageInfo images[]{
                {targets.hdrSampler(), show ? views[i] : targets.hdrView(), sampled},
                {targets.hdrSampler(), views[1-i], sampled}};
            for (unsigned j = 0; j < 2; ++j) {
                VkWriteDescriptorSet update{};
                update.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
                update.dstSet = set;
                update.dstBinding = j;
                update.descriptorType = sampler;
                update.descriptorCount = 1;
                update.pImageInfo = &images[j];
                vkUpdateDescriptorSets(device, 1, &update, 0, nullptr);
            }
        }
    }

    VkPushConstantRange range{VK_SHADER_STAGE_VERTEX_BIT, 0, 2 * sizeof(Mat4)};
    VkPipelineLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout.setLayoutCount = 1;
    layout.pSetLayouts = &binding_;
    layout.pushConstantRangeCount = 1;
    layout.pPushConstantRanges = &range;
    if (vkCreatePipelineLayout(device, &layout, nullptr, &layout_) != VK_SUCCESS) return false;

    const auto dir = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
    const auto vs = createShaderModule(device, readBinaryFile(dir / "pose_history.vert.spv"));
    const auto fs = createShaderModule(device, readBinaryFile(dir / "pose_history.frag.spv"));
    bool success = false;
    if (vs && fs) {
        const VkPipelineShaderStageCreateInfo stages[]{
            {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, VK_SHADER_STAGE_VERTEX_BIT, vs, "main", nullptr},
            {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, VK_SHADER_STAGE_FRAGMENT_BIT, fs, "main", nullptr}};
        const VkVertexInputBindingDescription streams[]{
            {0, sizeof(VulkanMeshVertex), VK_VERTEX_INPUT_RATE_VERTEX},
            {1, sizeof(VulkanMeshVertex), VK_VERTEX_INPUT_RATE_VERTEX}};
        const VkVertexInputAttributeDescription attributes[]{
            {0, 0, VK_FORMAT_R32G32B32_SFLOAT, 0}, {1, 1, VK_FORMAT_R32G32B32_SFLOAT, 0}};
        VkPipelineVertexInputStateCreateInfo input{};
        input.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        input.vertexBindingDescriptionCount = input.vertexAttributeDescriptionCount = 2;
        input.pVertexBindingDescriptions = streams;
        input.pVertexAttributeDescriptions = attributes;
        VkPipelineInputAssemblyStateCreateInfo assembly{};
        assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        const VkViewport viewport{0,0,float(extent.width),float(extent.height),0,1};
        const VkRect2D rect{{},extent};
        VkPipelineViewportStateCreateInfo screen{};
        screen.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        screen.viewportCount = screen.scissorCount = 1;
        screen.pViewports = &viewport;
        screen.pScissors = &rect;
        VkPipelineRasterizationStateCreateInfo raster{};
        raster.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        raster.lineWidth = 1;
        raster.frontFace = VK_FRONT_FACE_CLOCKWISE;
        VkPipelineMultisampleStateCreateInfo samples{};
        samples.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        samples.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo depth{};
        depth.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        depth.depthTestEnable = VK_TRUE;
        depth.depthCompareOp = VK_COMPARE_OP_EQUAL;
        VkPipelineColorBlendAttachmentState channels{};
        channels.colorWriteMask = 15;
        VkPipelineColorBlendStateCreateInfo blend{};
        blend.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        blend.attachmentCount = 1;
        blend.pAttachments = &channels;
        VkGraphicsPipelineCreateInfo pipeline{};
        pipeline.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipeline.stageCount = 2;
        pipeline.pStages = stages;
        pipeline.pVertexInputState = &input;
        pipeline.pInputAssemblyState = &assembly;
        pipeline.pViewportState = &screen;
        pipeline.pRasterizationState = &raster;
        pipeline.pMultisampleState = &samples;
        pipeline.pDepthStencilState = &depth;
        pipeline.pColorBlendState = &blend;
        pipeline.layout = layout_;
        pipeline.renderPass = targets.occlusionResume();
        ++counters.attempts;
        success = vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipeline, nullptr, &pipeline_) == VK_SUCCESS;
        if (success) ++counters.successes;
        else ++counters.failures;
    }
    vkDestroyShaderModule(device, vs, nullptr);
    vkDestroyShaderModule(device, fs, nullptr);
    return success && createGpuBuffer(context, maxBytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                                    VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, poses_);
}

void PoseHistory::destroy() {
    const auto device = context_->device();
    destroyGpuBuffer(*context_, poses_);
    vkDestroyPipeline(device, pipeline_, nullptr);
    vkDestroyPipelineLayout(device, layout_, nullptr);
    vkDestroyDescriptorPool(device, pool_, nullptr);
    vkDestroyDescriptorSetLayout(device, binding_, nullptr);
    for (auto frame : frames_) vkDestroyFramebuffer(device, frame, nullptr);
}

void PoseHistory::begin(std::uint32_t index, VkImage destination, bool continuous, unsigned phase,
                         RenderHistoryView view, std::array<float, 2> jitter) {
    index_ = index;
    image_ = destination;
    flags_ = ((phase & 7U) << 12) | (static_cast<unsigned>(view) << 16);
    continuous_ = continuous;
    current_.owners = {};
    current_.count = 0;
    current_.indices = 0;
    current_.bytes = 0;
    jitter_ = jitter;
}

void PoseHistory::append(unsigned owner, std::size_t primitive, const Mat4& clip, const GpuBuffer& source,
                         std::size_t vertices, MeshIndexDraw indices, bool deforming) {
    if (owner >= PoseOwnership::capacity || current_.count == maxDraws) return;
    const auto bytes = deforming ? vertices * sizeof(VulkanMeshVertex) : 0;
    if (bytes > maxBytes - current_.bytes || bytes > source.size) return;
    current_.draws[current_.count++] = {owner, primitive, clip, source.buffer, indices, current_.bytes, bytes};
    current_.bytes += bytes;
    current_.indices += indices.count;
}

void PoseHistory::resolve(VkCommandBuffer cmd, RenderMeshLayer layer) {
    const auto& targets = *targets_;
    const bool weapon = layer == RenderMeshLayer::ViewModel;
    const auto belongs = [&](const Draw& draw) { return current_.owners.slots[draw.owner].layer == layer; };
    const auto list = std::span{current_.draws.data(), current_.count};
    if (std::none_of(list.begin(), list.end(), belongs)) return;
    vkCmdEndRenderPass(cmd);
    constexpr auto fragment = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    // The compute result (including local mist) has already reached HDR.
    // Replace only samples passing the exact depth test. No second velocity
    // image, screen-sized copy or read/write feedback loop is required.
    synchronize(cmd, compute | copy | fragment | colorStage, fragment | colorStage, std::array{
        transition(targets.hdrImage(), attachment, sampled, colorAccess | VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT),
        transition(image_, sampled, attachment, VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_TRANSFER_READ_BIT |
                   VK_ACCESS_SHADER_WRITE_BIT, colorAccess)});
    for (unsigned show = 0; show < 2; ++show) {
        VkRenderPassBeginInfo pass{};
        pass.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        pass.renderPass = targets.occlusionResume();
        pass.renderArea.extent = targets.worldExtent();
        pass.framebuffer = show ? targets.framebuffer(0) : frames_[index_];
        vkCmdBeginRenderPass(cmd, &pass, VK_SUBPASS_CONTENTS_INLINE);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout_, 0, 1, &sets_[2*index_+show], 0, nullptr);
        for (unsigned i = 0; i < list.size(); ++i) {
            const auto& d = list[i];
            if (!belongs(d)) continue;
            const auto& actor = current_.owners.slots[d.owner];
            const unsigned last = continuous_ ? previous_.owners.match(actor) : PoseOwnership::capacity;
            const Draw* prior = nullptr;
            if (last < PoseOwnership::capacity) {
                for (unsigned k = 0; k < previous_.count; ++k) {
                    // Stable submission order is common. Try the same slot first.
                    const auto j = i >= previous_.count ? k : (k == 0 ? i : k == i ? 0 : k);
                    const auto& p = previous_.draws[j];
                    if (p.owner == last && p.primitive == d.primitive && p.bytes == d.bytes &&
                        p.indices.buffer == d.indices.buffer && p.indices.count == d.indices.count &&
                        p.indices.firstIndex == d.indices.firstIndex) {
                        prior = &p;
                        break;
                    }
                }
            }
            const auto tag = actor.ambiguous ? 0U : PoseOwnership::tag(d.owner);
            const auto oldTag = prior ? PoseOwnership::tag(last) : 0U;
            const auto key = flags_ | tag | (oldTag << 5) | (show << 10) | (unsigned(weapon) << 11);
            const VkBuffer streams[]{d.vertices, prior && d.bytes ? poses_.buffer : d.vertices};
            const VkDeviceSize offsets[]{0, prior && d.bytes ? prior->offset : 0};
            const Mat4 transforms[]{d.clip, prior ? prior->clip : d.clip};
            vkCmdBindVertexBuffers(cmd, 0, 2, streams, offsets);
            vkCmdBindIndexBuffer(cmd, d.indices.buffer, 0, d.indices.type);
            vkCmdPushConstants(cmd, layout_, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(transforms), transforms);
            vkCmdDrawIndexed(cmd, d.indices.count, 1, d.indices.firstIndex, 0, key);
        }
        // Leave the normal HDR/depth continuation open for the caller.
        if (show) break;
        vkCmdEndRenderPass(cmd);
        synchronize(cmd, fragment | colorStage, fragment | colorStage | compute, std::array{
            transition(image_, attachment, sampled, colorAccess, VK_ACCESS_SHADER_READ_BIT),
            transition(targets.hdrImage(), sampled, attachment, VK_ACCESS_SHADER_READ_BIT, colorAccess)});
    }
}

void PoseHistory::finish(VkCommandBuffer cmd) {
    if (current_.bytes) {
        VkMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
        barrier.srcAccessMask = VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_TRANSFER_READ_BIT;
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_VERTEX_INPUT_BIT | compute, copy, 0,
                             1, &barrier, 0, nullptr, 0, nullptr);
        for (unsigned i = 0; i < current_.count; ++i) {
            const auto& d = current_.draws[i];
            if (!d.bytes) continue;
            const VkBufferCopy region{0, d.offset, d.bytes};
            vkCmdCopyBuffer(cmd, d.vertices, poses_.buffer, 1, &region);
        }
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT;
        vkCmdPipelineBarrier(cmd, copy, VK_PIPELINE_STAGE_VERTEX_INPUT_BIT, 0,
                             1, &barrier, 0, nullptr, 0, nullptr);
    }
    previous_.owners = current_.owners;
    previous_.count = current_.count;
    std::copy_n(current_.draws.begin(), current_.count, previous_.draws.begin());
}
