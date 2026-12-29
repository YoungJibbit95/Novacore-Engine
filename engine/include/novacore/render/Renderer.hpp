#pragma once

#include "novacore/animation/AnimationTypes.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include "novacore/platform/Window.hpp"
#include "novacore/math/Types.hpp"
#include "novacore/render/VulkanRuntime.hpp"
#include "novacore/render/UiDrawData.hpp"
#include "novacore/render/CameraProjection.hpp"
#include "novacore/render/RenderSettings.hpp"
#include "novacore/render/AtmosphericEffects.hpp"
#include "novacore/render/LocalIrradiance.hpp"

#include <array>
#include <cstdint>
#include <limits>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::render {

class VulkanBackend;
struct MeshResourceRegistry;

struct MeshResourceHandle final {
    static constexpr std::uint32_t InvalidIndex = std::numeric_limits<std::uint32_t>::max();

    std::uint32_t index = InvalidIndex;
    std::uint32_t generation = 0;

    [[nodiscard]] bool isValid() const {
        return index != InvalidIndex && generation != 0;
    }

    friend bool operator==(MeshResourceHandle lhs, MeshResourceHandle rhs) {
        return lhs.index == rhs.index && lhs.generation == rhs.generation;
    }

    friend bool operator!=(MeshResourceHandle lhs, MeshResourceHandle rhs) {
        return !(lhs == rhs);
    }
};

enum class MeshResourceUsage : std::uint8_t {
    Static,
    DynamicVertices
};

struct MeshResourceStats final {
    std::size_t registeredResources = 0;
    std::size_t dynamicVertexResources = 0;
    std::size_t pendingUploadResources = 0;
    std::size_t residentResources = 0;
    std::size_t failedResources = 0;
    std::size_t uploadQueueLength = 0;
    std::size_t deferredDestroyCount = 0;
    std::size_t totalPrimitives = 0;
    std::size_t totalVertices = 0;
    std::size_t totalIndices = 0;
    std::uint64_t gpuUploadAttemptCount = 0;
    std::uint64_t gpuUploadSuccessCount = 0;
    std::uint64_t gpuUploadFailureCount = 0;
    std::uint64_t gpuUploadQueueProcessedCount = 0;
    std::uint64_t gpuUploadRetireCount = 0;
    std::uint64_t gpuUploadDestroyedCount = 0;
    std::uint64_t dynamicVertexUpdateAttemptCount = 0; // Backend queue requests.
    // Completed safe-slot copies; both frame slots may consume one request.
    std::uint64_t dynamicVertexUpdateSuccessCount = 0;
    // Rejected requests plus failed/discarded safe-slot copy attempts.
    std::uint64_t dynamicVertexUpdateFailureCount = 0;
    // Vertex attributes and indices shared with an external immutable CPU import.
    std::uint64_t sharedStaticGeometryBytes = 0;
};

// Last recorded world-mesh color pass. Shadow casters and first-person draws
// have separate projections and are excluded from these counters.
struct WorldMeshVisibilityStats final {
    std::size_t residentInstances = 0;
    std::size_t culledInstances = 0;
    std::size_t candidatePrimitives = 0;
    std::size_t culledPrimitives = 0;
    std::size_t indexedDraws = 0;
    std::uint64_t submittedIndices = 0;
    std::uint64_t culledRangeIndices = 0; // Additional savings within surviving mesh primitives.
    std::size_t pipelineBinds = 0;
    std::size_t descriptorBinds = 0;
    std::uint64_t lodReducedIndices = 0;
    // Visible static placements, before primitive and compute culling.
    std::size_t lodHistoryMatches = 0;
    std::size_t lodHeldInstances = 0;
    std::size_t lodChangedInstances = 0;
    // Current-frame CPU coverage submitted for indirect depth rejection.
    std::uint32_t hiZOccluders = 0;
    std::uint32_t hiZCoveredTiles = 0;
};

// Results belong to a completed graphics submission. Zero means no sample is available.
struct RenderGpuTimings final {
    std::uint64_t submittedFrame = 0;
    double shadowMs = 0.0;
    double worldMs = 0.0; // Sky, world geometry, viewmodel and debug world lines.
    double postMs = 0.0;
    double uiMs = 0.0;
    double skinningMs = 0.0;
    // Subintervals of worldMs. Do not add these to total frame time.
    double reflectionMs = 0.0;
    double occlusionMs = 0.0;
    double historyMs = 0.0;
    // Same completed submission as historyMs, even across a live option change.
    bool localMistActive = false;
    double opaqueMs = 0.0; // After planar capture through world geometry and sky, before GTAO.
    double hdrResolveMs = 0.0; // Subinterval of postMs, including metering and bloom when active.
    // Subintervals of historyMs on this submission. rayTimingValid distinguishes
    // unavailable device timestamps from an empty or cached build.
    bool rayTimingValid = false;
    double rayBlasMs = 0;
    double rayTlasMs = 0;
    double rayTraceMs = 0;
    double rayFilterMs = 0;
};

