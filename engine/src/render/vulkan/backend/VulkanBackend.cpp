#include "VulkanBackend.hpp"
#include "../diagnostics/VulkanDiagnostics.hpp"
#include "../VulkanShaderInterfaces.hpp"
#include "../VulkanObjectHandle.hpp"
#include "../pipelines/VulkanPipelineBuilders.hpp"
#include "../pipelines/MeshInstancePipelines.hpp"
#include "../pipelines/SkinningPipeline.hpp"
#include "../presentation/VulkanSwapchain.hpp"
#include "../presentation/VulkanRenderTargets.hpp"
#include "../resources/VulkanBufferOperations.hpp"
#include "../resources/mesh/GpuMeshStore.hpp"
#include "../resources/TransferCompletion.hpp"
#include "../passes/DebugOverlayPass.hpp"
#include "../passes/environment/EnvironmentPass.hpp"
#include "../passes/effects/AtmosphericParticlePass.hpp"
#include "../passes/mesh/MeshPass.hpp"
#include "../passes/mesh/MeshDrawMath.hpp"
#include "../../visibility/CameraCulling.hpp"
#include "../passes/reflection/PlanarReflectionPass.hpp"
#include "../passes/mesh/GpuMeshDraws.hpp"
#include "../passes/mesh/MeshHiZ.hpp"
#include "../passes/mesh/MeshInstanceStream.hpp"
#include "../passes/world/WorldBoxPass.hpp"
#include "../passes/shadows/DirectionalShadowPass.hpp"
#include "../passes/compute/SkinningPass.hpp"
#include "../rayquery/RayContactPass.hpp"
#include "../../postprocessing/PostProcessPass.hpp"
#include "../../postprocessing/gtao/GtaoPass.hpp"
#include "../../postprocessing/history/WorldHistoryPass.hpp"
#include "../passes/world/GpuWorldBoxes.hpp"
#include "../device/VulkanDeviceCapabilities.hpp"
#include "../device/VulkanDeviceContext.hpp"
#include "../../camera/CameraMath.hpp"
#include "../../lighting/DirectionalShadowMath.hpp"
#include "../resources/mesh/GpuSkinningData.hpp"
#include "../../geometry/MeshBounds.hpp"
#include "../resources/mesh/DynamicMeshUpdates.hpp"
#include "../../lighting/MeshLighting.hpp"
#include "../../visibility/SpatialIndexRanges.hpp"
#include "../presentation/SwapchainPresentSemaphores.hpp"
#include "../passes/shadows/VulkanDirectionalShadowMap.hpp"
#include "../materials/MeshMaterialPreparation.hpp"
#include "../materials/VulkanMaterialTextures.hpp"
#include "../passes/ui/VulkanUiRenderer.hpp"

#include "novacore/core/Log.hpp"
#include "novacore/render/Renderer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <limits>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <vulkan/vulkan.h>
#include "../diagnostics/VulkanGpuTimers.hpp"
#include "../diagnostics/HistoryProfile.hpp"
#include "../diagnostics/VulkanFrameCapture.hpp"
#include "../presentation/VulkanPresentTiming.hpp"
#include "../presentation/PresentationPolicy.hpp"
#include "../passes/mesh/VulkanMeshBindings.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <chrono>
#include <cstring>
#endif

namespace novacore::render {

namespace {

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

constexpr std::uint32_t kMaxFramesInFlight = detail::kDynamicMeshFrameCount;


class ScopedCpuTiming final {
public:
    ScopedCpuTiming(RenderCpuTimings& timings, double RenderCpuTimings::*phase)
        : result_(timings.measured ? &(timings.*phase) : nullptr),
          start_(result_ ? Clock::now() : Clock::time_point{}) {}

    ~ScopedCpuTiming() {
        if (result_) {
            *result_ += std::chrono::duration<double, std::milli>(Clock::now() - start_).count();
        }
    }

    ScopedCpuTiming(const ScopedCpuTiming&) = delete;
    ScopedCpuTiming& operator=(const ScopedCpuTiming&) = delete;

private:
    using Clock = std::chrono::steady_clock;
    double* result_;
    Clock::time_point start_;
};

template <typename Operation>
[[nodiscard]] decltype(auto) timeCpuCall(RenderCpuTimings& timings, double RenderCpuTimings::*phase,
                                       Operation&& operation) {
    const ScopedCpuTiming timer(timings, phase);
    return std::forward<Operation>(operation)();
}

using detail::vulkanObjectHandle;

using detail::Mat4;
using detail::identity;
using detail::multiply;

using detail::WorldLinePushConstants;
using detail::VulkanMeshVertex;

[[nodiscard]] Mat4 viewProjectionForCamera(const RenderCamera3D& camera, VkExtent2D extent) {
    return detail::cameraViewProjection(camera, extent.width, extent.height);
}

[[nodiscard]] WorldLinePushConstants pushConstantsForLine(const Mat4& viewProjection, const RenderLine3D& line) {
    return WorldLinePushConstants{
        viewProjection.value,
        {line.start.x, line.start.y, line.start.z, 0.0F},
        {line.end.x, line.end.y, line.end.z, 0.0F},
        line.color,
    };
}

using detail::GpuBuffer;

#endif

} // namespace

struct VulkanBackend::Impl final {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    detail::VulkanDeviceContext deviceContext;
    detail::VulkanSwapchain swapchainResources;
    detail::VulkanRenderTargets renderTargets;
    VulkanUiRenderer uiRenderer;
    std::unique_ptr<detail::VulkanFrameCapture<kMaxFramesInFlight, GpuBuffer>> frameCapture;
    std::size_t lastUiGeometryDrawCount = 0;
    bool uiGeometryReady = false;
    platform::Window* ownerWindow = nullptr;
    VkPipelineLayout skyPipelineLayout = VK_NULL_HANDLE;
    VkPipeline skyPipeline = VK_NULL_HANDLE;
    detail::PostProcessPass postProcess;
    detail::GtaoPass gtao;
    detail::WorldHistoryPass worldHistory;
    detail::RayContactPass rayContacts;
    detail::HistoryOptions historyOptions{};
    detail::MistBudget mistBudget{};
    std::array<detail::MistBudget::Submission, kMaxFramesInFlight> submittedMist{};
    detail::HistoryProfile historyProfile;
    detail::MeshLodHistory meshLodHistory;
    detail::GpuWorldBoxes gpuWorldBoxes;
    detail::GpuMeshDraws gpuMeshDraws;
    detail::MeshInstancePipelines meshInstancePipelines;
    detail::MeshInstanceStream meshInstances;
    detail::MeshHiZPacket meshHiZ{};
    std::size_t lastGpuDrivenMeshDrawCount = 0;
    std::size_t lastGpuDrivenShadowMeshDrawCount = 0;
    std::size_t lastGpuDrivenWorldBoxCount = 0;
    bool fxaaSupported = false;
    bool fxaaRequested = false;
    detail::AtmosphericParticlePass atmosphericParticles;
    VkPipelineLayout contactShadowPipelineLayout = VK_NULL_HANDLE;
    VkPipeline contactShadowPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldBoxPipelineLayout = VK_NULL_HANDLE;
    VkPipeline worldBoxPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldLinePipelineLayout = VK_NULL_HANDLE;
    VkPipeline worldLinePipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldMeshPipelineLayout = VK_NULL_HANDLE;
    VkPipeline worldMeshPipeline = VK_NULL_HANDLE;
    VulkanDirectionalShadowMap directionalShadowMap;
    VulkanMaterialTextures materialTextureOwner;
    detail::PlanarReflectionPass reflections;
    bool materialTextureOwnerInitialized = false;
    RendererCreateInfo createInfo{};
    bool materialTexturesPrepared = false;
    bool materialTexturesReady = false;
    bool attemptedMaterialPipelines = false;
    bool attemptedShadowMaterialPipelines = false;
    VkPipeline worldMeshTexturedPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldMeshTexturedPipelineLayout = VK_NULL_HANDLE;
    VkPipeline worldMeshTexturedShadowedPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldMeshTexturedShadowedPipelineLayout = VK_NULL_HANDLE;
    detail::MaterialDrawCounts materialDraws{};
    bool skyEnvironmentPrepared = false;
    bool skyEnvironmentReflectionsReady = false;
    bool attemptedEnvironmentPipelines = false;
    bool attemptedShadowEnvironmentPipelines = false;
    VkPipeline worldMeshEnvironmentPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldMeshEnvironmentPipelineLayout = VK_NULL_HANDLE;
    VkPipeline worldMeshEnvironmentShadowedPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldMeshEnvironmentShadowedPipelineLayout = VK_NULL_HANDLE;
    std::size_t lastSkyEnvironmentDrawCount = 0;
    VkPipelineLayout worldMeshShadowedPipelineLayout = VK_NULL_HANDLE;
    VkPipeline worldMeshShadowedPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldBoxShadowedPipelineLayout = VK_NULL_HANDLE;
    VkPipeline worldBoxShadowedPipeline = VK_NULL_HANDLE;
    bool directionalShadowsPrepared = false;
    bool directionalShadowsReady = false;
    bool attemptedShadowReceiverPipelines = false;
    std::size_t lastDirectionalShadowCasterDrawCount = 0;
    std::size_t lastDirectionalShadowDynamicCasterDrawCount = 0;
    std::uint64_t lastDirectionalShadowMeshIndexCount = 0;
    std::uint64_t lastDirectionalShadowLodReducedIndices = 0;
    VkPipelineLayout uiRectPipelineLayout = VK_NULL_HANDLE;
    VkPipeline uiRectPipeline = VK_NULL_HANDLE;
    VkPipelineLayout uiLinePipelineLayout = VK_NULL_HANDLE;
    VkPipeline uiLinePipeline = VK_NULL_HANDLE;
    VkCommandPool commandPool = VK_NULL_HANDLE;
    std::array<VkCommandBuffer, kMaxFramesInFlight> commandBuffers{};
    std::array<VkSemaphore, kMaxFramesInFlight> imageAvailable{};
    std::array<VkFence, kMaxFramesInFlight> inFlight{};
    detail::VulkanGpuTimers<kMaxFramesInFlight> gpuTimers;
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    detail::VulkanPresentTiming presentTiming;
#endif
    detail::PresentStalls presentStalls;
    RenderCpuTimings cpuTimings{};
    std::uint64_t measuredCpuFrameCount = 0;
    std::size_t lastGpuSkinningDispatchCount = 0;
    std::size_t lastGpuSkinnedVertexCount = 0;
    std::uint64_t frameSerial = 0;
    std::uint32_t currentFrame = 0;
    std::uint32_t acquiredImageIndex = 0;
    std::uint64_t submittedFrameCount = 0;
    std::uint64_t skippedFrameCount = 0;
    std::uint64_t swapchainRecreateCount = 0;
    std::uint64_t swapchainExtentMismatchCount = 0;
    detail::PipelineBuildCounters pipelineBuildCounters;
    detail::SkinningPipeline skinning;
    detail::GpuMeshStore meshStore{deviceContext, commandPool, skinning};
    std::uint32_t requestedSwapchainWidth = 0;
    std::uint32_t requestedSwapchainHeight = 0;
    std::size_t lastSkyDrawCount = 0;
    std::size_t lastContactShadowCount = 0;
    std::size_t lastAtmosphericParticleCount = 0;
    std::size_t lastWorldBoxCount = 0;
    std::size_t lastWorldBoxDrawCount = 0;
    std::size_t lastWorldMeshCount = 0;
    WorldMeshVisibilityStats worldMeshVisibility{};
    std::size_t lastWorldLineCount = 0;
    std::size_t lastUiRectCount = 0;
    std::size_t lastUiLineCount = 0;
    std::size_t lastUiTextCount = 0;
    bool frameActive = false;
    bool rebuildAfterPresent = false;
    bool loggedSkySubmission = false;
    bool loggedInvalidMeshTransform = false;
    bool loggedContactShadowSubmission = false;
    bool loggedWorldDrawSubmission = false;
    bool loggedWorldLineSubmission = false;
    bool loggedWorldMeshSubmission = false;
    bool loggedTexturedViewModel = false;
    bool loggedUiSubmission = false;
#endif
    std::array<float, 4> clearColor{0.03F, 0.04F, 0.06F, 1.0F};
    bool isReady = false;

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    [[nodiscard]] detail::VulkanPresentTiming* presentationTiming() {
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
        return &presentTiming;
#else
        return nullptr;
#endif
    }

