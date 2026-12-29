#include "MeshPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "MeshDrawConstants.hpp"
#include "MeshDrawMath.hpp"
#include "MeshInstanceBatch.hpp"
#include "MeshInstanceStream.hpp"
#include "StaticMeshBatch.hpp"
#include "MeshHiZ.hpp"
#include "../environment/EnvironmentPass.hpp"
#include "../../device/VulkanDeviceContext.hpp"
#include "../../../lighting/MeshLighting.hpp"
#include "../../../postprocessing/history/PoseHistory.hpp"
#include "VulkanMeshBindings.hpp"
#include "novacore/core/Log.hpp"

#include <SDL3/SDL_stdinc.h>

#include <algorithm>
#include <cstdint>
#include <string_view>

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

struct WorldDrawKey {
    const GpuMeshAsset* asset;
    GeometryLod tier;
    bool receivesShadow;
    bool operator==(const WorldDrawKey&) const = default;
};

struct MeshPlacement {
    const RenderMesh3D* mesh;
    const GpuMeshAsset* asset;
    Mat4 clip;
    std::array<float, 3> inverseScale;
    mesh_draw::SceneLod lod;
    bool testPrimitives;
};

bool staticBatchingEnabled() {
    static const bool enabled = [] {
        const auto* value = SDL_getenv("NOVACORE_STATIC_BATCH");
        return !value || std::string_view(value) != "0";
    }();
    return enabled;
}

const MeshPassPipeline& meshPipeline(const MeshPassPipelines& pipelines, bool environment, bool textured, bool shadowed) {
    if (environment) return shadowed ? pipelines.environmentShadowed : pipelines.environment;
    if (textured) return shadowed ? pipelines.texturedShadowed : pipelines.textured;
    return shadowed ? pipelines.shadowed : pipelines.base;
}

} // namespace

using mesh_draw::modelMatrixForMesh;
using mesh_draw::sceneLodForMesh;

