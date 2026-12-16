#include "VulkanMaterialTextures.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "vulkan/resources/CreateDeviceObject.hpp"
#endif

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../assets/ImageDecoder.hpp"
#include "DirectionalShadowMath.hpp"
#include "MaterialBaseMip.hpp"
#include "MaterialScalarPacking.hpp"
#include "MaterialTextureMath.hpp"
#include "SkyEnvironment.hpp"
#include "vulkan/materials/MaterialBlockCompression.hpp"
#include "vulkan/materials/MaterialFrame.hpp"
#include "vulkan/materials/MaterialStreaming.hpp"
#include "novacore/core/Log.hpp"
#include <bit>
#include <cstdio>
#include <cstring>
#include <exception>
#include <future>
#include <map>

namespace novacore::render {
namespace {
struct TextureBuffer final {
    VkDevice device{};
    VkBuffer buffer{};
    VkDeviceMemory memory{};
    void* mapped = nullptr;
    ~TextureBuffer() {
        if (mapped) {
            vkUnmapMemory(device, memory);
        }
        if (buffer) {
            vkDestroyBuffer(device, buffer, nullptr);
        }
        if (memory) {
            vkFreeMemory(device, memory, nullptr);
        }
    }
};
struct TextureImage final {
    VkDevice device{};
    VkImage image{};
    VkDeviceMemory memory{};
    VkImageView view{};
    // Cache by channel contract, not the physical format of a compact backing image.
    VkFormat sourceFormat{};
    std::uint32_t mipLevels = 1;
    bool completeMipChain = false;
    std::uint64_t hash = 0;
    detail::MaterialImageAllocation allocation;
    std::shared_ptr<const std::vector<std::uint8_t>> source;
    ~TextureImage() {
        if (view) {
            vkDestroyImageView(device, view, nullptr);
        }
        if (image) {
            vkDestroyImage(device, image, nullptr);
        }
        if (memory) {
            vkFreeMemory(device, memory, nullptr);
        }
    }
};
struct PendingTextureUpload final {
    VkCommandPool pool{};
    VkQueue queue{};
    VkCommandBuffer command{};
    std::unique_ptr<TextureBuffer> staging;
    std::shared_ptr<TextureImage> image;
};
VkSamplerAddressMode addressMode(int value) {
    return value == 33071   ? VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE
           : value == 33648 ? VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT
                            : VK_SAMPLER_ADDRESS_MODE_REPEAT;
}
bool validSampler(const assets::GltfSamplerData& sampler) {
    const auto wrap = [](int value) { return value == 10497 || value == 33071 || value == 33648; };
    return (sampler.magFilter == 9728 || sampler.magFilter == 9729) &&
           (sampler.minFilter == 9728 || sampler.minFilter == 9729 || detail::materialSamplerUsesMips(sampler)) &&
           wrap(sampler.wrapS) && wrap(sampler.wrapT);
}
constexpr auto materialTextureCount = detail::materialOcclusionSlot + 1;
constexpr auto materialBindingCount = 2 + materialTextureCount;

std::array<int, materialTextureCount> textureIndices(const assets::GltfMaterialData& material) {
    return {material.baseColorTextureIndex, material.metallicRoughnessTextureIndex, material.normalTextureIndex,
            material.emissiveTextureIndex, material.occlusionTextureIndex};
}
bool hasRequiredUvs(const assets::GltfMeshData& mesh, std::size_t material,
                    const detail::MaterialTextureUniforms& uniforms) {
    const auto indices = textureIndices(mesh.materials[material]);
    for (const auto& primitive : mesh.primitives) {
        if (primitive.materialIndex != static_cast<int>(material)) {
            continue;
        }
        if (indices[2] >= 0 && primitive.normals.size() != primitive.positions.size()) {
            return false;
        }
        for (std::size_t slot = 0; slot < uniforms.uvSets.size(); ++slot) {
            if (indices[slot] < 0) {
                continue;
            }
            const auto& uv = uniforms.uvSets[slot] == 1 ? primitive.texcoords1 : primitive.texcoords;
            if (uv.size() != primitive.positions.size() || uv.empty()) {
                return false;
            }
        }
    }
    return true;
}

bool hasOcclusionUvs(const assets::GltfMeshData& mesh, std::size_t material, std::uint32_t texCoord) {
    return std::ranges::none_of(mesh.primitives, [&](const auto& primitive) {
        if (primitive.materialIndex != static_cast<int>(material)) {
            return false;
        }
        const auto& uv = texCoord == 1 ? primitive.texcoords1 : primitive.texcoords;
        return uv.size() != primitive.positions.size() || uv.empty();
    });
}
} // namespace

struct VulkanMaterialTextures::Asset final {
    VkDevice device{};
    VkDescriptorPool pool{};
    std::unique_ptr<TextureBuffer> uniforms;
    std::vector<std::vector<VkDescriptorSet>> sets;
    std::vector<std::shared_ptr<TextureImage>> images;
    std::vector<MapUsage> usage;
    ~Asset() {
        if (pool) {
            vkDestroyDescriptorPool(device, pool, nullptr);
        }
    }
    [[nodiscard]] std::size_t index(int material) const {
        const auto count = sets.size() - 1;
        return material >= 0 && static_cast<std::size_t>(material) < count ? static_cast<std::size_t>(material) : count;
    }
};

struct VulkanMaterialTextures::Stream final {
    std::shared_ptr<Asset> asset;
    std::vector<bool> referenced;
    std::vector<detail::MaterialImageRequirements> requirements;
    detail::MaterialStreamCursor<TextureImage, materialTextureCount> cursor;
};

struct VulkanMaterialTextures::Impl final {
    detail::MaterialStreamBudget streamBudget;
    bool blockCompression = false;
    VkPhysicalDevice physical{};
    VkDevice device{};
    VkDescriptorSetLayout layout{};
    VkDescriptorSetLayout emptyLayout{};
    VkDescriptorSetLayout frameLayout{};
    VkDescriptorPool framePool{};
    std::vector<VkDescriptorSet> frameSets;
    VkDeviceSize materialStride = 0;
    std::uint32_t cameraStride = 0;
    std::uint32_t slotCount = 0;
    std::vector<std::unique_ptr<TextureBuffer>> frames;
    std::array<std::shared_ptr<TextureImage>, 4> defaults;
    std::vector<std::weak_ptr<TextureImage>> cache;
    struct MaterialSampler {
        VkSampler handle{};
        bool anisotropic = false;
    };
    // The policy is fixed for the lifetime of this sampler cache and its descriptors.
    std::map<std::array<int, 5>, MaterialSampler> samplers;
    detail::MaterialAnisotropyPolicy anisotropy{};
    bool attemptedCore = false;
    bool ready = false;
    bool loggedOutputFormat = false;
    std::shared_ptr<detail::MaterialImageBudget> budget;
    // Inline storage already exists before submission: retaining a failed-wait
    // upload performs no host allocation while the device may still use it.
    std::optional<PendingTextureUpload> pendingUpload;
    VkDescriptorSetLayout environmentLayout{};
    VkDescriptorPool environmentPool{};
    VkDescriptorSet environmentSet{};
    VkSampler environmentSampler{}, brdfSampler{};
    std::shared_ptr<TextureImage> environmentImage, brdfImage;
    std::optional<detail::SkyRadianceSnapshot> environmentSource;
    detail::SkyEnvironmentGenerationGate environmentGate;
    struct GeneratedSky {
        detail::SkyEnvironmentPixels pixels;
        double generationMs;
    };
    std::future<GeneratedSky> skyJob;
    detail::SkyRadianceSnapshot jobSource{};
    bool environmentPrepared = false;
    bool loggedEnvironmentFallback = false;

