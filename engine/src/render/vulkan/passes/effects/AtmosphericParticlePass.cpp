#include "AtmosphericParticlePass.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../../../visibility/CameraCulling.hpp"
#include "../../../camera/CameraMath.hpp"
#include "../../pipelines/ShaderModule.hpp"
#include "../../diagnostics/VulkanDiagnostics.hpp"
#include "../../VulkanObjectHandle.hpp"
#include "../../pipelines/VulkanPipelineBuilders.hpp"
#include "../../resources/VulkanTransferResult.hpp"
#include "novacore/render/Renderer.hpp"

#include <cstddef>
#include <cstring>
#include <filesystem>

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
#endif

namespace novacore::render::detail {

bool AtmosphericParticlePass::create(PipelineBuildTarget build) {
    build.beginPipelineCreate();
    const auto directory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
    const auto vertexBytes = readBinaryFile(directory / "atmospheric_particle.vert.spv");
    const auto fragmentBytes = readBinaryFile(directory / "atmospheric_particle.frag.spv");
    if (vertexBytes.empty() || fragmentBytes.empty()) {
        build.skipPipelineCreate();
        return false;
    }

    const VkDevice device = build.device();
    const auto vertex = createShaderModule(device, vertexBytes);
    const auto fragment = createShaderModule(device, fragmentBytes);
    const VkPushConstantRange range{VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(CameraConstants)};
    VkPipelineLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layoutInfo.pushConstantRangeCount = 1;
    layoutInfo.pPushConstantRanges = &range;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    if (vertex == VK_NULL_HANDLE || fragment == VK_NULL_HANDLE ||
        !vkOk(vkCreatePipelineLayout(device, &layoutInfo, nullptr, &layout),
            "vkCreatePipelineLayout(atmospheric particles)")) {
        vkDestroyShaderModule(device, fragment, nullptr);
        vkDestroyShaderModule(device, vertex, nullptr);
        build.finishPipelineCreate(false);
        return false;
    }

    VkPipelineShaderStageCreateInfo stages[2]{};
    stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = vertex;
    stages[0].pName = "main";
    stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = fragment;
    stages[1].pName = "main";

    const VkVertexInputBindingDescription binding{0, sizeof(AtmosphericParticle), VK_VERTEX_INPUT_RATE_INSTANCE};
    const VkVertexInputAttributeDescription attributes[]{
        {0, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(AtmosphericParticle, centreOpacity)},
        {1, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(AtmosphericParticle, colourShape)},
        {2, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(AtmosphericParticle, radiiAnglePhase)},
    };
    VkPipelineVertexInputStateCreateInfo vertexInput{};
    vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertexInput.vertexBindingDescriptionCount = 1;
    vertexInput.pVertexBindingDescriptions = &binding;
    vertexInput.vertexAttributeDescriptionCount = 3;
    vertexInput.pVertexAttributeDescriptions = attributes;

    VkPipelineInputAssemblyStateCreateInfo assembly{};
    assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    const VkViewport viewport{0.0F, 0.0F, static_cast<float>(build.swapchainExtent.width),
        static_cast<float>(build.swapchainExtent.height), 0.0F, 1.0F};
    const VkRect2D scissor{{0, 0}, build.swapchainExtent};
    VkPipelineViewportStateCreateInfo viewportState{};
    viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.pViewports = &viewport;
    viewportState.scissorCount = 1;
    viewportState.pScissors = &scissor;

    VkPipelineRasterizationStateCreateInfo rasterization{};
    rasterization.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterization.polygonMode = VK_POLYGON_MODE_FILL;
    rasterization.cullMode = VK_CULL_MODE_NONE;
    rasterization.lineWidth = 1.0F;

    VkPipelineMultisampleStateCreateInfo multisample{};
    multisample.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisample.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineDepthStencilStateCreateInfo depth{};
    depth.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depth.depthTestEnable = VK_TRUE;
    depth.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;

    VkPipelineColorBlendAttachmentState blend{};
    blend.blendEnable = VK_TRUE;
    blend.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
    blend.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    blend.colorBlendOp = VK_BLEND_OP_ADD;
    blend.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    blend.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    blend.alphaBlendOp = VK_BLEND_OP_ADD;
    blend.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    VkPipelineColorBlendStateCreateInfo blendState{};
    blendState.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    blendState.attachmentCount = 1;
    blendState.pAttachments = &blend;

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = stages;
    pipelineInfo.pVertexInputState = &vertexInput;
    pipelineInfo.pInputAssemblyState = &assembly;
    pipelineInfo.pViewportState = &viewportState;
    pipelineInfo.pRasterizationState = &rasterization;
    pipelineInfo.pMultisampleState = &multisample;
    pipelineInfo.pDepthStencilState = &depth;
    pipelineInfo.pColorBlendState = &blendState;
    pipelineInfo.layout = layout;
    pipelineInfo.renderPass = build.renderPass;

    VkPipeline pipeline = VK_NULL_HANDLE;
    const bool success = vkOk(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &pipeline),
        "vkCreateGraphicsPipelines(atmospheric particles)");
    vkDestroyShaderModule(device, fragment, nullptr);
    vkDestroyShaderModule(device, vertex, nullptr);
    if (success) {
        layout_ = layout;
        pipeline_ = pipeline;
        build.setObjectName(vulkanObjectHandle(pipeline_), VK_OBJECT_TYPE_PIPELINE, "NovaCore Atmospheric Particles");
        build.setObjectName(vulkanObjectHandle(layout_), VK_OBJECT_TYPE_PIPELINE_LAYOUT, "NovaCore Atmospheric Layout");
    } else {
        // vkCreateGraphicsPipelines returns a valid handle or VK_NULL_HANDLE
        // for every output, even when its aggregate result reports a failure.
        vkDestroyPipeline(device, pipeline, nullptr);
        vkDestroyPipelineLayout(device, layout, nullptr);
    }
    build.finishPipelineCreate(success);
    return success;
}