void recordMeshLayer(VkCommandBuffer commandBuffer, const MeshPassInputs& inputs,
    RenderMeshLayer layer, const Mat4& viewProjection, const MeshPassPipelines& pipelines,
    MeshPassResources resources, MeshPassDiagnostics diagnostics) {
    const auto& frame = inputs.frame;
    const auto layerLighting = packMeshLayerLighting(frame.lighting);
    const bool shadowed = inputs.directionalShadowsPrepared && layer == RenderMeshLayer::World;
    const bool world = layer == RenderMeshLayer::World;
    auto* history = world ? resources.lodHistory : nullptr;
    if (history) history->beginWorld(frame, inputs.frameSerial, inputs.displayExtent.width, inputs.displayExtent.height);
    const bool cull = world && frame.worldMeshFrustumCulling;
    const auto worldFrustum = cull ? detail::cameraFrustum(viewProjection) : detail::CameraFrustum{};
    detail::VulkanMeshBindings bindings;
    MeshInstanceBatch<MeshBatchState> pending;
    const VkDeviceSize offsets[2]{};
    const bool batchWorld = world && resources.indirect && resources.instances;
    mesh_draw::MeshYawCache<2> headings;
    mesh_draw::MeshYawCache<4> normalRotations;
    float lodPixelsAtOneMeter = 0.0F;
    const auto emit = [&](const MeshPlacement& placement) {
        const auto& mesh = *placement.mesh;
        const auto& asset = *placement.asset;
        const auto& clip = placement.clip;
        const auto& inverseScale = placement.inverseScale;
        const auto lod = placement.lod;
        const auto testPrimitives = placement.testPrimitives;
        // Admission and diagnostics precede residency as before. Only surviving
        // placements need a quaternion, shared by every primitive in the asset.
        const auto normalTransform = mesh_draw::drawNormalTransform(mesh, inverseScale, normalRotations);
        // The CPU path builds these planes once, on demand. Indirect draws
        // use the same local clip matrix in compute, including spatial ranges.
        detail::CameraFrustum localFrustum{};
        bool haveLocalFrustum = false;
        const auto culledBefore = diagnostics.visibility.culledPrimitives;
        const auto& materials = asset.materialTextures;
        const bool prepared = inputs.materialTexturesPrepared && materials;
        // World primitives share their asset's texture pipeline. The viewmodel
        // selects its presentation per material after visibility is resolved.
        const auto& worldVariant = meshPipeline(pipelines, prepared && inputs.skyEnvironmentPrepared, prepared, shadowed);
        const bool canBatchAsset = batchWorld && worldVariant.instanced;
        // Authored static placements already have camera reprojection. Actors
        // and attached rigid props also move when the camera is stationary.
        const bool track = resources.poses && !mesh.skyPanorama &&
            (!world || !mesh.geometryLodFromBounds || asset.usage == MeshResourceUsage::DynamicVertices ||
             asset.hasGpuPose(inputs.currentFrame));
        const auto owner = track ? resources.poses->admit(mesh) : PoseOwnership::capacity;
        // Bit 1 excludes a contact caster independently of the receiver binding.
        // Only active HDR contacts consume it, including the runtime override.
        const auto casterFlag = shadowed && !mesh.castsShadow ? 2U : 0U;
        const auto irradianceFlag = world && !mesh.receivesLocalIrradiance ? 4U : 0U;

        for (std::size_t index = 0; index < asset.primitives.size(); ++index) {
            const auto& primitive = asset.primitives[index];
            const auto& vertexBuffer = asset.drawVertices(index, inputs.currentFrame);
            const auto indices = primitive.sceneIndices(lod.tier, lod.ribbonPixels);
            const auto localBounds = [&] {
                const auto bounds = detail::cameraBounds(primitive.bounds[inputs.currentFrame]);
                return primitive.grassMotion ? mesh_draw::motionBounds(bounds, inverseScale) : bounds;
            };
            if (vertexBuffer.buffer == VK_NULL_HANDLE || indices.buffer == VK_NULL_HANDLE || indices.count == 0) {
                continue;
            }
            const bool instanceAvailable = canBatchAsset && resources.instances->hasSpace();
            // A GPU pose can replace an otherwise static source stream.
            // There is no previous palette to reproject in either path.
            const bool deforming = primitive.dynamicVertices || asset.hasGpuPrimitive(index, inputs.currentFrame);
            const auto dynamicInstance = casterFlag | irradianceFlag | (((world && deforming) || track) ? 1U : 0U);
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
                    bounded ? localBounds() : detail::CameraBounds{},
                    indices.count, ranged ? std::span{primitive.spatialIndexRanges}
                                          : std::span<const BoundedMeshIndexRange>{},
                    instanceAvailable ? resources.instances->nextIndex() : dynamicInstance, allowHiZ, indices.firstIndex);
            }
            if (!indirect && testPrimitives && !haveLocalFrustum) {
                localFrustum = detail::cameraFrustum(clip);
                haveLocalFrustum = true;
            }
            const auto primitiveRelation = !indirect && testPrimitives
                ? localFrustum.classify(localBounds())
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
            if (owner < PoseOwnership::capacity && !ranged && mesh.color[3] >= 1.0F &&
                (!gltfMaterial || gltfMaterial->alphaMode == "OPAQUE")) {
                resources.poses->append(owner, index, clip, vertexBuffer, primitive.vertexCount, indices, deforming);
            }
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
            const auto constants = mesh_draw::pushConstantsForMesh(
                clip,
                mesh,
                normalTransform,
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
                vkCmdBindIndexBuffer(commandBuffer, state.indices, 0, indices.type);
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
                            vkCmdDrawIndexed(commandBuffer, range.indexCount, 1,
                                             indices.firstIndex + range.firstIndex, 0, dynamicInstance);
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
                        core::logInfo("render", "Vulkan textured viewmodel draw: " + asset.assetId);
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
    };

    StaticMeshBatch<WorldDrawKey, MeshPlacement> batch;
    const bool groupStatic = batchWorld && inputs.extent.width && inputs.extent.height &&
        frame.worldMeshes.size() >= 64 && staticBatchingEnabled();
    const float pixelX = groupStatic ? 2.F / static_cast<float>(inputs.extent.width) : 0.F;
    const float pixelY = groupStatic ? 2.F / static_cast<float>(inputs.extent.height) : 0.F;
    auto uploaded = resources.meshes.end();
    for (const auto& mesh : frame.worldMeshes) {
        if (mesh.layer != layer || !mesh.mesh.isValid()) {
            continue;
        }
        const auto inverseScale = meshInverseScale(mesh);
        if (!inverseScale) {
            if (!diagnostics.loggedInvalidTransform) {
                core::logWarning(
                    "render", "Mesh draw skipped: non-finite rotation or singular/non-finite instance scale");
                diagnostics.loggedInvalidTransform = true;
            }
            continue;
        }

        const auto key = resourceKey(mesh.mesh);
        if (uploaded == resources.meshes.end() || uploaded->first != key) uploaded = resources.meshes.find(key);
        if (uploaded == resources.meshes.end() || uploaded->second.state != GpuMeshState::Resident) {
            continue;
        }
        const auto& asset = uploaded->second;
        if (world) {
            ++diagnostics.visibility.residentInstances;
            diagnostics.visibility.candidatePrimitives += asset.primitives.size();
            if (cull && mesh.geometryLodFromBounds && asset.usage == MeshResourceUsage::Static &&
                !asset.hasGpuPose(inputs.currentFrame) && outsideMeshSides(worldFrustum,
                    asset.cameraBounds[inputs.currentFrame], mesh.position, mesh.scale, asset.hasGrassMotion)) {
                ++diagnostics.visibility.culledInstances;
                diagnostics.visibility.culledPrimitives += asset.primitives.size();
                continue;
            }
        }
        const auto model = modelMatrixForMesh(mesh, &headings);
        // Bind and older CPU bounds cannot enclose a newly computed palette.
        const auto relation = cull && !asset.hasGpuPose(inputs.currentFrame)
            ? worldFrustum.classify(detail::worldCameraBounds(asset.hasGrassMotion
                ? mesh_draw::motionBounds(asset.cameraBounds[inputs.currentFrame], *inverseScale)
                : asset.cameraBounds[inputs.currentFrame], model))
            : detail::FrustumRelation::Inside;
        if (relation == detail::FrustumRelation::Outside) {
            ++diagnostics.visibility.culledInstances;
            diagnostics.visibility.culledPrimitives += asset.primitives.size();
            continue;
        }
        const auto clip = multiply(viewProjection, model);
        // Resolve partial, multi-primitive assets in local space. All
        // primitives share these planes and the MVP used by the shader.
        const bool testPrimitives = relation == detail::FrustumRelation::Intersecting &&
            (asset.primitives.size() > 1 || (frame.worldMeshRangeCulling && asset.hasSpatialIndexRanges));
        const auto lod = world ? sceneLodForMesh(mesh, frame.camera3D, asset, model, inputs.currentFrame,
                                                    inputs.extent, &clip, lodPixelsAtOneMeter, inputs.displayExtent, history)
                               : mesh_draw::SceneLod{};
        uploaded->second.lastTouchedFrame = inputs.frameSerial;
        const MeshPlacement placement{&mesh, &asset, clip, *inverseScale, lod, testPrimitives};
        // Resolve visibility, LOD history and residency in source order. Keep
        // all occluders, ranges, pose owners and fallback boundaries in place.
        // Each queued placement reserves exactly one candidate and one row.
        if (groupStatic && mesh.geometryLodFromBounds && !mesh.skyPanorama && mesh.color[3] >= 1.F &&
            asset.usage == MeshResourceUsage::Static && !asset.hasGpuPose(inputs.currentFrame) &&
            asset.primitives.size() == 1 && !asset.primitives.front().opaqueUnitBox && !testPrimitives &&
            meshBatchFits(resources.indirect->count(), batch.size() + 1) &&
            meshBatchFits(resources.instances->nextIndex(), batch.size() + 1)) {
            const bool textured = inputs.materialTexturesPrepared && asset.materialTextures;
            const auto& variant = meshPipeline(pipelines, textured && inputs.skyEnvironmentPrepared, textured, shadowed);
            if (variant.instanced && resources.instances->hasSpace()) {
                const auto bounds = asset.cameraBounds[inputs.currentFrame];
                const auto local = asset.hasGrassMotion ? mesh_draw::motionBounds(bounds, *inverseScale) : bounds;
                batch.push({&asset, lod.tier, shadowed && mesh.receivesShadow},
                           meshFootprint(clip, local, pixelX, pixelY), placement);
                if (batch.size() == batch.capacity) batch.flush(emit);
                continue;
            }
        }
        batch.flush(emit);
        emit(placement);
    }
    batch.flush(emit);
    pending.flush(commandBuffer, resources.indirect);
    if (world) {
        diagnostics.visibility.pipelineBinds = bindings.pipelineBinds;
        diagnostics.visibility.descriptorBinds = bindings.descriptorBinds;
        if (history) {
            diagnostics.visibility.lodHistoryMatches = history->matches;
            diagnostics.visibility.lodHeldInstances = history->held;
            diagnostics.visibility.lodChangedInstances = history->changed;
        }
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
        auto projection = cameraViewProjection(camera, inputs.extent.width, inputs.extent.height);
        if (resources.poses) projection = resources.poses->projection(projection);
        recordMeshLayer(commandBuffer, inputs, RenderMeshLayer::ViewModel, projection, pipelines, resources, diagnostics);
        if (resources.poses) resources.poses->resolve(commandBuffer, RenderMeshLayer::ViewModel);
    }
    detail::recordLightImpulses(deviceContext, commandBuffer, inputs.extent,
        lightImpulses.pipeline, lightImpulses.layout, camera, frame.lightImpulses, RenderMeshLayer::ViewModel);
    deviceContext.endDebugRegion(commandBuffer);
}

} // namespace novacore::render::detail
#endif