    bool retirePendingUpload() {
        if (!pendingUpload) {
            return true;
        }
        const auto completion = vkQueueWaitIdle(pendingUpload->queue);
        if (completion != VK_SUCCESS && completion != VK_ERROR_DEVICE_LOST) {
            return false;
        }
        vkFreeCommandBuffers(device, pendingUpload->pool, 1, &pendingUpload->command);
        pendingUpload.reset();
        return true;
    }

    std::optional<std::uint32_t> memoryType(std::uint32_t mask, VkMemoryPropertyFlags flags) const {
        VkPhysicalDeviceMemoryProperties properties{};
        vkGetPhysicalDeviceMemoryProperties(physical, &properties);
        for (std::uint32_t i = 0; i < properties.memoryTypeCount; ++i) {
            if ((mask & (1U << i)) && (properties.memoryTypes[i].propertyFlags & flags) == flags) {
                return i;
            }
        }
        return std::nullopt;
    }
    bool allocate(const VkMemoryRequirements& requirements, VkMemoryPropertyFlags flags, VkDeviceMemory& result) {
        const auto type = memoryType(requirements.memoryTypeBits, flags);
        if (!type) {
            return false;
        }
        VkMemoryAllocateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        info.allocationSize = requirements.size;
        info.memoryTypeIndex = *type;
        return vkAllocateMemory(device, &info, nullptr, &result) == VK_SUCCESS;
    }
    std::unique_ptr<TextureBuffer> buffer(VkDeviceSize size, VkBufferUsageFlags usage) {
        auto result = std::make_unique<TextureBuffer>();
        result->device = device;
        VkBufferCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        info.size = size;
        info.usage = usage;
        info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        if (vkCreateBuffer(device, &info, nullptr, &result->buffer) != VK_SUCCESS) {
            return {};
        }
        VkMemoryRequirements requirements{};
        vkGetBufferMemoryRequirements(device, result->buffer, &requirements);
        if (!allocate(requirements, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                      result->memory) ||
            vkBindBufferMemory(device, result->buffer, result->memory, 0) != VK_SUCCESS ||
            vkMapMemory(device, result->memory, 0, VK_WHOLE_SIZE, 0, &result->mapped) != VK_SUCCESS) {
            return {};
        }
        return result;
    }

    bool supportsFilteredTexture(VkFormat format, bool generateMips) const {
        VkFormatProperties properties{};
        vkGetPhysicalDeviceFormatProperties(physical, format, &properties);
        auto required = VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
        if (generateMips) {
            required |= VK_FORMAT_FEATURE_BLIT_SRC_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT;
        }
        return (properties.optimalTilingFeatures & required) == static_cast<VkFormatFeatureFlags>(required);
    }

