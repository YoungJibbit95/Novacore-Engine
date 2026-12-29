#include "VulkanMaterialTextures.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../resources/CreateDeviceObject.hpp"
#endif

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../../assets/import/image/ImageDecoder.hpp"
#include "../../lighting/DirectionalShadowMath.hpp"
#include "../../materials/MaterialBaseMip.hpp"
#include "../../materials/MaterialScalarPacking.hpp"
#include "../../materials/MaterialTextureMath.hpp"
#include "../../environment/SkyEnvironment.hpp"
#include "MaterialBlockCompression.hpp"
#include "MaterialFrame.hpp"
#include "MaterialImageCache.hpp"
#include "MaterialImageUploader.hpp"
#include "MaterialStreaming.hpp"
#include "VulkanLocalIrradiance.hpp"
#include "novacore/core/Log.hpp"
#include <bit>
#include <cstdio>
#include <cstring>
#include <exception>
#include <future>
#include <map>

namespace novacore::render {
namespace {
using detail::TextureBuffer;
using detail::TextureImage;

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
constexpr auto irradianceBinding = detail::VulkanLocalIrradiance::layout.binding;
static_assert(irradianceBinding == 2 + materialTextureCount);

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
    detail::VulkanLocalIrradiance irradiance;
    detail::IrradianceUpload irradianceUpload;
    std::array<std::shared_ptr<TextureImage>, 4> defaults;
    detail::MaterialImageCache<TextureImage> cache;
    struct MaterialSampler {
        VkSampler handle{};
        bool anisotropic = false;
    };
    // The policy is fixed for the lifetime of this sampler cache and its descriptors.
    std::map<std::array<int, 6>, MaterialSampler> samplers;
    detail::MaterialAnisotropyPolicy anisotropy{};
    float colorMipBias{};
    bool attemptedCore = false;
    bool ready = false;
    bool loggedOutputFormat = false;
    detail::MaterialImageUploader imageUploader;
    VkDescriptorSetLayout environmentLayout{};
    VkDescriptorPool environmentPool{};
    VkDescriptorSet environmentSet{}, reflectionSet{};
    VkImageView reflectionView{};
    bool reflectionActive{};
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

