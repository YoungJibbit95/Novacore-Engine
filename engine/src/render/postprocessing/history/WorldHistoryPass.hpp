#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "WorldHistory.hpp"
#include "PoseHistory.hpp"
#include "../../vulkan/pipelines/VulkanPipelineBuilders.hpp"
#include "../../vulkan/presentation/VulkanRenderTargets.hpp"

namespace novacore::render { class VulkanDirectionalShadowMap; }

namespace novacore::render::detail {
class RayContactPass;

// Two immutable descriptor sets alternate on the graphics queue. The color and
// depth views belong to the HDR target and outlive all references held here.
class WorldHistoryPass final {
public:
    WorldHistoryPass() = default;
    WorldHistoryPass(const WorldHistoryPass&) = delete;
    WorldHistoryPass& operator=(const WorldHistoryPass&) = delete;
    void prepare(VulkanDeviceContext&, const VulkanRenderTargets&, PipelineBuildCounters&, const RenderFrameInfo&,
                 HistoryOptions, const VulkanDirectionalShadowMap*, VkExtent2D outputExtent);
    static bool supportsCompute(VulkanDeviceContext&);
    // Called after the GPU skinning pass has chosen the current pose buffers.
    bool prepareRayProgram(VulkanDeviceContext&, const VulkanRenderTargets&, PipelineBuildCounters&,
                           const VulkanDirectionalShadowMap&, RayContactPass&, unsigned mode);
    void selectRayProgram(bool sceneReady);
    [[nodiscard]] bool rayDebug() const { return rayMode_ == 2; }
    [[nodiscard]] bool inspecting() const { return enabled_ && view_ != RenderHistoryView::Off; }
    [[nodiscard]] bool nativeResolved() const {
        return enabled_ && temporal_ && current_.nativeReconstruction && params_.sampling[2] > 0 && !inspecting() && !rayDebug();
    }
    [[nodiscard]] Mat4 projection(Mat4 original) const;
    [[nodiscard]] std::array<float, 2> jitter() const { return temporal_ ? current_.jitter : std::array<float, 2>{}; }
    void record(VkCommandBuffer, const VulkanRenderTargets&, VkRenderPassBeginInfo world,
                const VulkanDirectionalShadowMap&, std::uint32_t slot);
    void destroy(VkDevice);
    // Timers start before the scene is ready. Only the selected debug shader
    // skips buildMist, and a failed debug request still runs the raster pass.
    [[nodiscard]] bool mistPrepared() const { return mistActive_; }
    [[nodiscard]] bool usingMist() const { return mistPrepared() && !rayDebug(); }
    [[nodiscard]] unsigned contacts() const { return activeContacts_; }
    [[nodiscard]] std::uint64_t residentBytes() const { return bytes_; }
    [[nodiscard]] PoseHistory* poses() const { return enabled_ && temporal_ && !rayDebug() ? poses_.get() : nullptr; }
    void report(RenderBackendFrameStats&) const;

private:
    struct Buffer {
        VkImage image{};
        VkDeviceMemory memory{};
        VkImageView view{};
        VkDescriptorSet set{};
    };
    bool create(VulkanDeviceContext&, const VulkanRenderTargets&, PipelineBuildCounters&);
    struct Program { VkPipelineLayout layout{}; VkPipeline pipeline{}; };
    bool createProgram(VkDevice, PipelineBuildCounters&, Program&, VkDescriptorSetLayout shadow = {},
                       unsigned contacts = 0, VkDescriptorSetLayout rayLayout = {}, bool rayDebug = false);
    bool createImage(VulkanDeviceContext&, Buffer&, VkExtent2D);
    bool createBindings(VkDevice, const VulkanRenderTargets&);
    std::array<Buffer, 2> buffers_{};
    VkSampler point_{};
    VkDescriptorSetLayout binding_{};
    VkDescriptorPool pool_{};
    Program main_{}, mist_{};
    // Retain both specializations with and without mist. A live quality
    // switch must not destroy a pipeline still referenced in flight.
    std::array<Program, 4> contact_{};
    std::array<bool, 4> attemptedContact_{};
    std::array<Program, 8> rayPrograms_{};
    std::array<bool, 8> attemptedRay_{};
    RayContactPass* rays_{};
    Program* rayProgram_{};
    unsigned requestedRayMode_{}, rayMode_{};
    unsigned activeContacts_{};
    unsigned activeCascades_{};
    std::weak_ptr<const LocalIrradianceField> irradianceHistory_;
    std::unique_ptr<PoseHistory> poses_;
    bool poseProgram_{};
    Buffer diagnostic_{}; // Single write-only surface, only for the selected diagnostic.
    RenderHistoryView view_{};
    bool attemptedMist_{}, mistActive_{};
    std::array<float, 4> mistLight_{};
    std::uint64_t bytes_{};
    std::uint32_t groups_{}, resets_{};
    bool attempted_ = false;
    bool enabled_ = false;
    bool temporal_ = false;
    bool initialized_ = false;
    std::uint32_t sequence_ = 0;
    WorldHistoryParams params_{};
    WorldHistoryCamera current_{};
    WorldHistoryCamera previous_{};
};

} // namespace novacore::render::detail
#endif
