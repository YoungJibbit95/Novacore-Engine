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

void GpuMeshStore::destroyGpuMeshAsset(GpuMeshAsset& asset) {
    if (asset.skinning) {
        gpuSkinningResidentBytes -= asset.skinning->allocationBytes;
        GpuMeshStore::destroySkinningAsset(*asset.skinning);
        asset.skinning.reset();
    }
    for (auto& primitive : asset.primitives) {
        for (auto& buffer : primitive.vertexBuffers) {
            detail::destroyGpuBuffer(deviceContext, buffer);
        }
        detail::destroyGpuBuffer(deviceContext, primitive.indexBuffer);
        primitive.vertexCount = 0;
        primitive.indexCount = 0;
    }
    asset.primitives.clear();
    asset.materialTextures.reset();
    asset.materialStream.reset();
    asset.textureSource.reset();
    asset.materials.clear();
    asset.vertexCount = 0;
    asset.indexCount = 0;
}

void GpuMeshStore::destroyGpuMeshes() {
    for (auto& [_, asset] : gpuMeshes) {
        GpuMeshStore::destroyGpuMeshAsset(asset);
    }
    gpuMeshes.clear();
    gpuMeshResidency = {};
    pendingMeshUploads.clear();
    pendingDynamicMeshUpdates.clear();
    pendingGpuSkinning.clear();
    std::vector<VulkanMeshVertex>{}.swap(dynamicVertexScratch);
    for (auto& item : deferredMeshDestroys) {
        GpuMeshStore::destroyGpuMeshAsset(item.asset);
    }
    deferredMeshDestroys.clear();
    gpuIndexLods.clear();
    gpuBindStreams.clear();
}

void GpuMeshStore::registerMeshResource(const MeshResourceView& resource, std::uint64_t frameSerial) {
    if (!resource.handle.isValid() || resource.assetId.empty() || resource.meshData == nullptr) {
        return;
    }

    const auto key = resourceKey(resource.handle);
    const auto existing = gpuMeshes.find(key);
    if (existing != gpuMeshes.end()) {
        existing->second.lastTouchedFrame = frameSerial;
        if (existing->second.state != GpuMeshState::Failed) {
            return;
        }
    }

    const auto pending = std::ranges::find_if(
        pendingMeshUploads,
        [key](const PendingMeshUpload& upload) {
            return resourceKey(upload.resource.handle) == key;
        });
    if (pending != pendingMeshUploads.end()) {
        return;
    }

    GpuMeshAsset placeholder{};
    placeholder.handle = resource.handle;
    placeholder.assetId = std::string(resource.assetId);
    placeholder.usage = resource.usage;
    placeholder.state = GpuMeshState::PendingUpload;
    placeholder.lastTouchedFrame = frameSerial;
    const auto [entry, inserted] = gpuMeshes.try_emplace(key, std::move(placeholder));
    try {
        pendingMeshUploads.push_back(PendingMeshUpload{resource, frameSerial});
    } catch (...) {
        if (inserted) {
            gpuMeshes.erase(entry);
        }
        throw;
    }
    if (!inserted) {
        entry->second = std::move(placeholder);
    }
    gpuMeshResidency.queued(!inserted);
}

void GpuMeshStore::releaseMeshResource(MeshResourceHandle handle, std::uint64_t frameSerial) {
    if (!handle.isValid()) {
        return;
    }

    const auto key = resourceKey(handle);
    std::erase_if(
        pendingMeshUploads,
        [key](const PendingMeshUpload& upload) {
            return resourceKey(upload.resource.handle) == key;
        });
    detail::discardPendingDynamicMeshUpdate(pendingDynamicMeshUpdates, handle);
    std::erase(pendingGpuSkinning, handle);

    const auto it = gpuMeshes.find(key);
    if (it == gpuMeshes.end()) {
        return;
    }

    const auto state = it->second.state;
    const auto shape = it->second.shape();
    if (state == GpuMeshState::Resident) {
        // Grow the queue before relinquishing the live entry's GPU handles.
        auto& deferred = deferredMeshDestroys.emplace_back();
        deferred.asset = std::move(it->second);
        deferred.retireAfterFrame = frameSerial + kMaxFramesInFlight + 1U;
        ++gpuUploadRetireCount;
    } else {
        GpuMeshStore::destroyGpuMeshAsset(it->second);
    }
    gpuMeshResidency.removed(state, shape);
    gpuMeshes.erase(it);
}

