#include "GpuMeshStore.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../diagnostics/VulkanDiagnostics.hpp"
#include "GpuSkinningData.hpp"
#include "MeshIndexPacking.hpp"
#include "RibbonLods.hpp"
#include "../../../camera/RenderMath.hpp"
#include "../../passes/mesh/MeshHiZ.hpp"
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

bool GpuMeshStore::uploadMeshIndices(std::span<const std::uint32_t> source, GpuBuffer& buffer, VkIndexType& type) {
    const auto compact = compactMeshIndices(source);
    // upload() copies into staging before returning. Both streams keep the
    // original index order, firstIndex and draw count (in elements).
    const auto bytes = compact.empty() ? std::as_bytes(source) : std::as_bytes(std::span{compact});
    if (!bufferUploader.upload(deviceContext, commandPool, bytes.data(), bytes.size(),
                               VK_BUFFER_USAGE_INDEX_BUFFER_BIT, buffer)) return false;
    type = compact.empty() ? VK_INDEX_TYPE_UINT32 : VK_INDEX_TYPE_UINT16;
    return true;
}

[[nodiscard]] bool GpuMeshStore::initializeDynamicVertexBuffer(
    std::span<const VulkanMeshVertex> vertices, GpuBuffer& buffer) {
    const auto packed = std::as_bytes(vertices);
    if (!detail::createGpuBuffer(deviceContext, packed.size(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, buffer)) {
        return false;
    }
    void* mapped = nullptr;
    if (!vkOk(vkMapMemory(deviceContext.device(), buffer.memory, 0, buffer.size, 0, &mapped), "vkMapMemory(dynamic vertices)")) {
        return false;
    }
    buffer.persistentMapping = mapped;
    return detail::copyMappedDynamicVertices(buffer.persistentMapping, buffer.size, packed);
}

[[nodiscard]] std::vector<VulkanMeshVertex> GpuMeshStore::buildVertices(const assets::GltfPrimitiveData& primitive,
                                                          detail::MeshBounds& bounds) const {
    std::vector<VulkanMeshVertex> vertices;
    vertices.reserve(primitive.positions.size());
    for (std::size_t index = 0; index < primitive.positions.size(); ++index) {
        const auto position = primitive.positions[index];
        bounds.include(position);
        const auto normal = index < primitive.normals.size()
            ? detail::normalizedRenderDirection(primitive.normals[index])
            : novacore::math::Vec3{0.0F, 1.0F, 0.0F};
        const auto texcoord = index < primitive.texcoords.size()
            ? primitive.texcoords[index]
            : novacore::math::Vec2{position.x, position.z};
        const auto uv1 = index < primitive.texcoords1.size() ? primitive.texcoords1[index] : math::Vec2{};
        vertices.push_back(VulkanMeshVertex{
            {position.x, position.y, position.z},
            {normal.x, normal.y, normal.z},
            {texcoord.x, texcoord.y},
            {uv1.x, uv1.y},
        });
    }
    return vertices;
}

[[nodiscard]] std::shared_ptr<const SharedGpuIndexLods> GpuMeshStore::uploadSharedIndexLods(
    const assets::GltfPrimitiveData& source) {
    if (!source.indexLods) return {};
    const auto* key = source.indexLods.get();
    if (const auto found = gpuIndexLods.find(key); found != gpuIndexLods.end()) {
        if (auto shared = found->second.lock()) {
            if (shared->baseIndexCount == source.indices.size() && shared->vertexCount == source.positions.size()) {
                return shared;
            }
            return {};
        }
    }
    const auto release = [this, key](SharedGpuIndexLods* shared) {
        for (auto& buffer : shared->buffers) detail::destroyGpuBuffer(deviceContext, buffer);
        gpuIndexLods.erase(key);
        delete shared;
    };
    const auto shared = std::shared_ptr<SharedGpuIndexLods>(new SharedGpuIndexLods{}, release);
    shared->baseIndexCount = source.indices.size();
    shared->vertexCount = source.positions.size();
    std::size_t precedingCount = source.indices.size();
    for (std::size_t level = 0; level < key->size(); ++level) {
        const auto& indices = (*key)[level];
        if (indices.empty()) break;
        if (indices.size() > std::numeric_limits<std::uint32_t>::max() ||
            indices.size() % 3 || indices.size() >= precedingCount ||
            std::ranges::any_of(indices, [&](auto index) { return index >= source.positions.size(); })) return {};
        if (!uploadMeshIndices(indices, shared->buffers[level], shared->types[level])) return {};
        shared->counts[level] = static_cast<std::uint32_t>(indices.size());
        precedingCount = indices.size();
    }
    gpuIndexLods[key] = shared;
    return shared;
}

[[nodiscard]] bool GpuMeshStore::uploadMeshPrimitive(
    const assets::GltfPrimitiveData& source,
    MeshResourceUsage usage,
    const assets::GltfMaterialData* material,
    GpuMeshPrimitive& outPrimitive) {
    if (source.positions.empty() || source.indices.empty()) {
        core::logWarning("render", "Skipping empty glTF primitive during Vulkan upload");
        return false;
    }

    detail::MeshBounds bounds{};
    auto vertices = GpuMeshStore::buildVertices(source, bounds);
    RibbonLods ribbons;
    if (ribbonLods_ && usage == MeshResourceUsage::Static) {
        ribbons = buildRibbonLods(source, material, bounds, vertices);
        outPrimitive.ribbonLods = std::move(ribbons.ranges);
    }
    outPrimitive.grassMotion = outPrimitive.ribbonLods || (usage == MeshResourceUsage::Static &&
        std::ranges::any_of(source.texcoords1, [](auto uv) {
            return uv.x == ribbon::heightTag && uv.y >= 0 && uv.y <= 1;
        }));
    outPrimitive.bounds.fill(bounds);
    const VkDeviceSize vertexBytes = sizeof(VulkanMeshVertex) * vertices.size();

    outPrimitive.dynamicVertices = usage == MeshResourceUsage::DynamicVertices;
    if (!outPrimitive.dynamicVertices && !outPrimitive.grassMotion && source.skinIndex < 0 &&
        (!material || material->alphaMode == "OPAQUE")) {
        outPrimitive.opaqueUnitBox = isSolidUnitBox(source.positions, source.indices);
        outPrimitive.spatialIndexRanges = detail::buildSpatialIndexRanges(source.positions, source.indices, bounds);
    }
    outPrimitive.materialIndex = source.materialIndex;
    // Static UV0 is already in the vertex buffer. Only CPU pose updates
    // need a second copy, while planar depth also consults static UV1.
    outPrimitive.texcoords1 = source.texcoords1;
    outPrimitive.vertexCount = vertices.size();
    if (outPrimitive.dynamicVertices) {
        if (source.texcoords.size() == source.positions.size()) {
            outPrimitive.texcoords = source.texcoords;
        } else {
            outPrimitive.texcoords.reserve(source.positions.size());
            for (const auto& position : source.positions) {
                outPrimitive.texcoords.push_back(math::Vec2{position.x, position.z});
            }
        }
        for (auto& buffer : outPrimitive.vertexBuffers) {
            if (!initializeDynamicVertexBuffer(vertices, buffer)) {
                for (auto& created : outPrimitive.vertexBuffers) {
                    detail::destroyGpuBuffer(deviceContext, created);
                }
                return false;
            }
        }
    } else if (!bufferUploader.upload(deviceContext, commandPool, 
                   vertices.data(),
                   vertexBytes,
                   VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                   outPrimitive.vertexBuffers.front())) {
        return false;
    }
    outPrimitive.sharedIndexLods = GpuMeshStore::uploadSharedIndexLods(source);
    const auto& packed = ribbons.indices.empty() ? source.indices : ribbons.indices;
    if (!uploadMeshIndices(packed, outPrimitive.indexBuffer, outPrimitive.indexType)) {
        for (auto& buffer : outPrimitive.vertexBuffers) {
            detail::destroyGpuBuffer(deviceContext, buffer);
        }
        return false;
    }

    outPrimitive.indexCount = static_cast<std::uint32_t>(std::min<std::size_t>(
        source.indices.size(),
        std::numeric_limits<std::uint32_t>::max()));
    return true;
}

[[nodiscard]] bool GpuMeshStore::uploadMeshResource(const PendingMeshUpload& upload, std::uint64_t frameSerial) {
    ++gpuUploadAttemptCount;
    const auto key = resourceKey(upload.resource.handle);
    auto assetIt = gpuMeshes.find(key);
    if (assetIt == gpuMeshes.end()) {
        ++gpuUploadFailureCount;
        return false;
    }
    const auto failPendingUpload = [&] {
        assetIt->second.state = GpuMeshState::Failed;
        gpuMeshResidency.uploadFailed();
        ++gpuUploadFailureCount;
        return false;
    };
    if (upload.resource.meshData == nullptr || upload.resource.meshData->primitives.empty()) {
        return failPendingUpload();
    }

    GpuMeshAsset asset{};
    asset.handle = upload.resource.handle;
    asset.assetId = std::string(upload.resource.assetId);
    asset.usage = upload.resource.usage;
    asset.primitives.reserve(upload.resource.meshData->primitives.size());
    asset.materials = upload.resource.meshData->materials;
    asset.textureSource = upload.resource.meshData;
    asset.state = GpuMeshState::PendingUpload;
    asset.lastTouchedFrame = frameSerial;

    for (const auto& primitiveData : upload.resource.meshData->primitives) {
        GpuMeshPrimitive gpuPrimitive{};
        const auto materialIndex = static_cast<std::size_t>(primitiveData.materialIndex);
        const auto* material = materialIndex < asset.materials.size() ? &asset.materials[materialIndex] : nullptr;
        if (!uploadMeshPrimitive(primitiveData, upload.resource.usage, material, gpuPrimitive)) {
            GpuMeshStore::destroyGpuMeshAsset(asset);
            return failPendingUpload();
        }
        asset.vertexCount += primitiveData.positions.size();
        asset.indexCount += primitiveData.indices.size();
        asset.hasSpatialIndexRanges |= !gpuPrimitive.spatialIndexRanges.empty();
        asset.hasIndexLods |= gpuPrimitive.sharedIndexLods && gpuPrimitive.sharedIndexLods->counts[0] != 0;
        asset.hasRibbonLods |= bool(gpuPrimitive.ribbonLods);
        asset.hasGrassMotion |= gpuPrimitive.grassMotion;
        asset.primitives.push_back(std::move(gpuPrimitive));
    }

    if (asset.primitives.empty()) {
        return failPendingUpload();
    }
    asset.state = GpuMeshState::Resident;
    asset.refreshCameraBounds(0);
    asset.cameraBounds.fill(asset.cameraBounds.front());

    assetIt->second = std::move(asset);
    const auto& resident = assetIt->second;
    gpuMeshResidency.uploaded(resident.shape());
    ++gpuUploadSuccessCount;
    core::logInfo(
        "render",
        "Vulkan mesh resident: " + resident.assetId +
            " primitives=" + std::to_string(resident.primitives.size()) +
            " vertices=" + std::to_string(resident.vertexCount) +
            " indices=" + std::to_string(resident.indexCount));
    return true;
}

} // namespace novacore::render::detail
#endif