// CPU wall time for the most recent opt-in Vulkan frame attempt. Driver calls
// can block. Submission and presentation timings cover the calls, not scanout.
struct RenderCpuTimings final {
    bool measured = false;
    bool presentAccepted = false;
    std::uint64_t attemptedFrame = 0; // Monotonic among measured attempts for this backend.
    std::uint64_t submittedFrame = 0; // Zero if submit did not succeed. Joins delayed GPU timings.
    double fenceWaitMs = 0.0;
    double prepareMs = 0.0; // GPU query readback, resource preparation and UI uploads.
    double surfaceCheckMs = 0.0;
    double acquireMs = 0.0;
    double recordMs = 0.0; // Command buffer reset and recording.
    double submitMs = 0.0;
    double presentMs = 0.0;
    double swapchainRecreateMs = 0.0;
    double backendMs = 0.0; // Time in beginFrame and endFrame, excluding the gap between calls.
};

// Upload counters are per device. Staging memory is temporary host-visible
// storage and is independent of the resident image budget.
struct MaterialUploadStats final {
    bool enabled = false;
    std::size_t pending = 0;
    std::size_t peakPending = 0;
    std::uint64_t stagingBytes = 0;
    std::uint64_t peakStagingBytes = 0;
    std::uint64_t submissions = 0;
    std::uint64_t pressureWaits = 0;
    std::uint64_t recoveryWaits = 0;
    std::uint64_t drainWaits = 0;
};

enum class RenderHistoryView : std::uint8_t { Off, Motion, Disocclusion, Rejection, Reactive };

