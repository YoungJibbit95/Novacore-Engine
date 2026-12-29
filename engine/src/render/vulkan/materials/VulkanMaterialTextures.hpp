#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "novacore/render/Renderer.hpp"
#include <vulkan/vulkan.h>
#include <optional>

namespace novacore::render {

// Material image/descriptors follow mesh residency, surviving swapchain
// recreation. UI and directional-shadow descriptors remain separate owners.
class VulkanMaterialTextures final {
  public:
    struct Asset;
    struct Stream;
    struct MapUsage {
        bool textured = false;
        bool fallback = true;
        bool anisotropic = false;
    };
    VulkanMaterialTextures();
    ~VulkanMaterialTextures();
    [[nodiscard]] bool create(VkPhysicalDevice physical, VkDevice device, std::uint32_t slots,
                              bool samplerAnisotropyEnabled, bool blockCompressionEnabled, const RendererCreateInfo& info);
    // Call before backend teardown/recreation destroys any Vulkan resources.
    // Unconfirmed completion after bounded retries is terminal, never cleanup.
    void finishPendingUpload();
    void shutdown(); // after device idle and every mesh/deferred Asset release
    bool prepare(const RenderFrameInfo& frame, VkFormat outputFormat,
                 VkCommandPool pool, VkQueue queue, bool skyAvailable);
    void updateFrame(std::uint32_t slot, const RenderFrameInfo& frame, VkExtent2D extent, VkFormat outputFormat,
                     bool skyAvailable, std::array<float, 2> worldJitter, std::uint32_t outputHeight,
                     std::optional<float> reflectionHeight, bool depthReceiver, bool contacts = false,
                     bool poseProjection = false);
    // Attach once before first capture, detach after completion on resize.
    void setReflectionView(VkImageView view);
    // Keep progress with the mesh until all descriptors are ready. Retry only
    // on deferral. No partially populated set is ever returned to a draw.
    [[nodiscard]] std::shared_ptr<Asset> upload(const assets::GltfMeshData& mesh, std::shared_ptr<Stream>& progress,
                                               VkCommandPool pool, VkQueue queue, bool viewModel);
    [[nodiscard]] bool streamDeferred() const;
    [[nodiscard]] std::uint64_t streamDeferralCount() const;
    [[nodiscard]] MaterialUploadStats uploadStats() const;
    [[nodiscard]] bool localIrradianceActive() const;
    [[nodiscard]] std::uint64_t localIrradianceBytes() const;
    [[nodiscard]] std::uint64_t localIrradianceUploadBytes() const;
    [[nodiscard]] std::size_t residentBlockCompressedImageCount() const;
    [[nodiscard]] VkDescriptorSetLayout layout() const;
    [[nodiscard]] VkDescriptorSetLayout emptyLayout() const;
    [[nodiscard]] VkDescriptorSetLayout frameLayout() const;
    [[nodiscard]] VkDescriptorSetLayout environmentLayout() const;
    [[nodiscard]] bool environmentReady() const;
    void bindEnvironment(VkCommandBuffer command, VkPipelineLayout pipeline) const;
    void bindFrame(VkCommandBuffer command, VkPipelineLayout pipeline, std::uint32_t slot,
                   RenderMeshLayer layer, bool skyPanorama = false) const;
    void bind(VkCommandBuffer command, VkPipelineLayout pipeline, const Asset& asset, int material,
              std::uint32_t slot, RenderMeshLayer layer, bool skyPanorama) const;
    [[nodiscard]] MapUsage mapUsage(const Asset& asset, int material) const;
    [[nodiscard]] float anisotropySupported() const;
    [[nodiscard]] float anisotropyEnabled() const;
    [[nodiscard]] std::size_t residentImageCount() const;
    [[nodiscard]] std::size_t residentReducedImageCount() const;
    [[nodiscard]] std::uint64_t residentImageBytes() const;
    [[nodiscard]] std::uint64_t imageBudgetBytes() const;
    [[nodiscard]] std::uint64_t imageBudgetRejectCount() const;

  private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace novacore::render
#endif
