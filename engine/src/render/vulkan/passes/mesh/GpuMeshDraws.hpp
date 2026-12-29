#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "MeshCullBatch.hpp"
#include "../../resources/VulkanBufferOperations.hpp"
#include "../../resources/mesh/DynamicMeshUpdates.hpp"

#include <array>
#include <span>

namespace novacore::render::detail {

struct MeshHiZPacket;

struct MeshIndirectSpan {
    VkBuffer buffer{};
    VkDeviceSize offset{};
    std::uint32_t count{};
    explicit operator bool() const { return count != 0; }
};

// One compute dispatch before shadow/color rendering. append() writes the
// mapped input as commands are recorded. finish() publishes its final length
// before queue submission, avoiding a second traversal or CPU/GPU round trip.
class GpuMeshDraws final {
public:
    GpuMeshDraws() = default;
    GpuMeshDraws(const GpuMeshDraws&) = delete;
    GpuMeshDraws& operator=(const GpuMeshDraws&) = delete;

    [[nodiscard]] bool begin(VulkanDeviceContext& context, VkCommandBuffer command, std::uint32_t slot,
        bool profile, bool compact = true);
    void setHiZ(const MeshHiZPacket& packet);
    [[nodiscard]] MeshIndirectSpan append(const Mat4& clip, const CameraBounds& bounds,
        std::uint32_t indexCount, std::span<const BoundedMeshIndexRange> ranges, std::uint32_t firstInstance,
        bool allowHiZ = false, std::uint32_t firstIndex = 0);
    std::uint32_t draw(VkCommandBuffer command, MeshIndirectSpan span);
    [[nodiscard]] bool compactionActive() const { return drawCount_ != nullptr; }
    [[nodiscard]] std::uint32_t count() const { return count_; }
    void enableDense(bool enabled) { denseRequested_ = enabled; }
    [[nodiscard]] bool denseActive() const { return denseActive_; }
    void markWorld(std::uint32_t first) {
        active_->worldStart = first;
        active_->worldEnd = count_;
    }
    void finish();
    void submitted(std::uint32_t slot, std::uint64_t submittedFrame);
    void retire(std::uint32_t slot); // after the matching fence
    void destroy(VulkanDeviceContext& context);

    struct Results {
        std::uint64_t frame{};
        std::size_t rejectedDraws{};
        std::uint64_t rejectedIndices{};
        std::size_t submittedCalls{};
        std::size_t compactedDraws{};
        std::size_t occlusionRejectedDraws{};
        std::uint64_t worldRejectedIndices{};
        std::uint32_t worldRejected{}, worldOccluded{}, worldJoined{};
    };
    [[nodiscard]] Results latest() const { return latest_; }

private:
    struct Frame {
        GpuBuffer candidates, commands, diagnostics, hiZ;
        VkDescriptorSet set{};
        std::uint32_t profiledCount{};
        std::uint64_t submittedFrame{};
        std::uint32_t submittedCalls{};
        std::uint32_t worldStart{}, worldEnd{};
        bool compact{};
    };
    [[nodiscard]] bool create(VulkanDeviceContext& context);
    [[nodiscard]] bool createBuffers(VulkanDeviceContext& context, Frame& frame);

    VkPipeline compute_{};
    VkPipelineLayout layout_{};
    VkDescriptorSetLayout setLayout_{};
    VkDescriptorPool pool_{};
    std::array<Frame, kDynamicMeshFrameCount> frames_{};
    Frame* active_{};
    bool attempted_{};
    bool denseRequested_{}, denseActive_{};
    bool profile_{};
    PFN_vkCmdDrawIndexedIndirectCountKHR drawCount_{};
    MeshRunStarts runStarts_{};
    std::uint32_t maxDrawCount_{};
    std::uint32_t count_{};
    Results latest_{};
};

} // namespace novacore::render::detail
#endif