    [[nodiscard]] detail::PipelineBuildTarget pipelineBuildTarget() {
        return {deviceContext, renderTargets.worldPass(), renderTargets.worldExtent(), pipelineBuildCounters,
                renderTargets.linearHdr()};
    }

    [[nodiscard]] detail::PipelineBuildTarget displayBuildTarget() {
        return {deviceContext, renderTargets.displayPass(), swapchainResources.extent(), pipelineBuildCounters};
    }

    [[nodiscard]] bool createWorldBoxPipeline(bool shadowed = false) {
        auto& outputLayout = shadowed ? worldBoxShadowedPipelineLayout : worldBoxPipelineLayout;
        auto& outputPipeline = shadowed ? worldBoxShadowedPipeline : worldBoxPipeline;
        const std::array layouts{shadowed ? directionalShadowMap.receiverLayout() : materialTextureOwner.emptyLayout(),
                                 materialTextureOwner.frameLayout()};
        return detail::createWorldBoxPipeline(pipelineBuildTarget(), shadowed, layouts, outputLayout, outputPipeline);
    }

    [[nodiscard]] auto meshLayouts(bool shadowed, bool textured) {
        return std::array{shadowed ? directionalShadowMap.receiverLayout() : materialTextureOwner.emptyLayout(),
                          textured ? materialTextureOwner.layout() : materialTextureOwner.frameLayout(),
                          materialTextureOwner.environmentLayout()};
    }

    [[nodiscard]] bool createWorldMeshPipeline(bool shadowed = false, bool textured = false, bool environment = false) {
        auto& outputLayout =
            environment ? (shadowed ? worldMeshEnvironmentShadowedPipelineLayout : worldMeshEnvironmentPipelineLayout) :
            textured ? (shadowed ? worldMeshTexturedShadowedPipelineLayout : worldMeshTexturedPipelineLayout)
                     : (shadowed ? worldMeshShadowedPipelineLayout : worldMeshPipelineLayout);
        auto& outputPipeline = environment ? (shadowed ? worldMeshEnvironmentShadowedPipeline : worldMeshEnvironmentPipeline) :
                               textured ? (shadowed ? worldMeshTexturedShadowedPipeline : worldMeshTexturedPipeline)
                                        : (shadowed ? worldMeshShadowedPipeline : worldMeshPipeline);
        return detail::createWorldMeshPipeline(pipelineBuildTarget(), shadowed, textured, environment,
            meshLayouts(shadowed, textured), outputLayout, outputPipeline);
    }

    void prepareMeshInstances(const RenderFrameInfo& frame) {
        if (!frame.gpuDrivenMeshes || !frame.gpuMeshMultiDraw || !worldMeshPipeline ||
            !frame.camera3D.enabled || frame.worldMeshes.empty()) return;
        const bool shadows = directionalShadowsPrepared;
        meshInstancePipelines.prepare(pipelineBuildTarget(), shadows, false, false, meshLayouts(shadows, false));
        if (materialTexturesPrepared) {
            meshInstancePipelines.prepare(pipelineBuildTarget(), shadows, true, skyEnvironmentPrepared,
                                          meshLayouts(shadows, true));
        }
    }

    [[nodiscard]] bool createCommandPoolAndBuffers() {
        VkCommandPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        poolInfo.queueFamilyIndex = deviceContext.graphicsFamily();

        if (!vkOk(vkCreateCommandPool(deviceContext.device(), &poolInfo, nullptr, &commandPool), "vkCreateCommandPool")) {
            return false;
        }
        deviceContext.setObjectName(vulkanObjectHandle(commandPool), VK_OBJECT_TYPE_COMMAND_POOL, "NovaCore CommandPool");

        VkCommandBufferAllocateInfo allocateInfo{};
        allocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocateInfo.commandPool = commandPool;
        allocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocateInfo.commandBufferCount = static_cast<std::uint32_t>(commandBuffers.size());

        if (!vkOk(vkAllocateCommandBuffers(deviceContext.device(), &allocateInfo, commandBuffers.data()), "vkAllocateCommandBuffers")) {
            return false;
        }
        for (std::size_t index = 0; index < commandBuffers.size(); ++index) {
            deviceContext.setObjectName(
                vulkanObjectHandle(commandBuffers[index]),
                VK_OBJECT_TYPE_COMMAND_BUFFER,
                "NovaCore CommandBuffer " + std::to_string(index));
        }
        return true;
    }

    [[nodiscard]] bool startFrameCapture() {
        const char* path = SDL_getenv("NOVACORE_CAPTURE_BGRA");
        if (!path) return true;
        frameCapture = std::make_unique<detail::VulkanFrameCapture<kMaxFramesInFlight, GpuBuffer>>();
        if (!frameCapture->open(path, SDL_getenv("NOVACORE_CAPTURE_FRAMES"), swapchainResources.extent(),
                                swapchainResources.format(), swapchainResources.readableSceneColor(), SDL_getenv("NOVACORE_CAPTURE_HZ"),
                                SDL_getenv("NOVACORE_CAPTURE_DELAY_MS"),
                                SDL_getenv("NOVACORE_CAPTURE_MIN_FRAMES"))) return false;
        constexpr VkMemoryPropertyFlags host = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
        for (auto& buffer : frameCapture->buffers) {
            const auto bytes = frameCapture->frameBytes;
            if (!detail::createGpuBuffer(deviceContext, bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT, host | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, buffer) &&
                !detail::createGpuBuffer(deviceContext, bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT, host, buffer)) return false;
            if (!vkOk(vkMapMemory(deviceContext.device(), buffer.memory, 0, bytes, 0, &buffer.persistentMapping),
                      "vkMapMemory(frame capture)")) return false;
        }
        frameCapture->start();
        return true;
    }

    [[nodiscard]] bool createSyncObjects() {
        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        for (std::size_t index = 0; index < kMaxFramesInFlight; ++index) {
            VkSemaphore acquireSemaphore = VK_NULL_HANDLE;
            if (!vkOk(vkCreateSemaphore(deviceContext.device(), &semaphoreInfo, nullptr, &acquireSemaphore),
                      "vkCreateSemaphore(imageAvailable)")) {
                return false;
            }
            imageAvailable[index] = acquireSemaphore;
            VkFence fence = VK_NULL_HANDLE;
            if (!vkOk(vkCreateFence(deviceContext.device(), &fenceInfo, nullptr, &fence), "vkCreateFence")) {
                return false;
            }
            inFlight[index] = fence;
            deviceContext.setObjectName(
                vulkanObjectHandle(imageAvailable[index]),
                VK_OBJECT_TYPE_SEMAPHORE,
                "NovaCore ImageAvailable Semaphore " + std::to_string(index));
            deviceContext.setObjectName(
                vulkanObjectHandle(inFlight[index]),
                VK_OBJECT_TYPE_FENCE,
                "NovaCore InFlight Fence " + std::to_string(index));
        }
        return true;
    }

    void prepareDirectionalShadows(const RenderFrameInfo& frame) {
        directionalShadowsPrepared = directionalShadowMap.prepare(currentFrame, frame, renderTargets.worldExtent());
        if (!directionalShadowsPrepared) {
            directionalShadowsReady = false;
            lastDirectionalShadowCasterDrawCount = 0;
            lastDirectionalShadowDynamicCasterDrawCount = 0;
            return;
        }
        if (!attemptedShadowReceiverPipelines) {
            attemptedShadowReceiverPipelines = true;
            (void)createWorldBoxPipeline(true);
            (void)createWorldMeshPipeline(true);
        }
        directionalShadowsPrepared =
            worldBoxShadowedPipeline != VK_NULL_HANDLE && worldMeshShadowedPipeline != VK_NULL_HANDLE;
    }