struct RenderBackendFrameStats final {
    RenderGpuTimings gpuTimings{};
    std::size_t lastUiGeometryDrawCount = 0;
    bool uiGeometryReady = false;
    std::uint64_t submittedFrames = 0;
    std::uint64_t skippedFrames = 0;
    std::uint64_t swapchainRecreateCount = 0;
    std::uint64_t swapchainExtentMismatchCount = 0;
    std::uint64_t debugObjectNameCount = 0;
    std::uint64_t debugRegionCount = 0;
    std::uint64_t pipelineCreateAttemptCount = 0;
    std::uint64_t pipelineCreateSuccessCount = 0;
    std::uint64_t pipelineCreateFailureCount = 0;
    std::uint64_t pipelineCreateSkippedCount = 0;
    std::uint32_t swapchainWidth = 0;
    std::uint32_t swapchainHeight = 0;
    std::uint32_t requestedSwapchainWidth = 0;
    std::uint32_t requestedSwapchainHeight = 0;
    std::size_t lastSkyDrawCount = 0;
    std::size_t lastContactShadowCount = 0;
    std::size_t lastWorldBoxCount = 0;
    std::size_t lastWorldMeshCount = 0;
    std::size_t lastWorldLineCount = 0;
    std::size_t lastUiRectCount = 0;
    std::size_t lastUiLineCount = 0;
    std::size_t lastUiTextCount = 0;
    bool swapchainReady = false;
    bool debugLabelsAvailable = false;
    bool directionalShadowsReady = false;
    std::uint32_t directionalShadowResolution = 0;
    std::size_t lastDirectionalShadowCasterDrawCount = 0;
    std::size_t lastDirectionalShadowDynamicCasterDrawCount = 0;
    bool materialTexturesReady = false;
    std::size_t residentMaterialImageCount = 0;
    std::size_t lastMaterialTextureDrawCount = 0;
    std::size_t lastMaterialFallbackDrawCount = 0;
    std::uint64_t residentMaterialImageBytes = 0; // actual shared allocations, including opt-in sky environment images
    std::uint64_t materialImageBudgetBytes = 0;
    std::uint64_t materialImageBudgetRejectCount = 0;
    bool skyEnvironmentReflectionsReady = false;
    std::size_t lastSkyEnvironmentDrawCount = 0; // indexed draws recorded with the actual sky descriptors/pipeline
    WorldMeshVisibilityStats worldMeshVisibility{};
    RenderCpuTimings cpuTimings{};
    std::size_t lastGpuSkinningDispatchCount = 0;
    std::size_t lastGpuSkinnedVertexCount = 0;
    std::uint64_t gpuSkinningResidentBytes = 0; // Skinning buffer allocations, including deferred resources.
    std::uint64_t gpuSkinningBudgetBytes = 0;
    std::uint64_t gpuSkinningFallbackCount = 0; // Rejected Vulkan palette-update requests.
    std::uint64_t lastDirectionalShadowMeshIndexCount = 0;
    std::uint64_t lastDirectionalShadowLodReducedIndices = 0;
    std::size_t lastWorldBoxDrawCount = 0; // Color-pass draws recorded from lastWorldBoxCount input boxes.
    bool fxaaSupported = false; // Readable swapchain and filterable format.
    bool fxaaRequested = false; // Last frame opted in, even if execution fell back.
    bool gtaoActive = false;
    bool fxaaActive = false; // True when the last recorded world pass actually ran the filter.
    std::size_t lastAtmosphericParticleCount = 0; // Billboard instances in the last recorded world pass.
    // Available device cap and startup policy cap. 1x means ordinary filtering.
    float materialAnisotropySupported = 1.0F;
    float materialAnisotropyEnabled = 1.0F;
    // Recorded textured draws binding at least one anisotropic material sampler.
    std::size_t lastMaterialAnisotropicDrawCount = 0;
    // Subset of resident material images uploaded one mip lower due to budget pressure.
    std::size_t residentReducedMaterialImageCount = 0;
    std::size_t lastGpuDrivenWorldBoxCount = 0; // Inputs to the GPU visibility pass.
    bool linearHdrActive = false;
    std::uint32_t worldRenderWidth = 0;
    std::uint32_t worldRenderHeight = 0;
    bool temporalResolveActive = false;
    bool temporalHistoryValid = false;
    RenderHistoryView historyView = RenderHistoryView::Off;
    bool localMistActive = false;
    bool localMistBudgetBlocked = false;
    std::uint64_t historyDeviceBytes = 0; // Actual allocations, including the optional diagnostic image.
    std::uint32_t historyDispatchGroups = 0;
    std::uint32_t historyResetCount = 0; // Since creation of this world target.
    std::uint64_t adaptiveHdrDeviceBytes = 0; // Actual additional VkDeviceMemory allocations.
    bool adaptiveExposureActive = false;
    bool multiscaleBloomActive = false;
    bool screenReflectionsActive = false;
    bool indirectLightingActive = false;
    std::size_t residentBlockCompressedImageCount = 0;
    std::uint64_t materialStreamDeferralCount = 0;
    // Recorded indirect commands. Color includes world and view-model meshes.
    std::size_t lastGpuDrivenMeshDrawCount = 0;
    std::size_t lastGpuDrivenShadowMeshDrawCount = 0;
    // Visibility feedback belongs to the completed submission, never the current recording.
    std::uint64_t completedGpuMeshFrame = 0;
    std::size_t completedGpuMeshRejectedDraws = 0;
    std::uint64_t completedGpuMeshRejectedIndices = 0;
    // Same completed submission as completedGpuMeshFrame. A call may cover
    // several commands, including commands removed by the GPU before drawing.
    std::size_t completedGpuMeshCalls = 0;
    std::size_t completedGpuMeshCompactedDraws = 0;
    std::size_t completedGpuMeshOcclusionRejects = 0;
    bool menuBackdropBlurActive = false;
    MaterialUploadStats materialUploads{};
    // Recorded work and current target allocation for the single mirrored view.
    std::uint32_t planarReflectionDraws = 0;
    std::uint32_t planarReflectionIndices = 0;
    std::uint64_t planarReflectionBytes = 0;
    bool nativeReconstructionActive = false; // Native temporal history reused on the submitted frame.
    bool rayQueriesRequested = false;
    bool rayQueriesEnabled = false;
    std::uint32_t rayContactMode = 0; // Actually submitted. 0 also covers every raster fallback.
    std::uint32_t rayContactInstances = 0;
    std::uint64_t raySceneBytes = 0;
    std::uint64_t rayContactImageBytes = 0;
};

struct MeshResourceView final {
    MeshResourceHandle handle{};
    std::string assetId;
    std::shared_ptr<const assets::GltfMeshData> meshData;
    MeshResourceUsage usage = MeshResourceUsage::Static;
};

#define NOVACORE_RENDER_HAS_UI_SURFACES 1
// Normalized across the rectangle. Glow fades from the center to the
// inscribed ellipse. Gradients interpolate both RGB and alpha.
enum class UiSurface : std::uint32_t { Flat, HorizontalGradient, VerticalGradient, Glow };

