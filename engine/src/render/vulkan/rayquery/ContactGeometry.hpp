#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "ContactCasters.hpp"
#include "ContactStorage.hpp"
#include <cstring>
#include <memory>

namespace novacore::render::detail::contact_scene {

inline constexpr std::uint32_t maxStaticTriangles = 192'000;
inline constexpr std::uint32_t maxPoseTriangles = 192'000;
inline constexpr std::size_t maxPieces = 256;
inline constexpr VkDeviceSize hostLimit = inputLimit / 2;
inline constexpr VkDeviceSize poseLimit = inputLimit / 2;
inline constexpr VkPipelineStageFlags buildStage = VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
inline constexpr VkAccessFlags asRead = VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR;
inline constexpr VkAccessFlags asWrite = VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
inline constexpr VkBufferUsageFlags inputUsage = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR;

inline void barrier(VkCommandBuffer command, VkPipelineStageFlags src, VkAccessFlags writes,
                    VkPipelineStageFlags dst, VkAccessFlags reads) {
    const VkMemoryBarrier memory{VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, writes, reads};
    vkCmdPipelineBarrier(command, src, dst, 0, 1, &memory, 0, nullptr, 0, nullptr);
}

struct PoseCopy final {
    VkBuffer input{};
    VkBufferCopy region{};
};

struct Piece final {
    std::size_t primitive{};
    VkDeviceSize vertices{};
    VkDeviceSize indices{};
};

// Opaque submeshes in one BLAS retain the source's local indexing. No CPU
// flattening of transformed vertices and no separate AS for repeated draws.
struct Bottom final {
    Acceleration acceleration;
    std::weak_ptr<const assets::GltfMeshData> source;
    std::vector<Piece> pieces;
    std::vector<VkAccelerationStructureGeometryKHR> geometries;
    std::vector<VkAccelerationStructureBuildRangeInfoKHR> ranges;
    VkAccelerationStructureBuildSizesInfoKHR sizes{};
    std::uint32_t triangles{};
    VkDeviceSize hostBytes{}, poseBytes{};
    std::uint64_t lastFrame{};
    float distance2{};
    bool dynamic{}, built{}, accepted{};

    [[nodiscard]] VkAccelerationStructureBuildGeometryInfoKHR info() const {
        VkAccelerationStructureBuildGeometryInfoKHR build{};
        build.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
        build.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
        build.flags = dynamic ? VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR |
                                VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR
                              : VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;
        build.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
        build.geometryCount = static_cast<std::uint32_t>(geometries.size());
        build.pGeometries = geometries.data();
        return build;
    }

    bool addPiece(std::size_t index, std::span<const math::Vec3> positions, std::span<const std::uint32_t> indices) {
        static_assert(sizeof(math::Vec3) == 12 && offsetof(VulkanMeshVertex, position) == 0);
        const auto limit = dynamic ? maxPoseTriangles : maxStaticTriangles;
        if (positions.empty() || indices.empty() || indices.size() % 3 || indices.size() / 3 > limit - triangles ||
            pieces.size() >= maxPieces || positions.size_bytes() > hostLimit ||
            (dynamic && positions.size() * sizeof(VulkanMeshVertex) > poseLimit - poseBytes)) return false;
        const auto vertexOffset = dynamic ? poseBytes : hostBytes;
        if (dynamic) poseBytes += positions.size() * sizeof(VulkanMeshVertex);
        else hostBytes += positions.size_bytes();
        const auto indexOffset = hostBytes;
        hostBytes += indices.size_bytes();
        if (hostBytes > hostLimit ||
            std::ranges::any_of(indices, [&](auto v) { return v >= positions.size(); }) ||
            (!dynamic && std::ranges::any_of(positions, [](auto v) { return !finiteVec3(v); }))) return false;
        VkAccelerationStructureGeometryKHR geometry{};
        geometry.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
        geometry.geometryType = VK_GEOMETRY_TYPE_TRIANGLES_KHR;
        geometry.flags = VK_GEOMETRY_OPAQUE_BIT_KHR;
        auto& data = geometry.geometry.triangles;
        data.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR;
        data.vertexFormat = VK_FORMAT_R32G32B32_SFLOAT;
        data.vertexStride = dynamic ? sizeof(VulkanMeshVertex) : sizeof(math::Vec3);
        data.maxVertex = static_cast<std::uint32_t>(positions.size() - 1);
        data.indexType = VK_INDEX_TYPE_UINT32;
        pieces.push_back({index, vertexOffset, indexOffset});
        geometries.push_back(geometry);
        const auto count = static_cast<std::uint32_t>(indices.size() / 3);
        triangles += count;
        ranges.push_back({count, 0, 0, 0});
        return true;
    }