    void prepareMaterialTextures(const RenderFrameInfo& frame) {
        skyEnvironmentPrepared = false;
        skyEnvironmentReflectionsReady = false;
        lastSkyEnvironmentDrawCount = 0;
        materialTexturesPrepared = materialTextureOwner.prepare(frame, swapchainResources.format(), commandPool, deviceContext.graphicsQueue(),
                                                                skyPipeline != VK_NULL_HANDLE);
        materialTexturesReady = false;
        materialDraws = {};
        if (!materialTexturesPrepared) {
            return;
        }
        if (!attemptedMaterialPipelines) {
            attemptedMaterialPipelines = true;
            (void)createWorldMeshPipeline(false, true);
        }
        if (directionalShadowsPrepared && !attemptedShadowMaterialPipelines) {
            attemptedShadowMaterialPipelines = true;
            (void)createWorldMeshPipeline(true, true);
        }
        materialTexturesPrepared = worldMeshTexturedPipeline != VK_NULL_HANDLE &&
                                   (!directionalShadowsPrepared || worldMeshTexturedShadowedPipeline != VK_NULL_HANDLE);
        if (!materialTexturesPrepared) {
            return;
        }
        if (materialTextureOwner.environmentReady()) {
            if (!attemptedEnvironmentPipelines) {
                attemptedEnvironmentPipelines = true;
                (void)createWorldMeshPipeline(false, true, true);
            }
            if (directionalShadowsPrepared && !attemptedShadowEnvironmentPipelines) {
                attemptedShadowEnvironmentPipelines = true;
                (void)createWorldMeshPipeline(true, true, true);
            }
            skyEnvironmentPrepared = worldMeshEnvironmentPipeline != VK_NULL_HANDLE &&
                (!directionalShadowsPrepared || worldMeshEnvironmentShadowedPipeline != VK_NULL_HANDLE);
        }
        const bool prioritize = createInfo.materialStreamImagesPerFrame &&
                                materialTextureOwner.imageBudgetBytes() <= 1024ULL * 1024 * 1024;
        std::optional<detail::CameraFrustum> view;
        detail::prepareMeshMaterials(frame.worldMeshes, meshStore.resources(), detail::resourceKey,
            [this](detail::GpuMeshAsset& asset, bool viewModel) {
                asset.materialTextures = materialTextureOwner.upload(*asset.textureSource, asset.materialStream,
                                                                      commandPool, deviceContext.graphicsQueue(), viewModel);
                if (materialTextureOwner.streamDeferred()) {
                    return detail::MeshMaterialUpload::Deferred;
                }
                if (!asset.materialTextures) {
                    core::logWarning("render",
                                     "Mesh material upload failed; retaining factor rendering for " + asset.assetId);
                    return detail::MeshMaterialUpload::Failed;
                }
                return detail::MeshMaterialUpload::Complete;
            }, prioritize, [&](const RenderMesh3D& mesh, const detail::GpuMeshAsset& asset) {
                if (asset.hasGpuPose(currentFrame)) return true;
                if (!view) view = detail::cameraFrustum(viewProjectionForCamera(
                    frame.camera3D, renderTargets.worldExtent()));
                const auto box = detail::worldCameraBounds(asset.cameraBounds[currentFrame],
                                                           detail::mesh_draw::modelMatrixForMesh(mesh));
                return view->classify(box) != detail::FrustumRelation::Outside;
            });
    }

    void recordCommandBuffer(VkCommandBuffer commandBuffer, std::uint32_t imageIndex, const RenderFrameInfo& frame) {
        lastSkyEnvironmentDrawCount = 0;
        skyEnvironmentReflectionsReady = false;
        materialDraws = {};
        materialTexturesReady = false;
        lastSkyDrawCount = (skyPipeline != VK_NULL_HANDLE && frame.sky.enabled) ? 1U : 0U;
        lastContactShadowCount = contactShadowPipeline != VK_NULL_HANDLE && frame.lighting.contactShadowsEnabled
            ? frame.contactShadows.size()
            : 0U;
        lastWorldBoxCount = frame.worldBoxes.size();
        lastWorldBoxDrawCount = 0;
        lastWorldMeshCount = frame.worldMeshes.size();
        worldMeshVisibility = {};
        lastWorldLineCount = frame.worldLines.size();
        lastUiRectCount = frame.debugRects.size();
        lastUiLineCount = frame.debugLines.size();
        lastUiTextCount = frame.debugTexts.size();

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        vkBeginCommandBuffer(commandBuffer, &beginInfo);
        const bool tryRays = frame.rayContactMode && worldHistory.contacts() && deviceContext.rayQueriesEnabled();
        gpuTimers.begin(commandBuffer, currentFrame, tryRays || frame.gpuTimingEnabled || worldHistory.mistPrepared() || historyProfile.enabled());
        detail::recordGpuSkinning(deviceContext, commandBuffer, skinning, meshStore.resources(),
            meshStore.pendingSkinning(), currentFrame, lastGpuSkinningDispatchCount, lastGpuSkinnedVertexCount);
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterSkinning);
        // The raster receiver must be fully usable before attempting the optional
        // path. The current frame's skinning buffers are valid at this point.
        const bool raysReady = tryRays &&
            worldHistory.prepareRayProgram(deviceContext, renderTargets, pipelineBuildCounters,
                                           directionalShadowMap, rayContacts, frame.rayContactMode) &&
            rayContacts.prepare(deviceContext, frame, meshStore.resources(), currentFrame,
                                worldHistory.jitter(), worldHistory.contacts());
        worldHistory.selectRayProgram(raysReady);
        if (historyProfile.enabled())
            historyProfile.prepare(frame, mistBudget.requested(), worldHistory.usingMist(), mistBudget.blocked,
                                   materialTextureOwner.streamDeferred());
        auto* indirectMeshes = frame.gpuDrivenMeshes && frame.camera3D.enabled && !frame.worldMeshes.empty() &&
            gpuMeshDraws.begin(deviceContext, commandBuffer, currentFrame,
                               frame.gpuTimingEnabled || historyProfile.geometryEnabled(), frame.gpuMeshCompaction)
            ? &gpuMeshDraws : nullptr;
        auto* instances = indirectMeshes && frame.gpuMeshMultiDraw && meshInstances.begin(deviceContext, currentFrame)
            ? &meshInstances : nullptr;
        detail::recordDirectionalShadows(deviceContext, commandBuffer, directionalShadowMap, meshStore.resources(),
            frame, renderTargets.worldExtent(), currentFrame, frameSerial, directionalShadowsPrepared,
            {directionalShadowsReady, lastDirectionalShadowCasterDrawCount, lastDirectionalShadowDynamicCasterDrawCount,
             lastDirectionalShadowMeshIndexCount, lastDirectionalShadowLodReducedIndices}, indirectMeshes, instances);
        lastGpuDrivenShadowMeshDrawCount = indirectMeshes ? indirectMeshes->count() : 0;
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterShadow);
        if (historyProfile.shadowsEnabled())
            historyProfile.captureShadows(frame, directionalShadowsReady ? directionalShadowMap.cascadeCount() : 0,
                                          directionalShadowMap.depthBytes(), lastDirectionalShadowCasterDrawCount,
                                          lastDirectionalShadowDynamicCasterDrawCount, lastDirectionalShadowMeshIndexCount);