struct DebugRect final {
    float x = 0.0F;
    float y = 0.0F;
    float width = 0.0F;
    float height = 0.0F;
    std::array<float, 4> color{1.0F, 1.0F, 1.0F, 1.0F};
    UiSurface surface = UiSurface::Flat;
    std::array<float, 4> endColor{};
};

struct DebugLine final {
    float x0 = 0.0F;
    float y0 = 0.0F;
    float x1 = 0.0F;
    float y1 = 0.0F;
    std::array<float, 4> color{1.0F, 1.0F, 1.0F, 1.0F};
};

struct DebugText final {
    float x = 0.0F;
    float y = 0.0F;
    float scale = 2.0F;
    std::array<float, 4> color{1.0F, 1.0F, 1.0F, 1.0F};
    std::string text;
};

#define NOVACORE_RENDER_HAS_PIPELINED_MATERIAL_UPLOADS 1
#define NOVACORE_RENDER_HAS_MATERIAL_IMAGE_BUDGET 1
#define NOVACORE_RENDER_HAS_MATERIAL_MIP_REDUCTION 1
#define NOVACORE_RENDER_HAS_MATERIAL_ANISOTROPY 1
struct RendererCreateInfo final {
    std::array<float, 4> clearColor{0.03F, 0.04F, 0.06F, 1.0F};
    bool preferVulkan = false;
    bool requireVulkan = false;
    // Startup cap for resident material, fallback and environment images.
    // 0 selects 1 GiB. Vulkan limits either choice to one quarter of the
    // largest device-local heap. The actual cap is in RenderBackendFrameStats.
    std::uint64_t materialImageBudgetBytes = 0;
    // Startup cap for mipmapped trilinear material maps. 1 disables anisotropy.
    // Choose 1, 4, 8 or 16. Invalid requests revert to 4 before device clamping.
    std::uint32_t materialAnisotropy = 4;
    // Optional floating point world, reconstructed into the native display before UI.
    bool linearHdr = false;
    float linearHdrScale = 1.0F;
    bool materialBlockCompression = false;
    std::uint32_t materialStreamImagesPerFrame = 0; // 0 keeps eager loading.
    // Opt in with a nonzero streaming quota. CPU staging for accepted
    // transfers can overlap rendering on the same Vulkan graphics queue.
    bool pipelinedMaterialUploads = false;
    bool requestRayQueries = false; // Optional device features, selected only at startup.
};

// Public material-frame support for coloured illumination and bounded local emitters.
#define NOVACORE_RENDER_HAS_LOCAL_LIGHTS 1

#define NOVACORE_RENDER_HAS_DOWNLIGHTS 1
#define NOVACORE_RENDER_HAS_DIRECTED_LANTERNS 1
struct RenderPointLight final {
    math::Vec3 position{};
    float radius = 0;
    math::Vec3 color{1,1,1};
    float intensity = 0; // Linear radiant intensity, with metre-space inverse-square falloff.
    bool downlight = false;
    float emitterHalfHeight = 0; // Positive for an exposed lantern, in metres.
    math::Vec3 emitterUp{0,1,0}; // Axis from socket to cap in world space.
};

struct RenderHeightFog final {
    math::Vec3 radiance{};
    float density = 0; // Extinction per metre at referenceHeight; zero disables fog.
    float referenceHeight = 0;
    float heightFalloff = 0;
    float startDistance = 0;
    float anisotropy = 0.3F;
#define NOVACORE_RENDER_HAS_SOLAR_FOG 1
    // Opt in to drifting mist and up to six shadow gathers per fogged world
    // fragment. Also requires a solar sky and nonzero height fog density.
    bool solarScattering = false;
#define NOVACORE_RENDER_HAS_LOCAL_MIST 1
    // Optional near-field scattering in the HDR temporal resolve. Falls back
    // to the scene fog when shadows, GPU timing or frame budget are unavailable.
    bool localMist = false;
};

struct RenderWorldLighting final {
    // World-space vector from the shaded surface toward the sun. The sky disc
    // uses this same direction; incoming sunlight travels in the opposite one.
    math::Vec3 sunDirection{0.35F, 0.85F, 0.28F};
    float ambientIntensity = 0.32F;
    math::Vec3 fillDirection{-0.45F, 0.35F, -0.62F};
    float fillIntensity = 0.18F;
    float rimIntensity = 0.16F;
    float specularIntensity = 0.12F;
    float contrast = 1.08F;
    float saturation = 1.04F;
    bool contactShadowsEnabled = true;
    float contactShadowOpacity = 0.42F;
    float contactShadowSoftness = 0.58F;
    math::Vec3 keyRadiance{1,1,1};
    math::Vec3 fillRadiance{1,1,1};
    math::Vec3 ambientRadiance{1,1,1};
    std::array<RenderPointLight, 8> pointLights{};
    std::uint32_t pointLightCount = 0;
    RenderHeightFog heightFog{};
    float duskBlend = 0; // Powers visible luminaire glass independently of the local light cap.
};

