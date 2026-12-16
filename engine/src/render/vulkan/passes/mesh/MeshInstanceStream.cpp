#include "MeshInstanceStream.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../device/VulkanDeviceContext.hpp"
#include "../../resources/VulkanTransferResult.hpp"
#include <cstring>

namespace novacore::render::detail {
bool MeshInstanceStream::begin(VulkanDeviceContext& context, std::uint32_t slot) {
    used_ = 0;
    active_ = nullptr;
    if (slot >= slots_.size()) return false;
    auto& storage = slots_[slot];
    if (!attempted_[slot]) {
        attempted_[slot] = true;
        constexpr VkDeviceSize bytes = sizeof(MeshInstanceData) * kMeshCommandCapacity;
        if (!createGpuBuffer(context, bytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, storage)) return false;
        if (!bufferOperationOk(context, vkMapMemory(context.device(), storage.memory, 0, bytes, 0,
                &storage.persistentMapping), "vkMapMemory(meshInstances)")) {
            destroyGpuBuffer(context, storage);
            return false;
        }
    }
    if (!storage.persistentMapping) return false;
    active_ = &storage;
    return true;
}

void MeshInstanceStream::write(const WorldMeshPushConstants& mesh, std::uint32_t reactive) {
    const MeshInstanceData row{mesh, reactive};
    auto* dst = static_cast<std::byte*>(active_->persistentMapping) + sizeof(row) * used_++;
    std::memcpy(dst, &row, sizeof(row));
}

void MeshInstanceStream::writeShadow(const Mat4& clip) {
    auto* dst = static_cast<std::byte*>(active_->persistentMapping) + sizeof(MeshInstanceData) * used_++;
    std::memcpy(dst, clip.value.data(), sizeof(clip.value));
}

void MeshInstanceStream::destroy(VulkanDeviceContext& context) {
    active_ = nullptr;
    for (auto& slot : slots_) destroyGpuBuffer(context, slot);
    attempted_ = {};
    used_ = 0;
}
} // namespace novacore::render::detail
#endif