[[nodiscard]] bool GpuMeshStore::queueDynamicMeshUpdate(
    MeshResourceHandle handle,
    const assets::GltfMeshData& meshData) {
    ++dynamicVertexUpdateAttemptCount;
    const auto key = resourceKey(handle);
    const auto asset = gpuMeshes.find(key);
    if (asset == gpuMeshes.end() || asset->second.usage != MeshResourceUsage::DynamicVertices ||
        asset->second.state == GpuMeshState::Failed ||
        (asset->second.state == GpuMeshState::Resident &&
            asset->second.primitives.size() != meshData.primitives.size())) {
        ++dynamicVertexUpdateFailureCount;
        return false;
    }

    PendingDynamicMeshUpdate replacement{};
    replacement.handle = handle;
    replacement.primitives.reserve(meshData.primitives.size());
    for (const auto& primitive : meshData.primitives) {
        replacement.primitives.push_back(PendingDynamicPrimitiveUpdate{
            primitive.positions,
            primitive.normals,
        });
    }

    detail::queuePendingDynamicMeshUpdate(pendingDynamicMeshUpdates, std::move(replacement));
    if (auto* skin = asset->second.skinning.get(); skin && skin->pendingSlots) {
        std::erase(pendingGpuSkinning, handle);
        skin->pendingSlots = 0;
    }
    return true;
}

void GpuMeshStore::processDynamicMeshUpdates(std::uint32_t currentFrame) {
    if (pendingDynamicMeshUpdates.empty()) {
        return;
    }

    const auto upload = [&](const PendingDynamicMeshUpdate& update, std::size_t safeFrameSlot) {
        using detail::DynamicMeshUploadResult;
        const auto assetIt = gpuMeshes.find(resourceKey(update.handle));
        if (assetIt != gpuMeshes.end() && assetIt->second.state == GpuMeshState::PendingUpload) {
            return DynamicMeshUploadResult::Retry;
        }
        if (assetIt == gpuMeshes.end() || assetIt->second.state != GpuMeshState::Resident ||
            assetIt->second.usage != MeshResourceUsage::DynamicVertices ||
            assetIt->second.primitives.size() != update.primitives.size()) {
            ++dynamicVertexUpdateFailureCount;
            return DynamicMeshUploadResult::Discard;
        }

        bool updated = true;
        for (std::size_t primitiveIndex = 0;
             primitiveIndex < assetIt->second.primitives.size();
             ++primitiveIndex) {
            auto& destination = assetIt->second.primitives[primitiveIndex];
            const auto& source = update.primitives[primitiveIndex];
            if (!destination.dynamicVertices || destination.vertexCount != source.positions.size()) {
                updated = false;
                break;
            }

            detail::MeshBounds bounds{};
            auto& vertices = dynamicVertexScratch;
            vertices.clear();
            vertices.reserve(source.positions.size());
            for (std::size_t vertexIndex = 0; vertexIndex < source.positions.size(); ++vertexIndex) {
                const auto position = source.positions[vertexIndex];
                bounds.include(position);
                const auto normal = vertexIndex < source.normals.size()
                    ? detail::normalizedRenderDirection(source.normals[vertexIndex])
                    : math::Vec3{0.0F, 1.0F, 0.0F};
                const auto texcoord = vertexIndex < destination.texcoords.size()
                    ? destination.texcoords[vertexIndex]
                    : math::Vec2{position.x, position.z};
                const auto uv1 = vertexIndex < destination.texcoords1.size() ? destination.texcoords1[vertexIndex]
                                                                             : math::Vec2{};
                vertices.push_back(VulkanMeshVertex{
                    {position.x, position.y, position.z},
                    {normal.x, normal.y, normal.z},
                    {texcoord.x, texcoord.y},
                    {uv1.x, uv1.y},
                });
            }
            const auto& buffer = destination.vertexBuffers[safeFrameSlot];
            if (!detail::copyMappedDynamicVertices(buffer.persistentMapping, buffer.size,
                                                   std::as_bytes(std::span{vertices}))) {
                updated = false;
                break;
            }
            destination.bounds[safeFrameSlot] = bounds;
        }

        // A later invalid primitive can leave earlier ones already updated.
        // Keep every bound tied to the vertices actually copied to the slot.
        assetIt->second.refreshCameraBounds(safeFrameSlot);
        if (updated) {
            if (assetIt->second.skinning) assetIt->second.skinning->computedSlots[safeFrameSlot] = false;
            ++dynamicVertexUpdateSuccessCount;
            return DynamicMeshUploadResult::Uploaded;
        } else {
            ++dynamicVertexUpdateFailureCount;
            return DynamicMeshUploadResult::Retry;
        }
    };
    detail::processPendingDynamicMeshUpdates(pendingDynamicMeshUpdates, currentFrame, upload);
}

