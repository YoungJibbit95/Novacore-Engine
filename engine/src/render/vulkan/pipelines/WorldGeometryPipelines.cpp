#include "VulkanPipelineBuilders.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../VulkanShaderInterfaces.hpp"
#include "../passes/world/WorldBoxBatch.hpp"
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

[[nodiscard]] bool createWorldBoxPipeline(PipelineBuildTarget build, bool shadowed, const std::array<VkDescriptorSetLayout, 2>& layouts,
    VkPipelineLayout& outputLayout, VkPipeline& outputPipeline, bool instanced) {
    build.beginPipelineCreate();
    const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
    const auto* vertexName = instanced
        ? (shadowed ? "world_box_shadowed_instanced.vert.spv" : "world_box_instanced.vert.spv")
        : (shadowed ? "world_box_shadowed.vert.spv" : "world_box.vert.spv");
    const auto vertexShaderBytes = readBinaryFile(shaderDirectory / vertexName);
    const auto fragmentShaderBytes =
        readBinaryFile(shaderDirectory / (shadowed ? "world_box_shadowed.frag.spv" : "world_box.frag.spv"));
    if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
        build.skipPipelineCreate();
        core::logWarning("render", "Vulkan world box pipeline skipped because shader binaries are missing");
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
    if (build.linearHdr) fragmentStage.pSpecializationInfo = &output.info;

    const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

    VkPipelineVertexInputStateCreateInfo vertexInput{};
    vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    constexpr VkVertexInputBindingDescription binding{0, sizeof(WorldBoxInstance), VK_VERTEX_INPUT_RATE_INSTANCE};
    constexpr VkVertexInputAttributeDescription attributes[]{
        {0, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(WorldBoxInstance, centerReceiver)},
        {1, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(WorldBoxInstance, extent)},
        {2, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(WorldBoxInstance, color)}};
    if (instanced) {
        vertexInput.vertexBindingDescriptionCount = 1;
        vertexInput.pVertexBindingDescriptions = &binding;
        vertexInput.vertexAttributeDescriptionCount = 3;
        vertexInput.pVertexAttributeDescriptions = attributes;
    }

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
    colorBlendAttachment.blendEnable = VK_FALSE;

    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.logicOpEnable = VK_FALSE;
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &colorBlendAttachment;

    VkPipelineDepthStencilStateCreateInfo depthStencil{};
    depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depthStencil.depthTestEnable = VK_TRUE;
    depthStencil.depthWriteEnable = VK_TRUE;
    depthStencil.depthCompareOp = VK_COMPARE_OP_LESS;
    depthStencil.depthBoundsTestEnable = VK_FALSE;
    depthStencil.stencilTestEnable = VK_FALSE;

    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = static_cast<std::uint32_t>(sizeof(WorldBoxPushConstants));

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = static_cast<std::uint32_t>(layouts.size());
    pipelineLayoutInfo.pSetLayouts = layouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
    if (!vkOk(vkCreatePipelineLayout(build.device(), &pipelineLayoutInfo, nullptr, &outputLayout),
              "vkCreatePipelineLayout(worldBox)")) {
        vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
        vkDestroyShaderModule(build.device(), vertexShader, nullptr);
        build.finishPipelineCreate(false);
        return false;
    }
    build.setObjectName(vulkanObjectHandle(outputLayout), VK_OBJECT_TYPE_PIPELINE_LAYOUT,
                  "NovaCore WorldBox PipelineLayout");

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = shaderStages;
    pipelineInfo.pVertexInputState = &vertexInput;
    pipelineInfo.pInputAssemblyState = &inputAssembly;
    pipelineInfo.pViewportState = &viewportState;
    pipelineInfo.pRasterizationState = &rasterizer;
    pipelineInfo.pMultisampleState = &multisampling;
    pipelineInfo.pDepthStencilState = &depthStencil;
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.layout = outputLayout;
    pipelineInfo.renderPass = build.renderPass;
    pipelineInfo.subpass = 0;

    const bool success =
        vkOk(vkCreateGraphicsPipelines(build.device(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &outputPipeline),
             "vkCreateGraphicsPipelines(worldBox)");

    vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
    vkDestroyShaderModule(build.device(), vertexShader, nullptr);

    if (success) {
        build.setObjectName(vulkanObjectHandle(outputPipeline), VK_OBJECT_TYPE_PIPELINE, "NovaCore WorldBox Pipeline");
        core::logInfo("render", "Vulkan world box graphics pipeline created");
    }
    if (!success) {
        vkDestroyPipelineLayout(build.device(), outputLayout, nullptr);
        outputLayout = VK_NULL_HANDLE;
    }
    build.finishPipelineCreate(success);
    return success;
}

[[nodiscard]] bool createWorldLinePipeline(PipelineBuildTarget build, VkPipelineLayout& worldLinePipelineLayout, VkPipeline& worldLinePipeline) {
    build.beginPipelineCreate();
    const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
    const auto vertexShaderBytes = readBinaryFile(shaderDirectory / "world_line.vert.spv");
    const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / "world_line.frag.spv");
    if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
        build.skipPipelineCreate();
        core::logWarning("render", "Vulkan world line pipeline skipped because shader binaries are missing");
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

    const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

    VkPipelineVertexInputStateCreateInfo vertexInput{};
    vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

    VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
    inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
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
    colorBlendAttachment.blendEnable = VK_FALSE;

    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.logicOpEnable = VK_FALSE;
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &colorBlendAttachment;

    VkPipelineDepthStencilStateCreateInfo depthStencil{};
    depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depthStencil.depthTestEnable = VK_TRUE;
    depthStencil.depthWriteEnable = VK_FALSE;
    depthStencil.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
    depthStencil.depthBoundsTestEnable = VK_FALSE;
    depthStencil.stencilTestEnable = VK_FALSE;

    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = static_cast<std::uint32_t>(sizeof(WorldLinePushConstants));

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
    if (!vkOk(vkCreatePipelineLayout(build.device(), &pipelineLayoutInfo, nullptr, &worldLinePipelineLayout), "vkCreatePipelineLayout(worldLine)")) {
        vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
        vkDestroyShaderModule(build.device(), vertexShader, nullptr);
        build.finishPipelineCreate(false);
        return false;
    }
    build.setObjectName(
        vulkanObjectHandle(worldLinePipelineLayout),
        VK_OBJECT_TYPE_PIPELINE_LAYOUT,
        "NovaCore WorldLine PipelineLayout");

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = shaderStages;
    pipelineInfo.pVertexInputState = &vertexInput;
    pipelineInfo.pInputAssemblyState = &inputAssembly;
    pipelineInfo.pViewportState = &viewportState;
    pipelineInfo.pRasterizationState = &rasterizer;
    pipelineInfo.pMultisampleState = &multisampling;
    pipelineInfo.pDepthStencilState = &depthStencil;
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.layout = worldLinePipelineLayout;
    pipelineInfo.renderPass = build.renderPass;
    pipelineInfo.subpass = 0;

    const bool success = vkOk(
        vkCreateGraphicsPipelines(build.device(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &worldLinePipeline),
        "vkCreateGraphicsPipelines(worldLine)");

    vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
    vkDestroyShaderModule(build.device(), vertexShader, nullptr);

    if (success) {
        build.setObjectName(vulkanObjectHandle(worldLinePipeline), VK_OBJECT_TYPE_PIPELINE, "NovaCore WorldLine Pipeline");
        core::logInfo("render", "Vulkan world line graphics pipeline created");
    }
    build.finishPipelineCreate(success);
    return success;
}

} // namespace novacore::render::detail
#endif
