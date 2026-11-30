#include "VulkanPipelineBuilders.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../VulkanShaderInterfaces.hpp"
#include "../VulkanObjectHandle.hpp"
#include "../../ShaderModule.hpp"
#include "../../VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"

#include <array>
#include <filesystem>
#include <string>

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
#endif

namespace novacore::render::detail {

[[nodiscard]] bool createContactShadowPipeline(PipelineBuildTarget build, VkPipelineLayout& contactShadowPipelineLayout, VkPipeline& contactShadowPipeline) {
    build.beginPipelineCreate();
    const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
    const auto vertexShaderBytes = readBinaryFile(shaderDirectory / "contact_shadow.vert.spv");
    const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / "contact_shadow.frag.spv");
    if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
        build.skipPipelineCreate();
        core::logWarning("render", "Vulkan contact shadow pipeline skipped because shader binaries are missing");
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

    std::array<VkPipelineShaderStageCreateInfo, 2> stages{};
    stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = vertexShader;
    stages[0].pName = "main";
    stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = fragmentShader;
    stages[1].pName = "main";

    VkPipelineVertexInputStateCreateInfo vertexInput{};
    vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
    inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    VkViewport viewport{};
    viewport.width = static_cast<float>(build.swapchainExtent.width);
    viewport.height = static_cast<float>(build.swapchainExtent.height);
    viewport.maxDepth = 1.0F;
    VkRect2D scissor{{0, 0}, build.swapchainExtent};
    VkPipelineViewportStateCreateInfo viewportState{};
    viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.pViewports = &viewport;
    viewportState.scissorCount = 1;
    viewportState.pScissors = &scissor;

    VkPipelineRasterizationStateCreateInfo rasterizer{};
    rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
    rasterizer.lineWidth = 1.0F;
    rasterizer.cullMode = VK_CULL_MODE_NONE;
    rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
    rasterizer.depthBiasEnable = VK_TRUE;
    rasterizer.depthBiasConstantFactor = -1.0F;
    rasterizer.depthBiasSlopeFactor = -1.0F;

    VkPipelineMultisampleStateCreateInfo multisampling{};
    multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineColorBlendAttachmentState blendAttachment{};
    blendAttachment.colorWriteMask =
        VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
        VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    blendAttachment.blendEnable = VK_TRUE;
    blendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    blendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    blendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
    blendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    blendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    blendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &blendAttachment;

    VkPipelineDepthStencilStateCreateInfo depthStencil{};
    depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depthStencil.depthTestEnable = VK_TRUE;
    depthStencil.depthWriteEnable = VK_FALSE;
    depthStencil.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;

    VkPushConstantRange pushRange{};
    pushRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushRange.size = static_cast<std::uint32_t>(sizeof(ContactShadowPushConstants));
    VkPipelineLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layoutInfo.pushConstantRangeCount = 1;
    layoutInfo.pPushConstantRanges = &pushRange;
    if (!vkOk(
            vkCreatePipelineLayout(build.device(), &layoutInfo, nullptr, &contactShadowPipelineLayout),
            "vkCreatePipelineLayout(contactShadow)")) {
        vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
        vkDestroyShaderModule(build.device(), vertexShader, nullptr);
        build.finishPipelineCreate(false);
        return false;
    }

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = static_cast<std::uint32_t>(stages.size());
    pipelineInfo.pStages = stages.data();
    pipelineInfo.pVertexInputState = &vertexInput;
    pipelineInfo.pInputAssemblyState = &inputAssembly;
    pipelineInfo.pViewportState = &viewportState;
    pipelineInfo.pRasterizationState = &rasterizer;
    pipelineInfo.pMultisampleState = &multisampling;
    pipelineInfo.pDepthStencilState = &depthStencil;
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.layout = contactShadowPipelineLayout;
    pipelineInfo.renderPass = build.renderPass;
    const bool success = vkOk(
        vkCreateGraphicsPipelines(build.device(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &contactShadowPipeline),
        "vkCreateGraphicsPipelines(contactShadow)");

    vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
    vkDestroyShaderModule(build.device(), vertexShader, nullptr);
    if (success) {
        build.setObjectName(vulkanObjectHandle(contactShadowPipeline), VK_OBJECT_TYPE_PIPELINE, "NovaCore Contact Shadow Pipeline");
        build.setObjectName(vulkanObjectHandle(contactShadowPipelineLayout), VK_OBJECT_TYPE_PIPELINE_LAYOUT, "NovaCore Contact Shadow PipelineLayout");
        core::logInfo("render", "Vulkan contact shadow graphics pipeline created");
    }
    build.finishPipelineCreate(success);
    return success;

}

} // namespace novacore::render::detail

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