    std::shared_ptr<TextureImage> uploadPixels(std::uint32_t width, std::uint32_t height,
                                               std::span<const std::uint8_t> pixels, VkFormat format, bool generateMips,
                                               VkCommandPool pool, VkQueue queue, VkComponentMapping components = {},
                                               std::uint32_t layers = 1, std::uint32_t suppliedMipLevels = 0,
                                               std::span<const VkBufferImageCopy> suppliedCopies = {}) {
        if (pendingUpload || !supportsFilteredTexture(format, generateMips)) {
            return {};
        }
        auto result = std::make_shared<TextureImage>();
        result->device = device;
        result->sourceFormat = format;
        result->mipLevels =
            suppliedMipLevels
                ? suppliedMipLevels
                : (generateMips ? static_cast<std::uint32_t>(std::bit_width(std::max(width, height))) : 1);
        result->completeMipChain = generateMips || (width == 1 && height == 1);
        VkImageCreateInfo image{};
        image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        image.imageType = VK_IMAGE_TYPE_2D;
        image.flags = layers == 6 ? VkImageCreateFlags{VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT} : VkImageCreateFlags{0};
        image.format = format;
        image.extent = {width, height, 1};
        image.mipLevels = result->mipLevels;
        image.arrayLayers = layers;
        image.samples = VK_SAMPLE_COUNT_1_BIT;
        image.tiling = VK_IMAGE_TILING_OPTIMAL;
        image.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
                      (generateMips ? VkImageUsageFlags{VK_IMAGE_USAGE_TRANSFER_SRC_BIT} : VkImageUsageFlags{0});
        image.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        if (vkCreateImage(device, &image, nullptr, &result->image) != VK_SUCCESS) {
            return {};
        }
        VkMemoryRequirements requirements{};
        vkGetImageMemoryRequirements(device, result->image, &requirements);
        if (!result->allocation.reserve(budget, requirements.size)) {
            core::logWarning("render", "Material image budget rejected " + std::to_string(requirements.size) +
                                           " bytes (used " + std::to_string(budget ? budget->used : 0) + ", limit " +
                                           std::to_string(budget ? budget->limit : 0) + "); explicit texture fallback");
            return {};
        }
        if (!allocate(requirements, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, result->memory) ||
            vkBindImageMemory(device, result->image, result->memory, 0) != VK_SUCCESS) {
            return {};
        }
        auto staging = buffer(pixels.size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT);
        if (!staging) {
            return {};
        }
        std::memcpy(staging->mapped, pixels.data(), pixels.size());
        VkCommandBufferAllocateInfo allocation{};
        allocation.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocation.commandPool = pool;
        allocation.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocation.commandBufferCount = 1;
        VkCommandBuffer command{};
        if (vkAllocateCommandBuffers(device, &allocation, &command) != VK_SUCCESS) {
            return {};
        }
        VkCommandBufferBeginInfo begin{};
        begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        bool success = vkBeginCommandBuffer(command, &begin) == VK_SUCCESS;
        const auto transition = [&](std::uint32_t first, std::uint32_t count, VkImageLayout before, VkImageLayout after,
                                    VkAccessFlags sourceAccess, VkAccessFlags targetAccess,
                                    VkPipelineStageFlags sourceStage, VkPipelineStageFlags targetStage) {
            VkImageMemoryBarrier barrier{};
            barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            barrier.srcAccessMask = sourceAccess;
            barrier.dstAccessMask = targetAccess;
            barrier.oldLayout = before;
            barrier.newLayout = after;
            barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.image = result->image;
            barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, first, count, 0, layers};
            vkCmdPipelineBarrier(command, sourceStage, targetStage, 0, 0, nullptr, 0, nullptr, 1, &barrier);
        };
        if (success) {
            transition(0, result->mipLevels, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0,
                       VK_ACCESS_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT);
            VkBufferImageCopy copy{};
            copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            copy.imageExtent = {width, height, 1};
            vkCmdCopyBufferToImage(command, staging->buffer, result->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                   suppliedCopies.empty() ? 1U : static_cast<std::uint32_t>(suppliedCopies.size()),
                                   suppliedCopies.empty() ? &copy : suppliedCopies.data());
            auto previousWidth = static_cast<std::int32_t>(width);
            auto previousHeight = static_cast<std::int32_t>(height);
            for (std::uint32_t level = 1; generateMips && level < result->mipLevels; ++level) {
                transition(level - 1, 1, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                           VK_PIPELINE_STAGE_TRANSFER_BIT);
                const auto nextWidth = std::max(1, previousWidth / 2);
                const auto nextHeight = std::max(1, previousHeight / 2);
                VkImageBlit blit{};
                blit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level - 1, 0, 1};
                blit.srcOffsets[1] = {previousWidth, previousHeight, 1};
                blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level, 0, 1};
                blit.dstOffsets[1] = {nextWidth, nextHeight, 1};
                vkCmdBlitImage(command, result->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, result->image,
                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit, VK_FILTER_LINEAR);
                transition(level - 1, 1, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                           VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_SHADER_READ_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                           VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
                previousWidth = nextWidth;
                previousHeight = nextHeight;
            }
            transition(generateMips ? result->mipLevels - 1 : 0, generateMips ? 1 : result->mipLevels,
                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                       VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                       VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
            success = vkEndCommandBuffer(command) == VK_SUCCESS;
            if (success) {
                VkSubmitInfo submit{};
                submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
                submit.commandBufferCount = 1;
                submit.pCommandBuffers = &command;
                success = vkQueueSubmit(queue, 1, &submit, VK_NULL_HANDLE) == VK_SUCCESS;
                if (success) {
                    const auto completion = vkQueueWaitIdle(queue);
                    success = completion == VK_SUCCESS;
                    if (!success && completion != VK_ERROR_DEVICE_LOST) {
                        pendingUpload.emplace(PendingTextureUpload{pool, queue, command, std::move(staging), result});
                        core::logWarning("render", "Material upload completion unconfirmed; retaining "
                                                   "command/staging/image until queue completion");
                        return {};
                    }
                }
            }
        }
        vkFreeCommandBuffers(device, pool, 1, &command);
        if (!success) {
            return {};
        }
        VkImageViewCreateInfo view{};
        view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        view.image = result->image;
        view.viewType = layers == 6 ? VK_IMAGE_VIEW_TYPE_CUBE : VK_IMAGE_VIEW_TYPE_2D;
        view.format = format;
        view.components = components;
        view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, result->mipLevels, 0, layers};
        if (vkCreateImageView(device, &view, nullptr, &result->view) != VK_SUCCESS) {
            return {};
        }
        return result;
    }

    bool supportsSampledImage(VkFormat format, std::uint32_t size, std::uint32_t levels, bool cube) const {
        VkFormatProperties properties{};
        vkGetPhysicalDeviceFormatProperties(physical, format, &properties);
        constexpr auto required =
            VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
        if ((properties.optimalTilingFeatures & required) != required) {
            return false;
        }
        VkImageFormatProperties image{};
        return vkGetPhysicalDeviceImageFormatProperties(physical, format, VK_IMAGE_TYPE_2D, VK_IMAGE_TILING_OPTIMAL,
                                                        VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                                                        cube ? VkImageCreateFlags{VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT}
                                                             : VkImageCreateFlags{0},
                                                        &image) == VK_SUCCESS &&
               image.maxExtent.width >= size && image.maxExtent.height >= size && image.maxMipLevels >= levels &&
               image.maxArrayLayers >= (cube ? 6U : 1U);
    }

    bool createEnvironmentDescriptors() {
        if (!environmentLayout) {
            const std::array<VkDescriptorSetLayoutBinding, 2> bindings{
                {{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
                 {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr}}};
            VkDescriptorSetLayoutCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
            info.bindingCount = static_cast<std::uint32_t>(bindings.size());
            info.pBindings = bindings.data();
            if (vkCreateDescriptorSetLayout(device, &info, nullptr, &environmentLayout) != VK_SUCCESS) {
                return false;
            }
        }
        for (auto* sampler : {&environmentSampler, &brdfSampler}) {
            if (*sampler) {
                continue;
            }
            VkSamplerCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
            info.magFilter = VK_FILTER_LINEAR;
            info.minFilter = VK_FILTER_LINEAR;
            info.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
            info.addressModeU = info.addressModeV = info.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
            info.maxLod = sampler == &environmentSampler ? static_cast<float>(detail::skyCubeMipLevels - 1) : 0;
            if (vkCreateSampler(device, &info, nullptr, sampler) != VK_SUCCESS) {
                return false;
            }
        }
        if (!environmentPool) {
            const VkDescriptorPoolSize size{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 2};
            VkDescriptorPoolCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
            info.maxSets = 1;
            info.poolSizeCount = 1;
            info.pPoolSizes = &size;
            if (vkCreateDescriptorPool(device, &info, nullptr, &environmentPool) != VK_SUCCESS) {
                return false;
            }
        }
        if (!environmentSet) {
            VkDescriptorSetAllocateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
            info.descriptorPool = environmentPool;
            info.descriptorSetCount = 1;
            info.pSetLayouts = &environmentLayout;
            if (vkAllocateDescriptorSets(device, &info, &environmentSet) != VK_SUCCESS) {
                return false;
            }
        }
        return true;
    }

    void prepareEnvironment(const RenderFrameInfo& frame, VkCommandPool pool, VkQueue queue) {
        const auto source =
            frame.skyEnvironmentReflectionsEnabled ? detail::skyRadianceSnapshot(frame.sky) : std::nullopt;
        using Clock = std::chrono::steady_clock;
        const auto generate = environmentGate.observe(source, Clock::now(), !skyJob.valid());
        if (skyJob.valid() && source != jobSource &&
            skyJob.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            skyJob = {}; // Discard a completed stale result without transferring any Vulkan resource.
        }
        if (!source) {
            if (frame.skyEnvironmentReflectionsEnabled && !loggedEnvironmentFallback) {
                core::logWarning("render", "Sky specular IBL requires an active finite bounded linear sky; using R4");
                loggedEnvironmentFallback = true;
            }
            return;
        }
        if (environmentImage && brdfImage && environmentSet && source == environmentSource) {
            environmentPrepared = true;
            return;
        }
        const auto fallback = [&]() {
            environmentGate.finishAttempt(false);
            if (!loggedEnvironmentFallback) {
                core::logWarning("render", "Sky specular IBL generation/format/upload/budget unavailable; using R4");
                loggedEnvironmentFallback = true;
            }
        };
        GeneratedSky result;
        try {
            if (generate) {
                if (!supportsSampledImage(VK_FORMAT_R32G32B32A32_SFLOAT, detail::skyCubeSize,
                                              detail::skyCubeMipLevels, true) ||
                    !supportsSampledImage(VK_FORMAT_R32G32_SFLOAT, detail::skyBrdfSize, 1, false)) {
                    fallback();
                    return;
                }
                jobSource = *source;
                // The worker owns only an immutable radiance snapshot and the bounded pixel arrays.
                skyJob = std::async(std::launch::async, [sky = *source, includeBrdf = !brdfImage] {
                    const auto start = Clock::now();
                    auto pixels = detail::generateSkyEnvironment(sky, includeBrdf);
                    const auto ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
                    return GeneratedSky{std::move(pixels), ms};
                });
                if (!frame.waitForSkyEnvironment) return;
            }
            if (!skyJob.valid() || source != jobSource || environmentGate.stableCount < 2 ||
                (!frame.waitForSkyEnvironment && skyJob.wait_for(std::chrono::seconds(0)) != std::future_status::ready)) {
                return;
            }
            result = skyJob.get();
        } catch (const std::exception&) {
            fallback();
            return;
        }
        const auto started = Clock::now();
        const auto& pixels = result.pixels;
        const auto bytes = [](const std::vector<float>& values) {
            return std::span<const std::uint8_t>(reinterpret_cast<const std::uint8_t*>(values.data()),
                                                 values.size() * sizeof(float));
        };
        if (!brdfImage) {
            brdfImage = uploadPixels(detail::skyBrdfSize, detail::skyBrdfSize, bytes(pixels.brdf),
                                     VK_FORMAT_R32G32_SFLOAT, false, pool, queue);
            if (!brdfImage) {
                fallback();
                return;
            }
        }
        std::array<VkBufferImageCopy, detail::skyCubeMipLevels> copies{};
        VkDeviceSize offset = 0;
        for (std::uint32_t level = 0, size = detail::skyCubeSize; level < copies.size();
             ++level, size = std::max(1U, size / 2)) {
            copies[level].bufferOffset = offset;
            copies[level].imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level, 0, 6};
            copies[level].imageExtent = {size, size, 1};
            offset += static_cast<VkDeviceSize>(size) * size * 6 * 4 * sizeof(float);
        }
        const auto image =
            uploadPixels(detail::skyCubeSize, detail::skyCubeSize, bytes(pixels.cube), VK_FORMAT_R32G32B32A32_SFLOAT,
                         false, pool, queue, {}, 6, detail::skyCubeMipLevels, copies);
        if (!image || !createEnvironmentDescriptors()) {
            fallback();
            return;
        }
        // uploadPixels returned only after graphics queue completion. Every old
        // set/image use has finished before updating the immutable global set or
        // releasing its old image; no wait-OOM path can reach this replacement.
        const std::array<VkDescriptorImageInfo, 2> infos{
            {{environmentSampler, image->view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
             {brdfSampler, brdfImage->view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL}}};
        std::array<VkWriteDescriptorSet, 2> writes{};
        for (std::uint32_t i = 0; i < writes.size(); ++i) {
            writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            writes[i].dstSet = environmentSet;
            writes[i].dstBinding = i;
            writes[i].descriptorCount = 1;
            writes[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            writes[i].pImageInfo = &infos[i];
        }
        vkUpdateDescriptorSets(device, static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
        environmentImage = image;
        environmentSource = source;
        environmentGate.finishAttempt(true);
        environmentPrepared = true;
        loggedEnvironmentFallback = false;
        const auto elapsed =
            std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - started).count();
        core::logInfo("render", "Sky specular IBL worker_ms=" + std::to_string(result.generationMs) +
                                    " render_upload_ms=" + std::to_string(elapsed) +
                                    " shared_image_bytes=" + std::to_string(budget->used));
    }

    MaterialSampler sampler(const assets::GltfSamplerData& source, std::uint32_t levels) {
        if (!validSampler(source)) {
            return {};
        }
        const std::array key{source.magFilter, source.minFilter, source.wrapS, source.wrapT, static_cast<int>(levels)};
        if (const auto it = samplers.find(key); it != samplers.end()) {
            return it->second;
        }
        VkSamplerCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        info.magFilter = source.magFilter == 9728 ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
        info.minFilter = source.minFilter == 9728 || source.minFilter == 9984 || source.minFilter == 9986
                             ? VK_FILTER_NEAREST
                             : VK_FILTER_LINEAR;
        info.mipmapMode = source.minFilter == 9986 || source.minFilter == 9987 ? VK_SAMPLER_MIPMAP_MODE_LINEAR
                                                                               : VK_SAMPLER_MIPMAP_MODE_NEAREST;
        info.addressModeU = addressMode(source.wrapS);
        info.addressModeV = addressMode(source.wrapT);
        info.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
        info.maxLod = detail::materialSamplerUsesMips(source) ? static_cast<float>(levels - 1) : 0;
        info.maxAnisotropy = anisotropy.forSampler(source, levels);
        info.anisotropyEnable = info.maxAnisotropy > 1.0F ? VK_TRUE : VK_FALSE;
        MaterialSampler result{};
        if (vkCreateSampler(device, &info, nullptr, &result.handle) != VK_SUCCESS) {
            return {};
        }
        result.anisotropic = info.anisotropyEnable == VK_TRUE;
        samplers.emplace(key, result);
        return result;
    }

    std::shared_ptr<TextureImage> uploadLinearBlocks(const assets::detail::DecodedImage& decoded, VkFormat format,
                                                     bool mips, VkCommandPool pool, VkQueue queue,
                                                     VkComponentMapping components) {
        const bool scalar = format == VK_FORMAT_R8_UNORM;
        if (!blockCompression || (!scalar && format != VK_FORMAT_R8G8_UNORM)) return {};
        const auto bc = scalar ? VK_FORMAT_BC4_UNORM_BLOCK : VK_FORMAT_BC5_UNORM_BLOCK;
        const auto size = std::max(decoded.width, decoded.height);
        if (!supportsSampledImage(bc, size, mips ? std::bit_width(size) : 1U, false)) return {};
        const auto blocks = detail::compressMaterialBlocks(decoded.pixels, decoded.width, decoded.height,
                                                           scalar ? 1U : 2U, mips);
        if (!blocks) return {};
        std::array<VkBufferImageCopy, 32> copies{};
        for (std::uint32_t i = 0; i < blocks->count; ++i) {
            const auto [offset, width, height] = blocks->levels[i];
            copies[i].bufferOffset = offset;
            copies[i].imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, i, 0, 1};
            copies[i].imageExtent = {width, height, 1};
        }
        auto result = uploadPixels(decoded.width, decoded.height, blocks->bytes, bc, false, pool, queue, components,
                                   1, blocks->count, std::span{copies}.first(blocks->count));
        if (result) result->completeMipChain = mips;
        return result;
    }

    std::shared_ptr<TextureImage> image(const assets::GltfImageData& source, VkFormat format,
                                        detail::MaterialMipRequest request,
                                        VkCommandPool pool, VkQueue queue) {
        if (pendingUpload || !source.encodedBytes || source.encodedBytes->empty()) {
            return {};
        }
        const bool mips = request.generateChain;
        if (format == VK_FORMAT_R8G8_UNORM && !supportsFilteredTexture(format, mips)) {
            format = VK_FORMAT_R8G8B8A8_UNORM;
        }
        const auto hash = detail::imageContentHash(*source.encodedBytes);
        std::erase_if(cache, [](const auto& entry) { return entry.expired(); });
        for (const auto& entry : cache) {
            const auto candidate = entry.lock();
            const bool compatibleFormat = candidate && (candidate->sourceFormat == format ||
                (format == VK_FORMAT_R8G8_UNORM && candidate->sourceFormat == VK_FORMAT_R8G8B8A8_UNORM));
            // A non-mip sampler must still see the source at level zero.
            if (compatibleFormat && request.accepts(candidate->completeMipChain, candidate->allocation.reduced()) &&
                candidate->hash == hash && candidate->source &&
                detail::sameImageContent(candidate->source, source.encodedBytes)) {
                return candidate;
            }
        }
        if (!streamBudget.startImage()) return {};
        auto decoded = assets::detail::decodeGltfImage(*source.encodedBytes, source.mimeType);
        if (!decoded.ok()) {
            core::logWarning("render", "glTF image fallback: " + decoded.error);
            return {};
        }
        if (detail::collapseUniformMaterial(decoded.pixels)) {
            decoded.width = decoded.height = 1;
            decoded.pixels.resize(4);
        }
        const bool reduced = budget && budget->preferLowerBaseMip(decoded.width, decoded.height, request.allowReduction) &&
            detail::reduceMaterialBaseMip(decoded.pixels, decoded.width, decoded.height, format == VK_FORMAT_R8G8B8A8_SRGB);
        VkComponentMapping components{};
        const auto sourceFormat = format;
        const bool mr = format == VK_FORMAT_R8G8_UNORM;
        if ((mr || format == VK_FORMAT_R8G8B8A8_UNORM) && supportsFilteredTexture(VK_FORMAT_R8_UNORM, mips)) {
            const auto channels = mr ? detail::MaterialChannels::GreenBlue : detail::MaterialChannels::Rgba;
            if (const auto channelMap = detail::packScalarMaterial(decoded.pixels, channels)) {
                const auto swizzle = [](detail::ScalarChannel channel) {
                    if (channel == detail::ScalarChannel::Sample) return VK_COMPONENT_SWIZZLE_R;
                    return channel == detail::ScalarChannel::One ? VK_COMPONENT_SWIZZLE_ONE : VK_COMPONENT_SWIZZLE_ZERO;
                };
                components = {swizzle((*channelMap)[0]), swizzle((*channelMap)[1]),
                              swizzle((*channelMap)[2]), swizzle((*channelMap)[3])};
                format = VK_FORMAT_R8_UNORM;
            }
        }
        if (format == VK_FORMAT_R8G8_UNORM) {
            detail::packMetallicRoughness(decoded.pixels);
            // Preserve glTF G/B sampling for every mip using a view of the RG image.
            components = {VK_COMPONENT_SWIZZLE_ZERO, VK_COMPONENT_SWIZZLE_R,
                          VK_COMPONENT_SWIZZLE_G, VK_COMPONENT_SWIZZLE_ONE};
        } else if (format == VK_FORMAT_R8G8B8A8_UNORM && supportsFilteredTexture(VK_FORMAT_R8G8_UNORM, mips)) {
            if (const auto endpoints = detail::packLinearMaterialRg(decoded.pixels)) {
                components = {VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_G,
                              endpoints->blueOne ? VK_COMPONENT_SWIZZLE_ONE : VK_COMPONENT_SWIZZLE_ZERO,
                              endpoints->alphaOne ? VK_COMPONENT_SWIZZLE_ONE : VK_COMPONENT_SWIZZLE_ZERO};
                format = VK_FORMAT_R8G8_UNORM;
            }
        }
        auto result = uploadLinearBlocks(decoded, format, mips, pool, queue, components);
        const bool compressed = result != nullptr;
        if (!compressed && !pendingUpload) {
            result = uploadPixels(decoded.width, decoded.height, decoded.pixels, format, mips, pool, queue, components);
        }
        if (result) {
            result->sourceFormat = sourceFormat;
            result->hash = hash;
            result->source = source.encodedBytes;
            cache.push_back(result);
            result->allocation.markCached(reduced, compressed);
        }
        return result;
    }

    bool createFrames() {
        VkDescriptorSetLayoutCreateInfo empty{};
        empty.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        if (vkCreateDescriptorSetLayout(device, &empty, nullptr, &emptyLayout) != VK_SUCCESS) {
            return false;
        }
        const VkDescriptorSetLayoutBinding binding{0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        VkDescriptorSetLayoutCreateInfo descriptor{};
        descriptor.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        descriptor.bindingCount = 1;
        descriptor.pBindings = &binding;
        if (vkCreateDescriptorSetLayout(device, &descriptor, nullptr, &frameLayout) != VK_SUCCESS) {
            return false;
        }
        const VkDescriptorPoolSize poolSize{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, slotCount};
        VkDescriptorPoolCreateInfo pool{};
        pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        pool.maxSets = slotCount;
        pool.poolSizeCount = 1;
        pool.pPoolSizes = &poolSize;
        if (vkCreateDescriptorPool(device, &pool, nullptr, &framePool) != VK_SUCCESS) {
            return false;
        }
        for (std::uint32_t slot = 0; slot < slotCount; ++slot) {
            auto frame = buffer(detail::materialFrameLayerCount * VkDeviceSize{cameraStride}, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT);
            if (!frame) {
                return false;
            }
            VkDescriptorSetAllocateInfo alloc{};
            alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
            alloc.descriptorPool = framePool;
            alloc.descriptorSetCount = 1;
            alloc.pSetLayouts = &frameLayout;
            VkDescriptorSet set{};
            if (vkAllocateDescriptorSets(device, &alloc, &set) != VK_SUCCESS) {
                return false;
            }
            const VkDescriptorBufferInfo bufferInfo{frame->buffer, 0, sizeof(detail::MaterialFrameUniforms)};
            VkWriteDescriptorSet write{};
            write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            write.dstSet = set;
            write.descriptorCount = 1;
            write.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
            write.pBufferInfo = &bufferInfo;
            vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
            frameSets.push_back(set);
            frames.push_back(std::move(frame));
        }
        return true;
    }

    bool createCore(VkCommandPool pool, VkQueue queue) {
        std::array<VkDescriptorSetLayoutBinding, materialBindingCount> bindings{};
        bindings[0] = {0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1,
                       VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        bindings[1] = {1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        for (std::uint32_t i = 2; i < bindings.size(); ++i) {
            bindings[i] = {i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        }
        VkDescriptorSetLayoutCreateInfo descriptor{};
        descriptor.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        descriptor.bindingCount = static_cast<std::uint32_t>(bindings.size());
        descriptor.pBindings = bindings.data();
        if (detail::createDeviceObject(device, descriptor, layout, vkCreateDescriptorSetLayout) != VK_SUCCESS) {
            return false;
        }
        constexpr std::array<std::array<std::uint8_t, 4>, 4> pixels{
            {{255, 255, 255, 255}, {255, 255, 255, 255}, {128, 128, 255, 255}, {0, 0, 0, 255}}};
        decltype(defaults) pendingDefaults{};
        for (std::size_t i = 0; i < pendingDefaults.size(); ++i) {
            pendingDefaults[i] =
                uploadPixels(1, 1, pixels[i], i == 0 || i == 3 ? VK_FORMAT_R8G8B8A8_SRGB : VK_FORMAT_R8G8B8A8_UNORM,
                             false, pool, queue);
            if (!pendingDefaults[i]) return false;
        }
        defaults = std::move(pendingDefaults);
        return true;
    }
};

VulkanMaterialTextures::VulkanMaterialTextures() : impl_(std::make_unique<Impl>()) {}
VulkanMaterialTextures::~VulkanMaterialTextures() = default;
bool VulkanMaterialTextures::create(VkPhysicalDevice physical, VkDevice device, std::uint32_t slots,
                                    bool samplerAnisotropyEnabled, bool blockCompressionEnabled,
                                    const RendererCreateInfo& info) {
    impl_->blockCompression = info.materialBlockCompression && blockCompressionEnabled;
    impl_->streamBudget.limit = info.materialStreamImagesPerFrame;
    impl_->physical = physical;
    impl_->device = device;
    impl_->slotCount = slots;
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physical, &properties);
    impl_->anisotropy = detail::materialAnisotropyPolicy(samplerAnisotropyEnabled,
        properties.limits.maxSamplerAnisotropy, info.materialAnisotropy);
    const auto alignment = std::max<VkDeviceSize>(1, properties.limits.minUniformBufferOffsetAlignment);
    impl_->materialStride = (sizeof(detail::MaterialTextureUniforms) + alignment - 1) / alignment * alignment;
    impl_->cameraStride = detail::materialFrameStride(alignment);
    VkPhysicalDeviceMemoryProperties memory{};
    vkGetPhysicalDeviceMemoryProperties(physical, &memory);
    VkDeviceSize largestLocalHeap = 0;
    for (std::uint32_t i = 0; i < memory.memoryHeapCount; ++i) {
        if ((memory.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0) {
            largestLocalHeap = std::max(largestLocalHeap, memory.memoryHeaps[i].size);
        }
    }
    impl_->budget = std::make_shared<detail::MaterialImageBudget>();
    impl_->budget->limit = detail::materialImageLimit(largestLocalHeap, info.materialImageBudgetBytes);
    if (!impl_->createFrames()) {
        shutdown();
        return false;
    }
    core::logInfo("render", "Material trilinear sampler anisotropy cap: " +
        std::to_string(impl_->anisotropy.enabled) + "x (device " + std::to_string(impl_->anisotropy.supported) + "x)");
    return true;
}
void VulkanMaterialTextures::finishPendingUpload() {
    for (int attempt = 0; attempt < 3; ++attempt) {
        if (impl_->retirePendingUpload()) {
            return;
        }
    }
    // Keep every submitted object alive if the driver cannot confirm completion.
    // Do not unwind into RAII destruction of possibly pending Vulkan resources.
    std::fputs("Fatal: material upload completion unconfirmed after three teardown waits; retaining resources and "
               "terminating.\n",
               stderr);
    std::terminate();
}
void VulkanMaterialTextures::shutdown() {
    if (!impl_->device) {
        return;
    }
    if (impl_->skyJob.valid()) {
        impl_->skyJob.wait();
    }
    finishPendingUpload();
    if (impl_->environmentPool) {
        vkDestroyDescriptorPool(impl_->device, impl_->environmentPool, nullptr);
    }
    impl_->environmentImage.reset();
    impl_->brdfImage.reset();
    for (const auto sampler : {impl_->environmentSampler, impl_->brdfSampler}) {
        if (sampler) {
            vkDestroySampler(impl_->device, sampler, nullptr);
        }
    }
    if (impl_->environmentLayout) {
        vkDestroyDescriptorSetLayout(impl_->device, impl_->environmentLayout, nullptr);
    }
    impl_->defaults = {};
    impl_->cache.clear();
    if (impl_->framePool) {
        vkDestroyDescriptorPool(impl_->device, impl_->framePool, nullptr);
    }
    if (impl_->frameLayout) {
        vkDestroyDescriptorSetLayout(impl_->device, impl_->frameLayout, nullptr);
    }
    impl_->frames.clear();
    for (const auto& [_, sampler] : impl_->samplers) {
        vkDestroySampler(impl_->device, sampler.handle, nullptr);
    }
    if (impl_->layout) {
        vkDestroyDescriptorSetLayout(impl_->device, impl_->layout, nullptr);
    }
    if (impl_->emptyLayout) {
        vkDestroyDescriptorSetLayout(impl_->device, impl_->emptyLayout, nullptr);
    }
    *impl_ = {};
}

bool VulkanMaterialTextures::prepare(const RenderFrameInfo& frame, VkFormat outputFormat,
                                     VkCommandPool pool, VkQueue queue, bool skyAvailable) {
    impl_->streamBudget.beginFrame();
    impl_->environmentPrepared = false;
    if (!frame.materialTexturesEnabled || !frame.skyEnvironmentReflectionsEnabled || !frame.sky.enabled) {
        impl_->environmentGate.deactivate();
    }
    if (!impl_->retirePendingUpload()) {
        impl_->environmentGate.suspend();
        return false;
    }
    if (!frame.materialTexturesEnabled || !frame.camera3D.enabled ||
        !detail::validShadowReceiverCamera(frame.camera3D)) {
        impl_->environmentGate.suspend();
        return false;
    }
    if (outputFormat != VK_FORMAT_B8G8R8A8_UNORM && outputFormat != VK_FORMAT_R8G8B8A8_UNORM &&
        outputFormat != VK_FORMAT_B8G8R8A8_SRGB && outputFormat != VK_FORMAT_R8G8B8A8_SRGB) {
        if (!impl_->loggedOutputFormat) {
            core::logWarning("render", "Material texture output requires supported RGBA8/BGRA8 SDR presentation; "
                                       "retaining baseline rendering");
            impl_->loggedOutputFormat = true;
        }
        return false;
    }
    if (!impl_->attemptedCore) {
        impl_->attemptedCore = true;
        impl_->ready = impl_->createCore(pool, queue);
        if (!impl_->ready) {
            core::logWarning("render", "glTF material textures unavailable; retaining baseline rendering");
        }
    }
    if (!impl_->ready) {
        return false;
    }
    if (skyAvailable) {
        impl_->prepareEnvironment(frame, pool, queue);
    } else {
        // An enabled sky setting is not an actual sky when its optional
        // graphics pipeline could not be created. Keep the R4 material path.
        impl_->environmentGate.suspend();
    }
    // A pending sky upload defers the asset preparation loop.
    return !impl_->pendingUpload;
}

void VulkanMaterialTextures::updateFrame(std::uint32_t slot, const RenderFrameInfo& frame, VkExtent2D extent,
                                         VkFormat outputFormat, bool skyAvailable, std::array<float, 2> worldJitter,
                                         std::uint32_t outputHeight) {
    const bool encode = outputFormat != VK_FORMAT_B8G8R8A8_SRGB && outputFormat != VK_FORMAT_R8G8B8A8_SRGB;
    auto* destination = static_cast<std::byte*>(impl_->frames[slot]->mapped);
    detail::writeMaterialFrame(destination, impl_->cameraStride, frame, extent.width, extent.height,
                               encode, impl_->environmentPrepared, skyAvailable, worldJitter, outputHeight);
}

std::shared_ptr<VulkanMaterialTextures::Asset> VulkanMaterialTextures::upload(
    const assets::GltfMeshData& mesh, std::shared_ptr<Stream>& progress, VkCommandPool pool, VkQueue queue) {
    // All non-deferred exits release partial descriptors and image references.
    // The mesh owns progress between frames, including through deferred destruction.
    Stream stream;
    if (progress) {
        stream = std::move(*progress);
        progress.reset();
    }
    if (!impl_->ready || impl_->pendingUpload || mesh.materials.size() > 4096 || mesh.images.size() > 4096) {
        return {};
    }
    const auto count = mesh.materials.size() + 1;
    auto& result = stream.asset;
    auto& referenced = stream.referenced;
    if (!result) {
        result = std::make_shared<Asset>();
        result->device = impl_->device;
        result->sets.resize(count);
        result->usage.resize(count);
        result->uniforms = impl_->buffer(impl_->materialStride * count, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT);
        if (!result->uniforms) {
            return {};
        }
        const auto setCount = static_cast<std::uint32_t>(count * impl_->slotCount);
        const VkDescriptorPoolSize sizes[]{{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, setCount},
                                           {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, setCount},
                                           {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                                            setCount * static_cast<std::uint32_t>(materialTextureCount)}};
        VkDescriptorPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        poolInfo.poolSizeCount = static_cast<std::uint32_t>(std::size(sizes));
        poolInfo.pPoolSizes = sizes;
        poolInfo.maxSets = setCount;
        if (vkCreateDescriptorPool(impl_->device, &poolInfo, nullptr, &result->pool) != VK_SUCCESS) {
            return {};
        }
        referenced.resize(count, false);
        for (const auto& primitive : mesh.primitives) {
            if (primitive.materialIndex >= 0 && static_cast<std::size_t>(primitive.materialIndex) < mesh.materials.size()) {
                referenced[static_cast<std::size_t>(primitive.materialIndex)] = true;
            }
        }
        stream.requirements = detail::materialImageRequirements(mesh, referenced);
    }
    const auto& requirements = stream.requirements;
    for (; stream.cursor.material < count; stream.cursor.advance()) {
        const auto material = stream.cursor.material;
        detail::MaterialTextureUniforms constants{};
        constants.emissiveNormalScale[3] = 1;
        std::array<std::shared_ptr<TextureImage>, materialTextureCount> images{
            impl_->defaults[0], impl_->defaults[1], impl_->defaults[2], impl_->defaults[3], impl_->defaults[1]};
        std::array<VkSampler, materialTextureCount> samplers{};
        for (auto& sampler : samplers) {
            sampler = impl_->sampler({}, 1).handle;
            if (!sampler) {
                return {};
            }
        }
        if (referenced[material]) {
            const auto& source = mesh.materials[material];
            // An unsupported map/alpha/UV path still has real material factors.
            // The textured shader adds emission separately from albedo, so do
            // not lose it merely because every image falls back.
            constants = detail::materialFactorFallbackUniforms(source);
            const auto candidate = detail::materialTextureUniforms(source);
            if (!candidate || !hasRequiredUvs(mesh, material, *candidate)) {
                core::logWarning("render", "glTF material " + std::to_string(material) +
                                               " uses unsupported alpha/UV/texture-transform/normal/non-finite data; "
                                               "explicit opaque factor fallback");
            } else {
                constants = *candidate;
                const auto indices = textureIndices(source);
                const auto occlusion = detail::materialOcclusionPlan(mesh, source);
                const auto occlusionSource = occlusion ? occlusion->mode : detail::MaterialOcclusionMode::Disabled;
                bool failed = false;
                bool unsupportedOcclusion = false;
                bool requested = false;
                for (std::size_t slot = 0; slot < indices.size(); ++slot) {
                    if (indices[slot] == -1) {
                        continue;
                    }
                    if (slot == detail::materialOcclusionSlot) {
                        if (!occlusion || (occlusionSource == detail::MaterialOcclusionMode::SeparateSample &&
                                           !hasOcclusionUvs(mesh, material, source.occlusionTexCoord))) {
                            unsupportedOcclusion = true;
                            core::logWarning("render", "glTF material " + std::to_string(material) +
                                " has unsupported occlusion texture metadata or UVs; using unoccluded indirect lighting");
                            continue;
                        }
                        if (occlusionSource == detail::MaterialOcclusionMode::Disabled) {
                            continue;
                        }
                        if (occlusionSource == detail::MaterialOcclusionMode::SharedSample) {
                            requested = true;
                            if (constants.mapEnabled[1] > 0.5F) {
                                constants.occlusion = {source.occlusionStrength, static_cast<float>(occlusionSource), 0, source.baseColorTiling};
                            }
                            continue;
                        }
                    }
                    requested = true;
                    const auto texture = detail::resolveMaterialTexture(mesh, indices[slot]);
                    if (!texture || !validSampler(texture->sampler)) {
                        failed = true;
                        continue;
                    }
                    const auto& usage = requirements[texture->imageIndex];
                    constexpr std::array formats{VK_FORMAT_R8G8B8A8_SRGB, VK_FORMAT_R8G8_UNORM,
                                                 VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_SRGB,
                                                 VK_FORMAT_R8G8B8A8_UNORM};
                    const auto format = slot == 1 && usage.preserveRed ? VK_FORMAT_R8G8B8A8_UNORM : formats[slot];
                    const auto request = usage.mipRequest(detail::materialSamplerUsesMips(texture->sampler),
                                                          format == VK_FORMAT_R8G8B8A8_UNORM);
                    const auto image = stream.cursor.resolve(slot, impl_->streamBudget, [&] {
                        return impl_->image(mesh.images[texture->imageIndex], format, request, pool, queue);
                    });
                    if (impl_->streamBudget.deferred) {
                        progress = std::make_shared<Stream>(std::move(stream));
                        return {};
                    }
                    if (impl_->pendingUpload) {
                        return {}; // Roll back descriptors; keep the submitted upload alive in Impl.
                    }
                    const auto sampler = image ? impl_->sampler(texture->sampler, image->mipLevels) : Impl::MaterialSampler{};
                    if (!sampler.handle) {
                        failed = true;
                        continue;
                    }
                    images[slot] = image;
                    samplers[slot] = sampler.handle;
                    if (slot == detail::materialOcclusionSlot) {
                        constants.occlusion = {source.occlusionStrength, static_cast<float>(occlusionSource),
                                               static_cast<float>(source.occlusionTexCoord), source.baseColorTiling};
                    } else {
                        constants.mapEnabled[slot] = 1;
                    }
                    result->usage[material].textured = true;
                    result->usage[material].anisotropic |= sampler.anisotropic;
                }
                result->usage[material].fallback = failed || unsupportedOcclusion || !requested;
                if (failed) {
                    core::logWarning("render", "glTF material " + std::to_string(material) +
                                                   " has an unavailable image/sampler; explicit per-map fallback");
                }
            }
        }
        std::memcpy(static_cast<std::byte*>(result->uniforms->mapped) + impl_->materialStride * material, &constants,
                    sizeof(constants));
        result->images.insert(result->images.end(), images.begin(), images.end());
        for (std::uint32_t slot = 0; slot < impl_->slotCount; ++slot) {
            VkDescriptorSetAllocateInfo allocation{};
            allocation.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
            allocation.descriptorPool = result->pool;
            allocation.descriptorSetCount = 1;
            allocation.pSetLayouts = &impl_->layout;
            VkDescriptorSet descriptor{};
            if (vkAllocateDescriptorSets(impl_->device, &allocation, &descriptor) != VK_SUCCESS) {
                return {};
            }
            result->sets[material].push_back(descriptor);
            const VkDescriptorBufferInfo buffers[]{
                {impl_->frames[slot]->buffer, 0, sizeof(detail::MaterialFrameUniforms)},
                {result->uniforms->buffer, impl_->materialStride * material, sizeof(detail::MaterialTextureUniforms)}};
            std::array<VkDescriptorImageInfo, materialTextureCount> imageInfos{};
            std::array<VkWriteDescriptorSet, materialBindingCount> writes{};
            for (std::uint32_t binding = 0; binding < writes.size(); ++binding) {
                auto& write = writes[binding];
                write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
                write.dstSet = descriptor;
                write.dstBinding = binding;
                write.descriptorCount = 1;
                write.descriptorType = binding == 0   ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC
                                       : binding == 1 ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER
                                                      : VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
                if (binding < 2) {
                    write.pBufferInfo = &buffers[binding];
                } else {
                    imageInfos[binding - 2] = {samplers[binding - 2], images[binding - 2]->view,
                                               VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
                    write.pImageInfo = &imageInfos[binding - 2];
                }
            }
            vkUpdateDescriptorSets(impl_->device, static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
        }
    }
    return std::move(result);
}

bool VulkanMaterialTextures::streamDeferred() const { return impl_->streamBudget.deferred; }
std::uint64_t VulkanMaterialTextures::streamDeferralCount() const { return impl_->streamBudget.deferrals; }
std::size_t VulkanMaterialTextures::residentBlockCompressedImageCount() const {
    return impl_->budget ? impl_->budget->compressedImages : 0;
}

VkDescriptorSetLayout VulkanMaterialTextures::layout() const { return impl_->layout; }
VkDescriptorSetLayout VulkanMaterialTextures::emptyLayout() const { return impl_->emptyLayout; }
VkDescriptorSetLayout VulkanMaterialTextures::frameLayout() const { return impl_->frameLayout; }
VkDescriptorSetLayout VulkanMaterialTextures::environmentLayout() const { return impl_->environmentLayout; }
bool VulkanMaterialTextures::environmentReady() const { return impl_->environmentPrepared; }
void VulkanMaterialTextures::bindEnvironment(VkCommandBuffer command, VkPipelineLayout pipeline) const {
    vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline, 2, 1, &impl_->environmentSet, 0,
                            nullptr);
}
void VulkanMaterialTextures::bindFrame(VkCommandBuffer command, VkPipelineLayout pipeline, std::uint32_t slot,
                                       RenderMeshLayer layer, bool skyPanorama) const {
    const auto offset = detail::materialFrameOffset(layer, skyPanorama, impl_->cameraStride);
    vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline, 1, 1, &impl_->frameSets[slot], 1, &offset);
}
void VulkanMaterialTextures::bind(VkCommandBuffer command, VkPipelineLayout pipeline, const Asset& asset, int material,
                                  std::uint32_t slot, RenderMeshLayer layer, bool skyPanorama) const {
    const auto descriptor = asset.sets[asset.index(material)][slot];
    const auto cameraOffset = detail::materialFrameOffset(layer, skyPanorama, impl_->cameraStride);
    vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline, 1, 1, &descriptor, 1, &cameraOffset);
}
VulkanMaterialTextures::MapUsage VulkanMaterialTextures::mapUsage(const Asset& asset, int material) const {
    return asset.usage[asset.index(material)];
}
float VulkanMaterialTextures::anisotropySupported() const { return impl_->anisotropy.supported; }
float VulkanMaterialTextures::anisotropyEnabled() const { return impl_->anisotropy.enabled; }
std::size_t VulkanMaterialTextures::residentImageCount() const {
    return impl_->budget ? impl_->budget->cachedImages : 0;
}
std::size_t VulkanMaterialTextures::residentReducedImageCount() const {
    return impl_->budget ? impl_->budget->reducedImages : 0;
}
std::uint64_t VulkanMaterialTextures::residentImageBytes() const { return impl_->budget ? impl_->budget->used : 0; }
std::uint64_t VulkanMaterialTextures::imageBudgetBytes() const { return impl_->budget ? impl_->budget->limit : 0; }
std::uint64_t VulkanMaterialTextures::imageBudgetRejectCount() const {
    return impl_->budget ? impl_->budget->rejected : 0;
}

} // namespace novacore::render
#endif