    bool describe(Device& device, const GpuMeshAsset* asset) {
        if (!asset) {
            if (!addPiece(0, boxVertices, boxIndices)) return false;
        } else {
            source = asset->textureSource;
            dynamic = asset->usage == MeshResourceUsage::DynamicVertices;
            const auto& primitives = asset->textureSource->primitives;
            if (primitives.size() != asset->primitives.size()) return false;
            for (std::size_t i = 0; i < primitives.size(); ++i) {
                if (!opaqueCaster(*asset, i)) continue;
                const auto& primitive = primitives[i];
                const auto& raster = asset->primitives[i];
                if (raster.vertexCount != primitive.positions.size() || raster.indexCount != primitive.indices.size() ||
                    raster.dynamicVertices != dynamic || !addPiece(i, primitive.positions, primitive.indices)) return false;
            }
        }
        if (pieces.empty() || pieces.size() > device.limits.maxGeometryCount ||
            triangles > device.limits.maxPrimitiveCount) return false;
        const auto build = info();
        std::array<std::uint32_t, maxPieces> counts;
        for (std::size_t i = 0; i < ranges.size(); ++i) counts[i] = ranges[i].primitiveCount;
        sizes.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;
        device.sizes(device.handle, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &build, counts.data(), &sizes);
        return sizes.accelerationStructureSize && sizes.accelerationStructureSize <= blasLimit &&
               sizes.buildScratchSize <= scratchLimit && (!dynamic || sizes.updateScratchSize <= scratchLimit);
    }

    bool stage(const GpuMeshAsset* asset, std::uint32_t slot, const Buffer& host, VkDeviceSize hostBase,
               const Buffer& poses, VkDeviceSize poseBase, std::vector<PoseCopy>& copies) {
        for (std::size_t i = 0; i < pieces.size(); ++i) {
            const auto& part = pieces[i];
            const auto* primitive = asset ? &asset->textureSource->primitives[part.primitive] : nullptr;
            const auto indices = primitive ? std::span<const std::uint32_t>{primitive->indices}
                                           : std::span<const std::uint32_t>{boxIndices};
            std::memcpy(host.mapped + hostBase + part.indices, indices.data(), indices.size_bytes());
            auto& data = geometries[i].geometry.triangles;
            data.indexData.deviceAddress = host.address + hostBase + part.indices;
            if (dynamic) {
                // Both GPU skinning and CPU-updated vertex buffers already have
                // TRANSFER_SRC. Copy only this slot, after its skinning dispatch.
                const auto& from = asset->drawVertices(part.primitive, slot);
                const auto bytes = primitive->positions.size() * sizeof(VulkanMeshVertex);
                if (!from.buffer || from.size < bytes) return false;
                copies.push_back({from.buffer, {0, poseBase + part.vertices, bytes}});
                data.vertexData.deviceAddress = poses.address + poseBase + part.vertices;
            } else {
                const auto positions = primitive ? std::span<const math::Vec3>{primitive->positions}
                                                 : std::span<const math::Vec3>{boxVertices};
                std::memcpy(host.mapped + hostBase + part.vertices, positions.data(), positions.size_bytes());
                data.vertexData.deviceAddress = host.address + hostBase + part.vertices;
            }
        }
        return true;
    }

    void record(Device& device, VkCommandBuffer command, VkDeviceAddress scratch) {
        auto build = info();
        build.dstAccelerationStructure = acceleration.handle;
        build.scratchData.deviceAddress = scratch;
        if (built && dynamic) {
            // Same handle generation, index stream, geometry count, flags and
            // primitive ranges. Only vertex positions change between poses.
            build.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR;
            build.srcAccelerationStructure = acceleration.handle;
        }
        const auto* range = ranges.data();
        device.build(command, 1, &build, &range);
        built = true;
    }
};

} // namespace novacore::render::detail::contact_scene
#endif