void AtmosphericParticlePass::prepare(VulkanDeviceContext& context, PipelineBuildTarget build,
    const RenderFrameInfo& frame, std::uint32_t slot, std::uint32_t slotCount) {
    preparedBuffer_ = VK_NULL_HANDLE;
    if (unavailable_ || frame.atmosphericEffects.empty() || !frame.camera3D.enabled ||
        frame.debugView != RenderDebugView::Lit) return;

    const auto worldClip = cameraViewProjection(frame.camera3D, build.swapchainExtent.width, build.swapchainExtent.height);
    const auto projection = cameraProjection(frame.camera3D, build.swapchainExtent.width, build.swapchainExtent.height);
    const auto frustum = cameraFrustum(worldClip);
    if (!frustum.valid) return;
    if (particles_.capacity() == 0) particles_.reserve(kMaxAtmosphericParticles);
    sampleAtmosphericParticles(frame.atmosphericEffects, frame.camera3D, projection, frustum, particles_);
    if (particles_.empty()) return;

    if (pipeline_ == VK_NULL_HANDLE && !create(build)) {
        unavailable_ = true;
        return;
    }

    if (frames_.empty()) frames_.resize(slotCount);
    auto& buffer = frames_[slot];
    if (buffer.buffer == VK_NULL_HANDLE) {
        constexpr auto bytes = sizeof(AtmosphericParticle) * kMaxAtmosphericParticles;
        if (!createGpuBuffer(context, bytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, buffer)) {
            unavailable_ = true;
            return;
        }
        void* mapping = nullptr;
        if (!bufferOperationOk(context, vkMapMemory(context.device(), buffer.memory, 0, buffer.size, 0,
            &mapping), "vkMapMemory(atmospheric particles)")) {
            destroyGpuBuffer(context, buffer);
            // Other slots may still be in use. Keep them until swapchain
            // teardown and suppress every subsequent draw to avoid flicker.
            unavailable_ = true;
            return;
        }
        buffer.persistentMapping = mapping;
    }

    // prepare runs only after the slot fence. Host-coherent writes are made
    // visible to the graphics queue by the existing queue submission.
    std::memcpy(buffer.persistentMapping, particles_.data(), particles_.size() * sizeof(AtmosphericParticle));
    const auto basis = cameraFrame(frame.camera3D);
    cameraConstants_ = {worldClip.value,
        {basis.right.x, basis.right.y, basis.right.z, 0.0F},
        {basis.up.x, basis.up.y, basis.up.z, 0.0F}};
    preparedBuffer_ = buffer.buffer;
}

std::size_t AtmosphericParticlePass::record(VulkanDeviceContext& context, VkCommandBuffer command) const {
    if (preparedBuffer_ == VK_NULL_HANDLE) return 0;
    context.beginDebugRegion(command, "Atmospheric Particles", {0.88F, 0.52F, 0.22F, 1.0F});
    vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);
    vkCmdPushConstants(command, layout_, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(CameraConstants), &cameraConstants_);
    constexpr VkDeviceSize offset = 0;
    vkCmdBindVertexBuffers(command, 0, 1, &preparedBuffer_, &offset);
    vkCmdDraw(command, 6, static_cast<std::uint32_t>(particles_.size()), 0, 0);
    context.endDebugRegion(command);
    return particles_.size();
}

void AtmosphericParticlePass::destroy(VulkanDeviceContext& context) {
    preparedBuffer_ = VK_NULL_HANDLE;
    for (auto& buffer : frames_) destroyGpuBuffer(context, buffer);
    frames_.clear();
    vkDestroyPipeline(context.device(), pipeline_, nullptr);
    vkDestroyPipelineLayout(context.device(), layout_, nullptr);
    pipeline_ = VK_NULL_HANDLE;
    layout_ = VK_NULL_HANDLE;
    unavailable_ = false;
}

} // namespace novacore::render::detail

#endif
