#pragma once

#include "WorldHistory.hpp"
#include <array>
#include <cstdint>

namespace novacore::render::detail {

// FP16 history alpha: positive view depth for rigid surfaces, -1 for sky,
// zero for uncovered poses. Reserve normal negative exponents except 15
// (which contains -1) for moving surfaces. The mantissa carries log depth.
struct PoseOwnership final {
    static constexpr unsigned capacity = 29;
    struct Owner {
        MeshResourceHandle mesh{};
        RenderMeshLayer layer{};
        std::uintptr_t placement{};
        bool ambiguous{};
    };
    std::array<Owner, capacity> slots{};

    // Repeated handles in a layer have no durable instance ID. Do not infer
    // identity from array order, or from the transform nearest to last frame.
    unsigned admit(const RenderMesh3D& draw) {
        unsigned free = capacity;
        for (unsigned i = 0; i < capacity; ++i) {
            auto& o = slots[i];
            if (!o.placement && free == capacity) free = i;
            if (o.placement && o.mesh == draw.mesh && o.layer == draw.layer) {
                if (o.placement != reinterpret_cast<std::uintptr_t>(&draw)) o.ambiguous = true;
                return i;
            }
        }
        if (free < capacity) slots[free] = {draw.mesh, draw.layer, reinterpret_cast<std::uintptr_t>(&draw), false};
        return free;
    }

    unsigned match(const Owner& current) const {
        if (!current.placement || current.ambiguous) return capacity;
        for (unsigned i = 0; i < capacity; ++i) {
            const auto& o = slots[i];
            if (o.placement && !o.ambiguous && o.mesh == current.mesh && o.layer == current.layer) return i;
        }
        return capacity;
    }

    static constexpr unsigned tag(unsigned i) {
        return i >= capacity ? 0 : (i < 14 ? i + 1 : i + 2);
    }
};
} // namespace novacore::render::detail

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../vulkan/presentation/VulkanRenderTargets.hpp"
#include "../../vulkan/resources/mesh/GpuMeshResources.hpp"
#include "../../vulkan/VulkanShaderInterfaces.hpp"

namespace novacore::render::detail {

class PoseHistory final {
public:
    bool create(VulkanDeviceContext&, const VulkanRenderTargets&, PipelineBuildCounters&,
                std::array<VkImageView, 2> views);
    void destroy();
    void begin(std::uint32_t index, VkImage destination, bool continuous, unsigned phase,
               RenderHistoryView view, std::array<float, 2> jitter);
    void append(unsigned owner, std::size_t primitive, const Mat4&, const GpuBuffer&,
                std::size_t vertices, MeshIndexDraw, bool deforming);
    unsigned admit(const RenderMesh3D& mesh) { return current_.owners.admit(mesh); }
    Mat4 projection(Mat4 camera) const { return jitterProjection(camera, jitter_); }
    void resolve(VkCommandBuffer, RenderMeshLayer);
    void finish(VkCommandBuffer);
    std::uint64_t bytes() const { return poses_.allocationBytes; }
    unsigned draws() const { return current_.count * 2; }
    std::uint64_t indices() const { return current_.indices * 2; }
    VkDeviceSize copiedBytes() const { return current_.bytes; }

private:
    // The device copy is necessary even with two in-flight slots: mapped
    // CPU skinning may overwrite slot N-1 before frame N stops reading it.
    static constexpr VkDeviceSize maxBytes = 196608ULL * sizeof(VulkanMeshVertex);
    static constexpr unsigned maxDraws = 512;
    struct Draw {
        unsigned owner{};
        std::size_t primitive{};
        Mat4 clip{};
        VkBuffer vertices{};
        MeshIndexDraw indices{};
        VkDeviceSize offset{}, bytes{};
    };
    struct Batch {
        PoseOwnership owners{};
        std::array<Draw, maxDraws> draws{};
        unsigned count{};
        std::uint64_t indices{};
        VkDeviceSize bytes{};
    };
    Batch current_, previous_;
    VulkanDeviceContext* context_{};
    const VulkanRenderTargets* targets_{};
    GpuBuffer poses_{};
    VkPipeline pipeline_{};
    VkPipelineLayout layout_{};
    VkDescriptorSetLayout binding_{};
    VkDescriptorPool pool_{};
    std::array<VkFramebuffer, 2> frames_{};
    std::array<VkDescriptorSet, 4> sets_{};
    VkImage image_{};
    unsigned index_{}, flags_{};
    bool continuous_{};
    std::array<float, 2> jitter_{};
};

} // namespace novacore::render::detail
#endif
