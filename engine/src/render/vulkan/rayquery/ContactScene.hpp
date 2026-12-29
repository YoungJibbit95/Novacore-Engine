#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../resources/mesh/GpuMeshResources.hpp"
#include <cstdint>
#include <memory>

namespace novacore::render::detail {

class VulkanDeviceContext;
namespace contact_scene { struct Cache; }

// One owner per device on the graphics queue. Retire only after the slot fence.
// A successful prepare must be followed by both builds, even if tracing fails.
// Borrowed source vertices are the same slots as the corresponding raster draws.
class ContactScene final {
public:
    ContactScene();
    ~ContactScene();
    ContactScene(const ContactScene&) = delete;
    ContactScene& operator=(const ContactScene&) = delete;

    void retire(std::uint32_t slot, bool enabled);
    [[nodiscard]] bool prepare(VulkanDeviceContext&, const RenderFrameInfo&, const GpuMeshResourceMap&,
                               std::uint32_t slot);
    void recordBlas(VkCommandBuffer, std::uint32_t slot);
    void recordTlas(VkCommandBuffer, std::uint32_t slot);
    [[nodiscard]] VkAccelerationStructureKHR tlas(std::uint32_t slot) const;
    [[nodiscard]] std::uint64_t residentBytes() const;
    [[nodiscard]] std::uint32_t instanceCount() const;
    // The device must be idle and still valid.
    void destroy(VkDevice);

private:
    std::unique_ptr<contact_scene::Cache> cache_;
};

} // namespace novacore::render::detail
#endif
