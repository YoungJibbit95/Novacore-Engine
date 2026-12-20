#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../resources/VulkanBufferOperations.hpp"
#include "../../VulkanShaderInterfaces.hpp"
#include "MeshCullBatch.hpp"
#include "../../resources/mesh/DynamicMeshUpdates.hpp"

namespace novacore::render::detail {

// Both mesh passes index this stream with VkDrawIndexedIndirectCommand::firstInstance.
// The shadow variant consumes only the leading clip matrix.
struct MeshInstanceData {
    WorldMeshPushConstants mesh;
    std::uint32_t reactive;
};
static_assert(offsetof(MeshInstanceData, reactive) == 128 && sizeof(MeshInstanceData) == 132);

class MeshInstanceStream final {
public:
    MeshInstanceStream() = default;
    MeshInstanceStream(const MeshInstanceStream&) = delete;
    MeshInstanceStream& operator=(const MeshInstanceStream&) = delete;
    // The matching frame fence must have retired before reuse.
    [[nodiscard]] bool begin(VulkanDeviceContext& context, std::uint32_t slot);
    void destroy(VulkanDeviceContext& context);
    [[nodiscard]] bool hasSpace() const { return active_ && used_ < kMeshCommandCapacity; }
    [[nodiscard]] std::uint32_t nextIndex() const { return used_; }
    [[nodiscard]] VkBuffer buffer() const { return active_->buffer; }
    void write(const WorldMeshPushConstants& mesh, std::uint32_t reactive);
    void writeShadow(const Mat4& clip);

private:
    std::array<GpuBuffer, kDynamicMeshFrameCount> slots_{};
    std::array<bool, kDynamicMeshFrameCount> attempted_{};
    GpuBuffer* active_{};
    std::uint32_t used_{};
};
} // namespace novacore::render::detail
#endif