        const auto worldViewProjection = frame.camera3D.enabled
            ? worldHistory.projection(viewProjectionForCamera(frame.camera3D, renderTargets.worldExtent())) : Mat4{};
        const auto reflection = reflections.record(deviceContext, pipelineBuildCounters, commandBuffer,
            renderTargets.worldExtent(), frame, worldViewProjection, meshStore.resources(), materialTextureOwner,
            currentFrame, frameSerial, skyEnvironmentPrepared);
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterReflection);
        if (historyProfile.enabled())
            historyProfile.capture(reflections.depthReceiver(), reflections.draws(), reflections.indices());
        // Current fence slot is writable until submit. Capture and world use
        // the same camera rays, temporal jitter and dynamic light snapshot.
        if (frame.camera3D.enabled) {
            const auto begin = historyProfile.irradianceEnabled()
                ? detail::HistoryProfile::Clock::now() : detail::HistoryProfile::Clock::time_point{};
            materialTextureOwner.updateFrame(currentFrame, frame, renderTargets.worldExtent(), swapchainResources.format(),
                                             skyPipeline != VK_NULL_HANDLE, worldHistory.jitter(),
                                             swapchainResources.extent().height, reflection, reflections.depthReceiver(),
                                             worldHistory.contacts() != 0, worldHistory.poses() != nullptr);
            if (historyProfile.irradianceEnabled()) {
                const double us = std::chrono::duration<double, std::micro>(detail::HistoryProfile::Clock::now() - begin).count();
                historyProfile.captureIrradiance(frame.localIrradianceEnabled && localIrradianceAllowed(),
                    materialTextureOwner.localIrradianceActive(), materialTextureOwner.localIrradianceBytes(),
                    materialTextureOwner.localIrradianceUploadBytes(), us);
            }
        }
        const auto* boxShadows = directionalShadowsPrepared ? &directionalShadowMap : nullptr;
        const bool indirectBoxes = worldBoxPipeline && frame.camera3D.enabled && frame.gpuDrivenWorldBoxes &&
            gpuWorldBoxes.dispatch(deviceContext, pipelineBuildTarget(), commandBuffer, currentFrame, frame,
                                   worldViewProjection, materialTextureOwner, boxShadows);
        lastGpuDrivenWorldBoxCount = indirectBoxes ? frame.worldBoxes.size() : 0U;

        std::array<VkClearValue, 2> clearValues{};
        clearValues[0].color = {{frame.clearColor[0], frame.clearColor[1], frame.clearColor[2], renderTargets.linearHdr() ? 1.0F : frame.clearColor[3]}};
        clearValues[1].depthStencil = {1.0F, 0};

        VkRenderPassBeginInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassInfo.renderPass = gtao.active() ? renderTargets.occlusionSource() : renderTargets.worldPass();
        renderPassInfo.framebuffer = renderTargets.framebuffer(imageIndex);
        renderPassInfo.renderArea.offset = {0, 0};
        renderPassInfo.renderArea.extent = renderTargets.worldExtent();
        renderPassInfo.clearValueCount = static_cast<std::uint32_t>(clearValues.size());
        renderPassInfo.pClearValues = clearValues.data();

        vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
        deviceContext.beginDebugRegion(commandBuffer, "World Render Pass", {0.18F, 0.42F, 0.75F, 1.0F});

        if (worldBoxPipeline != VK_NULL_HANDLE && frame.camera3D.enabled && !frame.worldBoxes.empty()) {
            deviceContext.beginDebugRegion(commandBuffer, "World Boxes", {0.24F, 0.72F, 0.42F, 1.0F});
            lastWorldBoxDrawCount = indirectBoxes
                ? gpuWorldBoxes.draw(commandBuffer, currentFrame, frame, worldViewProjection, materialTextureOwner, boxShadows)
                : detail::recordWorldBoxes(commandBuffer, worldViewProjection,
                directionalShadowsPrepared ? worldBoxShadowedPipeline : worldBoxPipeline,
                directionalShadowsPrepared ? worldBoxShadowedPipelineLayout : worldBoxPipelineLayout,
                currentFrame, frame, materialTextureOwner, directionalShadowsPrepared ? &directionalShadowMap : nullptr);
            deviceContext.endDebugRegion(commandBuffer);
            if (!loggedWorldDrawSubmission) {
                core::logInfo(
                    "render",
                    "Vulkan world box draw submission active: boxes=" + std::to_string(frame.worldBoxes.size()) +
                    " draws=" + std::to_string(lastWorldBoxDrawCount));
                loggedWorldDrawSubmission = true;
            }
        }

        auto* hiZ = indirectMeshes && frame.gpuMeshHiZ && frame.worldMeshFrustumCulling ? &meshHiZ : nullptr;
        if (hiZ) {
            const auto extent = renderTargets.worldExtent();
            detail::beginMeshHiZ(*hiZ, extent.width, extent.height);
            if (lastWorldBoxDrawCount) detail::addMeshHiZWorldBoxes(*hiZ, worldViewProjection, frame.worldBoxes);
        }
        const auto& variants = meshInstancePipelines;
        const detail::MeshPassPipelines meshPipelines{
            {worldMeshPipeline, worldMeshPipelineLayout, variants.get(false, false, false)},
            {worldMeshShadowedPipeline, worldMeshShadowedPipelineLayout, variants.get(true, false, false)},
            {worldMeshTexturedPipeline, worldMeshTexturedPipelineLayout, variants.get(false, true, false)},
            {worldMeshTexturedShadowedPipeline, worldMeshTexturedShadowedPipelineLayout, variants.get(true, true, false)},
            {worldMeshEnvironmentPipeline, worldMeshEnvironmentPipelineLayout, variants.get(false, true, true)},
            {worldMeshEnvironmentShadowedPipeline, worldMeshEnvironmentShadowedPipelineLayout, variants.get(true, true, true)}};
        const detail::MeshPassInputs meshInputs{frame, renderTargets.worldExtent(), swapchainResources.extent(),
            currentFrame, frameSerial, directionalShadowsPrepared, materialTexturesPrepared, skyEnvironmentPrepared};
        const detail::MeshPassResources meshResources{
            meshStore.resources(), materialTextureOwner, directionalShadowMap, indirectMeshes, instances, hiZ,
            &meshLodHistory, worldHistory.poses()};
        const detail::MeshPassDiagnostics meshDiagnostics{worldMeshVisibility, lastSkyEnvironmentDrawCount,
            materialDraws, loggedInvalidMeshTransform, loggedTexturedViewModel};

        if (worldMeshPipeline != VK_NULL_HANDLE && frame.camera3D.enabled && !frame.worldMeshes.empty()) {
            if (!loggedWorldMeshSubmission) {
                core::logInfo(
                    "render",
                    "Vulkan world mesh draw submission active: meshes=" + std::to_string(frame.worldMeshes.size()));
                loggedWorldMeshSubmission = true;
            }

            deviceContext.beginDebugRegion(commandBuffer, "World Meshes", {0.94F, 0.62F, 0.20F, 1.0F});
            detail::recordMeshLayer(commandBuffer, meshInputs, RenderMeshLayer::World, worldViewProjection,
                meshPipelines, meshResources, meshDiagnostics);

            deviceContext.endDebugRegion(commandBuffer);
        }

        if (historyProfile.geometryEnabled()) {
            const auto start = static_cast<std::uint32_t>(lastGpuDrivenShadowMeshDrawCount);
            if (indirectMeshes) indirectMeshes->markWorld(start);
            historyProfile.geometry(frame.camera3D, worldMeshVisibility,
                indirectMeshes ? indirectMeshes->count() - start : 0,
                indirectMeshes && indirectMeshes->denseActive(), indirectMeshes && indirectMeshes->compactionActive());
        }

        // Keep world depth for the background and projected shadows until the viewmodel resets it.
        detail::recordSky(deviceContext, commandBuffer, renderTargets.worldExtent(),
            skyPipeline, skyPipelineLayout, frame.sky, frame.camera3D, frame.lighting, loggedSkySubmission);
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::BeforeOcclusion);
        gtao.record(commandBuffer, imageIndex, renderTargets, renderPassInfo, frame.camera3D);
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::BeforeHistory);
        worldHistory.record(commandBuffer, renderTargets, renderPassInfo, directionalShadowMap, currentFrame);
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterHistory);
        if (!worldHistory.rayDebug()) {
            detail::recordContactShadows(deviceContext, commandBuffer, renderTargets.worldExtent(),
                contactShadowPipeline, contactShadowPipelineLayout, frame.camera3D, frame.lighting,
                frame.contactShadows, loggedContactShadowSubmission);
            detail::recordLightImpulses(deviceContext, commandBuffer, renderTargets.worldExtent(),
                contactShadowPipeline, contactShadowPipelineLayout, frame.camera3D, frame.lightImpulses, RenderMeshLayer::World);
            lastAtmosphericParticleCount = atmosphericParticles.record(deviceContext, commandBuffer);
            detail::recordViewModel(deviceContext, commandBuffer, meshInputs, meshPipelines, meshResources,
                meshDiagnostics, {contactShadowPipeline, contactShadowPipelineLayout});
        } else lastAtmosphericParticleCount = 0;
        lastGpuDrivenMeshDrawCount = indirectMeshes ? indirectMeshes->count() - lastGpuDrivenShadowMeshDrawCount : 0;
        if (hiZ) {
            worldMeshVisibility.hiZCoveredTiles = detail::finishMeshHiZ(*hiZ);
            worldMeshVisibility.hiZOccluders = hiZ->header[3];
            indirectMeshes->setHiZ(*hiZ);
        }
        if (indirectMeshes) indirectMeshes->finish();

        if (!worldHistory.rayDebug() && worldLinePipeline != VK_NULL_HANDLE && frame.camera3D.enabled && !frame.worldLines.empty()) {
            if (!loggedWorldLineSubmission) {
                core::logInfo(
                    "render",
                    "Vulkan world line draw submission active: lines=" + std::to_string(frame.worldLines.size()));
                loggedWorldLineSubmission = true;
            }

            deviceContext.beginDebugRegion(commandBuffer, "World Lines", {0.66F, 0.44F, 0.96F, 1.0F});
            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, worldLinePipeline);
            for (const auto& line : frame.worldLines) {
                const auto constants = pushConstantsForLine(worldViewProjection, line);
                vkCmdPushConstants(
                    commandBuffer,
                    worldLinePipelineLayout,
                    VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                    0,
                    static_cast<std::uint32_t>(sizeof(WorldLinePushConstants)),
                    &constants);
                vkCmdDraw(commandBuffer, 2, 1, 0, 0);
            }
            deviceContext.endDebugRegion(commandBuffer);
        }

        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterWorld);
        renderTargets.resolveHdr(commandBuffer, imageIndex, renderPassInfo,
            frame.debugView != RenderDebugView::Lit || worldHistory.inspecting() || worldHistory.rayDebug());
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterHdr);
        if (historyProfile.enabled()) {
            const auto& hdr = renderTargets.adaptiveHdr();
            const auto display = swapchainResources.extent();
            historyProfile.hdr(renderTargets.linearHdr(), hdr.active(), hdr.bytes(), display.width, display.height);
        }
        fxaaRequested = frame.antiAliasing == RenderAntiAliasing::Fxaa;
        postProcess.record(commandBuffer, currentFrame, swapchainResources.image(imageIndex),
                           renderTargets.hudPass(), renderPassInfo, frame, worldHistory.nativeResolved(), worldHistory.rayDebug());
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterPost);
        detail::recordDebugOverlay(deviceContext, commandBuffer, swapchainResources.extent(),
            {uiRectPipeline, uiRectPipelineLayout, uiLinePipeline, uiLinePipelineLayout},
            frame.debugRects, frame.debugTexts, frame.debugLines, loggedUiSubmission);

        deviceContext.endDebugRegion(commandBuffer);
        materialTexturesReady = materialDraws.textured > 0;
        skyEnvironmentReflectionsReady = lastSkyEnvironmentDrawCount > 0;
        lastUiGeometryDrawCount = uiRenderer.record(commandBuffer, frame.ui, currentFrame, swapchainResources.extent());
        vkCmdEndRenderPass(commandBuffer);
        auto* poses = worldHistory.poses();
        if (poses) poses->finish(commandBuffer);
        if (historyProfile.enabled()) {
            historyProfile.captureContact(worldHistory.contacts(), worldHistory.residentBytes());
            historyProfile.capturePose(poses ? detail::HistoryProfile::Pose{
                poses->indices(), poses->copiedBytes(), poses->bytes(), poses->draws()} : detail::HistoryProfile::Pose{});
        }
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::End);

        if (frameCapture) frameCapture->record(commandBuffer, swapchainResources.image(imageIndex));
        swapchainResources.setImageLayout(imageIndex, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
        vkEndCommandBuffer(commandBuffer);
    }

    void destroySwapchainResources() {
        if (deviceContext.device() == VK_NULL_HANDLE) {
            return;
        }
        fxaaRequested = fxaaSupported = false;
        lastGpuDrivenWorldBoxCount = 0;
        gpuWorldBoxes.destroy(deviceContext);
        lastGpuDrivenMeshDrawCount = lastGpuDrivenShadowMeshDrawCount = 0;
        gpuMeshDraws.destroy(deviceContext);
        meshInstances.destroy(deviceContext);
        meshInstancePipelines.destroy(deviceContext.device());
        reflections.destroy(deviceContext.device(), materialTextureOwner);
        worldHistory.destroy(deviceContext.device());
        rayContacts.destroy(deviceContext.device());
        meshLodHistory = {};
        gtao.destroy(deviceContext.device());
        postProcess.destroy(deviceContext.device());
        atmosphericParticles.destroy(deviceContext);
        lastAtmosphericParticleCount = 0;
        renderTargets.destroyOverlayPass(deviceContext);

        directionalShadowsPrepared = false;
        directionalShadowsReady = false;
        attemptedShadowReceiverPipelines = false;
        lastDirectionalShadowCasterDrawCount = 0;
        lastDirectionalShadowDynamicCasterDrawCount = 0;
        attemptedMaterialPipelines = false;
        attemptedShadowMaterialPipelines = false;
        attemptedEnvironmentPipelines = false;
        attemptedShadowEnvironmentPipelines = false;
        skyEnvironmentPrepared = false;
        skyEnvironmentReflectionsReady = false;
        lastSkyEnvironmentDrawCount = 0;
        materialTexturesPrepared = false;
        materialTexturesReady = false;
        materialDraws = {};
        for (auto* pipeline : {&worldMeshShadowedPipeline, &worldBoxShadowedPipeline, &worldMeshTexturedPipeline,
                               &worldMeshTexturedShadowedPipeline, &worldMeshEnvironmentPipeline,
                               &worldMeshEnvironmentShadowedPipeline}) {
            if (*pipeline != VK_NULL_HANDLE) {
                vkDestroyPipeline(deviceContext.device(), *pipeline, nullptr);
                *pipeline = VK_NULL_HANDLE;
            }
        }
        for (auto* layout : {&worldMeshShadowedPipelineLayout, &worldBoxShadowedPipelineLayout,
                             &worldMeshTexturedPipelineLayout, &worldMeshTexturedShadowedPipelineLayout,
                             &worldMeshEnvironmentPipelineLayout, &worldMeshEnvironmentShadowedPipelineLayout}) {
            if (*layout != VK_NULL_HANDLE) {
                vkDestroyPipelineLayout(deviceContext.device(), *layout, nullptr);
                *layout = VK_NULL_HANDLE;
            }
        }
        directionalShadowMap.shutdown();
        uiRenderer.shutdown();
        if (uiLinePipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(deviceContext.device(), uiLinePipeline, nullptr);
            uiLinePipeline = VK_NULL_HANDLE;
        }

        if (uiLinePipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(deviceContext.device(), uiLinePipelineLayout, nullptr);
            uiLinePipelineLayout = VK_NULL_HANDLE;
        }

        if (uiRectPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(deviceContext.device(), uiRectPipeline, nullptr);
            uiRectPipeline = VK_NULL_HANDLE;
        }

        if (uiRectPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(deviceContext.device(), uiRectPipelineLayout, nullptr);
            uiRectPipelineLayout = VK_NULL_HANDLE;
        }

        if (worldMeshPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(deviceContext.device(), worldMeshPipeline, nullptr);
            worldMeshPipeline = VK_NULL_HANDLE;
        }

        if (worldMeshPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(deviceContext.device(), worldMeshPipelineLayout, nullptr);
            worldMeshPipelineLayout = VK_NULL_HANDLE;
        }

        if (worldLinePipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(deviceContext.device(), worldLinePipeline, nullptr);
            worldLinePipeline = VK_NULL_HANDLE;
        }

        if (worldLinePipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(deviceContext.device(), worldLinePipelineLayout, nullptr);
            worldLinePipelineLayout = VK_NULL_HANDLE;
        }

        if (worldBoxPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(deviceContext.device(), worldBoxPipeline, nullptr);
            worldBoxPipeline = VK_NULL_HANDLE;
        }

        if (worldBoxPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(deviceContext.device(), worldBoxPipelineLayout, nullptr);
            worldBoxPipelineLayout = VK_NULL_HANDLE;
        }

        if (contactShadowPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(deviceContext.device(), contactShadowPipeline, nullptr);
            contactShadowPipeline = VK_NULL_HANDLE;
        }

        if (contactShadowPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(deviceContext.device(), contactShadowPipelineLayout, nullptr);
            contactShadowPipelineLayout = VK_NULL_HANDLE;
        }

        if (skyPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(deviceContext.device(), skyPipeline, nullptr);
            skyPipeline = VK_NULL_HANDLE;
        }

        if (skyPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(deviceContext.device(), skyPipelineLayout, nullptr);
            skyPipelineLayout = VK_NULL_HANDLE;
        }

        renderTargets.destroy(deviceContext);
        swapchainResources.destroy(deviceContext, presentationTiming());
    }

    [[nodiscard]] bool createSwapchainResources(platform::Window& window, bool allowHdr = true) {
        if (!swapchainResources.createHandle(deviceContext, window, presentationTiming())) {
            destroySwapchainResources();
            return false;
        }
        requestedSwapchainWidth = swapchainResources.extent().width;
        requestedSwapchainHeight = swapchainResources.extent().height;
        if (!swapchainResources.createImageResources(deviceContext) ||
            !renderTargets.create(deviceContext, swapchainResources.format(), swapchainResources.extent(),
                                  swapchainResources.views(), pipelineBuildCounters,
                                  allowHdr && createInfo.linearHdr, createInfo.linearHdrScale)) {
            destroySwapchainResources();
            return false;
        }

        if (!materialTextureOwnerInitialized) {
            if (!materialTextureOwner.create(deviceContext.physicalDevice(), deviceContext.device(), kMaxFramesInFlight,
                                             deviceContext.materialSamplerAnisotropyEnabled(),
                                             deviceContext.materialBlockCompressionEnabled(), createInfo)) {
                core::logWarning("render", "Vulkan world frame descriptors could not be created");
                destroySwapchainResources();
                return false;
            }
            materialTextureOwnerInitialized = true;
        }
        // The player can enable mist after the shadow layout was created.
        // No additional depth image or draw pass is needed.
        (void)directionalShadowMap.create(deviceContext.physicalDevice(), deviceContext.device(), kMaxFramesInFlight,
            renderTargets.linearHdr() && historyOptions.filter && detail::WorldHistoryPass::supportsCompute(deviceContext));
        fxaaSupported = swapchainResources.readableSceneColor() &&
            SceneColorCopy::supports(deviceContext.physicalDevice(), swapchainResources.format(), true);
        (void)detail::createFullscreenPipeline(pipelineBuildTarget(), detail::FullscreenPass::Sky,
                                               VK_NULL_HANDLE, skyPipelineLayout, skyPipeline);
        (void)createWorldBoxPipeline();
        (void)detail::createContactShadowPipeline(pipelineBuildTarget(), contactShadowPipelineLayout, contactShadowPipeline);
        (void)detail::createWorldLinePipeline(pipelineBuildTarget(), worldLinePipelineLayout, worldLinePipeline);
        (void)createWorldMeshPipeline();
        if (renderTargets.linearHdr() && (!worldMeshPipeline || !worldBoxPipeline || !skyPipeline)) {
            core::logWarning("render", "HDR world pipeline unavailable, retrying at native SDR resolution");
            destroySwapchainResources();
            return createSwapchainResources(window, false);
        }
        (void)detail::createUiRectPipeline(displayBuildTarget(), uiRectPipelineLayout, uiRectPipeline);
        (void)detail::createUiLinePipeline(displayBuildTarget(), uiLinePipelineLayout, uiLinePipeline);
        uiGeometryReady = uiRenderer.create(deviceContext.physicalDevice(), deviceContext.device(), renderTargets.displayPass(), swapchainResources.format());
        return true;
    }

    [[nodiscard]] bool recreateSwapchain() {
        const ScopedCpuTiming timer(cpuTimings, &RenderCpuTimings::swapchainRecreateMs);
        if (deviceContext.device() == VK_NULL_HANDLE || ownerWindow == nullptr) {
            return false;
        }

        frameActive = false;
        materialTextureOwner.finishPendingUpload();
        if (!vkOk(vkDeviceWaitIdle(deviceContext.device()), "vkDeviceWaitIdle(recreateSwapchain)")) {
            isReady = false;
            return false;
        }
        destroySwapchainResources();
        loggedSkySubmission = false;
        loggedInvalidMeshTransform = false;
        loggedContactShadowSubmission = false;
        loggedWorldDrawSubmission = false;
        loggedWorldLineSubmission = false;
        loggedWorldMeshSubmission = false;
        loggedTexturedViewModel = false;
        loggedUiSubmission = false;
        lastSkyDrawCount = 0;
        lastContactShadowCount = 0;
        lastWorldBoxCount = 0;
        lastWorldBoxDrawCount = 0;
        lastWorldMeshCount = 0;
        worldMeshVisibility = {};
        lastWorldLineCount = 0;
        lastUiRectCount = 0;
        lastUiLineCount = 0;
        lastUiTextCount = 0;

        if (!createSwapchainResources(*ownerWindow)) {
            core::logWarning("render", "Vulkan swapchain recreation failed");
            isReady = false;
            return false;
        }

        if (frameCapture) frameCapture->checkSurface(swapchainResources.extent(), swapchainResources.format(), swapchainResources.readableSceneColor());
        ++swapchainRecreateCount;
        core::logInfo(
            "render",
            "Vulkan swapchain recreated: " + std::to_string(swapchainResources.extent().width) + "x" +
                std::to_string(swapchainResources.extent().height) + " count=" + std::to_string(swapchainRecreateCount));
        return true;
    }
