#include "VulkanRenderTargets.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../VulkanObjectHandle.hpp"
#include "../resources/VulkanMemoryType.hpp"
#include "../resources/CreateDeviceObject.hpp"
#include "../../VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"
#include <array>
#include <string>

namespace novacore::render::detail {

bool VulkanRenderTargets::create(VulkanDeviceContext& deviceContext, VkFormat colorFormat,
                                 VkExtent2D extent, std::span<const VkImageView> colorViews) {
    return createRenderPass(deviceContext, colorFormat, Pass::World, renderPass) &&
        createDepthResources(deviceContext, extent) && createFramebuffers(deviceContext, extent, colorViews);
}

bool VulkanRenderTargets::createOverlayPass(VulkanDeviceContext& deviceContext, VkFormat colorFormat) {
    return createRenderPass(deviceContext, colorFormat, Pass::Overlay, overlayPass);
}

bool VulkanRenderTargets::createOcclusionPasses(VulkanDeviceContext& context, VkFormat format) {
    return createRenderPass(context, format, Pass::BeforeOcclusion, beforeOcclusion) &&
           createRenderPass(context, format, Pass::AfterOcclusion, afterOcclusion);
}

bool VulkanRenderTargets::createRenderPass(VulkanDeviceContext& deviceContext, VkFormat swapchainFormat,
                                            Pass pass, VkRenderPass& handle) {
    // All four variants share attachment formats, subpass references and dependencies.
    // Only the AO source stores depth. Normal frames keep the discard path.
    const bool resume = pass == Pass::AfterOcclusion;
    const bool overlay = pass == Pass::Overlay || resume;
    const bool save = pass == Pass::BeforeOcclusion;
    VkAttachmentDescription colorAttachment{};
    colorAttachment.format = swapchainFormat;
    colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    colorAttachment.loadOp = overlay ? VK_ATTACHMENT_LOAD_OP_LOAD : VK_ATTACHMENT_LOAD_OP_CLEAR;
    colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    colorAttachment.initialLayout = overlay ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED;
    colorAttachment.finalLayout = save ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference colorReference{};
    colorReference.attachment = 0;
    colorReference.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkAttachmentDescription depthAttachment{};
    depthAttachment.format = depthFormat;
    depthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    depthAttachment.loadOp = resume ? VK_ATTACHMENT_LOAD_OP_LOAD : overlay ? VK_ATTACHMENT_LOAD_OP_DONT_CARE : VK_ATTACHMENT_LOAD_OP_CLEAR;
    depthAttachment.storeOp = save ? VK_ATTACHMENT_STORE_OP_STORE : VK_ATTACHMENT_STORE_OP_DONT_CARE;
    depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    depthAttachment.initialLayout = resume ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED;
    depthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkAttachmentReference depthReference{};
    depthReference.attachment = 1;
    depthReference.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &colorReference;
    subpass.pDepthStencilAttachment = &depthReference;

    VkSubpassDependency dependency{};
    dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
    dependency.dstSubpass = 0;
    dependency.srcStageMask =
        VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
        VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
        VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    // The HUD continuation and the next submitted frame share this depth
    // image. Even a DONT_CARE store is an attachment write before its reuse.
    dependency.srcAccessMask =
        VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    dependency.dstStageMask = dependency.srcStageMask;
    dependency.dstAccessMask =
        VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
        VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    dependency.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

    const std::array<VkAttachmentDescription, 2> attachments{colorAttachment, depthAttachment};

    VkRenderPassCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    createInfo.attachmentCount = static_cast<std::uint32_t>(attachments.size());
    createInfo.pAttachments = attachments.data();
    createInfo.subpassCount = 1;
    createInfo.pSubpasses = &subpass;
    createInfo.dependencyCount = 1;
    createInfo.pDependencies = &dependency;

    if (!vkOk(createDeviceObject(deviceContext.device(), createInfo, handle, vkCreateRenderPass), "vkCreateRenderPass")) {
        return false;
    }
    const char* name = save ? "NovaCore opaque world" : resume ? "NovaCore world continuation" :
        overlay ? "NovaCore HUD continuation" : "NovaCore World RenderPass";
    deviceContext.setObjectName(vulkanObjectHandle(handle), VK_OBJECT_TYPE_RENDER_PASS, name);
    return true;
}

bool VulkanRenderTargets::createDepthResources(VulkanDeviceContext& deviceContext, VkExtent2D swapchainExtent) {
    VkImageCreateInfo imageInfo{};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.extent.width = swapchainExtent.width;
    imageInfo.extent.height = swapchainExtent.height;
    imageInfo.extent.depth = 1;
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.format = depthFormat;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    imageInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
    VkImageFormatProperties support{};
    sampleable = vkGetPhysicalDeviceImageFormatProperties(deviceContext.physicalDevice(), depthFormat,
        imageInfo.imageType, imageInfo.tiling, imageInfo.usage | VK_IMAGE_USAGE_SAMPLED_BIT, 0, &support) == VK_SUCCESS &&
        support.maxExtent.width >= swapchainExtent.width && support.maxExtent.height >= swapchainExtent.height;
    if (sampleable) imageInfo.usage |= VK_IMAGE_USAGE_SAMPLED_BIT;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (!vkOk(vkCreateImage(deviceContext.device(), &imageInfo, nullptr, &depthImage), "vkCreateImage(depth)")) {
        return false;
    }
    deviceContext.setObjectName(vulkanObjectHandle(depthImage), VK_OBJECT_TYPE_IMAGE, "NovaCore Depth Image");

    VkMemoryRequirements memoryRequirements{};
    vkGetImageMemoryRequirements(deviceContext.device(), depthImage, &memoryRequirements);
    const auto memoryType = findVulkanMemoryType(deviceContext.physicalDevice(), memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (!memoryType.has_value()) {
        core::logWarning("render", "No suitable memory type for Vulkan depth image");
        return false;
    }

    VkMemoryAllocateInfo allocateInfo{};
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.allocationSize = memoryRequirements.size;
    allocateInfo.memoryTypeIndex = *memoryType;

    if (!vkOk(vkAllocateMemory(deviceContext.device(), &allocateInfo, nullptr, &depthMemory), "vkAllocateMemory(depth)")) {
        return false;
    }
    deviceContext.setObjectName(vulkanObjectHandle(depthMemory), VK_OBJECT_TYPE_DEVICE_MEMORY, "NovaCore Depth Memory");
    if (!vkOk(vkBindImageMemory(deviceContext.device(), depthImage, depthMemory, 0), "vkBindImageMemory(depth)")) {
        return false;
    }

    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.image = depthImage;
    viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    viewInfo.format = depthFormat;
    viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    viewInfo.subresourceRange.baseMipLevel = 0;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.baseArrayLayer = 0;
    viewInfo.subresourceRange.layerCount = 1;

    if (!vkOk(vkCreateImageView(deviceContext.device(), &viewInfo, nullptr, &depthImageView), "vkCreateImageView(depth)")) {
        return false;
    }
    deviceContext.setObjectName(vulkanObjectHandle(depthImageView), VK_OBJECT_TYPE_IMAGE_VIEW, "NovaCore Depth ImageView");
    return true;
}

bool VulkanRenderTargets::createFramebuffers(VulkanDeviceContext& deviceContext, VkExtent2D swapchainExtent,
                                             std::span<const VkImageView> swapchainImageViews) {
    framebuffers.resize(swapchainImageViews.size());
    for (std::size_t index = 0; index < swapchainImageViews.size(); ++index) {
        const std::array<VkImageView, 2> attachments{swapchainImageViews[index], depthImageView};

        VkFramebufferCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        createInfo.renderPass = renderPass;
        createInfo.attachmentCount = static_cast<std::uint32_t>(attachments.size());
        createInfo.pAttachments = attachments.data();
        createInfo.width = swapchainExtent.width;
        createInfo.height = swapchainExtent.height;
        createInfo.layers = 1;

        if (!vkOk(vkCreateFramebuffer(deviceContext.device(), &createInfo, nullptr, &framebuffers[index]), "vkCreateFramebuffer")) {
            return false;
        }
        deviceContext.setObjectName(
            vulkanObjectHandle(framebuffers[index]),
            VK_OBJECT_TYPE_FRAMEBUFFER,
            "NovaCore Framebuffer " + std::to_string(index));
    }
    return true;
}

void VulkanRenderTargets::destroyOverlayPass(VulkanDeviceContext& deviceContext) {
    vkDestroyRenderPass(deviceContext.device(), overlayPass, nullptr);
    overlayPass = VK_NULL_HANDLE;
}

void VulkanRenderTargets::destroy(VulkanDeviceContext& deviceContext) {
    for (auto framebuffer : framebuffers) {
        if (framebuffer != VK_NULL_HANDLE) {
            vkDestroyFramebuffer(deviceContext.device(), framebuffer, nullptr);
        }
    }
    framebuffers.clear();

    vkDestroyRenderPass(deviceContext.device(), beforeOcclusion, nullptr);
    vkDestroyRenderPass(deviceContext.device(), afterOcclusion, nullptr);
    beforeOcclusion = afterOcclusion = VK_NULL_HANDLE;

    if (renderPass != VK_NULL_HANDLE) {
        vkDestroyRenderPass(deviceContext.device(), renderPass, nullptr);
        renderPass = VK_NULL_HANDLE;
    }

    if (depthImageView != VK_NULL_HANDLE) {
        vkDestroyImageView(deviceContext.device(), depthImageView, nullptr);
        depthImageView = VK_NULL_HANDLE;
    }

    if (depthImage != VK_NULL_HANDLE) {
        vkDestroyImage(deviceContext.device(), depthImage, nullptr);
        depthImage = VK_NULL_HANDLE;
    }

    if (depthMemory != VK_NULL_HANDLE) {
        vkFreeMemory(deviceContext.device(), depthMemory, nullptr);
        depthMemory = VK_NULL_HANDLE;
    }
}
} // namespace novacore::render::detail
#endif
