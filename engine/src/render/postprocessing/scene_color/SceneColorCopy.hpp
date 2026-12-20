#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include <vulkan/vulkan.h>
#include <cstdint>
#include <vector>

namespace novacore::render {

// Each in-flight command buffer owns its sampled scene copy until its fence.
class SceneColorCopy final {
public:
    [[nodiscard]] static bool supports(VkPhysicalDevice physical, VkFormat format, bool fullResolution);
    bool create(VkPhysicalDevice physical, VkDevice device, VkFormat format, VkExtent2D fullExtent,
                std::uint32_t frameSlots, bool fullResolution);
    void destroy(VkDevice device);
    void capture(VkCommandBuffer command, std::uint32_t slot, VkImage source, VkImageLayout sourceLayout) const;
    void composite(VkCommandBuffer command, std::uint32_t slot, VkPipeline pipeline, VkPipelineLayout layout,
                   float intensity, float threshold) const;
    VkDescriptorSetLayout descriptorLayout() const { return descriptorLayout_; }

private:
    struct Slot {
        VkImage image = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
        VkImageView view = VK_NULL_HANDLE;
        VkDescriptorSet descriptor = VK_NULL_HANDLE;
    };
    std::vector<Slot> slots_;
    VkDescriptorSetLayout descriptorLayout_ = VK_NULL_HANDLE;
    VkDescriptorPool descriptorPool_ = VK_NULL_HANDLE;
    VkSampler sampler_ = VK_NULL_HANDLE;
    VkExtent2D fullExtent_{}, sampleExtent_{};
    bool displayEncoded_ = false;
    bool fullResolution_ = false;
};

} // namespace novacore::render
#endif