#endif
};

VulkanBackend::VulkanBackend()
    : impl_(std::make_unique<Impl>()) {}

VulkanBackend::~VulkanBackend() {
    shutdown();
}

VulkanBackend::VulkanBackend(VulkanBackend&&) noexcept = default;
VulkanBackend& VulkanBackend::operator=(VulkanBackend&& other) noexcept {
    if (this != &other) {
        shutdown();
        impl_ = std::move(other.impl_);
    }
    return *this;
}

bool VulkanBackend::create(platform::Window& window, const RendererCreateInfo& info) {
    impl_->clearColor = info.clearColor;

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    impl_->createInfo = info;
    impl_->mistBudget = {};
    impl_->submittedMist = {};
    const auto* profile = SDL_getenv("NOVACORE_HISTORY_PROFILE");
    const auto* waterProfile = SDL_getenv("NOVACORE_WATER_PROFILE");
    const auto* terrainProfile = SDL_getenv("NOVACORE_TERRAIN_PROFILE");
    const auto* hdrProfile = SDL_getenv("NOVACORE_HDR_PROFILE");
    const auto* lightProfile = SDL_getenv("NOVACORE_LIGHT_PROFILE");
    const auto* ribbonLods = SDL_getenv("NOVACORE_RIBBON_LOD");
    impl_->meshStore.enableRibbonLods(!ribbonLods || std::string_view(ribbonLods) != "0");
    const auto* denseCull = SDL_getenv("NOVACORE_DENSE_CULL");
    impl_->gpuMeshDraws.enableDense(denseCull ? std::string_view(denseCull) == "1" : !info.linearHdr);
    const auto* geometryProfile = SDL_getenv("NOVACORE_GEOMETRY_PROFILE");
    const auto* shadowProfile = SDL_getenv("NOVACORE_SHADOW_PROFILE");
    const auto* irradianceProfile = SDL_getenv("NOVACORE_IRRADIANCE_PROFILE");
    impl_->historyProfile.start(profile && std::string_view(profile) == "1",
                                waterProfile && std::string_view(waterProfile) == "1",
                                terrainProfile && std::string_view(terrainProfile) == "1",
                                hdrProfile && std::string_view(hdrProfile) == "1",
                                lightProfile && std::string_view(lightProfile) == "1",
                                geometryProfile && std::string_view(geometryProfile) == "1",
                                shadowProfile && std::string_view(shadowProfile) == "1",
                                irradianceProfile && std::string_view(irradianceProfile) == "1");
    impl_->historyOptions = detail::historyOptions(SDL_getenv("NOVACORE_HISTORY_VIEW"),
        SDL_getenv("NOVACORE_LOCAL_MIST"), SDL_getenv("NOVACORE_HISTORY_FILTER"));
    const auto* poseMode = SDL_getenv("NOVACORE_HISTORY_POSE");
    impl_->historyOptions.pose = !poseMode || std::string_view(poseMode) != "0";
    impl_->historyOptions.contactOverride = detail::contactQuality(SDL_getenv("NOVACORE_CONTACT_SHADOWS"));
    if (!impl_->historyOptions.valid)
        core::logWarning("render", "Invalid history option. Using normal output and disabling local mist");
    const auto* trace = SDL_getenv("NOVACORE_TRACE_PRESENT_FENCES");
    impl_->presentStalls.traceEntry = trace && std::strcmp(trace, "1") == 0;
    impl_->ownerWindow = &window;
    if (window.isHeadless()) {
        core::logWarning("render", "Vulkan backend skipped because the window is headless");
        return false;
    }

    detail::VulkanPresentTiming* presentTiming = nullptr;
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    presentTiming = &impl_->presentTiming;
#endif
    if (!impl_->deviceContext.initialize(window, presentTiming, info.requestRayQueries) ||
        !impl_->createSwapchainResources(window) ||
        !impl_->createCommandPoolAndBuffers() ||
        !impl_->createSyncObjects() ||
        !impl_->startFrameCapture()) {
        shutdown();
        return false;
    }

    impl_->isReady = true;
    core::logInfo("render", "Vulkan world and mesh backend created");
    return true;
#else
    (void)window;
    core::logWarning("render", "Vulkan backend was not compiled into NovaCore");
    return false;
#endif
}

