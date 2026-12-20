#pragma once

#include "../shadows/VulkanDirectionalShadowMap.hpp"
#include "../../materials/VulkanMaterialTextures.hpp"

namespace novacore::render::detail {

// Scoped to one uninterrupted mesh layer in one command buffer. Pipeline layout
// transitions invalidate all cached descriptor bindings, including dynamic offsets.
struct VulkanMeshBindings final {
    VkPipeline pipeline = VK_NULL_HANDLE;
    const VulkanMaterialTextures::Asset* materialAsset = nullptr;
    int materialIndex = -1;
    bool panorama = false;
    bool receivesShadow = false;
    std::size_t pipelineBinds = 0;
    std::size_t descriptorBinds = 0;

    void apply(VkCommandBuffer command, std::uint32_t slot, RenderMeshLayer layer,
               VkPipeline next, VkPipelineLayout layout, const VulkanMaterialTextures& textures,
               const VulkanDirectionalShadowMap& shadowMap, bool environment, bool shadowed,
               const VulkanMaterialTextures::Asset* asset, int index, const RenderMesh3D& mesh) {
        const bool changed = pipeline != next;
        if (changed) {
            vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_GRAPHICS, next);
            ++pipelineBinds;
            if (environment) {
                textures.bindEnvironment(command, layout);
                ++descriptorBinds;
            }
        }
        if (shadowed && (changed || receivesShadow != mesh.receivesShadow)) {
            shadowMap.bindReceiver(command, layout, slot, mesh.receivesShadow);
            ++descriptorBinds;
        }
        if (changed || panorama != mesh.skyPanorama || asset != materialAsset || (asset && index != materialIndex)) {
            if (asset) textures.bind(command, layout, *asset, index, slot, layer, mesh.skyPanorama);
            else textures.bindFrame(command, layout, slot, layer, mesh.skyPanorama);
            ++descriptorBinds;
        }
        pipeline = next;
        materialAsset = asset;
        materialIndex = index;
        panorama = mesh.skyPanorama;
        receivesShadow = mesh.receivesShadow;
    }
};

} // namespace novacore::render::detail
