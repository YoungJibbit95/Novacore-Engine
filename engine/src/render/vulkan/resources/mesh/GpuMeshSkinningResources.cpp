#include "GpuMeshStore.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../diagnostics/VulkanDiagnostics.hpp"
#include "GpuSkinningData.hpp"
#include "../../../camera/RenderMath.hpp"
#include "../../VulkanShaderInterfaces.hpp"
#include "novacore/core/Log.hpp"

#include <algorithm>
#include <array>
#include <limits>
#include <ranges>
#include <span>
#include <utility>

namespace novacore::render::detail {
namespace { constexpr auto kMaxFramesInFlight = kDynamicMeshFrameCount; }

void GpuMeshStore::destroySkinningAsset(GpuSkinningAsset& skin) {
    if (skin.descriptorPool) vkDestroyDescriptorPool(deviceContext.device(), skin.descriptorPool, nullptr);
    for (auto& primitive : skin.primitives) {
        primitive.bindStream.reset();
        for (auto& output : primitive.outputVertices) detail::destroyGpuBuffer(deviceContext, output);
    }
    for (auto& palette : skin.paletteBuffers) detail::destroyGpuBuffer(deviceContext, palette);
}

[[nodiscard]] bool GpuMeshStore::allocateSkinningDescriptors(GpuSkinningAsset& skin, std::uint32_t setCount) {
    const VkDescriptorPoolSize descriptorCount{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, setCount * 3};
    VkDescriptorPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    poolInfo.maxSets = setCount;
    poolInfo.poolSizeCount = 1;
    poolInfo.pPoolSizes = &descriptorCount;
    return vkOk(vkCreateDescriptorPool(deviceContext.device(), &poolInfo, nullptr, &skin.descriptorPool),
                "vkCreateDescriptorPool(skinning)");
}

[[nodiscard]] bool GpuMeshStore::writeSkinningDescriptors(const GpuSkinningAsset& skin, GpuSkinningPrimitive& primitive) {
    std::array<VkDescriptorSetLayout, kMaxFramesInFlight> layouts{};
    layouts.fill(skinning.descriptors());
    VkDescriptorSetAllocateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    info.descriptorPool = skin.descriptorPool;
    info.descriptorSetCount = kMaxFramesInFlight;
    info.pSetLayouts = layouts.data();
    if (!vkOk(vkAllocateDescriptorSets(deviceContext.device(), &info, primitive.descriptors.data()),
              "vkAllocateDescriptorSets(skinning)")) return false;

    for (std::uint32_t slot = 0; slot < kMaxFramesInFlight; ++slot) {
        const auto& input = primitive.bindStream->buffer;
        const auto& palette = skin.paletteBuffers[slot];
        const auto& output = primitive.outputVertices[slot];
        const std::array<VkDescriptorBufferInfo, 3> buffers{{
            {input.buffer, 0, input.size}, {palette.buffer, 0, palette.size}, {output.buffer, 0, output.size},
        }};
        std::array<VkWriteDescriptorSet, 3> writes{};
        for (std::uint32_t binding = 0; binding < writes.size(); ++binding) {
            auto& write = writes[binding];
            write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            write.dstSet = primitive.descriptors[slot];
            write.dstBinding = binding;
            write.descriptorCount = 1;
            write.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
            write.pBufferInfo = &buffers[binding];
        }
        vkUpdateDescriptorSets(deviceContext.device(), static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
    }
    return true;
}

[[nodiscard]] std::shared_ptr<const SharedGpuBindStream> GpuMeshStore::acquireBindStream(
    const std::shared_ptr<const assets::GltfMeshData>& mesh, std::size_t index, VkDeviceSize available) {
    const auto& source = mesh->primitives[index];
    if (const auto found = gpuBindStreams.find(&source); found != gpuBindStreams.end()) {
        if (auto shared = found->second.lock()) return shared;
    }
    std::vector<detail::GpuBindSkinVertex> vertices;
    const auto requiredJoints = detail::packGpuSkinningVertices(source, vertices);
    if (!requiredJoints) return {};
    const auto release = [this](SharedGpuBindStream* stream) {
        gpuBindStreams.erase(stream->source.get());
        gpuSkinningResidentBytes -= stream->buffer.allocationBytes;
        detail::destroyGpuBuffer(deviceContext, stream->buffer);
        delete stream;
    };
    auto stream = std::shared_ptr<SharedGpuBindStream>(new SharedGpuBindStream{}, release);
    stream->source = std::shared_ptr<const assets::GltfPrimitiveData>(mesh, &source);
    stream->requiredJoints = *requiredJoints;
    if (!bufferUploader.upload(deviceContext, commandPool, vertices.data(), vertices.size() * sizeof(vertices.front()),
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, stream->buffer, available)) return {};
    gpuSkinningResidentBytes += stream->buffer.allocationBytes;
    gpuBindStreams[&source] = stream;
    return stream;
}

[[nodiscard]] bool GpuMeshStore::uploadSkinningAsset(const GpuMeshAsset& asset, GpuSkinningAsset& skin) {
    const auto& sources = asset.textureSource->primitives;
    const auto remaining = [&] { return skinning.budgetBytes() - gpuSkinningResidentBytes - skin.allocationBytes; };
    const auto paletteBytes = static_cast<VkDeviceSize>(skin.palette.size() * sizeof(animation::Mat4));
    VkDeviceSize requiredBytes = paletteBytes * kMaxFramesInFlight;
    std::size_t skinnedPrimitiveCount = 0;
    for (const auto& source : sources) {
        if (source.skinIndex < 0 || static_cast<std::size_t>(source.skinIndex) != skin.skinIndex) continue;
        const auto count = source.positions.size();
        if (!detail::hasGpuSkinningInputs(source) || count > skinning.maxBufferRange() / sizeof(detail::GpuBindSkinVertex) ||
            (count + detail::kSkinningWorkgroupSize - 1) / detail::kSkinningWorkgroupSize > skinning.maxWorkgroups()) {
            return false;
        }
        requiredBytes += count * sizeof(VulkanMeshVertex) * kMaxFramesInFlight;
        if (!gpuBindStreams.contains(&source)) requiredBytes += count * sizeof(detail::GpuBindSkinVertex);
        if (requiredBytes > remaining()) return false;
        ++skinnedPrimitiveCount;
    }
    if (!skinnedPrimitiveCount || paletteBytes > skinning.maxBufferRange() || requiredBytes > remaining() ||
        skinnedPrimitiveCount > std::numeric_limits<std::uint32_t>::max() / (3 * kMaxFramesInFlight)) return false;

    skin.primitives.resize(sources.size());
    if (!allocateSkinningDescriptors(skin, static_cast<std::uint32_t>(skinnedPrimitiveCount) * kMaxFramesInFlight)) {
        return false;
    }
    for (auto& palette : skin.paletteBuffers) {
        if (!detail::createGpuBuffer(deviceContext, paletteBytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT, palette, remaining())) {
            return false;
        }
        skin.allocationBytes += palette.allocationBytes;
        if (!vkOk(vkMapMemory(deviceContext.device(), palette.memory, 0, palette.size, 0, &palette.persistentMapping),
                  "vkMapMemory(skinning palette)")) return false;
    }
    for (std::size_t i = 0; i < sources.size(); ++i) {
        const auto& source = sources[i];
        if (source.skinIndex < 0 || static_cast<std::size_t>(source.skinIndex) != skin.skinIndex) continue;
        auto& primitive = skin.primitives[i];
        primitive.bindStream = GpuMeshStore::acquireBindStream(asset.textureSource, i, remaining());
        if (!primitive.bindStream || primitive.bindStream->requiredJoints > skin.palette.size()) return false;
        skin.requiredJointCount = std::max(skin.requiredJointCount, primitive.bindStream->requiredJoints);
        primitive.vertexCount = static_cast<std::uint32_t>(source.positions.size());
        for (auto& output : primitive.outputVertices) {
            if (!detail::createGpuBuffer(deviceContext, source.positions.size() * sizeof(VulkanMeshVertex), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                    VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                    VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, output, remaining())) {
                return false;
            }
            skin.allocationBytes += output.allocationBytes;
        }
        if (!writeSkinningDescriptors(skin, primitive)) return false;
    }
    return true;
}

[[nodiscard]] bool GpuMeshStore::queueSkinnedMeshUpdate(MeshResourceHandle handle, std::size_t skinIndex,
                                          std::span<const animation::Mat4> palette) {
    const auto reject = [&] {
        ++gpuSkinningFallbackCount;
        return false;
    };
    const auto found = gpuMeshes.find(resourceKey(handle));
    if (found == gpuMeshes.end() || found->second.state != GpuMeshState::Resident ||
        found->second.usage != MeshResourceUsage::DynamicVertices || found->second.gpuSkinningRejected ||
        !skinning.ensure(deviceContext) || palette.size() > skinning.maxBufferRange() / sizeof(animation::Mat4) ||
        !detail::validGpuSkinningPalette(palette)) return reject();
    auto& asset = found->second;
    if (!asset.skinning) {
        if (!std::ranges::any_of(asset.textureSource->primitives, [skinIndex](const auto& primitive) {
                return primitive.skinIndex >= 0 && static_cast<std::size_t>(primitive.skinIndex) == skinIndex;
            })) return reject();
        auto skin = std::make_unique<GpuSkinningAsset>();
        skin->skinIndex = skinIndex;
        skin->palette.resize(palette.size());
        if (!uploadSkinningAsset(asset, *skin)) {
            GpuMeshStore::destroySkinningAsset(*skin);
            asset.gpuSkinningRejected = true;
            core::logWarning("render", "GPU skinning unavailable for " + asset.assetId + "; using CPU fallback");
            return reject();
        }
        gpuSkinningResidentBytes += skin->allocationBytes;
        asset.skinning = std::move(skin);
    }
    auto& skin = *asset.skinning;
    if (skin.skinIndex != skinIndex || palette.size() != skin.palette.size() ||
        palette.size() < skin.requiredJointCount) return reject();

    if (!skin.pendingSlots) pendingGpuSkinning.push_back(handle);
    std::ranges::copy(palette, skin.palette.begin());
    static_assert(kMaxFramesInFlight < 32);
    skin.pendingSlots = (1U << kMaxFramesInFlight) - 1U;
    detail::discardPendingDynamicMeshUpdate(pendingDynamicMeshUpdates, handle);
    return true;
}

} // namespace novacore::render::detail
#endif
