#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../../../effects/AtmosphericParticles.hpp"
#include "../../resources/VulkanBufferOperations.hpp"

namespace novacore::render {
struct RenderFrameInfo;

namespace detail {
class PipelineBuildTarget;

// Owned by the backend, but only prepared on the acquired frame's retired
// slot. World pass compatibility and its extent determine pipeline lifetime.
class AtmosphericParticlePass final {
public:
    AtmosphericParticlePass() = default;
    AtmosphericParticlePass(const AtmosphericParticlePass&) = delete;
    AtmosphericParticlePass& operator=(const AtmosphericParticlePass&) = delete;

    void prepare(VulkanDeviceContext& context, PipelineBuildTarget build,
        const RenderFrameInfo& frame, std::uint32_t slot, std::uint32_t slotCount);
    [[nodiscard]] std::size_t record(VulkanDeviceContext& context, VkCommandBuffer command) const;
    void destroy(VulkanDeviceContext& context);

private:
    struct CameraConstants final {
        std::array<float, 16> viewProjection{};
        std::array<float, 4> right{};
        std::array<float, 4> up{};
    };
    static_assert(sizeof(CameraConstants) == 96);

    struct FrameSlot final {
        GpuBuffer vertices;
        bool attempted = false;
    };

    [[nodiscard]] bool create(PipelineBuildTarget build);

    std::vector<AtmosphericParticle> particles_;
    std::vector<FrameSlot> frames_;
    CameraConstants cameraConstants_{};
    VkPipelineLayout layout_ = VK_NULL_HANDLE;
    VkPipeline pipeline_ = VK_NULL_HANDLE;
    VkBuffer preparedBuffer_ = VK_NULL_HANDLE;
    bool attemptedPipeline_ = false;
};
} // namespace detail
} // namespace novacore::render

#endif
