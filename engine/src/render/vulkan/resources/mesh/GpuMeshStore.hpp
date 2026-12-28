#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "GpuMeshResources.hpp"
#include "../VulkanBufferUploader.hpp"
#include "../../pipelines/SkinningPipeline.hpp"
#include "../../VulkanShaderInterfaces.hpp"

namespace novacore::render::detail {

// Sole owner of registered GPU mesh assets and their deferred retirement,
// shared index/bind buffers, staging and per-slot geometry update queues.
// Frame coordinator owns the borrowed device/pool/pipeline and must retire
// after completed fences; shutdown before destroying any borrowed owner.
class GpuMeshStore final {
public:
    GpuMeshStore(VulkanDeviceContext& device, VkCommandPool& pool, SkinningPipeline& pipeline)
        : deviceContext(device), commandPool(pool), skinning(pipeline) {}
    GpuMeshStore(const GpuMeshStore&) = delete;
    GpuMeshStore& operator=(const GpuMeshStore&) = delete;

    void registerMeshResource(const MeshResourceView&, std::uint64_t frameSerial);
    void releaseMeshResource(MeshResourceHandle, std::uint64_t frameSerial);
    [[nodiscard]] bool queueDynamicMeshUpdate(MeshResourceHandle, const assets::GltfMeshData&);
    [[nodiscard]] bool queueSkinnedMeshUpdate(MeshResourceHandle, std::size_t, std::span<const animation::Mat4>);
    void processDynamicMeshUpdates(std::uint32_t safeSlot);
    void processMeshUploadQueue(bool pipelineReady, std::size_t maxUploads, std::uint64_t frameSerial);
    void processDeferredMeshDestroys(std::uint64_t frameSerial);
    void shutdown();
    // A live upload failure for this exact handle generation, excluding retired scenes.
    [[nodiscard]] bool meshUploadFailed(MeshResourceHandle handle) const;
    [[nodiscard]] MeshResourceStats meshStats() const;
    [[nodiscard]] VkDeviceSize skinningResidentBytes() const noexcept { return gpuSkinningResidentBytes; }
    [[nodiscard]] std::uint64_t skinningFallbackCount() const noexcept { return gpuSkinningFallbackCount; }
    void enableRibbonLods(bool enabled) noexcept { ribbonLods_ = enabled; }
    // Borrowed only during preparation/recording, never retain an entry across retirement.
    [[nodiscard]] GpuMeshResourceMap& resources() noexcept { return gpuMeshes; }
    [[nodiscard]] std::vector<MeshResourceHandle>& pendingSkinning() noexcept { return pendingGpuSkinning; }

private:
    struct PendingMeshUpload final { MeshResourceView resource; std::uint64_t queuedFrame = 0; };
    struct DeferredGpuMeshDestroy final { GpuMeshAsset asset; std::uint64_t retireAfterFrame = 0; };
    [[nodiscard]] bool initializeDynamicVertexBuffer(std::span<const VulkanMeshVertex>, GpuBuffer&);
    [[nodiscard]] std::vector<VulkanMeshVertex> buildVertices(const assets::GltfPrimitiveData&, MeshBounds&) const;
    [[nodiscard]] bool uploadMeshIndices(std::span<const std::uint32_t>, GpuBuffer&, VkIndexType&);
    [[nodiscard]] std::shared_ptr<const SharedGpuIndexLods> uploadSharedIndexLods(const assets::GltfPrimitiveData&);
    [[nodiscard]] bool uploadMeshPrimitive(const assets::GltfPrimitiveData&, MeshResourceUsage,
                                           const assets::GltfMaterialData*, GpuMeshPrimitive&);
    [[nodiscard]] bool uploadMeshResource(const PendingMeshUpload&, std::uint64_t frameSerial);
    void destroySkinningAsset(GpuSkinningAsset&);
    [[nodiscard]] bool allocateSkinningDescriptors(GpuSkinningAsset&, std::uint32_t);
    [[nodiscard]] bool writeSkinningDescriptors(const GpuSkinningAsset&, GpuSkinningPrimitive&);
    [[nodiscard]] std::shared_ptr<const SharedGpuBindStream> acquireBindStream(
        const std::shared_ptr<const assets::GltfMeshData>&, std::size_t, VkDeviceSize);
    [[nodiscard]] bool uploadSkinningAsset(const GpuMeshAsset&, GpuSkinningAsset&);
    void destroyGpuMeshAsset(GpuMeshAsset&);
    void destroyGpuMeshes();

    VulkanDeviceContext& deviceContext;
    VkCommandPool& commandPool;
    SkinningPipeline& skinning;
    detail::VulkanBufferUploader bufferUploader;
    bool ribbonLods_ = true;
    VkDeviceSize gpuSkinningResidentBytes = 0;
    std::vector<MeshResourceHandle> pendingGpuSkinning;
    std::uint64_t gpuSkinningFallbackCount = 0;
    std::unordered_map<const assets::GltfPrimitiveData::IndexLods*, std::weak_ptr<const SharedGpuIndexLods>> gpuIndexLods;
    std::unordered_map<const assets::GltfPrimitiveData*, std::weak_ptr<const SharedGpuBindStream>> gpuBindStreams;
    detail::GpuMeshResidency gpuMeshResidency;
    std::vector<PendingMeshUpload> pendingMeshUploads;
    std::vector<PendingDynamicMeshUpdate> pendingDynamicMeshUpdates;
    std::vector<VulkanMeshVertex> dynamicVertexScratch;
    std::uint64_t gpuUploadAttemptCount = 0;
    std::uint64_t gpuUploadSuccessCount = 0;
    std::uint64_t gpuUploadFailureCount = 0;
    std::uint64_t gpuUploadQueueProcessedCount = 0;
    std::uint64_t gpuUploadRetireCount = 0;
    std::uint64_t gpuUploadDestroyedCount = 0;
    std::uint64_t dynamicVertexUpdateAttemptCount = 0;
    std::uint64_t dynamicVertexUpdateSuccessCount = 0;
    std::uint64_t dynamicVertexUpdateFailureCount = 0;
    // Owning entries outlive neither the caches nor the counters used by their deleters.
    GpuMeshResourceMap gpuMeshes;
    std::vector<DeferredGpuMeshDestroy> deferredMeshDestroys;
};
} // namespace novacore::render::detail
#endif
