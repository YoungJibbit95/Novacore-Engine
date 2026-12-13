#pragma once

#include "novacore/platform/Window.hpp"
#include "novacore/render/Renderer.hpp"

#include <array>
#include <memory>
#include <string>
#include <string_view>

namespace novacore::render {

class VulkanBackend final {
public:
    VulkanBackend();
    ~VulkanBackend();

    VulkanBackend(const VulkanBackend&) = delete;
    VulkanBackend& operator=(const VulkanBackend&) = delete;

    VulkanBackend(VulkanBackend&&) noexcept;
    VulkanBackend& operator=(VulkanBackend&&) noexcept;

    [[nodiscard]] bool create(platform::Window& window, std::array<float, 4> clearColor,
                std::uint64_t materialImageBudgetBytes = 0);
    void registerMeshResource(const MeshResourceView& resource);
    [[nodiscard]] bool updateMeshResourceVertices(
        MeshResourceHandle handle,
        const assets::GltfMeshData& meshData);
    [[nodiscard]] bool supportsGpuSkinning() const;
    [[nodiscard]] bool updateSkinnedMeshResource(MeshResourceHandle handle, std::size_t skinIndex,
        std::span<const animation::Mat4> palette);
    void releaseMeshResource(MeshResourceHandle handle);
    void beginFrame(const RenderFrameInfo& frame);
    void endFrame();
    void shutdown();

    [[nodiscard]] bool ready() const;
    [[nodiscard]] std::string_view deviceName() const;
    [[nodiscard]] std::string deviceFeatureSummary() const;
    [[nodiscard]] MeshResourceStats meshResourceStats() const;
    [[nodiscard]] RenderBackendFrameStats frameStats() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace novacore::render
