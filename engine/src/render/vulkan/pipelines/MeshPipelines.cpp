#include "VulkanPipelineBuilders.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../passes/mesh/MeshInstanceStream.hpp"
#include "../VulkanObjectHandle.hpp"
#include "../resources/CreateDeviceObject.hpp"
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

[[nodiscard]] bool createWorldMeshPipeline(PipelineBuildTarget build, bool shadowed, bool textured, bool environment,
    const std::array<VkDescriptorSetLayout, 3>& layouts, VkPipelineLayout& outputLayout, VkPipeline& outputPipeline, bool instanced, bool reflection) {
    build.beginPipelineCreate();
    const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
    const std::string stem = textured ? (shadowed ? "world_mesh_textured_shadowed" : "world_mesh_textured")
                                      : (shadowed ? "world_mesh_shadowed" : "world_mesh");
    const auto vertexShaderBytes = readBinaryFile(shaderDirectory / (stem + (instanced ? "_instanced.vert.spv" : ".vert.spv")));
    const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / (reflection
        ? "planar_capture.frag.spv" : stem + (environment ? "_environment.frag.spv" : ".frag.spv")));
    if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
        build.skipPipelineCreate();
        core::logWarning("render", "Vulkan world mesh pipeline skipped because shader binaries are missing");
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
    // The planar pipeline reuses the world vertex shader with a mirrored
    // view matrix. Keep the vegetation field in its original world space.
    constexpr VkBool32 mirroredGrass = VK_TRUE;
    constexpr VkSpecializationMapEntry grassEntry{1, 0, sizeof(mirroredGrass)};
    const VkSpecializationInfo grassView{1, &grassEntry, sizeof(mirroredGrass), &mirroredGrass};
    if (reflection) vertexStage.pSpecializationInfo = &grassView;

    VkPipelineShaderStageCreateInfo fragmentStage{};
    fragmentStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragmentStage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    fragmentStage.module = fragmentShader;
    fragmentStage.pName = "main";
    const WorldOutputSpecialization output;
    if (build.linearHdr) fragmentStage.pSpecializationInfo = &output.info;

    const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

    const VkVertexInputBindingDescription bindings[]{
        {0, sizeof(VulkanMeshVertex), VK_VERTEX_INPUT_RATE_VERTEX},
        {1, sizeof(MeshInstanceData), VK_VERTEX_INPUT_RATE_INSTANCE},
    };
    std::array<VkVertexInputAttributeDescription, 14> attributes{{
        {0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(VulkanMeshVertex, position)},
        {1, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(VulkanMeshVertex, normal)},
        {2, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(VulkanMeshVertex, texcoord)},
        {3, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(VulkanMeshVertex, texcoord1)},
    }};
    // The second UV lane also carries grass weights when textures are off.
    std::uint32_t count = 4;
    if (instanced) {
        for (std::uint32_t i = 0; i < 4; ++i)
            attributes[count++] = {4 + i, 1, VK_FORMAT_R32G32B32A32_SFLOAT, i * 16};
        attributes[count++] = {8, 1, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(WorldMeshPushConstants, color)};
        attributes[count++] = {9, 1, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(WorldMeshPushConstants, normalRotation)};
        attributes[count++] = {10, 1, VK_FORMAT_R32G32B32_SFLOAT, offsetof(WorldMeshPushConstants, inverseScale)};
        attributes[count++] = {11, 1, VK_FORMAT_R32_UINT, offsetof(WorldMeshPushConstants, sunDirection)};
        attributes[count++] = {12, 1, VK_FORMAT_R32G32B32A32_UINT, offsetof(WorldMeshPushConstants, lightingMaterial)};
        attributes[count++] = {13, 1, VK_FORMAT_R32_UINT, offsetof(MeshInstanceData, reactive)};
    }

    VkPipelineVertexInputStateCreateInfo vertexInput{};
    vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertexInput.vertexBindingDescriptionCount = instanced ? 2U : 1U;
    vertexInput.pVertexBindingDescriptions = bindings;
    vertexInput.vertexAttributeDescriptionCount = count;
    vertexInput.pVertexAttributeDescriptions = attributes.data();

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
    pushConstantRange.size = static_cast<std::uint32_t>(sizeof(WorldMeshPushConstants));

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = environment ? 3U : 2U;
    pipelineLayoutInfo.pSetLayouts = layouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
    if (!vkOk(createDeviceObject(build.device(), pipelineLayoutInfo, outputLayout, vkCreatePipelineLayout),
              "vkCreatePipelineLayout(worldMesh)")) {
        vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
        vkDestroyShaderModule(build.device(), vertexShader, nullptr);
        build.finishPipelineCreate(false);
        return false;
    }
    build.setObjectName(vulkanObjectHandle(outputLayout), VK_OBJECT_TYPE_PIPELINE_LAYOUT,
                  "NovaCore WorldMesh PipelineLayout");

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

    VkPipeline pending{};
    const bool success =
        vkOk(vkCreateGraphicsPipelines(build.device(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &pending),
             "vkCreateGraphicsPipelines(worldMesh)");

    vkDestroyShaderModule(build.device(), fragmentShader, nullptr);
    vkDestroyShaderModule(build.device(), vertexShader, nullptr);

    if (success) {
        outputPipeline = pending;
        build.setObjectName(vulkanObjectHandle(outputPipeline), VK_OBJECT_TYPE_PIPELINE, "NovaCore WorldMesh Pipeline");
        core::logInfo("render", "Vulkan world mesh graphics pipeline created");
    }
    if (!success) {
        vkDestroyPipelineLayout(build.device(), outputLayout, nullptr);
        outputLayout = VK_NULL_HANDLE;
    }
    build.finishPipelineCreate(success);
    return success;
}

} // namespace novacore::render::detail
#endif
