#include "PlanarReflectionPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "PlanarView.hpp"
#include "../mesh/MeshDrawConstants.hpp"
#include "../mesh/MeshDrawMath.hpp"
#include "../../resources/CreateDeviceObject.hpp"
#include "../../resources/VulkanMemoryType.hpp"
#include "novacore/core/Log.hpp"

namespace novacore::render::detail {
namespace {

constexpr auto colorFormat = VK_FORMAT_R16G16B16A16_SFLOAT;
constexpr auto depthFormat = VK_FORMAT_D32_SFLOAT;

// Valid only during one recording. Adjacent placements often share a
// resource, but never trust a bound from an earlier pose or frame slot.
struct ReflectionBounds {
    const GpuMeshResourceMap& meshes;
    std::uint32_t slot;
    MeshResourceHandle previous{};
    const GpuMeshAsset* asset{};

    [[nodiscard]] CameraBounds get(const RenderMesh3D& mesh, bool receiver) {
        if (!mesh.mesh.isValid() || mesh.layer != RenderMeshLayer::World || mesh.skyPanorama ||
            !finiteVec3(mesh.position) || !meshInverseScale(mesh)) return {};
        if (previous != mesh.mesh) {
            previous = mesh.mesh;
            const auto it = meshes.find(resourceKey(previous));
            asset = it == meshes.end() ? nullptr : &it->second;
            if (asset && (asset->state != GpuMeshState::Resident || !asset->materialTextures ||
                          asset->hasGpuPose(slot))) asset = nullptr;
        }
        if (!asset) return {};
        const auto& local = asset->cameraBounds[slot];
        if (mesh.pitchDegrees == 0 && mesh.rollDegrees == 0) {
            // Yaw cannot flatten a tall prop into a rain receiver.
            const auto y = std::abs(mesh.scale.y) * local.extent.y;
            if (receiver && y > planar::maxReceiverHalfHeight) return {};
            if (mesh.yawDegrees == 0) {
                const auto& s = mesh.scale;
                const auto& c = local.center;
                return {{s.x*c.x + mesh.position.x, s.y*c.y + mesh.position.y, s.z*c.z + mesh.position.z},
                        {std::abs(s.x)*local.extent.x, y, std::abs(s.z)*local.extent.z}, local.valid};
            }
        }
        return worldCameraBounds(local, mesh_draw::modelMatrixForMesh(mesh));
    }
};

} // namespace

bool PlanarReflectionPass::createAttachment(VulkanDeviceContext& context, Attachment& target,
                                            VkFormat format, bool depth) {
    const auto device = context.device();
    VkImageCreateInfo image{};
    image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image.imageType = VK_IMAGE_TYPE_2D;
    image.extent = {extent_.width, extent_.height, 1};
    image.mipLevels = image.arrayLayers = 1;
    image.format = format;
    image.samples = VK_SAMPLE_COUNT_1_BIT;
    image.tiling = VK_IMAGE_TILING_OPTIMAL;
    image.usage = depth ? VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT :
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    VkImageFormatProperties support{};
    if (vkGetPhysicalDeviceImageFormatProperties(context.physicalDevice(), format, image.imageType,
        image.tiling, image.usage, 0, &support) != VK_SUCCESS ||
        extent_.width > support.maxExtent.width || extent_.height > support.maxExtent.height ||
        createDeviceObject(device, image, target.image, vkCreateImage) != VK_SUCCESS) return false;

    VkMemoryRequirements requirements{};
    vkGetImageMemoryRequirements(device, target.image, &requirements);
    auto type = findVulkanMemoryType(context.physicalDevice(), requirements.memoryTypeBits,
                                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (!type) return false;
    VkMemoryAllocateInfo allocation{};
    allocation.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation.allocationSize = requirements.size;
    allocation.memoryTypeIndex = *type;
    if (createDeviceObject(device, allocation, target.memory, vkAllocateMemory) != VK_SUCCESS ||
        vkBindImageMemory(device, target.image, target.memory, 0) != VK_SUCCESS) return false;
    target.bytes = requirements.size;
    VkImageViewCreateInfo view{};
    view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view.image = target.image;
    view.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view.format = format;
    view.subresourceRange.aspectMask = depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    view.subresourceRange.levelCount = view.subresourceRange.layerCount = 1;
    return createDeviceObject(device, view, target.view, vkCreateImageView) == VK_SUCCESS;
}

bool PlanarReflectionPass::create(VulkanDeviceContext& context, PipelineBuildCounters& counters,
                                  VkExtent2D extent, VulkanMaterialTextures& textures) {
    extent_ = {planar::dimension(extent.width), planar::dimension(extent.height)};
    VkFormatProperties format{};
    vkGetPhysicalDeviceFormatProperties(context.physicalDevice(), colorFormat, &format);
    if (!(format.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT) ||
        !createAttachment(context, color_, colorFormat, false) ||
        !createAttachment(context, depth_, depthFormat, true)) return false;

    const VkAttachmentDescription attachments[]{
        {0, colorFormat, VK_SAMPLE_COUNT_1_BIT, VK_ATTACHMENT_LOAD_OP_CLEAR, VK_ATTACHMENT_STORE_OP_STORE,
         VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_ATTACHMENT_STORE_OP_DONT_CARE,
         VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
        {0, depthFormat, VK_SAMPLE_COUNT_1_BIT, VK_ATTACHMENT_LOAD_OP_CLEAR, VK_ATTACHMENT_STORE_OP_DONT_CARE,
         VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_ATTACHMENT_STORE_OP_DONT_CARE,
         VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL}};
    const VkAttachmentReference color{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    const VkAttachmentReference depth{1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &color;
    subpass.pDepthStencilAttachment = &depth;
    // UNDEFINED discards contents, not outstanding reads or depth writes.
    // These are full-image dependencies: distorted sampling crosses pixels.
    constexpr auto raster = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
        VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    constexpr auto writes = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    const VkSubpassDependency dependencies[]{
        {VK_SUBPASS_EXTERNAL, 0, raster | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, raster,
         writes | VK_ACCESS_SHADER_READ_BIT, writes | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT, 0},
        {0, VK_SUBPASS_EXTERNAL, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
         VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT, 0}};
    VkRenderPassCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    info.attachmentCount = 2;
    info.pAttachments = attachments;
    info.subpassCount = 1;
    info.pSubpasses = &subpass;
    info.dependencyCount = 2;
    info.pDependencies = dependencies;
    if (createDeviceObject(context.device(), info, pass_, vkCreateRenderPass) != VK_SUCCESS) return false;

    const VkImageView views[]{color_.view, depth_.view};
    VkFramebufferCreateInfo framebuffer{};
    framebuffer.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebuffer.renderPass = pass_;
    framebuffer.attachmentCount = 2;
    framebuffer.pAttachments = views;
    framebuffer.width = extent_.width;
    framebuffer.height = extent_.height;
    framebuffer.layers = 1;
    if (createDeviceObject(context.device(), framebuffer, framebuffer_, vkCreateFramebuffer) != VK_SUCCESS) return false;
    const std::array<VkDescriptorSetLayout, 3> layouts{textures.emptyLayout(), textures.layout(), {}};
    if (!createWorldMeshPipeline({context, pass_, extent_, counters}, false, true, false, layouts,
                                 layout_, pipeline_, false, true)) return false;
    textures.setReflectionView(color_.view);
    return true;
}

void PlanarReflectionPass::destroy(VkDevice device, VulkanMaterialTextures& textures) {
    if (color_.view && pipeline_) textures.setReflectionView(VK_NULL_HANDLE);
    if (pipeline_) vkDestroyPipeline(device, pipeline_, nullptr);
    if (layout_) vkDestroyPipelineLayout(device, layout_, nullptr);
    if (framebuffer_) vkDestroyFramebuffer(device, framebuffer_, nullptr);
    if (pass_) vkDestroyRenderPass(device, pass_, nullptr);
    for (auto* a : {&color_, &depth_}) {
        if (a->view) vkDestroyImageView(device, a->view, nullptr);
        if (a->image) vkDestroyImage(device, a->image, nullptr);
        if (a->memory) vkFreeMemory(device, a->memory, nullptr);
    }
    *this = {};
}

std::optional<float> PlanarReflectionPass::record(VulkanDeviceContext& context, PipelineBuildCounters& counters,
    VkCommandBuffer command, VkExtent2D extent, const RenderFrameInfo& frame, const Mat4& clip,
    GpuMeshResourceMap& meshes, VulkanMaterialTextures& textures, std::uint32_t slot, std::uint64_t serial,
    bool environmentReady) {
    draws_ = indices_ = 0;
    depthReceiver_ = false;
    if (!environmentReady || !frame.planarReflectionsEnabled || !frame.camera3D.enabled ||
        frame.debugView != RenderDebugView::Lit || !extent.width || !extent.height ||
        (attempted_ && !pipeline_)) return std::nullopt;

    const auto eye = frame.camera3D.position;
    planar::Receiver receiver;
    const auto view = cameraFrustum(clip);
    ReflectionBounds bounds{meshes, slot};
    for (const auto& mesh : frame.worldMeshes) {
        if (!planar::receiver(mesh) || (receiver.lake && !planar::water(mesh))) continue;
        const auto previous = receiver;
        receiver.consider(mesh, bounds.get(mesh, true), view, eye);
        if (receiver.score != previous.score || receiver.lake != previous.lake) {
            // Only the winning plane can supply the capture's depth. A rain
            // patch may be active when the lake is culled or still uploading.
            depthReceiver_ = frame.meshWaterDepthEnabled && receiver.lake &&
                std::ranges::any_of(bounds.asset->primitives, [](const auto& primitive) {
                    const auto& uv = primitive.texcoords1;
                    return !uv.empty() && uv.size() == primitive.vertexCount &&
                        uv.front().y == RenderFrameInfo::waterDepthTag;
                });
        }
    }
    if (!receiver.score) return std::nullopt;
    const auto reflection = planar::reflectView(clip, receiver.height);
    const auto frustum = cameraFrustum(reflection);
    if (!frustum.valid) return std::nullopt;
    planar::Candidates candidates;
    for (const auto& mesh : frame.worldMeshes) {
        if (planar::water(mesh)) continue;
        const auto box = bounds.get(mesh, false);
        if (!box.valid) continue;
        const auto capture = planar::grassCaptureBounds(box, eye, bounds.asset->hasGrassMotion, frame.grassMotion);
        candidates.consider(mesh, capture, frustum, eye, receiver, bounds.asset->indexCount, &frame.lighting);
    }
    if (!candidates.count) return std::nullopt;
    candidates.prioritize();
    if (!pipeline_ && !create(context, counters, extent, textures)) {
        destroy(context.device(), textures);
        attempted_ = true;
        core::logWarning("render", "Planar reflection unavailable, using sky until swapchain recreation");
        return std::nullopt;
    }

    VkClearValue clear[2]{};
    clear[1].depthStencil = {1.F, 0};
    VkRenderPassBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    begin.renderPass = pass_;
    begin.framebuffer = framebuffer_;
    begin.renderArea.extent = extent_;
    begin.clearValueCount = 2;
    begin.pClearValues = clear;
    vkCmdBeginRenderPass(command, &begin, VK_SUBPASS_CONTENTS_INLINE);
    vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);
    const auto lighting = packMeshLayerLighting(frame.lighting);
    for (std::size_t n = 0; n < candidates.count && draws_ < planar::maxDraws; ++n) {
        const auto& mesh = *candidates.items[n].mesh;
        auto& asset = meshes.find(resourceKey(mesh.mesh))->second;
        const auto transform = *meshNormalTransform(mesh);
        const auto mvp = multiply(reflection, mesh_draw::modelMatrixForMesh(mesh));
        for (std::size_t i = 0; i < asset.primitives.size() && draws_ < planar::maxDraws; ++i) {
            const auto& primitive = asset.primitives[i];
            const auto vertices = asset.drawVertices(i, slot).buffer;
            const auto indices = primitive.drawIndices(GeometryLod::Far);
            if (!vertices || !indices.buffer || !indices.count || indices.count > planar::maxIndices - indices_) continue;
            const assets::GltfMaterialData* material = nullptr;
            auto color = mesh.color;
            if (primitive.materialIndex >= 0 && static_cast<std::size_t>(primitive.materialIndex) < asset.materials.size()) {
                material = &asset.materials[primitive.materialIndex];
                if (material->alphaMode != "OPAQUE" || material->baseColorFactor[3] < 1.F) continue;
                for (int c = 0; c < 3; ++c) color[c] *= material->baseColorFactor[c];
            }
            const auto constants = mesh_draw::pushConstantsForMesh(mvp, mesh, transform, frame.lighting,
                                                                    lighting, color, material, true);
            textures.bind(command, layout_, *asset.materialTextures, primitive.materialIndex,
                          slot, RenderMeshLayer::World, false);
            constexpr VkDeviceSize offset = 0;
            vkCmdBindVertexBuffers(command, 0, 1, &vertices, &offset);
            vkCmdBindIndexBuffer(command, indices.buffer, 0, indices.type);
            vkCmdPushConstants(command, layout_, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                               0, sizeof(constants), &constants);
            vkCmdDrawIndexed(command, indices.count, 1, 0, 0, 0);
            asset.lastTouchedFrame = serial;
            indices_ += indices.count;
            ++draws_;
        }
    }
    vkCmdEndRenderPass(command);
    return draws_ ? std::optional<float>(receiver.height) : std::nullopt;
}

} // namespace novacore::render::detail
#endif
