#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../VulkanBufferOperations.hpp"
#include "../../../visibility/CameraCulling.hpp"
#include "DynamicMeshUpdates.hpp"
#include "../../../visibility/GeometryLod.hpp"
#include "GpuMeshResidency.hpp"
#include "RibbonRanges.hpp"
#include "../../../visibility/SpatialIndexRanges.hpp"
#include "../../materials/VulkanMaterialTextures.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace novacore::render::detail {

// Shared GPU mesh representation owned by GpuMeshStore. Render passes borrow
// the map and touch residency timestamps only.
struct SharedGpuBindStream final {
    GpuBuffer buffer;
    std::size_t requiredJoints = 0;
    // Retain the owning immutable mesh so its primitive address cannot be recycled.
    std::shared_ptr<const assets::GltfPrimitiveData> source;
};

struct GpuSkinningPrimitive final {
    std::shared_ptr<const SharedGpuBindStream> bindStream;
    std::array<GpuBuffer, kDynamicMeshFrameCount> outputVertices{};
    std::array<VkDescriptorSet, kDynamicMeshFrameCount> descriptors{};
    std::uint32_t vertexCount = 0;
};

struct GpuSkinningAsset final {
    std::vector<GpuSkinningPrimitive> primitives;
    std::array<GpuBuffer, kDynamicMeshFrameCount> paletteBuffers{};
    std::array<bool, kDynamicMeshFrameCount> computedSlots{};
    VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
    std::vector<animation::Mat4> palette;
    VkDeviceSize allocationBytes = 0;
    std::size_t skinIndex = 0;
    std::size_t requiredJointCount = 0;
    std::uint32_t pendingSlots = 0;
};

struct MeshIndexDraw final {
    VkBuffer buffer = VK_NULL_HANDLE;
    std::uint32_t count = 0;
    VkIndexType type = VK_INDEX_TYPE_UINT32;
    std::uint32_t firstIndex = 0;
};

struct SharedGpuIndexLods final {
    std::array<GpuBuffer, 2> buffers{};
    std::array<std::uint32_t, 2> counts{};
    std::array<VkIndexType, 2> types{VK_INDEX_TYPE_UINT32, VK_INDEX_TYPE_UINT32};
    std::size_t baseIndexCount = 0;
    std::size_t vertexCount = 0;
};

struct GpuMeshPrimitive final {
    std::array<GpuBuffer, kDynamicMeshFrameCount> vertexBuffers{};
    std::array<detail::MeshBounds, kDynamicMeshFrameCount> bounds{};
    std::vector<detail::BoundedMeshIndexRange> spatialIndexRanges;
    GpuBuffer indexBuffer{};
    VkIndexType indexType = VK_INDEX_TYPE_UINT32;
    std::shared_ptr<const SharedGpuIndexLods> sharedIndexLods;
    std::unique_ptr<RibbonRanges> ribbonLods;
    bool grassMotion = false;
    std::size_t vertexCount = 0;
    std::uint32_t indexCount = 0;
    int materialIndex = -1;
    bool dynamicVertices = false;
    bool opaqueUnitBox = false;
    std::vector<math::Vec2> texcoords;
    std::vector<math::Vec2> texcoords1;

    [[nodiscard]] MeshIndexDraw drawIndices(detail::GeometryLod requested) const {
        auto tier = static_cast<std::size_t>(requested);
        if (sharedIndexLods) {
            while (tier > 0 && !sharedIndexLods->counts[tier - 1]) --tier;
            if (tier > 0) {
                const auto level = tier - 1;
                return {sharedIndexLods->buffers[level].buffer, sharedIndexLods->counts[level],
                        sharedIndexLods->types[level]};
            }
        }
        return {indexBuffer.buffer, indexCount, indexType};
    }

    // Planar captures and non-world draws use the original drawIndices.
    [[nodiscard]] MeshIndexDraw sceneIndices(GeometryLod requested, float ribbonPixels) const {
        if (ribbonLods && ribbonPixels >= 0.0F) {
            const auto range = ribbonLods->select(ribbonPixels);
            return {indexBuffer.buffer, range.indexCount, indexType, range.firstIndex};
        }
        return drawIndices(requested);
    }
};

struct GpuMeshAsset final {
    MeshResourceHandle handle{};
    std::string assetId;
    std::vector<GpuMeshPrimitive> primitives;
    std::array<detail::CameraBounds, kDynamicMeshFrameCount> cameraBounds{};
    std::vector<assets::GltfMaterialData> materials;
    std::shared_ptr<const assets::GltfMeshData> textureSource;
    std::shared_ptr<VulkanMaterialTextures::Asset> materialTextures;
    std::shared_ptr<VulkanMaterialTextures::Stream> materialStream;
    std::unique_ptr<GpuSkinningAsset> skinning;
    bool gpuSkinningRejected = false;
    bool attemptedMaterialUpload = false;
    bool hasSpatialIndexRanges = false;
    bool hasIndexLods = false;
    bool hasRibbonLods = false;
    bool hasGrassMotion = false;
    std::uint32_t materialWait = 0;
    std::size_t materialCandidate = 0; // Revalidated against the current frame's candidate list.
    std::size_t vertexCount = 0;
    std::size_t indexCount = 0;
    MeshResourceUsage usage = MeshResourceUsage::Static;
    GpuMeshState state = GpuMeshState::PendingUpload;
    std::uint64_t lastTouchedFrame = 0;

    [[nodiscard]] bool hasGpuPose(std::size_t slot) const {
        return skinning && skinning->computedSlots[slot];
    }

    [[nodiscard]] bool hasGpuPrimitive(std::size_t primitive, std::size_t slot) const {
        return hasGpuPose(slot) && skinning->primitives[primitive].vertexCount != 0;
    }

    [[nodiscard]] const GpuBuffer& drawVertices(std::size_t primitive, std::size_t slot) const {
        if (hasGpuPrimitive(primitive, slot)) return skinning->primitives[primitive].outputVertices[slot];
        const auto& source = primitives[primitive];
        return source.vertexBuffers[source.dynamicVertices ? slot : 0U];
    }

    [[nodiscard]] detail::GpuMeshShape shape() const noexcept {
        return {primitives.size(), vertexCount, indexCount, usage == MeshResourceUsage::DynamicVertices};
    }

    void refreshCameraBounds(std::size_t slot) {
        detail::MeshBounds combined{};
        for (const auto& primitive : primitives) {
            const auto& box = primitive.bounds[slot];
            if (!box.valid) {
                cameraBounds[slot] = {};
                return;
            }
            combined.include(box.minimum);
            combined.include(box.maximum);
        }
        cameraBounds[slot] = detail::cameraBounds(combined);
    }
};


using GpuMeshResourceMap = std::unordered_map<std::uint64_t, GpuMeshAsset>;

[[nodiscard]] inline std::uint64_t resourceKey(MeshResourceHandle handle) {
    return (static_cast<std::uint64_t>(handle.generation) << 32U) |
        static_cast<std::uint64_t>(handle.index);
}


} // namespace novacore::render::detail
#endif