void VulkanBackend::beginFrame(const RenderFrameInfo& frame) {
    impl_->clearColor = frame.clearColor;

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (!ready() || impl_->deviceContext.device() == VK_NULL_HANDLE || impl_->swapchainResources.handle() == VK_NULL_HANDLE) {
        return;
    }
    auto& timings = impl_->cpuTimings;
    if (frame.cpuTimingEnabled || timings.measured) {
        timings = {};
        timings.measured = frame.cpuTimingEnabled;
        if (timings.measured) timings.attemptedFrame = ++impl_->measuredCpuFrameCount;
    }
    const ScopedCpuTiming backendTime(timings, &RenderCpuTimings::backendMs);

    const auto desired = timeCpuCall(timings, &RenderCpuTimings::surfaceCheckMs, [&] {
        return impl_->swapchainResources.desiredExtent(impl_->deviceContext, impl_->ownerWindow);
    });
    if (desired && (desired->width != impl_->swapchainResources.extent().width || desired->height != impl_->swapchainResources.extent().height)) {
        const auto stress = evaluateRenderSwapchainExtentStress(
                impl_->swapchainResources.extent().width,
                impl_->swapchainResources.extent().height,
                desired->width,
                desired->height);
        impl_->requestedSwapchainWidth = stress.requestedWidth;
        impl_->requestedSwapchainHeight = stress.requestedHeight;
        ++impl_->swapchainExtentMismatchCount;
        ++impl_->skippedFrameCount;
        core::logWarning(
            "render",
            "Vulkan swapchain extent mismatch: current=" +
                std::to_string(impl_->swapchainResources.extent().width) + "x" +
                std::to_string(impl_->swapchainResources.extent().height) + " requested=" +
                std::to_string(impl_->requestedSwapchainWidth) + "x" +
                std::to_string(impl_->requestedSwapchainHeight));
        (void)impl_->recreateSwapchain();
        impl_->frameActive = false;
        return;
    }

    const VkResult fenceResult = timeCpuCall(timings, &RenderCpuTimings::fenceWaitMs, [&] {
        return vkWaitForFences(impl_->deviceContext.device(), 1, &impl_->inFlight[impl_->currentFrame], VK_TRUE, UINT64_MAX);
    });
    if (!vkOk(fenceResult, "vkWaitForFences(frame)")) {
        impl_->isReady = false;
        ++impl_->skippedFrameCount;
        return;
    }
    {
        const ScopedCpuTiming prepareTime(timings, &RenderCpuTimings::prepareMs);
        impl_->mistBudget.request(impl_->historyOptions.wantsMist(frame), impl_->submittedFrameCount + 1);
        const bool tryRays = frame.rayContactMode && impl_->deviceContext.rayQueriesEnabled();
        if (tryRays || frame.gpuTimingEnabled || impl_->mistBudget.requested() || impl_->historyProfile.enabled())
            impl_->gpuTimers.initialize(impl_->deviceContext.physicalDevice(), impl_->deviceContext.device(), impl_->deviceContext.graphicsFamily());
        if (impl_->frameCapture) impl_->frameCapture->retire(impl_->currentFrame);
        impl_->gpuTimers.retire(impl_->deviceContext.device(), impl_->currentFrame);
        const auto [mistId, uploadBacklog] = std::exchange(impl_->submittedMist[impl_->currentFrame], {});
        auto& completed = impl_->gpuTimers.latest;
        impl_->rayContacts.retire(impl_->deviceContext.device(), impl_->currentFrame, tryRays, completed);
        completed.localMistActive = mistId && completed.submittedFrame == mistId;
        impl_->historyProfile.retire(completed);
        if (impl_->mistBudget.retire(mistId, completed, uploadBacklog))
            core::logWarning("render", "Local mist disabled after eight over-budget or unavailable GPU samples");
        impl_->gpuMeshDraws.retire(impl_->currentFrame);
        if (impl_->historyProfile.geometryEnabled()) {
            const auto mesh = impl_->gpuMeshDraws.latest();
            impl_->historyProfile.retireGeometry(mesh.frame, mesh.worldRejectedIndices, mesh.worldRejected,
                                                mesh.worldOccluded, mesh.worldJoined);
        }
        impl_->meshStore.processDeferredMeshDestroys(impl_->frameSerial);
        impl_->meshStore.processMeshUploadQueue(impl_->worldMeshPipeline != VK_NULL_HANDLE, 32, impl_->frameSerial);
        if (impl_->deviceContext.deviceLost()) {
            impl_->isReady = false;
            impl_->frameActive = false;
            ++impl_->skippedFrameCount;
            return;
        }
        impl_->meshStore.processDynamicMeshUpdates(impl_->currentFrame);
        impl_->prepareDirectionalShadows(frame);
        auto historyOptions = impl_->historyOptions;
        historyOptions.mist = impl_->mistBudget.requested() && impl_->gpuTimers.available() && !impl_->mistBudget.blocked;
        impl_->worldHistory.prepare(impl_->deviceContext, impl_->renderTargets, impl_->pipelineBuildCounters,
            frame, historyOptions, impl_->directionalShadowsPrepared ? &impl_->directionalShadowMap : nullptr,
            impl_->swapchainResources.extent());
        impl_->prepareMaterialTextures(frame);
        impl_->prepareMeshInstances(frame);
        impl_->gtao.prepare(impl_->deviceContext, impl_->renderTargets, impl_->swapchainResources,
                             impl_->pipelineBuildCounters, frame);
        impl_->postProcess.prepare(impl_->deviceContext, impl_->displayBuildTarget(), impl_->renderTargets,
            impl_->swapchainResources.format(), impl_->swapchainResources.readableSceneColor(), kMaxFramesInFlight, frame);
        (void)impl_->uiRenderer.prepare(frame.ui, impl_->currentFrame, impl_->commandPool, impl_->deviceContext.graphicsQueue());
        impl_->atmosphericParticles.prepare(impl_->deviceContext, impl_->pipelineBuildTarget(),
            frame, impl_->currentFrame, kMaxFramesInFlight);
        if (impl_->deviceContext.deviceLost()) {
            impl_->isReady = false;
            impl_->frameActive = false;
            ++impl_->skippedFrameCount;
            return;
        }
    }

    const VkResult acquireResult = timeCpuCall(timings, &RenderCpuTimings::acquireMs, [&] {
        return vkAcquireNextImageKHR(
            impl_->deviceContext.device(), impl_->swapchainResources.handle(), UINT64_MAX, impl_->imageAvailable[impl_->currentFrame],
            VK_NULL_HANDLE, &impl_->acquiredImageIndex);
    });

    if (acquireResult == VK_ERROR_OUT_OF_DATE_KHR) {
        core::logWarning("render", "Vulkan swapchain needs rebuild: " + vkResultName(acquireResult));
        ++impl_->skippedFrameCount;
        (void)impl_->recreateSwapchain();
        impl_->frameActive = false;
        return;
    }
    // SUBOPTIMAL still returns an image and signals imageAvailable. Consume that
    // semaphore in this submission before rebuilding.
    impl_->rebuildAfterPresent = acquireResult == VK_SUBOPTIMAL_KHR;
    if (acquireResult != VK_SUCCESS && !impl_->rebuildAfterPresent) {
        core::logWarning("render", "vkAcquireNextImageKHR failed: " + vkResultName(acquireResult));
        ++impl_->skippedFrameCount;
        impl_->frameActive = false;
        return;
    }

    {
        const ScopedCpuTiming recordTime(timings, &RenderCpuTimings::recordMs);
        vkResetCommandBuffer(impl_->commandBuffers[impl_->currentFrame], 0);
        impl_->recordCommandBuffer(impl_->commandBuffers[impl_->currentFrame], impl_->acquiredImageIndex, frame);
    }
    impl_->frameActive = true;
#else
    (void)frame;
#endif
}