struct RenderMaterialFallback final {
    float rimScale = 1.0F;
    float specularScale = 1.0F;
    float contrastScale = 1.0F;
    float saturationScale = 1.0F;
};

struct RenderMaterialBinding final {
    std::uint32_t materialIndex = 0;
    bool descriptorReady = false;
    bool textureBound = false;
    bool fallbackOnly = true;
    // Compatibility metadata. Actual image/descriptor readiness is owned by
    // the backend and reported through RenderBackendFrameStats.
};

struct RenderMaterialFallbackValidation final {
    RenderMaterialFallback sanitized{};
    bool rimScaleClamped = false;
    bool specularScaleClamped = false;
    bool contrastScaleClamped = false;
    bool saturationScaleClamped = false;

    [[nodiscard]] bool valid() const {
        return !rimScaleClamped && !specularScaleClamped && !contrastScaleClamped && !saturationScaleClamped;
    }
};

[[nodiscard]] RenderMaterialFallbackValidation validateRenderMaterialFallback(RenderMaterialFallback material);
[[nodiscard]] RenderMaterialFallback sanitizeRenderMaterialFallback(RenderMaterialFallback material);

struct RenderSwapchainExtentStressResult final {
    std::uint32_t currentWidth = 0;
    std::uint32_t currentHeight = 0;
    std::uint32_t requestedWidth = 0;
    std::uint32_t requestedHeight = 0;
    bool currentValid = false;
    bool requestedValid = false;
    bool extentMismatch = false;
    bool shouldRecreate = false;
};

[[nodiscard]] RenderSwapchainExtentStressResult evaluateRenderSwapchainExtentStress(
    std::uint32_t currentWidth,
    std::uint32_t currentHeight,
    std::uint32_t requestedWidth,
    std::uint32_t requestedHeight);

#define NOVACORE_RENDER_HAS_SOLAR_SKY 1

struct RenderSky final {
    bool enabled = false;
    std::array<float, 4> zenithColor{0.08F, 0.20F, 0.38F, 1.0F};
    std::array<float, 4> horizonColor{0.46F, 0.60F, 0.72F, 1.0F};
    std::array<float, 4> groundColor{0.03F, 0.04F, 0.05F, 1.0F};
    float horizonHeight = 0.48F;
    float gradientPower = 1.35F;
    float exposure = 1.0F;
    float sunAngularRadiusDegrees = 1.8F;
    float sunIntensity = 1.35F;
    float hazeStrength = 0.24F;
    float cloudStrength = 0.18F;
    float panoramaSeconds = 0;
    float panoramaFlow = 0;
    float panoramaScintillation = 0;
    // Explicit presentation clock. Holding the value freezes the cloud layer.
    // The solar atmosphere uses RenderWorldLighting's sunDirection and keyRadiance.
    float cloudSeconds = 0;
    bool solarAtmosphere = false;
    // Set by applyDaylightWeather. Uses a fixed gradient basis, a world-space
    // cloud layer and live linear radiances instead of rebaking the sky per tick.
    bool dynamicDaylight = false;
};

enum class RenderMeshLayer : std::uint8_t {
    World,
    ViewModel
};

struct RenderBox3D final {
    math::Vec3 center{};
    math::Vec3 halfExtents{0.5F, 0.5F, 0.5F};
    std::array<float, 4> color{0.72F, 0.82F, 0.86F, 1.0F};
    bool castsShadow = true;
    bool receivesShadow = true;
    bool receivesLocalIrradiance = true;
};

struct RenderLine3D final {
    math::Vec3 start{};
    math::Vec3 end{};
    std::array<float, 4> color{0.80F, 0.95F, 1.0F, 1.0F};
};

#define NOVACORE_RENDER_HAS_SURFACE_PROFILE 1
// Optional response for opaque world materials. Select only on draws whose
// primitives share a substrate. Water, panoramas and camera models ignore it.
#define NOVACORE_RENDER_HAS_TERRAIN_LAYERS 1
enum class RenderSurfaceProfile : std::uint8_t {
    Standard, Terrain, ThinFoliage,
    Meadow, GravelPath, ForestFloor, Shingle, WeatheredStone
};