void GpuMeshStore::processMeshUploadQueue(bool pipelineReady, std::size_t maxUploadsPerFrame, std::uint64_t frameSerial) {
    if (!pipelineReady || pendingMeshUploads.empty() || maxUploadsPerFrame == 0) {
        return;
    }

    std::size_t processed = 0;
    while (!pendingMeshUploads.empty() && processed < maxUploadsPerFrame && !deviceContext.deviceLost()) {
        auto upload = pendingMeshUploads.front();
        pendingMeshUploads.erase(pendingMeshUploads.begin());
        (void)uploadMeshResource(upload, frameSerial);
        ++gpuUploadQueueProcessedCount;
        ++processed;
    }
}

void GpuMeshStore::processDeferredMeshDestroys(std::uint64_t frameSerial) {
    if (deferredMeshDestroys.empty()) {
        return;
    }

    std::erase_if(
        deferredMeshDestroys,
        [this, frameSerial](DeferredGpuMeshDestroy& item) {
            if (item.retireAfterFrame > frameSerial) {
                return false;
            }
            GpuMeshStore::destroyGpuMeshAsset(item.asset);
            ++gpuUploadDestroyedCount;
            return true;
        });
}

bool GpuMeshStore::meshUploadFailed(MeshResourceHandle handle) const {
    const auto it = gpuMeshes.find(resourceKey(handle));
    return it != gpuMeshes.end() && it->second.state == GpuMeshState::Failed;
}

[[nodiscard]] MeshResourceStats GpuMeshStore::meshStats() const {
    auto stats = gpuMeshResidency.stats();
    stats.uploadQueueLength = pendingMeshUploads.size();
    stats.deferredDestroyCount = deferredMeshDestroys.size();
    stats.gpuUploadAttemptCount = gpuUploadAttemptCount;
    stats.gpuUploadSuccessCount = gpuUploadSuccessCount;
    stats.gpuUploadFailureCount = gpuUploadFailureCount;
    stats.gpuUploadQueueProcessedCount = gpuUploadQueueProcessedCount;
    stats.gpuUploadRetireCount = gpuUploadRetireCount;
    stats.gpuUploadDestroyedCount = gpuUploadDestroyedCount;
    stats.dynamicVertexUpdateAttemptCount = dynamicVertexUpdateAttemptCount;
    stats.dynamicVertexUpdateSuccessCount = dynamicVertexUpdateSuccessCount;
    stats.dynamicVertexUpdateFailureCount = dynamicVertexUpdateFailureCount;

    return stats;
}


void GpuMeshStore::shutdown() {
    destroyGpuMeshes();
    bufferUploader.destroy(deviceContext);
    gpuSkinningFallbackCount = 0;
    gpuUploadAttemptCount = 0;
    gpuUploadSuccessCount = 0;
    gpuUploadFailureCount = 0;
    gpuUploadQueueProcessedCount = 0;
    gpuUploadRetireCount = 0;
    gpuUploadDestroyedCount = 0;
}

} // namespace novacore::render::detail
#endif