void VulkanBackend::endFrame() {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (!ready() || !impl_->frameActive) {
        return;
    }
    auto& timings = impl_->cpuTimings;
    const ScopedCpuTiming backendTime(timings, &RenderCpuTimings::backendMs);

    const VkSemaphore waitSemaphores[] = {impl_->imageAvailable[impl_->currentFrame]};
    const VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
    const VkSemaphore signalSemaphores[] = {impl_->swapchainResources.presentSemaphore(impl_->acquiredImageIndex)};

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.waitSemaphoreCount = 1;
    submitInfo.pWaitSemaphores = waitSemaphores;
    submitInfo.pWaitDstStageMask = waitStages;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &impl_->commandBuffers[impl_->currentFrame];
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores = signalSemaphores;

    const auto submit = [&] {
        return timeCpuCall(timings, &RenderCpuTimings::submitMs, [&] {
            return vkQueueSubmit(impl_->deviceContext.graphicsQueue(), 1, &submitInfo, impl_->inFlight[impl_->currentFrame]);
        });
    };
    if (!vkOk(vkResetFences(impl_->deviceContext.device(), 1, &impl_->inFlight[impl_->currentFrame]), "vkResetFences(frame)") ||
        !vkOk(submit(), "vkQueueSubmit")) {
        // An unsuccessful submission cannot signal this fence.
        impl_->isReady = false;
        ++impl_->skippedFrameCount;
        impl_->frameActive = false;
        return;
    }

    const auto submittedFrame = impl_->submittedFrameCount + 1;
    impl_->renderTargets.hdrSubmitted();
    if (timings.measured) timings.submittedFrame = submittedFrame;
    if (impl_->frameCapture) impl_->frameCapture->submitted(impl_->currentFrame);
    impl_->submittedMist[impl_->currentFrame] = {
        impl_->worldHistory.usingMist() ? submittedFrame : 0, impl_->materialTextureOwner.streamDeferred()};
    impl_->gpuTimers.submitted(impl_->currentFrame, submittedFrame);
    impl_->rayContacts.submitted(impl_->currentFrame, submittedFrame);
    impl_->gpuMeshDraws.submitted(impl_->currentFrame, submittedFrame);
    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores = signalSemaphores;
    presentInfo.swapchainCount = 1;
    const auto presentSwapchain = impl_->swapchainResources.handle();
    presentInfo.pSwapchains = &presentSwapchain;
    presentInfo.pImageIndices = &impl_->acquiredImageIndex;

#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    std::optional<detail::VulkanPresentTiming::Request> timingRequest;
    if (impl_->presentTiming.requested()) {
        timingRequest.emplace();
        impl_->presentTiming.prepare(impl_->deviceContext.device(), impl_->swapchainResources.handle(), submittedFrame, presentInfo, *timingRequest);
    }
#endif
    const auto graphicsStatus = [&] {
        const auto result = vkGetFenceStatus(impl_->deviceContext.device(), impl_->inFlight[impl_->currentFrame]);
        if (result == VK_ERROR_DEVICE_LOST) impl_->deviceContext.markDeviceLost();
        return result;
    };
    // Keep driver polling outside presentMs. A lost device follows the same
    // terminal path as a failed present without issuing another queue call.
    const auto before = impl_->presentStalls.beforePresent(timings.measured, graphicsStatus);
    const VkResult presentResult = before == VK_ERROR_DEVICE_LOST ? VK_ERROR_DEVICE_LOST :
        timeCpuCall(timings, &RenderCpuTimings::presentMs, [&] {
            return vkQueuePresentKHR(impl_->deviceContext.presentQueue(), &presentInfo);
        });
    if (impl_->historyProfile.enabled()) {
        const auto extent = impl_->renderTargets.worldExtent();
        impl_->historyProfile.presented(submittedFrame, extent.width, extent.height,
            presentResult == VK_SUCCESS || presentResult == VK_SUBOPTIMAL_KHR);
    }
    if (timings.measured) {
        timings.presentAccepted = presentResult == VK_SUCCESS || presentResult == VK_SUBOPTIMAL_KHR;
        if (timings.presentAccepted) {
            impl_->presentStalls.observe(submittedFrame, timings.presentMs, impl_->acquiredImageIndex,
                                         graphicsStatus, before);
        }
    }
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    if (timingRequest) impl_->presentTiming.finish(*timingRequest, presentResult);
#endif
    bool recreateSwapchain = impl_->rebuildAfterPresent;
    if (presentResult == VK_ERROR_OUT_OF_DATE_KHR || presentResult == VK_SUBOPTIMAL_KHR) {
        core::logWarning("render", "Vulkan present requested swapchain rebuild: " + vkResultName(presentResult));
        recreateSwapchain = true;
    } else if (presentResult != VK_SUCCESS) {
        if (before == VK_ERROR_DEVICE_LOST) {
            core::logWarning("render", "Device lost during vkGetFenceStatus before present, queue call skipped");
        } else {
            core::logWarning("render", "vkQueuePresentKHR failed: " + vkResultName(presentResult));
        }
        // The wait may not have been queued. Do not recycle this semaphore
        // or the acquired image after an unexpected presentation failure.
        impl_->isReady = false;
        recreateSwapchain = false;
        ++impl_->skippedFrameCount;
    }

    ++impl_->submittedFrameCount;
    impl_->currentFrame = (impl_->currentFrame + 1U) % kMaxFramesInFlight;
    ++impl_->frameSerial;
    impl_->frameActive = false;
    if (recreateSwapchain && !impl_->deviceContext.deviceLost()) {
        (void)impl_->recreateSwapchain();
    }
#endif
}

void VulkanBackend::registerMeshResource(const MeshResourceView& resource) {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (!ready() || impl_->deviceContext.device() == VK_NULL_HANDLE) {
        return;
    }
    impl_->meshStore.registerMeshResource(resource, impl_->frameSerial);
#else
    (void)resource;
#endif
}

bool VulkanBackend::updateMeshResourceVertices(
    MeshResourceHandle handle,
    const assets::GltfMeshData& meshData) {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (!ready() || impl_->deviceContext.device() == VK_NULL_HANDLE) {
        return false;
    }
    return impl_->meshStore.queueDynamicMeshUpdate(handle, meshData);
#else
    (void)handle;
    (void)meshData;
    return true;
#endif
}

bool VulkanBackend::supportsGpuSkinning() const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return ready() && impl_->deviceContext.device() != VK_NULL_HANDLE && impl_->skinning.ensure(impl_->deviceContext);
#else
    return false;
#endif
}

bool VulkanBackend::updateSkinnedMeshResource(MeshResourceHandle handle, std::size_t skinIndex,
                                              std::span<const animation::Mat4> palette) {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return ready() && impl_->deviceContext.device() != VK_NULL_HANDLE && impl_->meshStore.queueSkinnedMeshUpdate(handle, skinIndex, palette);
#else
    (void)handle;
    (void)skinIndex;
    (void)palette;
    return false;
#endif
}

void VulkanBackend::releaseMeshResource(MeshResourceHandle handle) {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (!ready() || impl_->deviceContext.device() == VK_NULL_HANDLE) {
        return;
    }
    impl_->meshStore.releaseMeshResource(handle, impl_->frameSerial);
#else
    (void)handle;
#endif
}

bool VulkanBackend::meshUploadFailed(MeshResourceHandle handle) const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return impl_->meshStore.meshUploadFailed(handle);
#else
    (void)handle;
    return false;
#endif
}

MeshResourceStats VulkanBackend::meshResourceStats() const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return impl_->meshStore.meshStats();
#else
    return {};
#endif
}