// Boundaries common to all the ground draws in one world. Axis-aligned
// paths form a union, so crossing paths have no internal seam. Units in m.
struct RenderTerrainContacts final {
    std::array<std::array<float, 4>, 8> paths{}; // centre XZ, half width/depth
    std::array<float, 4> bank{}; // centre XZ, lake radii, zero when absent
    std::uint32_t pathCount{};
    float meadowHeight{};
    bool hasMeadow{};
    bool enabled{};
};

struct RenderMesh3D final {
    MeshResourceHandle mesh{};
    std::string assetId;
    math::Vec3 position{};
    math::Vec3 scale{1.0F, 1.0F, 1.0F};
    float yawDegrees = 0.0F;
    float pitchDegrees = 0.0F;
    float rollDegrees = 0.0F;
    std::array<float, 4> color{0.70F, 0.78F, 0.80F, 1.0F};
    RenderMaterialFallback material{};
    RenderMaterialBinding materialBinding{};
    RenderMeshLayer layer = RenderMeshLayer::World;
    // Explicit flags also apply to camera-attached geometry in the World layer.
    bool castsShadow = true;
    bool receivesShadow = true;
    bool skyPanorama = false; // Camera-centred backdrop with fixed horizon and animated upper sky.
#define NOVACORE_RENDER_HAS_GEOMETRY_LODS 1
    float geometryLodHeightMeters = 0.0F; // Nominal model height including instance scale. Zero keeps full detail.
    bool geometryLodFromBounds = false; // Use imported static bounds when no nominal height is supplied.
#define NOVACORE_RENDER_HAS_SURFACE_RIPPLES 1
    // Experimental, visual only. A nonnegative presentation clock animates
    // the normals of upward-facing opaque PBR world surfaces in world XZ.
    // Negative or nonfinite values disable it. Geometry and bounds are unchanged.
    float surfaceRippleSeconds = -1.0F;
#define NOVACORE_RENDER_HAS_SURFACE_WEATHER 1
    // Accumulated exposure of this outdoor draw, independent of the camera.
    // 0..1. Leave sheltered, indoor, character and other dry draws at zero.
    // Water takes precedence. Neither value changes gameplay or bounds.
    float surfaceWetness = 0.0F;
    float surfaceSnow = 0.0F;
    RenderSurfaceProfile surfaceProfile = RenderSurfaceProfile::Standard;
#define NOVACORE_RENDER_HAS_PLANAR_WATER 1
    // Optical depth to the diffuse bed represented by this opaque water
    // material. Zero disables focusing. Ignored unless ripples are enabled.
    float waterDepthMeters = 0.0F;
    // Independent of projection and shadowing. Camera attachments can use
    // world depth while retaining the same ambient response as the viewmodel.
    bool receivesLocalIrradiance = true;
};

struct RenderContactShadow3D final {
    math::Vec3 casterPosition{};
    float receiverHeight = 0.012F;
    math::Vec2 radius{0.45F, 0.32F};
    float casterHeight = 0.0F;
    float opacity = 1.0F;
    float softness = 1.0F;
};

struct RenderLightImpulse3D final {
    math::Vec3 center{};
    math::Vec2 halfExtents{}; // Metres, facing the camera.
    std::array<float, 4> emission{}; // RGB tint and additive intensity.
    RenderMeshLayer layer = RenderMeshLayer::World;
};

#define NOVACORE_RENDER_HAS_SHADOW_CASCADES 1
#define NOVACORE_RENDER_HAS_NATIVE_RECONSTRUCTION 1
#define NOVACORE_RENDER_HAS_RAY_CONTACTS 1
struct RenderDirectionalShadows final {
    // Opt in only after the consuming scene's GPU/visual validation.
    bool enabled = false;
    std::uint32_t resolution = 1024; // 256, 512, 1024 or 2048
    float distance = 35.0F; // Camera-centred receiver sphere, 1..150 metres.
    float depthBias = 0.0007F; // Normalized light depth, 0..0.05.
    float normalBias = 0.002F; // Additional slope-dependent depth bias, 0..0.05.
    // 1 retains the original full-distance map. 2 adds a stabilized near map.
    std::uint32_t cascades = 1;
    bool stableFiltering = false;
};

#define NOVACORE_RENDER_HAS_DEBUG_VIEW 1
#define NOVACORE_RENDER_HAS_PBR_INSPECTION 1
// Roughness, Metallic and Occlusion show display-encoded grayscale before lighting and post-processing.
// Without maps, meshes use their scalar factors. Boxes are rough, nonmetallic and unoccluded.
enum class RenderDebugView : std::uint8_t {
    Lit = 0, WorldNormals = 1, BaseColor = 2,
    Roughness = 3, // Perceptual roughness after normal variance, minimum 0.04.
    Metallic = 4,  // Metallic factor times map blue.
    Occlusion = 5  // Ambient visibility after occlusion strength, white means unoccluded.
};