    bool createEnvironmentDescriptors() {
        if (!environmentLayout) {
            const std::array<VkDescriptorSetLayoutBinding, 3> bindings{
                {{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
                 {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
                 {2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr}}};
            VkDescriptorSetLayoutCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
            info.bindingCount = static_cast<std::uint32_t>(bindings.size());
            info.pBindings = bindings.data();
            if (detail::createDeviceObject(device, info, environmentLayout, vkCreateDescriptorSetLayout) != VK_SUCCESS) {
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
            if (detail::createDeviceObject(device, info, *sampler, vkCreateSampler) != VK_SUCCESS) {
                return false;
            }
        }
        if (!environmentPool) {
            const VkDescriptorPoolSize size{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 6};
            VkDescriptorPoolCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
            info.maxSets = 2;
            info.poolSizeCount = 1;
            info.pPoolSizes = &size;
            if (detail::createDeviceObject(device, info, environmentPool, vkCreateDescriptorPool) != VK_SUCCESS) {
                return false;
            }
        }
        if (!environmentSet) {
            VkDescriptorSetAllocateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
            info.descriptorPool = environmentPool;
            const std::array layouts{environmentLayout, environmentLayout};
            info.descriptorSetCount = 2;
            info.pSetLayouts = layouts.data();
            VkDescriptorSet pending[2]{};
            if (vkAllocateDescriptorSets(device, &info, pending) != VK_SUCCESS) return false;
            environmentSet = pending[0];
            reflectionSet = pending[1];
        }
        return true;
    }

    void writeEnvironment(VkDescriptorSet set, VkImageView capture) {
        // The permanent fallback also has a valid 2D image at binding 2.
        const VkDescriptorImageInfo infos[]{
            {environmentSampler, environmentImage->view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
            {brdfSampler, brdfImage->view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
            {brdfSampler, capture ? capture : brdfImage->view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL}};
        std::array<VkWriteDescriptorSet, 3> writes{};
        for (std::uint32_t i = 0; i < writes.size(); ++i) {
            writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            writes[i].dstSet = set;
            writes[i].dstBinding = i;
            writes[i].descriptorCount = 1;
            writes[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            writes[i].pImageInfo = &infos[i];
        }
        vkUpdateDescriptorSets(device, static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
    }

    void prepareEnvironment(const RenderFrameInfo& frame, VkCommandPool pool, VkQueue queue) {
        const auto source =
            frame.skyEnvironmentReflectionsEnabled ? detail::skyReflectionSnapshot(frame.sky) : std::nullopt;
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
                if (!imageUploader.supportsSampledImage(VK_FORMAT_R32G32B32A32_SFLOAT, detail::skyCubeSize,
                                                        detail::skyCubeMipLevels, true) ||
                    !imageUploader.supportsSampledImage(VK_FORMAT_R32G32_SFLOAT, detail::skyBrdfSize, 1, false)) {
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
            // Leave a completed job available until transient material
            // allocations no longer distort the shared residency budget.
            if (!imageUploader.budgetReady()) return;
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
            brdfImage = imageUploader.uploadPixels(detail::skyBrdfSize, detail::skyBrdfSize, bytes(pixels.brdf),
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
        const auto image = imageUploader.uploadPixels(
            detail::skyCubeSize, detail::skyCubeSize, bytes(pixels.cube), VK_FORMAT_R32G32B32A32_SFLOAT, false,
            pool, queue, detail::UploadScope::Shared, {}, 6, detail::skyCubeMipLevels, copies);
        if (!image || !createEnvironmentDescriptors()) {
            fallback();
            return;
        }
        // uploadPixels returned only after graphics queue completion. Every old
        // set/image use has finished before updating the immutable global set or
        // releasing its old image; no wait-OOM path can reach this replacement.
        environmentImage = image;
        writeEnvironment(environmentSet, VK_NULL_HANDLE);
        writeEnvironment(reflectionSet, reflectionView);
        environmentSource = source;
        environmentGate.finishAttempt(true);
        environmentPrepared = true;
        loggedEnvironmentFallback = false;
        const auto elapsed =
            std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - started).count();
        core::logInfo("render", "Sky specular IBL worker_ms=" + std::to_string(result.generationMs) +
                                    " render_upload_ms=" + std::to_string(elapsed) +
                                    " shared_image_bytes=" + std::to_string(imageUploader.imageBudget()->used));
    }

    MaterialSampler sampler(const assets::GltfSamplerData& source, std::uint32_t levels, bool opaqueColor = false) {
        if (!validSampler(source)) {
            return {};
        }
        const float anisotropyLevel = anisotropy.forSampler(source, levels);
        const bool bias = opaqueColor && anisotropyLevel > 1.F && colorMipBias < 0.F;
        const std::array key{source.magFilter, source.minFilter, source.wrapS, source.wrapT,
                             static_cast<int>(levels), static_cast<int>(bias)};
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
        info.mipLodBias = bias ? colorMipBias : 0.F;
        info.maxAnisotropy = anisotropyLevel;
        info.anisotropyEnable = info.maxAnisotropy > 1.0F ? VK_TRUE : VK_FALSE;
        MaterialSampler result{};
        if (detail::createDeviceObject(device, info, result.handle, vkCreateSampler) != VK_SUCCESS) {
            return {};
        }
        result.anisotropic = info.anisotropyEnable == VK_TRUE;
        try {
            samplers.emplace(key, result);
        } catch (...) {
            vkDestroySampler(device, result.handle, nullptr);
            throw;
        }
        return result;
    }

    std::shared_ptr<TextureImage> uploadLinearBlocks(const assets::detail::DecodedImage& decoded, VkFormat format,
                                                     bool mips, VkCommandPool pool, VkQueue queue,
                                                     VkComponentMapping components) {
        const bool scalar = format == VK_FORMAT_R8_UNORM;
        if (!blockCompression || (!scalar && format != VK_FORMAT_R8G8_UNORM)) return {};
        const auto bc = scalar ? VK_FORMAT_BC4_UNORM_BLOCK : VK_FORMAT_BC5_UNORM_BLOCK;
        const auto size = std::max(decoded.width, decoded.height);
        if (!imageUploader.supportsSampledImage(bc, size, mips ? std::bit_width(size) : 1U, false)) return {};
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
        auto result = imageUploader.uploadPixels(decoded.width, decoded.height, blocks->bytes, bc, false, pool,
                                                 queue, detail::UploadScope::NewMaterial, components, 1, blocks->count,
                                                 std::span{copies}.first(blocks->count));
        if (result) result->completeMipChain = mips;
        return result;
    }

    std::shared_ptr<TextureImage> image(const assets::GltfImageData& source, VkFormat format,
                                        detail::MaterialMipRequest request, bool viewModel,
                                        VkCommandPool pool, VkQueue queue) {
        if (imageUploader.uploadBlocked() || !source.encodedBytes || source.encodedBytes->empty()) {
            return {};
        }
        const bool mips = request.generateChain;
        if (format == VK_FORMAT_R8G8_UNORM && !imageUploader.supportsFilteredTexture(format, mips)) {
            format = VK_FORMAT_R8G8B8A8_UNORM;
        }
        // A failed sampler or abandoned descriptor set can leave only the
        // transfer ticket owning an image. Retry before touching the weak
        // cache, choosing a base mip or debiting another decode.
        if (!imageUploader.budgetReady()) {
            streamBudget.defer();
            return {};
        }
        const auto* budget = imageUploader.imageBudget();
        const auto compatible = [format](VkFormat stored) {
            return stored == format || (format == VK_FORMAT_R8G8_UNORM && stored == VK_FORMAT_R8G8B8A8_UNORM);
        };
        if (auto cached = cache.find(source.encodedBytes, request, budget, compatible)) return cached;
        // Preserve the cursor and retry before decoding when every slot
        // is in flight. A cache hit needs no new transfer or frame allowance.
        if (streamBudget.limit && !imageUploader.canDecode()) {
            streamBudget.defer();
            return {};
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
        const unsigned baseMip = !budget ? 0U : streamBudget.limit
            ? budget->streamBaseMip(decoded.width, decoded.height, request.allowReduction, viewModel)
            : unsigned(budget->preferLowerBaseMip(decoded.width, decoded.height, request.allowReduction));
        bool reduced = false;
        for (unsigned level = 0; level < baseMip; ++level) {
            if (!detail::reduceMaterialBaseMip(decoded.pixels, decoded.width, decoded.height,
                                               format == VK_FORMAT_R8G8B8A8_SRGB)) break;
            reduced = true;
        }
        VkComponentMapping components{};
        const auto sourceFormat = format;
        const bool mr = format == VK_FORMAT_R8G8_UNORM;
        if ((mr || format == VK_FORMAT_R8G8B8A8_UNORM) &&
            imageUploader.supportsFilteredTexture(VK_FORMAT_R8_UNORM, mips)) {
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
        } else if (format == VK_FORMAT_R8G8B8A8_UNORM &&
                   imageUploader.supportsFilteredTexture(VK_FORMAT_R8G8_UNORM, mips)) {
            if (const auto endpoints = detail::packLinearMaterialRg(decoded.pixels)) {
                components = {VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_G,
                              endpoints->blueOne ? VK_COMPONENT_SWIZZLE_ONE : VK_COMPONENT_SWIZZLE_ZERO,
                              endpoints->alphaOne ? VK_COMPONENT_SWIZZLE_ONE : VK_COMPONENT_SWIZZLE_ZERO};
                format = VK_FORMAT_R8G8_UNORM;
            }
        }
        auto result = uploadLinearBlocks(decoded, format, mips, pool, queue, components);
        const bool compressed = result != nullptr;
        if (!compressed && !imageUploader.uploadBlocked()) {
            result = imageUploader.uploadPixels(decoded.width, decoded.height, decoded.pixels, format, mips, pool,
                                                queue, detail::UploadScope::NewMaterial, components);
        }
        // An unconfirmed transfer is retryable. Do not cache its null result
        // in the cursor or mark the mesh permanently unavailable.
        if (!result && streamBudget.limit && imageUploader.uploadBlocked()) {
            streamBudget.defer();
        }
        if (result) {
            result->sourceFormat = sourceFormat;
            result->source = source.encodedBytes;
            cache.publish(result, reduced, compressed);
        }
        return result;
    }

    bool createFrames() {
        VkDescriptorSetLayoutCreateInfo empty{};
        empty.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        if (detail::createDeviceObject(device, empty, emptyLayout, vkCreateDescriptorSetLayout) != VK_SUCCESS) {
            return false;
        }
        const VkDescriptorSetLayoutBinding bindings[]{
            {0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
            detail::VulkanLocalIrradiance::layout};
        VkDescriptorSetLayoutCreateInfo descriptor{};
        descriptor.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        descriptor.bindingCount = static_cast<std::uint32_t>(std::size(bindings));
        descriptor.pBindings = bindings;
        if (detail::createDeviceObject(device, descriptor, frameLayout, vkCreateDescriptorSetLayout) != VK_SUCCESS) {
            return false;
        }
        const VkDescriptorPoolSize poolSizes[]{{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, slotCount},
                                               {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, slotCount}};
        VkDescriptorPoolCreateInfo pool{};
        pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        pool.maxSets = slotCount;
        pool.poolSizeCount = static_cast<std::uint32_t>(std::size(poolSizes));
        pool.pPoolSizes = poolSizes;
        if (detail::createDeviceObject(device, pool, framePool, vkCreateDescriptorPool) != VK_SUCCESS) {
            return false;
        }
        for (std::uint32_t slot = 0; slot < slotCount; ++slot) {
            auto frame = imageUploader.buffer(detail::materialFrameLayerCount * VkDeviceSize{cameraStride},
                                              VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT);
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
            VkDescriptorBufferInfo field{};
            const VkWriteDescriptorSet writes[]{write, irradiance.write(set, slot, field)};
            vkUpdateDescriptorSets(device, static_cast<std::uint32_t>(std::size(writes)), writes, 0, nullptr);
            frameSets.push_back(set);
            frames.push_back(std::move(frame));
        }
        return true;
    }

    bool createCore(VkCommandPool pool, VkQueue queue) {
        std::array<VkDescriptorSetLayoutBinding, irradianceBinding + 1> bindings{};
        bindings[0] = {0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1,
                       VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        bindings[1] = {1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        for (std::uint32_t i = 2; i < irradianceBinding; ++i) {
            bindings[i] = {i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        }
        bindings[irradianceBinding] = detail::VulkanLocalIrradiance::layout;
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
            pendingDefaults[i] = imageUploader.uploadPixels(
                1, 1, pixels[i], i == 0 || i == 3 ? VK_FORMAT_R8G8B8A8_SRGB : VK_FORMAT_R8G8B8A8_UNORM,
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
    impl_->device = device;
    impl_->slotCount = slots;
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physical, &properties);
    impl_->anisotropy = detail::materialAnisotropyPolicy(samplerAnisotropyEnabled,
        properties.limits.maxSamplerAnisotropy, info.materialAnisotropy);
    impl_->colorMipBias = impl_->anisotropy.colorMipBias(info);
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
    const auto imageLimit = detail::materialImageLimit(largestLocalHeap, info.materialImageBudgetBytes);
    core::logInfo("render", "Material image capacity: local_heap_bytes=" + std::to_string(largestLocalHeap) +
        " requested_bytes=" + std::to_string(info.materialImageBudgetBytes) +
        " budget_bytes=" + std::to_string(imageLimit));
    impl_->imageUploader.initialize(physical, device, imageLimit,
                                   info.pipelinedMaterialUploads && info.materialStreamImagesPerFrame != 0);
    if (!impl_->irradiance.create(impl_->imageUploader, properties.limits, slots) || !impl_->createFrames()) {
        shutdown();
        return false;
    }
    core::logInfo("render", "Material trilinear sampler anisotropy cap: " +
        std::to_string(impl_->anisotropy.enabled) + "x (device " + std::to_string(impl_->anisotropy.supported) + "x)");
    return true;
}
void VulkanMaterialTextures::finishPendingUpload() {
    for (int attempt = 0; attempt < 3; ++attempt) {
        if (impl_->imageUploader.finishUploads()) {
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
    impl_->imageUploader.reportUploads();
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
    impl_->irradiance = {};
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
    impl_->irradianceUpload = {};
    impl_->environmentPrepared = false;
    if (!frame.materialTexturesEnabled || !frame.skyEnvironmentReflectionsEnabled || !frame.sky.enabled) {
        impl_->environmentGate.deactivate();
    }
    if (!impl_->imageUploader.beginFrame()) {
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
    // A failed or unconfirmed transfer defers the asset preparation loop.
    return !impl_->imageUploader.uploadBlocked();
}

void VulkanMaterialTextures::updateFrame(std::uint32_t slot, const RenderFrameInfo& frame, VkExtent2D extent,
                                         VkFormat outputFormat, bool skyAvailable, std::array<float, 2> worldJitter,
                                         std::uint32_t outputHeight, std::optional<float> reflectionHeight,
                                         bool depthReceiver, bool contacts, bool poseProjection) {
    impl_->reflectionActive = reflectionHeight.has_value() && impl_->reflectionView && impl_->environmentPrepared;
    const bool encode = outputFormat != VK_FORMAT_B8G8R8A8_SRGB && outputFormat != VK_FORMAT_R8G8B8A8_SRGB;
    auto* destination = static_cast<std::byte*>(impl_->frames[slot]->mapped);
    impl_->irradianceUpload = impl_->irradiance.update(slot, frame);
    detail::writeMaterialFrame(destination, impl_->cameraStride, frame, extent.width, extent.height,
                               encode, impl_->environmentPrepared, skyAvailable, worldJitter, outputHeight,
                               impl_->reflectionActive ? reflectionHeight : std::nullopt, depthReceiver,
                               contacts, poseProjection, impl_->irradianceUpload.active);
}

std::shared_ptr<VulkanMaterialTextures::Asset> VulkanMaterialTextures::upload(
    const assets::GltfMeshData& mesh, std::shared_ptr<Stream>& progress, VkCommandPool pool, VkQueue queue, bool viewModel) {
    // All non-deferred exits release partial descriptors and image references.
    // The mesh owns progress between frames, including through deferred destruction.
    Stream stream;
    if (progress) {
        stream = std::move(*progress);
        progress.reset();
    }
    if (!impl_->ready || impl_->imageUploader.uploadBlocked() || mesh.materials.size() > 4096 || mesh.images.size() > 4096) {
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
        result->uniforms = impl_->imageUploader.buffer(impl_->materialStride * count, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT);
        if (!result->uniforms) {
            return {};
        }
        const auto setCount = static_cast<std::uint32_t>(count * impl_->slotCount);
        const VkDescriptorPoolSize sizes[]{{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, setCount},
                                           {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, setCount},
                                           {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, setCount},
                                           {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                                            setCount * static_cast<std::uint32_t>(materialTextureCount)}};
        VkDescriptorPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        poolInfo.poolSizeCount = static_cast<std::uint32_t>(std::size(sizes));
        poolInfo.pPoolSizes = sizes;
        poolInfo.maxSets = setCount;
        if (detail::createDeviceObject(impl_->device, poolInfo, result->pool, vkCreateDescriptorPool) != VK_SUCCESS) {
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
                        return impl_->image(mesh.images[texture->imageIndex], format, request, viewModel, pool, queue);
                    });
                    if (impl_->streamBudget.deferred) {
                        progress = std::make_shared<Stream>(std::move(stream));
                        return {};
                    }
                    if (impl_->imageUploader.uploadBlocked()) {
                        return {}; // Roll back descriptors; keep the submitted upload alive in Impl.
                    }
                    const bool opaqueColor = slot == 0 && source.alphaMode == "OPAQUE";
                    const auto sampler = image ? impl_->sampler(texture->sampler, image->mipLevels, opaqueColor)
                                               : Impl::MaterialSampler{};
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
            std::array<VkWriteDescriptorSet, irradianceBinding + 1> writes{};
            for (std::uint32_t binding = 0; binding < irradianceBinding; ++binding) {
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
            VkDescriptorBufferInfo field{};
            writes[irradianceBinding] = impl_->irradiance.write(descriptor, slot, field);
            vkUpdateDescriptorSets(impl_->device, static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
        }
    }
    return std::move(result);
}

bool VulkanMaterialTextures::streamDeferred() const { return impl_->streamBudget.deferred; }
MaterialUploadStats VulkanMaterialTextures::uploadStats() const { return impl_->imageUploader.uploadStats(); }
bool VulkanMaterialTextures::localIrradianceActive() const { return impl_->irradianceUpload.active; }
std::uint64_t VulkanMaterialTextures::localIrradianceBytes() const { return impl_->irradiance.bytes(); }
std::uint64_t VulkanMaterialTextures::localIrradianceUploadBytes() const { return impl_->irradianceUpload.bytes; }
std::uint64_t VulkanMaterialTextures::streamDeferralCount() const { return impl_->streamBudget.deferrals; }
std::size_t VulkanMaterialTextures::residentBlockCompressedImageCount() const {
    const auto* budget = impl_->imageUploader.imageBudget();
    return budget ? budget->compressedImages : 0;
}

VkDescriptorSetLayout VulkanMaterialTextures::layout() const { return impl_->layout; }
VkDescriptorSetLayout VulkanMaterialTextures::emptyLayout() const { return impl_->emptyLayout; }
VkDescriptorSetLayout VulkanMaterialTextures::frameLayout() const { return impl_->frameLayout; }
VkDescriptorSetLayout VulkanMaterialTextures::environmentLayout() const { return impl_->environmentLayout; }
bool VulkanMaterialTextures::environmentReady() const { return impl_->environmentPrepared; }
void VulkanMaterialTextures::setReflectionView(VkImageView view) {
    // The fallback set may still be in flight on first use. Never edit it here.
    impl_->reflectionActive = false;
    impl_->reflectionView = view;
    impl_->writeEnvironment(impl_->reflectionSet, view);
}
void VulkanMaterialTextures::bindEnvironment(VkCommandBuffer command, VkPipelineLayout pipeline) const {
    const auto set = impl_->reflectionActive ? impl_->reflectionSet : impl_->environmentSet;
    vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline, 2, 1, &set, 0, nullptr);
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
    const auto* budget = impl_->imageUploader.imageBudget();
    return budget ? budget->cachedImages : 0;
}
std::size_t VulkanMaterialTextures::residentReducedImageCount() const {
    const auto* budget = impl_->imageUploader.imageBudget();
    return budget ? budget->reducedImages : 0;
}
std::uint64_t VulkanMaterialTextures::residentImageBytes() const {
    const auto* budget = impl_->imageUploader.imageBudget();
    return budget ? budget->used : 0;
}
std::uint64_t VulkanMaterialTextures::imageBudgetBytes() const {
    const auto* budget = impl_->imageUploader.imageBudget();
    return budget ? budget->limit : 0;
}
std::uint64_t VulkanMaterialTextures::imageBudgetRejectCount() const {
    const auto* budget = impl_->imageUploader.imageBudget();
    return budget ? budget->rejected : 0;
}

} // namespace novacore::render
#endif