RenderBackendFrameStats VulkanBackend::frameStats() const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    RenderBackendFrameStats stats{};
    stats.uiGeometryReady = impl_->uiGeometryReady;
    stats.gpuTimings = impl_->gpuTimers.latest;
    stats.cpuTimings = impl_->cpuTimings;
    stats.lastGpuSkinningDispatchCount = impl_->lastGpuSkinningDispatchCount;
    stats.lastGpuSkinnedVertexCount = impl_->lastGpuSkinnedVertexCount;
    stats.gpuSkinningResidentBytes = impl_->meshStore.skinningResidentBytes();
    stats.gpuSkinningBudgetBytes = impl_->skinning.budgetBytes();
    stats.gpuSkinningFallbackCount = impl_->meshStore.skinningFallbackCount();
    stats.lastUiGeometryDrawCount = impl_->lastUiGeometryDrawCount;
    stats.submittedFrames = impl_->submittedFrameCount;
    stats.skippedFrames = impl_->skippedFrameCount;
    stats.swapchainRecreateCount = impl_->swapchainRecreateCount;
    stats.swapchainExtentMismatchCount = impl_->swapchainExtentMismatchCount;
    stats.debugObjectNameCount = impl_->deviceContext.debugObjectNameCount();
    stats.debugRegionCount = impl_->deviceContext.debugRegionCount();
    stats.pipelineCreateAttemptCount = impl_->pipelineBuildCounters.attempts;
    stats.pipelineCreateSuccessCount = impl_->pipelineBuildCounters.successes;
    stats.pipelineCreateFailureCount = impl_->pipelineBuildCounters.failures;
    stats.pipelineCreateSkippedCount = impl_->pipelineBuildCounters.skipped;
    stats.swapchainWidth = impl_->swapchainResources.extent().width;
    stats.swapchainHeight = impl_->swapchainResources.extent().height;
    stats.requestedSwapchainWidth = impl_->requestedSwapchainWidth;
    stats.requestedSwapchainHeight = impl_->requestedSwapchainHeight;
    stats.lastSkyDrawCount = impl_->lastSkyDrawCount;
    stats.lastContactShadowCount = impl_->lastContactShadowCount;
    stats.lastWorldBoxCount = impl_->lastWorldBoxCount;
    stats.lastWorldBoxDrawCount = impl_->lastWorldBoxDrawCount;
    stats.lastAtmosphericParticleCount = impl_->lastAtmosphericParticleCount;
    stats.lastWorldMeshCount = impl_->lastWorldMeshCount;
    stats.worldMeshVisibility = impl_->worldMeshVisibility;
    stats.lastWorldLineCount = impl_->lastWorldLineCount;
    stats.lastUiRectCount = impl_->lastUiRectCount;
    stats.lastUiLineCount = impl_->lastUiLineCount;
    stats.lastUiTextCount = impl_->lastUiTextCount;
    stats.swapchainReady = ready() && impl_->swapchainResources.handle() != VK_NULL_HANDLE;
    stats.debugLabelsAvailable = impl_->deviceContext.debugLabelsAvailable();
    stats.materialTexturesReady = impl_->materialTexturesReady;
    stats.residentMaterialImageCount = impl_->materialTextureOwner.residentImageCount();
    stats.residentReducedMaterialImageCount = impl_->materialTextureOwner.residentReducedImageCount();
    stats.residentBlockCompressedImageCount = impl_->materialTextureOwner.residentBlockCompressedImageCount();
    stats.materialStreamDeferralCount = impl_->materialTextureOwner.streamDeferralCount();
    stats.materialUploads = impl_->materialTextureOwner.uploadStats();
    stats.residentMaterialImageBytes = impl_->materialTextureOwner.residentImageBytes();
    stats.menuBackdropBlurActive = impl_->postProcess.backdropBlurActive();
    stats.fxaaSupported = impl_->fxaaSupported;
    stats.fxaaRequested = impl_->fxaaRequested;
    stats.linearHdrActive = impl_->renderTargets.linearHdr();
    const auto& hdr = impl_->renderTargets.adaptiveHdr();
    stats.adaptiveHdrDeviceBytes = hdr.bytes();
    stats.adaptiveExposureActive = (hdr.active() & detail::hdrMeter) != 0;
    stats.multiscaleBloomActive = (hdr.active() & detail::hdrScatter) != 0;
    stats.worldRenderWidth = impl_->renderTargets.worldExtent().width;
    stats.worldRenderHeight = impl_->renderTargets.worldExtent().height;
    stats.lastGpuDrivenWorldBoxCount = impl_->lastGpuDrivenWorldBoxCount;
    stats.lastGpuDrivenMeshDrawCount = impl_->lastGpuDrivenMeshDrawCount;
    stats.lastGpuDrivenShadowMeshDrawCount = impl_->lastGpuDrivenShadowMeshDrawCount;
    const auto meshResults = impl_->gpuMeshDraws.latest();
    stats.completedGpuMeshFrame = meshResults.frame;
    stats.completedGpuMeshRejectedDraws = meshResults.rejectedDraws;
    stats.completedGpuMeshRejectedIndices = meshResults.rejectedIndices;
    stats.completedGpuMeshCalls = meshResults.submittedCalls;
    stats.completedGpuMeshCompactedDraws = meshResults.compactedDraws;
    stats.completedGpuMeshOcclusionRejects = meshResults.occlusionRejectedDraws;
    impl_->worldHistory.report(stats);
    stats.rayQueriesRequested = impl_->createInfo.requestRayQueries;
    stats.rayQueriesEnabled = impl_->deviceContext.rayQueriesEnabled();
    impl_->rayContacts.report(stats);
    stats.nativeReconstructionActive = impl_->worldHistory.nativeResolved();
    stats.localMistBudgetBlocked = impl_->mistBudget.requested() &&
        (impl_->mistBudget.blocked || !impl_->gpuTimers.available());
    stats.gtaoActive = impl_->gtao.active();
    stats.fxaaActive = impl_->postProcess.fxaaActive();
    stats.materialImageBudgetBytes = impl_->materialTextureOwner.imageBudgetBytes();
    stats.materialImageBudgetRejectCount = impl_->materialTextureOwner.imageBudgetRejectCount();
    stats.materialAnisotropySupported = impl_->materialTextureOwner.anisotropySupported();
    stats.materialAnisotropyEnabled = impl_->materialTextureOwner.anisotropyEnabled();
    stats.lastMaterialTextureDrawCount = impl_->materialDraws.textured;
    stats.lastMaterialFallbackDrawCount = impl_->materialDraws.fallback;
    stats.lastMaterialAnisotropicDrawCount = impl_->materialDraws.anisotropic;
    stats.skyEnvironmentReflectionsReady = impl_->skyEnvironmentReflectionsReady;
    stats.lastSkyEnvironmentDrawCount = impl_->lastSkyEnvironmentDrawCount;
    stats.planarReflectionDraws = impl_->reflections.draws();
    stats.planarReflectionIndices = impl_->reflections.indices();
    stats.planarReflectionBytes = impl_->reflections.bytes();
    stats.directionalShadowsReady = impl_->directionalShadowsReady;
    stats.directionalShadowResolution = impl_->directionalShadowsReady ? impl_->directionalShadowMap.resolution() : 0;
    stats.lastDirectionalShadowCasterDrawCount = impl_->lastDirectionalShadowCasterDrawCount;
    stats.lastDirectionalShadowDynamicCasterDrawCount = impl_->lastDirectionalShadowDynamicCasterDrawCount;
    stats.lastDirectionalShadowMeshIndexCount = impl_->lastDirectionalShadowMeshIndexCount;
    stats.lastDirectionalShadowLodReducedIndices = impl_->lastDirectionalShadowLodReducedIndices;
    return stats;
#else
    return {};
#endif
}

void VulkanBackend::shutdown() {
    if (!impl_) return;
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (impl_->deviceContext.device() != VK_NULL_HANDLE) {
        impl_->materialTextureOwner.finishPendingUpload();
        const auto completion = detail::awaitTransferCompletion([&]() noexcept {
            const auto result = vkDeviceWaitIdle(impl_->deviceContext.device());
            if (result == VK_SUCCESS) return detail::TransferWait::Complete;
            if (result == VK_ERROR_DEVICE_LOST) return detail::TransferWait::DeviceLost;
            std::fprintf(stderr, "Vulkan device idle during shutdown returned %d\n", static_cast<int>(result));
            return detail::TransferWait::Unknown;
        });
        if (completion == detail::TransferWait::Unknown) {
            std::fputs("Fatal: Vulkan device completion unconfirmed at shutdown; retaining GPU children and terminating.\n", stderr);
            std::terminate();
        }
        if (completion == detail::TransferWait::DeviceLost) impl_->deviceContext.markDeviceLost();
        if (impl_->frameCapture) {
            impl_->frameCapture->finish(completion == detail::TransferWait::Complete && !impl_->deviceContext.deviceLost());
            for (auto& buffer : impl_->frameCapture->buffers) detail::destroyGpuBuffer(impl_->deviceContext, buffer);
            impl_->frameCapture.reset();
        }
        if (impl_->historyProfile.enabled() && completion == detail::TransferWait::Complete) {
            for (std::uint32_t slot = 0; slot < kMaxFramesInFlight; ++slot) {
                impl_->gpuTimers.retire(impl_->deviceContext.device(), slot);
                impl_->rayContacts.retire(impl_->deviceContext.device(), slot, false, impl_->gpuTimers.latest);
                impl_->historyProfile.retire(impl_->gpuTimers.latest);
                if (impl_->historyProfile.geometryEnabled()) {
                    impl_->gpuMeshDraws.retire(slot);
                    const auto mesh = impl_->gpuMeshDraws.latest();
                    impl_->historyProfile.retireGeometry(mesh.frame, mesh.worldRejectedIndices, mesh.worldRejected,
                                                        mesh.worldOccluded, mesh.worldJoined);
                }
            }
        }
        impl_->historyProfile.writeAndReset();
        impl_->gpuTimers.shutdown(impl_->deviceContext.device());
    }

    impl_->destroySwapchainResources();
    impl_->presentStalls.writeAndReset();
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    impl_->presentTiming.write(impl_->submittedFrameCount);
#endif
    impl_->meshStore.shutdown();
    impl_->skinning.destroy(impl_->deviceContext);
    impl_->materialTextureOwner.shutdown();
    impl_->materialTextureOwnerInitialized = false;

    if (impl_->deviceContext.device() != VK_NULL_HANDLE) {
        for (std::size_t index = 0; index < kMaxFramesInFlight; ++index) {
            if (impl_->imageAvailable[index] != VK_NULL_HANDLE) {
                vkDestroySemaphore(impl_->deviceContext.device(), impl_->imageAvailable[index], nullptr);
                impl_->imageAvailable[index] = VK_NULL_HANDLE;
            }
            if (impl_->inFlight[index] != VK_NULL_HANDLE) {
                vkDestroyFence(impl_->deviceContext.device(), impl_->inFlight[index], nullptr);
                impl_->inFlight[index] = VK_NULL_HANDLE;
            }
        }

        if (impl_->commandPool != VK_NULL_HANDLE) {
            vkDestroyCommandPool(impl_->deviceContext.device(), impl_->commandPool, nullptr);
            impl_->commandPool = VK_NULL_HANDLE;
        }

    }

    // Retire all GPU children above before destroying device and surface.
    impl_->deviceContext.shutdown();
    impl_->ownerWindow = nullptr;
    impl_->commandBuffers = {};
    impl_->currentFrame = 0;
    impl_->frameSerial = 0;
    impl_->acquiredImageIndex = 0;
    impl_->submittedFrameCount = 0;
    impl_->cpuTimings = {};
    impl_->measuredCpuFrameCount = 0;
    impl_->skinning.resetAttempt();
    impl_->lastGpuSkinningDispatchCount = 0;
    impl_->lastGpuSkinnedVertexCount = 0;
    impl_->skippedFrameCount = 0;
    impl_->swapchainRecreateCount = 0;
    impl_->swapchainExtentMismatchCount = 0;
    impl_->pipelineBuildCounters = {};
    impl_->requestedSwapchainWidth = 0;
    impl_->requestedSwapchainHeight = 0;
    impl_->lastSkyDrawCount = 0;
    impl_->lastWorldBoxCount = 0;
    impl_->lastWorldBoxDrawCount = 0;
    impl_->lastWorldMeshCount = 0;
    impl_->worldMeshVisibility = {};
    impl_->lastWorldLineCount = 0;
    impl_->lastUiRectCount = 0;
    impl_->lastUiLineCount = 0;
    impl_->lastUiTextCount = 0;
    impl_->frameActive = false;
    impl_->loggedSkySubmission = false;
    impl_->loggedInvalidMeshTransform = false;
    impl_->loggedWorldDrawSubmission = false;
    impl_->loggedWorldLineSubmission = false;
    impl_->loggedWorldMeshSubmission = false;
    impl_->loggedTexturedViewModel = false;
    impl_->loggedUiSubmission = false;
#endif

    impl_->isReady = false;
}

bool VulkanBackend::ready() const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return impl_ && impl_->isReady && !impl_->deviceContext.deviceLost();
#else
    return impl_ && impl_->isReady;
#endif
}

std::string_view VulkanBackend::deviceName() const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return impl_ ? impl_->deviceContext.deviceName() : std::string_view{"none"};
#else
    return "none";
#endif
}

std::string VulkanBackend::deviceFeatureSummary() const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (ready()) return detail::rayTracingFeatureSummary(impl_->deviceContext.physicalDevice());
#endif
    return "Ray tracing device features: query unavailable";
}

} // namespace novacore::render