#define NOVACORE_RENDER_HAS_GRASS_MOTION 1
// The optional second UV pair carries (grassHeightTag, root-to-tip weight)
// for grass with a ground-level origin. Unmarked meshes remain rigid.
struct RenderGrassMotion final {
    static constexpr float grassHeightTag = -8192.F;
    struct Contact {
        math::Vec3 feet{};
        math::Vec3 trail{}; // lagged foot point, never extrapolated
        float radius = 0;
        float pressure = 0;
    };
    math::Vec2 wind{}; // horizontal tip offset per metre of blade height
    float seconds = 0;
    std::uint32_t count = 0;
    std::array<Contact, 8> contacts{};
};

#define NOVACORE_RENDER_HAS_LOCAL_IRRADIANCE 1
struct RenderFrameInfo final {
    std::array<float, 4> clearColor{0.03F, 0.04F, 0.06F, 1.0F};
    RenderSky sky{};
    RenderCamera3D camera3D{};
    RenderWorldLighting lighting{};
    std::vector<RenderContactShadow3D> contactShadows;
    std::vector<RenderBox3D> worldBoxes;
    std::vector<RenderLine3D> worldLines;
    std::vector<RenderMesh3D> worldMeshes;
    std::vector<DebugRect> debugRects;
    std::vector<DebugLine> debugLines;
    std::vector<DebugText> debugTexts;
    UiDrawData ui;
    RenderDirectionalShadows directionalShadows{};
    bool materialTexturesEnabled = false;
    bool skyEnvironmentReflectionsEnabled = false; // requires materialTexturesEnabled and a valid active sky
    bool worldMeshFrustumCulling = true;
    bool worldMeshRangeCulling = true;
    bool gpuTimingEnabled = false;
    // Offline reference cameras can finish a newly requested sky bake before
    // capture. Gameplay keeps the asynchronous worker and its fallback.
    bool waitForSkyEnvironment = false;
    // Optional highlight bloom on SDR world output, composited before HUD.
    float bloomStrength = 0.0F;
    float bloomThreshold = 0.7F;
    std::vector<RenderLightImpulse3D> lightImpulses;
    bool cpuTimingEnabled = false;
    RenderDebugView debugView = RenderDebugView::Lit;
    bool worldBoxFrustumCulling = true; // Color pass only; shadow casters use their light volume.
    RenderAntiAliasing antiAliasing = RenderAntiAliasing::Off; // World only, before bloom and HUD.
    // Optional visual placements in submission priority order. Vulkan draws at most 32 placements and
    // 1024 billboard instances per frame. An empty list skips the pass.
    std::vector<RenderAtmosphericEffect> atmosphericEffects;
    // Optional short-range screen-space occlusion of the opaque world.
    // Fraction of the SDR signal available for contact shading, before overlays.
    float gtaoStrength = 0.0F;
    bool gpuDrivenWorldBoxes = false;
    // Screen-space lighting and accumulation operate on opaque linear HDR only.
    bool temporalResolve = false;
#define NOVACORE_RENDER_HAS_DETAIL_RECOVERY 1
    // Scene-only detail after temporal accumulation, before filmic output.
    float detailRecovery = 0.0F;
#define NOVACORE_RENDER_HAS_SUN_CONTACTS 1
    // Opaque HDR sun contacts. 0 off, 1 low, 2 high. Independent of overlay quads.
    std::uint32_t sunContactQuality = 0;
    bool resetTemporalHistory = false;
    float screenReflectionStrength = 0.0F;
    float indirectLightingStrength = 0.0F;
    // Retains direct drawing when indirect commands are unavailable.
    bool gpuDrivenMeshes = false;
    // Independently selectable refinements to the indirect mesh path.
    // Each leaves the original commands available on unsupported devices.
    bool gpuMeshMultiDraw = false;
    bool gpuMeshCompaction = false;
    bool gpuMeshHiZ = false;
    // Gaussian scene blur before overlays on readable Vulkan swapchains.
    // 0 disables the filter, 1 selects its full radius.
    float menuBackdropBlur = 0.0F;
    // Share one horizontal reflected view between visible water and nearby
    // coplanar pools. Requires the textured environment lighting path.
    bool planarReflectionsEnabled = false;
#define NOVACORE_RENDER_HAS_MESH_WATER_DEPTH 1
    // A rippled world mesh may reserve an otherwise unused TEXCOORD_1
    // for (vertical water column in metres, waterDepthTag) at every vertex.
    // Untagged surfaces retain their constant waterDepthMeters.
    static constexpr float waterDepthTag = -4096.F;
    bool meshWaterDepthEnabled = false;
    RenderTerrainContacts terrain{};
#define NOVACORE_RENDER_HAS_ADAPTIVE_HDR 1
    // HDR world only. With both off the original resolve remains unchanged.
    bool adaptiveExposure = false;
    bool multiscaleBloom = false;
    bool resetExposure = false;
    std::uint64_t exposureScene = 0;
    bool localIrradianceEnabled = false;
    std::shared_ptr<const LocalIrradianceField> localIrradiance;
    RenderGrassMotion grassMotion{};
    // Explicit, per-world selections. Preserve previous rendering for other consumers.
    bool nativeReconstruction = false;
    bool enhancedMaterialLighting = false;
    // Requires an HDR world and active sun contacts. 1 uses inline queries,
    // 2 shows the raw visibility mask. Default and unsupported paths stay raster.
    std::uint32_t rayContactMode = 0;
};

