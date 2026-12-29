#include "VulkanPipelineBuilders.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../VulkanShaderInterfaces.hpp"
#include "../resources/CreateDeviceObject.hpp"
#include "../VulkanObjectHandle.hpp"
#include "ShaderModule.hpp"
#include "../diagnostics/VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"

#include <array>
#include <filesystem>
#include <string>

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
#endif

namespace novacore::render::detail {

[[nodiscard]] bool createFullscreenPipeline(PipelineBuildTarget build, FullscreenPass pass, VkDescriptorSetLayout descriptor,
    VkPipelineLayout& layout, VkPipeline& pipeline) {
    const bool ao = pass == FullscreenPass::Gtao;
    const bool forBloom = pass == FullscreenPass::Bloom;
    const bool sky = pass == FullscreenPass::Sky;
    const bool hdrResolve = pass == FullscreenPass::HdrResolve;
    const bool reduce = pass == FullscreenPass::HdrReduce;
    const bool meter = pass == FullscreenPass::HdrExposure;
    const bool composite = pass == FullscreenPass::HdrComposite;
    const char* shaderName = reduce ? "hdr_reduce.frag.spv" : meter ? "hdr_exposure.frag.spv" :
        composite ? "hdr_composite.frag.spv" : hdrResolve ? "hdr_resolve.frag.spv" : ao ? "gtao.frag.spv" : sky ? "sky.frag.spv" :
        forBloom ? "bloom.frag.spv" : "fxaa.frag.spv";
    const std::string label = reduce ? "HDR reduce" : meter ? "HDR exposure" : composite ? "HDR composite" :
        hdrResolve ? "HDR resolve" : ao ? "GTAO" : sky ? "Sky" : forBloom ? "Bloom" : "FXAA";
    build.beginPipelineCreate();
    const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
    const auto vertexShaderBytes = readBinaryFile(shaderDirectory / "sky.vert.spv");
    const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / shaderName);
    if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
        build.skipPipelineCreate();
        core::logWarning("render", "Fullscreen pipeline skipped because shader binaries are missing");
        return false;
    }

    const VkShaderModule vertexShader = createShaderModule(build.device(), vertexShaderBytes);
    const VkShaderModule fragmentShader = createShaderModule(build.device(), fragmentShaderBytes);
    if (vertexShader == VK_NULL_HANDLE || fragmentShader == VK_NULL_HANDLE) {
        if (vertexShader != VK_NULL_HANDLE) {
            vkDestroyShaderModule(build.device(), vertexShader, nullptr);
        }
        if (fragmentShader != VK_NULL_HANDLE) {
            vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
        }
        build.finishPipelineCreate(false);
        return false;
    }

    VkPipelineShaderStageCreateInfo vertexStage{};
    vertexStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    vertexStage.stage = VK_SHADER_STAGE_VERTEX_BIT;
    vertexStage.module = vertexShader;
    vertexStage.pName = "main";

    VkPipelineShaderStageCreateInfo fragmentStage{};
    fragmentStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragmentStage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    fragmentStage.module = fragmentShader;
    fragmentStage.pName = "main";
    const WorldOutputSpecialization output;
    if (sky && build.linearHdr) fragmentStage.pSpecializationInfo = &output.info;

    const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

    VkPipelineVertexInputStateCreateInfo vertexInput{};
    vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

    VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
    inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    inputAssembly.primitiveRestartEnable = VK_FALSE;

    VkViewport viewport{};
    viewport.x = 0.0F;
    viewport.y = 0.0F;
    viewport.width = static_cast<float>(build.swapchainExtent.width);
    viewport.height = static_cast<float>(build.swapchainExtent.height);
    viewport.minDepth = 0.0F;
    viewport.maxDepth = 1.0F;

    VkRect2D scissor{};
    scissor.offset = {0, 0};
    scissor.extent = build.swapchainExtent;

    VkPipelineViewportStateCreateInfo viewportState{};
    viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.pViewports = &viewport;
    viewportState.scissorCount = 1;
    viewportState.pScissors = &scissor;

    VkPipelineRasterizationStateCreateInfo rasterizer{};
    rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizer.depthClampEnable = VK_FALSE;
    rasterizer.rasterizerDiscardEnable = VK_FALSE;
    rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
    rasterizer.lineWidth = 1.0F;
    rasterizer.cullMode = VK_CULL_MODE_NONE;
    rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
    rasterizer.depthBiasEnable = VK_FALSE;

    VkPipelineMultisampleStateCreateInfo multisampling{};
    multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.sampleShadingEnable = VK_FALSE;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineColorBlendAttachmentState colorBlendAttachment{};
    colorBlendAttachment.colorWriteMask =
        VK_COLOR_COMPONENT_R_BIT |
        VK_COLOR_COMPONENT_G_BIT |
        VK_COLOR_COMPONENT_B_BIT |
        VK_COLOR_COMPONENT_A_BIT;
    colorBlendAttachment.blendEnable = forBloom || ao;
    if (ao) {
        colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ZERO;
        colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_SRC_COLOR;
        colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    } else if (forBloom) {
        colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE;
        colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    }

    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.logicOpEnable = VK_FALSE;
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &colorBlendAttachment;

    VkPipelineDepthStencilStateCreateInfo depthStencil{};
    depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depthStencil.depthTestEnable = sky ? VK_TRUE : VK_FALSE;
    depthStencil.depthWriteEnable = VK_FALSE;
    depthStencil.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
    depthStencil.depthBoundsTestEnable = VK_FALSE;
    depthStencil.stencilTestEnable = VK_FALSE;

    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    if (!sky) pushConstantRange.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.size = ao ? 6U * sizeof(float) : !sky ? 2U * sizeof(float) : static_cast<std::uint32_t>(sizeof(SkyPushConstants));

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
    if (!sky) {
        pipelineLayoutInfo.setLayoutCount = 1;
        pipelineLayoutInfo.pSetLayouts = &descriptor;
    }
    if (!vkOk(createDeviceObject(build.device(), pipelineLayoutInfo, layout, vkCreatePipelineLayout), "vkCreatePipelineLayout(fullscreen)")) {
        vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
        vkDestroyShaderModule(build.device(), vertexShader, nullptr);
        build.finishPipelineCreate(false);
        return false;
    }
    build.setObjectName(vulkanObjectHandle(layout), VK_OBJECT_TYPE_PIPELINE_LAYOUT,
        "NovaCore " + label + " Layout");

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = shaderStages;
    pipelineInfo.pVertexInputState = &vertexInput;
    pipelineInfo.pInputAssemblyState = &inputAssembly;
    pipelineInfo.pViewportState = &viewportState;
    const VkDynamicState dimensions[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo dynamic{};
    dynamic.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamic.dynamicStateCount = 2;
    dynamic.pDynamicStates = dimensions;
    if (reduce) pipelineInfo.pDynamicState = &dynamic;
    pipelineInfo.pRasterizationState = &rasterizer;
    pipelineInfo.pMultisampleState = &multisampling;
    pipelineInfo.pDepthStencilState = &depthStencil;
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.layout = layout;
    pipelineInfo.renderPass = build.renderPass;
    pipelineInfo.subpass = 0;

    VkPipeline candidate = VK_NULL_HANDLE;
    const bool success = vkOk(
        vkCreateGraphicsPipelines(build.device(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &candidate),
        "vkCreateGraphicsPipelines(fullscreen)");

    vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
    vkDestroyShaderModule(build.device(), vertexShader, nullptr);

    if (success) {
        pipeline = candidate;
        build.setObjectName(vulkanObjectHandle(pipeline), VK_OBJECT_TYPE_PIPELINE,
            "NovaCore " + label + " Pipeline");
        core::logInfo("render", "Vulkan " + label + " pipeline created");
    }
    build.finishPipelineCreate(success);
    return success;
}

} // namespace novacore::render::detail
#endif
