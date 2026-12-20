#include "MeshPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "MeshDrawMath.hpp"
#include "MeshInstanceBatch.hpp"
#include "MeshInstanceStream.hpp"
#include "MeshHiZ.hpp"
#include "../environment/EnvironmentPass.hpp"
#include "../../VulkanShaderInterfaces.hpp"
#include "../../device/VulkanDeviceContext.hpp"
#include "../../../lighting/MeshLighting.hpp"
#include "VulkanMeshBindings.hpp"
#include "novacore/core/Log.hpp"

#include <algorithm>
#include <array>
#include <cstdint>

namespace novacore::render::detail {
namespace {
struct MeshBatchState {
    VkPipeline pipeline;
    VkBuffer vertices;
    VkBuffer indices;
    const VulkanMaterialTextures::Asset* material;
    int materialIndex;
    bool panorama;
    bool receivesShadow;
    bool operator==(const MeshBatchState&) const = default;
};

const MeshPassPipeline& meshPipeline(const MeshPassPipelines& pipelines, bool environment, bool textured, bool shadowed) {
    if (environment) return shadowed ? pipelines.environmentShadowed : pipelines.environment;
    if (textured) return shadowed ? pipelines.texturedShadowed : pipelines.textured;
    return shadowed ? pipelines.shadowed : pipelines.base;
}

[[nodiscard]] std::array<float, 4> packedMaterialResponse(
    const RenderWorldLighting& lighting,
    const RenderMaterialFallback& material,
    const assets::GltfMaterialData* gltfMaterial) {
    const auto safeMaterial = sanitizeRenderMaterialFallback(material);
    return {
        std::clamp(lighting.rimIntensity * safeMaterial.rimScale, 0.0F, 1.0F),
        std::clamp(lighting.specularIntensity * safeMaterial.specularScale, 0.0F, 1.0F),
        gltfMaterial == nullptr ? 0.08F : std::clamp(gltfMaterial->metallicFactor, 0.0F, 1.0F),
        gltfMaterial == nullptr ? 0.72F : std::clamp(gltfMaterial->roughnessFactor, 0.04F, 1.0F),
    };
}

[[nodiscard]] WorldMeshPushConstants pushConstantsForMesh(
    const Mat4& worldViewProjection,
    const RenderMesh3D& mesh,
    const detail::MeshNormalTransform& normalTransform,
    const RenderWorldLighting& lighting,
    const PackedMeshLayerLighting& layerLighting,
    std::array<float, 4> color,
    const assets::GltfMaterialData* gltfMaterial,
    bool textured) {
    const auto response = packedMaterialResponse(lighting, mesh.material, gltfMaterial);
    return WorldMeshPushConstants{
        worldViewProjection.value,
        color,
        normalTransform.rotation,
        normalTransform.inverseScale,
        layerLighting.sunDirection,
        {
            layerLighting.fillDirection,
            layerLighting.ambientFill,
            detail::packMeshSurfaceResponse(mesh, textured, response[0], response[1]),
            detail::packUnitPair(response[2], response[3]),
        },
    };
}

} // namespace

using mesh_draw::modelMatrixForMesh;
using mesh_draw::geometryLodForMesh;

void recordMeshLayer(VkCommandBuffer commandBuffer, const MeshPassInputs& inputs,
    RenderMeshLayer layer, const Mat4& viewProjection, const MeshPassPipelines& pipelines,
    MeshPassResources resources, MeshPassDiagnostics diagnostics) {
    const auto& frame = inputs.frame;
    const auto layerLighting = packMeshLayerLighting(frame.lighting);
    const bool shadowed = inputs.directionalShadowsPrepared && layer == RenderMeshLayer::World;
    const bool world = layer == RenderMeshLayer::World;
    const bool cull = world && frame.worldMeshFrustumCulling;
    const auto worldFrustum = cull ? detail::cameraFrustum(viewProjection) : detail::CameraFrustum{};
    detail::VulkanMeshBindings bindings;
    MeshInstanceBatch<MeshBatchState> pending;
    const VkDeviceSize offsets[2]{};
    const bool batchWorld = world && resources.indirect && resources.instances;
    float lodPixelsAtOneMeter = 0.0F;
    for (const auto& mesh : frame.worldMeshes) {
        if (mesh.layer != layer || !mesh.mesh.isValid()) {
            continue;
        }
        const auto normalTransform = detail::meshNormalTransform(mesh);
        if (!normalTransform) {
            if (!diagnostics.loggedInvalidTransform) {
                core::logWarning(
                    "render", "Mesh draw skipped: non-finite rotation or singular/non-finite instance scale");
                diagnostics.loggedInvalidTransform = true;
            }
            continue;
        }

        const auto uploaded = resources.meshes.find(resourceKey(mesh.mesh));
        if (uploaded == resources.meshes.end() || uploaded->second.state != GpuMeshState::Resident) {
            continue;
        }
        const auto model = modelMatrixForMesh(mesh);
        const auto& asset = uploaded->second;
        // Bind and older CPU bounds cannot enclose a newly computed palette.
        const auto relation = cull && !asset.hasGpuPose(inputs.currentFrame)
            ? worldFrustum.classify(detail::worldCameraBounds(asset.cameraBounds[inputs.currentFrame], model))
            : detail::FrustumRelation::Inside;
        if (world) {
            ++diagnostics.visibility.residentInstances;
            diagnostics.visibility.candidatePrimitives += asset.primitives.size();
            if (relation == detail::FrustumRelation::Outside) {
                ++diagnostics.visibility.culledInstances;
                diagnostics.visibility.culledPrimitives += asset.primitives.size();
                continue;
            }
        }
        const auto clip = multiply(viewProjection, model);
        // Resolve partial, multi-primitive assets in local space. All
        // primitives share these planes and the MVP used by the shader.
        const bool testPrimitives = relation == detail::FrustumRelation::Intersecting &&
            (asset.primitives.size() > 1 || (frame.worldMeshRangeCulling && asset.hasSpatialIndexRanges));
        // The CPU path builds these planes once, on demand. Indirect draws
        // use the same local clip matrix in compute, including spatial ranges.
        detail::CameraFrustum localFrustum{};
        bool haveLocalFrustum = false;
        const auto culledBefore = diagnostics.visibility.culledPrimitives;
        uploaded->second.lastTouchedFrame = inputs.frameSerial;
        const auto& materials = uploaded->second.materialTextures;
        const bool prepared = inputs.materialTexturesPrepared && materials;
        // World primitives share their asset's texture pipeline. The viewmodel
        // selects its presentation per material after visibility is resolved.
        const auto& worldVariant = meshPipeline(pipelines, prepared && inputs.skyEnvironmentPrepared, prepared, shadowed);
        const bool canBatchAsset = batchWorld && worldVariant.instanced;
        const auto lod = world ? geometryLodForMesh(mesh, frame.camera3D, asset, model, inputs.currentFrame,
                                                    inputs.extent, &clip, lodPixelsAtOneMeter, inputs.displayExtent)
                               : detail::GeometryLod::Full;

        for (std::size_t index = 0; index < asset.primitives.size(); ++index) {
            const auto& primitive = asset.primitives[index];
            const auto& vertexBuffer = asset.drawVertices(index, inputs.currentFrame);
            const auto indices = primitive.drawIndices(lod);
            if (vertexBuffer.buffer == VK_NULL_HANDLE || indices.buffer == VK_NULL_HANDLE || indices.count == 0) {
                continue;
            }
            const bool instanceAvailable = canBatchAsset && resources.instances->hasSpace();
            const auto dynamicInstance = world && primitive.dynamicVertices ? 1U : 0U;
            const bool ranged = testPrimitives && indices.count == primitive.indexCount &&
                frame.worldMeshRangeCulling && !primitive.spatialIndexRanges.empty() && mesh.color[3] >= 1.0F;
            const assets::GltfMaterialData* gltfMaterial = nullptr;
            if (primitive.materialIndex >= 0 && static_cast<std::size_t>(primitive.materialIndex) < asset.materials.size())
                gltfMaterial = &asset.materials[static_cast<std::size_t>(primitive.materialIndex)];
            const bool hiZOccluder = resources.hiZ && world && primitive.opaqueUnitBox && !ranged &&
                indices.buffer == primitive.indexBuffer.buffer && !asset.hasGpuPose(inputs.currentFrame) &&
                !mesh.skyPanorama && mesh.color[3] >= 1.0F;
            MeshIndirectSpan indirect;
            if (resources.indirect) {
                const bool bounded = cull && !asset.hasGpuPose(inputs.currentFrame);
                const bool allowHiZ = resources.hiZ && !hiZOccluder && bounded && !primitive.dynamicVertices && !mesh.skyPanorama &&
                    mesh.color[3] >= 1.0F && (!gltfMaterial || (gltfMaterial->alphaMode == "OPAQUE" &&
                    gltfMaterial->baseColorFactor[3] >= 1.0F));
                indirect = resources.indirect->append(clip,
                    bounded ? detail::cameraBounds(primitive.bounds[inputs.currentFrame]) : detail::CameraBounds{},
                    indices.count, ranged ? std::span{primitive.spatialIndexRanges}
                                          : std::span<const BoundedMeshIndexRange>{},
                    instanceAvailable ? resources.instances->nextIndex() : dynamicInstance, allowHiZ);
            }
            if (!indirect && testPrimitives && !haveLocalFrustum) {
                localFrustum = detail::cameraFrustum(clip);
                haveLocalFrustum = true;
            }
            const auto primitiveRelation = !indirect && testPrimitives
                ? localFrustum.classify(detail::cameraBounds(primitive.bounds[inputs.currentFrame]))
                : detail::FrustumRelation::Inside;
            if (primitiveRelation == detail::FrustumRelation::Outside) {
                ++diagnostics.visibility.culledPrimitives;
                continue;
            }
            detail::VisibleMeshIndexRanges visible;
            if (ranged && primitiveRelation == detail::FrustumRelation::Intersecting) {
                visible = detail::selectVisibleIndexRanges(primitive.spatialIndexRanges, localFrustum);
                diagnostics.visibility.culledRangeIndices += primitive.indexCount - visible.submittedIndices;
                if (visible.drawCount == 0) {
                    ++diagnostics.visibility.culledPrimitives;
                    continue;
                }
            } else {
                visible = detail::VisibleMeshIndexRanges::full(indices.count);
            }

            // Only submitted complete, opaque baseline box geometry contributes depth.
            if (hiZOccluder) addMeshHiZUnitBox(*resources.hiZ, clip);

            const auto maps = prepared ? resources.textures.mapUsage(*materials, primitive.materialIndex)
                                       : VulkanMaterialTextures::MapUsage{};
            const bool textured = prepared && (world || maps.textured);
            const bool environment = textured && inputs.skyEnvironmentPrepared;
            const auto& variant = world ? worldVariant : meshPipeline(pipelines, environment, textured, shadowed);
            auto primitiveColor = mesh.color;
            if (gltfMaterial) {
                for (std::size_t component = 0; component < primitiveColor.size(); ++component) {
                    primitiveColor[component] *= gltfMaterial->baseColorFactor[component];
                }
                if (!textured && frame.debugView == RenderDebugView::Lit) {
                    primitiveColor[0] =
                        std::clamp(primitiveColor[0] + gltfMaterial->emissiveFactor.x * 0.35F, 0.0F, 1.0F);
                    primitiveColor[1] =
                        std::clamp(primitiveColor[1] + gltfMaterial->emissiveFactor.y * 0.35F, 0.0F, 1.0F);
                    primitiveColor[2] =
                        std::clamp(primitiveColor[2] + gltfMaterial->emissiveFactor.z * 0.35F, 0.0F, 1.0F);
                }
            }
            const auto constants = pushConstantsForMesh(
                clip,
                mesh,
                *normalTransform,
                frame.lighting,
                layerLighting,
                primitiveColor,
                gltfMaterial,
                textured);
            const bool instanced = indirect && instanceAvailable;
            const auto pipeline = instanced ? variant.instanced : variant.pipeline;
            const MeshBatchState state{pipeline, vertexBuffer.buffer, indices.buffer,
                textured ? materials.get() : nullptr, textured ? primitive.materialIndex : -1,
                mesh.skyPanorama, shadowed && mesh.receivesShadow};
            if (instanced) resources.instances->write(constants, dynamicInstance);
            if (!instanced || !pending.extend(state, indirect)) {
                pending.flush(commandBuffer, resources.indirect);
                bindings.apply(commandBuffer, inputs.currentFrame, layer, pipeline, variant.layout,
                    resources.textures, resources.shadows, environment, shadowed, state.material,
                    state.materialIndex, mesh);
                const VkBuffer buffers[]{state.vertices, instanced ? resources.instances->buffer() : VK_NULL_HANDLE};
                vkCmdBindVertexBuffers(commandBuffer, 0, instanced ? 2U : 1U, buffers, offsets);
                vkCmdBindIndexBuffer(commandBuffer, state.indices, 0, VK_INDEX_TYPE_UINT32);
                if (instanced) {
                    pending = {state, indirect};
                } else {
                    vkCmdPushConstants(commandBuffer, variant.layout,
                        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(constants), &constants);
                    if (indirect) {
                        resources.indirect->draw(commandBuffer, indirect);
                    } else {
                        for (std::size_t draw = 0; draw < visible.drawCount; ++draw) {
                            const auto& range = visible.ranges[draw];
                            vkCmdDrawIndexed(commandBuffer, range.indexCount, 1, range.firstIndex, 0, dynamicInstance);
                        }
                    }
                }
            }
            const auto drawCount = indirect ? indirect.count : visible.drawCount;
            if (world) diagnostics.visibility.lodReducedIndices += primitive.indexCount - indices.count;
            if (world) {
                diagnostics.visibility.indexedDraws += drawCount;
                diagnostics.visibility.submittedIndices += visible.submittedIndices;
            }
            if (environment) {
                diagnostics.environmentDraws += drawCount;
            }
            if (frame.materialTexturesEnabled) {
                if (maps.textured) {
                    diagnostics.materials.textured += drawCount;
                    if (maps.anisotropic) diagnostics.materials.anisotropic += drawCount;
                    if (layer == RenderMeshLayer::ViewModel && !diagnostics.loggedTexturedViewModel) {
                        core::logInfo("render", "Vulkan textured viewmodel draw: " + uploaded->second.assetId);
                        diagnostics.loggedTexturedViewModel = true;
                    }
                }
                if (!textured || maps.fallback) {
                    diagnostics.materials.fallback += drawCount;
                }
            }
        }
        if (testPrimitives && diagnostics.visibility.culledPrimitives - culledBefore == asset.primitives.size()) {
            ++diagnostics.visibility.culledInstances;
        }
    }
    pending.flush(commandBuffer, resources.indirect);
    if (world) {
        diagnostics.visibility.pipelineBinds = bindings.pipelineBinds;
        diagnostics.visibility.descriptorBinds = bindings.descriptorBinds;
    }
}

void recordViewModel(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer,
    const MeshPassInputs& inputs, const MeshPassPipelines& pipelines, MeshPassResources resources,
    MeshPassDiagnostics diagnostics, MeshPassPipeline lightImpulses) {
    const auto& frame = inputs.frame;
    if (!pipelines.base.pipeline || !frame.camera3D.enabled) return;
    const bool hasViewModel = std::ranges::any_of(frame.worldMeshes, [](const RenderMesh3D& mesh) {
        return mesh.layer == RenderMeshLayer::ViewModel;
    });
    if (!hasViewModel && !std::ranges::any_of(frame.lightImpulses, [](const RenderLightImpulse3D& impulse) {
            return impulse.layer == RenderMeshLayer::ViewModel;
        })) return;
    deviceContext.beginDebugRegion(commandBuffer, "View Model", {0.94F, 0.62F, 0.20F, 1.0F});
    VkClearAttachment depthClear{};
    depthClear.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    depthClear.clearValue.depthStencil = {1.0F, 0};
    VkClearRect clearRect{};
    clearRect.rect = VkRect2D{{0, 0}, inputs.extent};
    clearRect.layerCount = 1;
    vkCmdClearAttachments(commandBuffer, 1, &depthClear, 1, &clearRect);

    const auto camera = detail::viewModelCamera(frame.camera3D);
    if (hasViewModel) {
        recordMeshLayer(commandBuffer, inputs, RenderMeshLayer::ViewModel,
            cameraViewProjection(camera, inputs.extent.width, inputs.extent.height), pipelines, resources, diagnostics);
    }
    detail::recordLightImpulses(deviceContext, commandBuffer, inputs.extent,
        lightImpulses.pipeline, lightImpulses.layout, camera, frame.lightImpulses, RenderMeshLayer::ViewModel);
    deviceContext.endDebugRegion(commandBuffer);
}

} // namespace novacore::render::detail
#endif