[[nodiscard]] inline bool localIrradianceRequested(const RenderFrameInfo& frame) noexcept {
    return frame.localIrradianceEnabled && localIrradianceAllowed() && frame.localIrradiance &&
           validLocalIrradiance(*frame.localIrradiance);
}

class Renderer final {
public:
    Renderer();
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    bool create(platform::Window& window, const RendererCreateInfo& info);
    [[nodiscard]] MeshResourceHandle registerMeshResource(
        std::string assetId,
        const assets::GltfMeshData& meshData,
        MeshResourceUsage usage = MeshResourceUsage::Static);
    // Retains the caller's immutable mesh for deferred upload and backend recreation.
    [[nodiscard]] MeshResourceHandle registerSharedStaticMesh(
        std::string assetId, const std::shared_ptr<const assets::GltfMeshData>& meshData);
    // Multiple actors may share a bind mesh. Each handle owns its animated output.
    [[nodiscard]] MeshResourceHandle registerSharedMeshResource(
        std::string assetId, const std::shared_ptr<const assets::GltfMeshData>& meshData, MeshResourceUsage usage);
    [[nodiscard]] bool updateMeshResourceVertices(
        MeshResourceHandle handle,
        const assets::GltfMeshData& meshData);
#define NOVACORE_RENDER_HAS_GPU_SKINNING 1
    [[nodiscard]] bool supportsGpuSkinning() const;
    // The registered dynamic resource must contain its original bind geometry.
    // Palette entries are mesh-space pose multiplied by inverse bind matrices.
    // False leaves the active pose unchanged and allows a CPU vertex update instead.
    [[nodiscard]] bool updateSkinnedMeshResource(MeshResourceHandle handle, std::size_t skinIndex,
        std::span<const animation::Mat4> palette);
    void releaseMeshResource(MeshResourceHandle handle);
    [[nodiscard]] MeshResourceHandle findMeshResource(std::string_view assetId) const;
    // Read-only CPU snapshot of a live static mesh; no geometry copy.
    // A released/stale handle or dynamic resource returns an empty pointer.
    [[nodiscard]] std::shared_ptr<const assets::GltfMeshData> staticMeshData(MeshResourceHandle handle) const;
    // A live upload failure for this exact handle generation, excluding retired scenes.
    [[nodiscard]] bool meshUploadFailed(MeshResourceHandle handle) const;
    [[nodiscard]] MeshResourceStats meshResourceStats() const;
    [[nodiscard]] RenderBackendFrameStats backendFrameStats() const;
    void beginFrame(const RenderFrameInfo& info);
    void endFrame();
    void shutdown();

    [[nodiscard]] std::string_view backendName() const;
    [[nodiscard]] std::string_view vulkanSummary() const;
    [[nodiscard]] bool vulkanRuntimeAvailable() const;
    [[nodiscard]] bool isReady() const;

private:
    [[nodiscard]] MeshResourceHandle queueRegisteredMesh(MeshResourceHandle handle);
    bool ready_ = false;
    bool vulkanCapable_ = false;
    VulkanRuntimeInfo vulkanRuntime_;
    std::string vulkanSummary_ = "not probed";
    std::unique_ptr<MeshResourceRegistry> meshResources_;
    std::unique_ptr<VulkanBackend> vulkanBackend_;
    void* sdlRenderer_ = nullptr;
    std::array<float, 4> clearColor_{0.03F, 0.04F, 0.06F, 1.0F};
};

} // namespace novacore::render

