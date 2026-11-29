#include "VulkanBackend.hpp"
#include "CameraMath.hpp"
#include "CameraCulling.hpp"
#include "DirectionalShadowMath.hpp"
#include "GeometryLod.hpp"
#include "GpuMeshResidency.hpp"
#include "GpuSkinningData.hpp"
#include "MeshBounds.hpp"
#include "DynamicMeshUpdates.hpp"
#include "MeshLighting.hpp"
#include "SpatialIndexRanges.hpp"
#include "SwapchainPresentSemaphores.hpp"
#include "VulkanDirectionalShadowMap.hpp"
#include "VulkanMaterialTextures.hpp"
#include "VulkanUiRenderer.hpp"

#include "novacore/core/Log.hpp"
#include "novacore/render/Renderer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cctype>
#include <cstdio>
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
#include "VulkanGpuTimers.hpp"
#include "VulkanFrameCapture.hpp"
#include "VulkanPresentTiming.hpp"
#include "VulkanBloom.hpp"
#include "VulkanMeshBindings.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <chrono>
#include <cstring>
#endif

#ifndef NOVACORE_SHADER_BINARY_DIR
#define NOVACORE_SHADER_BINARY_DIR ""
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

[[nodiscard]] std::string vkResultName(VkResult result) {
    switch (result) {
    case VK_SUCCESS: return "VK_SUCCESS";
    case VK_NOT_READY: return "VK_NOT_READY";
    case VK_TIMEOUT: return "VK_TIMEOUT";
    case VK_EVENT_SET: return "VK_EVENT_SET";
    case VK_EVENT_RESET: return "VK_EVENT_RESET";
    case VK_INCOMPLETE: return "VK_INCOMPLETE";
    case VK_ERROR_OUT_OF_HOST_MEMORY: return "VK_ERROR_OUT_OF_HOST_MEMORY";
    case VK_ERROR_OUT_OF_DEVICE_MEMORY: return "VK_ERROR_OUT_OF_DEVICE_MEMORY";
    case VK_ERROR_INITIALIZATION_FAILED: return "VK_ERROR_INITIALIZATION_FAILED";
    case VK_ERROR_DEVICE_LOST: return "VK_ERROR_DEVICE_LOST";
    case VK_ERROR_MEMORY_MAP_FAILED: return "VK_ERROR_MEMORY_MAP_FAILED";
    case VK_ERROR_LAYER_NOT_PRESENT: return "VK_ERROR_LAYER_NOT_PRESENT";
    case VK_ERROR_EXTENSION_NOT_PRESENT: return "VK_ERROR_EXTENSION_NOT_PRESENT";
    case VK_ERROR_FEATURE_NOT_PRESENT: return "VK_ERROR_FEATURE_NOT_PRESENT";
    case VK_ERROR_INCOMPATIBLE_DRIVER: return "VK_ERROR_INCOMPATIBLE_DRIVER";
    case VK_ERROR_TOO_MANY_OBJECTS: return "VK_ERROR_TOO_MANY_OBJECTS";
    case VK_ERROR_FORMAT_NOT_SUPPORTED: return "VK_ERROR_FORMAT_NOT_SUPPORTED";
    case VK_ERROR_FRAGMENTED_POOL: return "VK_ERROR_FRAGMENTED_POOL";
    case VK_ERROR_SURFACE_LOST_KHR: return "VK_ERROR_SURFACE_LOST_KHR";
    case VK_ERROR_NATIVE_WINDOW_IN_USE_KHR: return "VK_ERROR_NATIVE_WINDOW_IN_USE_KHR";
    case VK_SUBOPTIMAL_KHR: return "VK_SUBOPTIMAL_KHR";
    case VK_ERROR_OUT_OF_DATE_KHR: return "VK_ERROR_OUT_OF_DATE_KHR";
    default: return "VkResult(" + std::to_string(static_cast<int>(result)) + ")";
    }
}

[[nodiscard]] bool vkOk(VkResult result, std::string_view label) {
    if (result == VK_SUCCESS) {
        return true;
    }
    core::logWarning("render", std::string(label) + " failed: " + vkResultName(result));
    return false;
}

[[nodiscard]] bool hasInstanceExtension(std::string_view name) {
    std::uint32_t extensionCount = 0;
    if (vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr) != VK_SUCCESS || extensionCount == 0) {
        return false;
    }

    std::vector<VkExtensionProperties> extensions(extensionCount);
    if (vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data()) != VK_SUCCESS) {
        return false;
    }

    return std::ranges::any_of(
        extensions,
        [name](const VkExtensionProperties& extension) {
            return name == extension.extensionName;
        });
}

template <typename Handle>
[[nodiscard]] std::uint64_t vulkanObjectHandle(Handle handle) {
    if constexpr (std::is_pointer_v<Handle>) {
        return reinterpret_cast<std::uint64_t>(handle);
    } else {
        return static_cast<std::uint64_t>(handle);
    }
}

[[nodiscard]] std::string deviceTypeName(VkPhysicalDeviceType type) {
    switch (type) {
    case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: return "integrated";
    case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: return "discrete";
    case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: return "virtual";
    case VK_PHYSICAL_DEVICE_TYPE_CPU: return "cpu";
    default: return "other";
    }
}

[[nodiscard]] std::vector<char> readBinaryFile(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::ate | std::ios::binary);
    if (!file) {
        core::logWarning("render", "Failed to open shader binary: " + path.generic_string());
        return {};
    }

    const auto size = static_cast<std::size_t>(file.tellg());
    if (size == 0) {
        core::logWarning("render", "Shader binary is empty: " + path.generic_string());
        return {};
    }

    std::vector<char> buffer(size);
    file.seekg(0);
    file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
    return buffer;
}

using detail::Mat4;
using detail::identity;
using detail::multiply;

struct SkyPushConstants final {
    std::array<float, 4> zenithColor{};
    std::array<float, 4> horizonColor{};
    std::array<float, 4> groundColor{};
    std::array<float, 4> parameters{};
    std::array<float, 4> sunDirectionSize{};
    std::array<float, 4> rayForwardHaze{};
    std::array<float, 4> rayRightCloud{};
    std::array<float, 4> rayDown{};
};

struct TranslucentQuadPushConstants final {
    std::array<float, 16> viewProjection{};
    std::array<float, 4> centerSoftness{}; // Negative softness selects additive emission.
    std::array<float, 4> right{};
    std::array<float, 4> up{};
    std::array<float, 4> color{};
};

struct WorldBoxPushConstants final {
    std::array<float, 16> viewProjection{};
    std::array<float, 4> center{};
    std::array<float, 4> halfExtents{};
    std::array<float, 4> color{};
    std::array<float, 4> lightDirectionAmbient{};
};

struct WorldMeshPushConstants final {
    std::array<float, 16> worldViewProjection{};
    std::array<float, 4> color{};
    std::array<float, 4> normalRotation{};
    std::array<float, 3> inverseScale{};
    std::uint32_t sunDirection = 0;
    std::array<std::uint32_t, 4> lightingMaterial{};
};

struct WorldLinePushConstants final {
    std::array<float, 16> viewProjection{};
    std::array<float, 4> start{};
    std::array<float, 4> end{};
    std::array<float, 4> color{};
};

struct UiPushConstants final {
    std::array<float, 2> viewport{};
    std::array<std::uint32_t, 2> glyphRows{};
    std::array<float, 4> rectOrLine{};
    std::array<float, 4> color{};
};

struct VulkanMeshVertex final {
    float position[3]{};
    float normal[3]{0.0F, 1.0F, 0.0F};
    float texcoord[2]{};
    float texcoord1[2]{};
};
static_assert(sizeof(VulkanMeshVertex) == detail::kSkinningVertexFloats * sizeof(float));

static_assert(sizeof(SkyPushConstants) <= 128, "Sky push constants must stay under the Vulkan minimum limit");
static_assert(sizeof(TranslucentQuadPushConstants) == 128);
static_assert(sizeof(WorldBoxPushConstants) <= 128, "World box push constants must stay under the Vulkan minimum limit");
static_assert(sizeof(WorldMeshPushConstants) <= 128, "World mesh push constants must stay under the Vulkan minimum limit");
static_assert(offsetof(WorldMeshPushConstants, normalRotation) == 80);
static_assert(offsetof(WorldMeshPushConstants, inverseScale) == 96);
static_assert(offsetof(WorldMeshPushConstants, sunDirection) == 108);
static_assert(offsetof(WorldMeshPushConstants, lightingMaterial) == 112);
static_assert(sizeof(WorldLinePushConstants) <= 128, "World line push constants must stay under the Vulkan minimum limit");
static_assert(sizeof(UiPushConstants) <= 128, "UI push constants must stay under the Vulkan minimum limit");
static_assert(offsetof(UiPushConstants, glyphRows) == 8 && offsetof(UiPushConstants, rectOrLine) == 16);

[[nodiscard]] std::array<std::uint8_t, 7> glyphRows(char raw) {
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(raw)));
    switch (c) {
    case 'A': return {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    case 'B': return {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    case 'C': return {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    case 'D': return {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    case 'E': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    case 'F': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    case 'G': return {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F};
    case 'H': return {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    case 'I': return {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    case 'J': return {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
    case 'K': return {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11};
    case 'L': return {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
    case 'M': return {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
    case 'N': return {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    case 'O': return {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    case 'P': return {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
    case 'Q': return {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D};
    case 'R': return {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
    case 'S': return {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
    case 'T': return {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    case 'U': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    case 'V': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04};
    case 'W': return {0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A};
    case 'X': return {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11};
    case 'Y': return {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04};
    case 'Z': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F};
    case '0': return {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
    case '1': return {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    case '2': return {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F};
    case '3': return {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    case '4': return {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
    case '5': return {0x1F, 0x10, 0x10, 0x1E, 0x01, 0x01, 0x1E};
    case '6': return {0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E};
    case '7': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08};
    case '8': return {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E};
    case '9': return {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E};
    case ':': return {0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00};
    case '.': return {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    case '-': return {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    case '/': return {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    case '>': return {0x10, 0x08, 0x04, 0x02, 0x04, 0x08, 0x10};
    case '<': return {0x01, 0x02, 0x04, 0x08, 0x04, 0x02, 0x01};
    case '+': return {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00};
    case '%': return {0x18, 0x19, 0x02, 0x04, 0x08, 0x13, 0x03};
    case '_': return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F};
    default: return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    }
}

[[nodiscard]] float degreesToRadians(float degrees) {
    constexpr float kPi = 3.14159265358979323846F;
    return degrees * (kPi / 180.0F);
}

[[nodiscard]] novacore::math::Vec3 normalized(novacore::math::Vec3 value) {
    const float lengthSquared = value.lengthSquared();
    if (lengthSquared <= 0.000001F) {
        return novacore::math::Vec3{0.0F, 0.0F, 1.0F};
    }
    const float invLength = 1.0F / std::sqrt(lengthSquared);
    return novacore::math::Vec3{value.x * invLength, value.y * invLength, value.z * invLength};
}

[[nodiscard]] std::array<float, 4> packedLighting(const RenderWorldLighting& lighting) {
    const auto direction = normalized(lighting.sunDirection);
    return {
        direction.x,
        direction.y,
        direction.z,
        std::clamp(lighting.ambientIntensity, 0.02F, 0.95F),
    };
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

[[nodiscard]] Mat4 translation(novacore::math::Vec3 value) {
    Mat4 result = identity();
    result.at(0, 3) = value.x;
    result.at(1, 3) = value.y;
    result.at(2, 3) = value.z;
    return result;
}

[[nodiscard]] Mat4 scale(novacore::math::Vec3 value) {
    Mat4 result{};
    result.at(0, 0) = value.x;
    result.at(1, 1) = value.y;
    result.at(2, 2) = value.z;
    result.at(3, 3) = 1.0F;
    return result;
}

[[nodiscard]] Mat4 rotationY(float yawDegrees) {
    const float yaw = degreesToRadians(yawDegrees);
    const float s = std::sin(yaw);
    const float c = std::cos(yaw);

    Mat4 result = identity();
    result.at(0, 0) = c;
    result.at(0, 2) = s;
    result.at(2, 0) = -s;
    result.at(2, 2) = c;
    return result;
}

[[nodiscard]] Mat4 rotationX(float pitchDegrees) {
    const float pitch = degreesToRadians(pitchDegrees);
    const float s = std::sin(pitch);
    const float c = std::cos(pitch);

    Mat4 result = identity();
    result.at(1, 1) = c;
    result.at(1, 2) = -s;
    result.at(2, 1) = s;
    result.at(2, 2) = c;
    return result;
}

[[nodiscard]] Mat4 rotationZ(float rollDegrees) {
    const float roll = degreesToRadians(rollDegrees);
    const float s = std::sin(roll);
    const float c = std::cos(roll);

    Mat4 result = identity();
    result.at(0, 0) = c;
    result.at(0, 1) = -s;
    result.at(1, 0) = s;
    result.at(1, 1) = c;
    return result;
}

[[nodiscard]] Mat4 meshRotation(const RenderMesh3D& mesh) {
    return multiply(
        rotationY(mesh.yawDegrees),
        multiply(rotationX(mesh.pitchDegrees), rotationZ(mesh.rollDegrees)));
}

[[nodiscard]] Mat4 modelMatrixForMesh(const RenderMesh3D& mesh) {
    return multiply(translation(mesh.position), multiply(meshRotation(mesh), scale(mesh.scale)));
}

[[nodiscard]] Mat4 viewProjectionForCamera(const RenderCamera3D& camera, VkExtent2D extent) {
    return detail::cameraViewProjection(camera, extent.width, extent.height);
}

[[nodiscard]] detail::GeometryLod geometryLodForMesh(const RenderMesh3D& mesh, const RenderCamera3D& camera,
                                                     VkExtent2D extent, bool shadow, float& pixelsAtOneMeter) {
    if (!(mesh.geometryLodHeightMeters > 0.0F)) return detail::GeometryLod::Full;
    if (pixelsAtOneMeter == 0.0F) {
        const auto projection = detail::cameraProjection(camera, extent.width, extent.height);
        pixelsAtOneMeter = static_cast<float>(extent.height) / (2.0F * projection.verticalRayScale);
    }
    const auto center = mesh.position + math::Vec3{0.0F, mesh.geometryLodHeightMeters * 0.5F, 0.0F};
    return detail::geometryLodForCoverage(center - camera.position, mesh.geometryLodHeightMeters,
                                          pixelsAtOneMeter, shadow);
}

[[nodiscard]] WorldBoxPushConstants pushConstantsForBox(
    const Mat4& viewProjection,
    const RenderBox3D& box,
    const RenderWorldLighting& lighting) {
    return WorldBoxPushConstants{
        viewProjection.value,
        {box.center.x, box.center.y, box.center.z, 0.0F},
        {
            std::max(0.001F, box.halfExtents.x),
            std::max(0.001F, box.halfExtents.y),
            std::max(0.001F, box.halfExtents.z),
            0.0F,
        },
        box.color,
        packedLighting(lighting),
    };
}

[[nodiscard]] SkyPushConstants pushConstantsForSky(
    const RenderSky& sky,
    const RenderCamera3D& camera,
    const RenderWorldLighting& lighting,
    VkExtent2D extent) {
    const auto sun = normalized(lighting.sunDirection);
    const auto rays = detail::skyRayBasis(camera, extent.width, extent.height);
    return SkyPushConstants{
        sky.zenithColor,
        sky.horizonColor,
        sky.groundColor,
        {
            std::clamp(sky.horizonHeight, 0.05F, 0.95F),
            std::clamp(sky.gradientPower, 0.20F, 5.0F),
            std::clamp(sky.exposure, 0.0F, 4.0F),
            std::clamp(sky.sunIntensity, 0.0F, 8.0F),
        },
        {
            sun.x,
            sun.y,
            sun.z,
            degreesToRadians(std::clamp(sky.sunAngularRadiusDegrees, 0.05F, 12.0F)),
        },
        {rays.forward.x, rays.forward.y, rays.forward.z, std::clamp(sky.hazeStrength, 0.0F, 1.0F)},
        {rays.right.x, rays.right.y, rays.right.z, std::clamp(sky.cloudStrength, 0.0F, 1.0F)},
        {rays.down.x, rays.down.y, rays.down.z, 0.0F},
    };
}

[[nodiscard]] TranslucentQuadPushConstants pushConstantsForContactShadow(
    const Mat4& viewProjection,
    const RenderContactShadow3D& shadow,
    const RenderWorldLighting& lighting) {
    const auto sun = normalized(lighting.sunDirection);
    const float projectionDistance = std::max(shadow.casterHeight, 0.0F) / std::max(sun.y, 0.12F);
    return TranslucentQuadPushConstants{
        viewProjection.value,
        {
            shadow.casterPosition.x - sun.x * projectionDistance,
            shadow.receiverHeight,
            shadow.casterPosition.z - sun.z * projectionDistance,
            std::clamp(shadow.softness * lighting.contactShadowSoftness, 0.05F, 1.0F),
        },
        {std::max(shadow.radius.x, 0.02F), 0.0F, 0.0F, 0.0F},
        {0.0F, 0.0F, std::max(shadow.radius.y, 0.02F), 0.0F},
        {
            0.008F, 0.012F, 0.016F,
            std::clamp(shadow.opacity * lighting.contactShadowOpacity, 0.0F, 1.0F),
        },
    };
}

[[nodiscard]] WorldMeshPushConstants pushConstantsForMesh(
    const Mat4& worldViewProjection,
    const RenderMesh3D& mesh,
    const detail::MeshNormalTransform& normalTransform,
    const RenderWorldLighting& lighting,
    std::array<float, 4> color,
    const assets::GltfMaterialData* gltfMaterial) {
    const auto response = packedMaterialResponse(lighting, mesh.material, gltfMaterial);
    return WorldMeshPushConstants{
        worldViewProjection.value,
        color,
        normalTransform.rotation,
        normalTransform.inverseScale,
        detail::packLightDirection(lighting.sunDirection),
        {
            detail::packLightDirection(lighting.fillDirection),
            detail::packUnitPair(
                std::clamp(lighting.ambientIntensity, 0.02F, 0.95F),
                std::clamp(lighting.fillIntensity, 0.0F, 1.0F)),
            detail::packUnitPair(response[0], response[1]),
            detail::packUnitPair(response[2], response[3]),
        },
    };
}

[[nodiscard]] WorldLinePushConstants pushConstantsForLine(const Mat4& viewProjection, const RenderLine3D& line) {
    return WorldLinePushConstants{
        viewProjection.value,
        {line.start.x, line.start.y, line.start.z, 0.0F},
        {line.end.x, line.end.y, line.end.z, 0.0F},
        line.color,
    };
}

struct QueueFamilySelection final {
    std::optional<std::uint32_t> graphics;
    std::optional<std::uint32_t> present;

    [[nodiscard]] bool complete() const {
        return graphics.has_value() && present.has_value();
    }
};

struct SwapchainSupport final {
    VkSurfaceCapabilitiesKHR capabilities{};
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;

    [[nodiscard]] bool usable() const {
        return !formats.empty() && !presentModes.empty();
    }
};

struct GpuBuffer final {
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize size = 0;
    VkDeviceSize allocationBytes = 0;
    void* persistentMapping = nullptr;
};

using detail::GpuMeshState;

struct SharedGpuBindStream final {
    GpuBuffer buffer;
    std::size_t requiredJoints = 0;
    // Retain the owning immutable mesh so its primitive address cannot be recycled.
    std::shared_ptr<const assets::GltfPrimitiveData> source;
};

struct GpuSkinningPrimitive final {
    std::shared_ptr<const SharedGpuBindStream> bindStream;
    std::array<GpuBuffer, kMaxFramesInFlight> outputVertices{};
    std::array<VkDescriptorSet, kMaxFramesInFlight> descriptors{};
    std::uint32_t vertexCount = 0;
};

struct GpuSkinningAsset final {
    std::vector<GpuSkinningPrimitive> primitives;
    std::array<GpuBuffer, kMaxFramesInFlight> paletteBuffers{};
    std::array<bool, kMaxFramesInFlight> computedSlots{};
    VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
    std::vector<animation::Mat4> palette;
    VkDeviceSize allocationBytes = 0;
    std::size_t skinIndex = 0;
    std::size_t requiredJointCount = 0;
    std::uint32_t pendingSlots = 0;
};

struct MeshIndexDraw final {
    VkBuffer buffer = VK_NULL_HANDLE;
    std::uint32_t count = 0;
};

struct SharedGpuIndexLods final {
    std::array<GpuBuffer, 2> buffers{};
    std::array<std::uint32_t, 2> counts{};
    std::size_t baseIndexCount = 0;
    std::size_t vertexCount = 0;
};

struct GpuMeshPrimitive final {
    std::array<GpuBuffer, kMaxFramesInFlight> vertexBuffers{};
    std::array<detail::MeshBounds, kMaxFramesInFlight> bounds{};
    std::vector<detail::BoundedMeshIndexRange> spatialIndexRanges;
    GpuBuffer indexBuffer{};
    std::shared_ptr<const SharedGpuIndexLods> sharedIndexLods;
    std::size_t vertexCount = 0;
    std::uint32_t indexCount = 0;
    int materialIndex = -1;
    bool dynamicVertices = false;
    std::vector<math::Vec2> texcoords;
    std::vector<math::Vec2> texcoords1;

    [[nodiscard]] MeshIndexDraw drawIndices(detail::GeometryLod requested) const {
        auto tier = static_cast<std::size_t>(requested);
        if (sharedIndexLods) {
            while (tier > 0 && !sharedIndexLods->counts[tier - 1]) --tier;
            if (tier > 0) return {sharedIndexLods->buffers[tier - 1].buffer, sharedIndexLods->counts[tier - 1]};
        }
        return {indexBuffer.buffer, indexCount};
    }
};

struct GpuMeshAsset final {
    MeshResourceHandle handle{};
    std::string assetId;
    std::vector<GpuMeshPrimitive> primitives;
    std::array<detail::CameraBounds, kMaxFramesInFlight> cameraBounds{};
    std::vector<assets::GltfMaterialData> materials;
    std::shared_ptr<const assets::GltfMeshData> textureSource;
    std::shared_ptr<VulkanMaterialTextures::Asset> materialTextures;
    std::unique_ptr<GpuSkinningAsset> skinning;
    bool gpuSkinningRejected = false;
    bool attemptedMaterialUpload = false;
    bool hasSpatialIndexRanges = false;
    std::size_t vertexCount = 0;
    std::size_t indexCount = 0;
    MeshResourceUsage usage = MeshResourceUsage::Static;
    GpuMeshState state = GpuMeshState::PendingUpload;
    std::uint64_t lastTouchedFrame = 0;

    [[nodiscard]] bool hasGpuPose(std::size_t slot) const {
        return skinning && skinning->computedSlots[slot];
    }

    [[nodiscard]] bool hasGpuPrimitive(std::size_t primitive, std::size_t slot) const {
        return hasGpuPose(slot) && skinning->primitives[primitive].vertexCount != 0;
    }

    [[nodiscard]] const GpuBuffer& drawVertices(std::size_t primitive, std::size_t slot) const {
        if (hasGpuPrimitive(primitive, slot)) return skinning->primitives[primitive].outputVertices[slot];
        const auto& source = primitives[primitive];
        return source.vertexBuffers[source.dynamicVertices ? slot : 0U];
    }

    [[nodiscard]] detail::GpuMeshShape shape() const noexcept {
        return {primitives.size(), vertexCount, indexCount, usage == MeshResourceUsage::DynamicVertices};
    }

    void refreshCameraBounds(std::size_t slot) {
        detail::MeshBounds combined{};
        for (const auto& primitive : primitives) {
            const auto& box = primitive.bounds[slot];
            if (!box.valid) {
                cameraBounds[slot] = {};
                return;
            }
            combined.include(box.minimum);
            combined.include(box.maximum);
        }
        cameraBounds[slot] = detail::cameraBounds(combined);
    }
};

struct PendingMeshUpload final {
    MeshResourceView resource;
    std::uint64_t queuedFrame = 0;
};

using detail::PendingDynamicPrimitiveUpdate;
using detail::PendingDynamicMeshUpdate;

struct DeferredGpuMeshDestroy final {
    GpuMeshAsset asset;
    std::uint64_t retireAfterFrame = 0;
};

[[nodiscard]] std::uint64_t resourceKey(MeshResourceHandle handle) {
    return (static_cast<std::uint64_t>(handle.generation) << 32U) |
        static_cast<std::uint64_t>(handle.index);
}

[[nodiscard]] QueueFamilySelection findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface) {
    std::uint32_t familyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &familyCount, nullptr);
    std::vector<VkQueueFamilyProperties> families(familyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &familyCount, families.data());

    QueueFamilySelection selection{};
    for (std::uint32_t index = 0; index < familyCount; ++index) {
        if ((families[index].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0) {
            selection.graphics = index;
        }

        VkBool32 supportsPresent = VK_FALSE;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, index, surface, &supportsPresent);
        if (supportsPresent == VK_TRUE) {
            selection.present = index;
        }

        if (selection.complete()) {
            break;
        }
    }
    return selection;
}

[[nodiscard]] bool hasRequiredDeviceExtensions(VkPhysicalDevice device) {
    std::uint32_t extensionCount = 0;
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);
    std::vector<VkExtensionProperties> extensions(extensionCount);
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, extensions.data());

    for (const auto& extension : extensions) {
        if (std::strcmp(extension.extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0) {
            return true;
        }
    }
    return false;
}

[[nodiscard]] SwapchainSupport querySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface) {
    SwapchainSupport support{};
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &support.capabilities);

    std::uint32_t formatCount = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);
    support.formats.resize(formatCount);
    if (formatCount > 0) {
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, support.formats.data());
    }

    std::uint32_t presentModeCount = 0;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, nullptr);
    support.presentModes.resize(presentModeCount);
    if (presentModeCount > 0) {
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, support.presentModes.data());
    }
    return support;
}

[[nodiscard]] VkSurfaceFormatKHR chooseSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& formats) {
    for (const auto& format : formats) {
        if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            return format;
        }
    }

    for (const auto& format : formats) {
        if (format.format == VK_FORMAT_B8G8R8A8_UNORM && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            return format;
        }
    }

    return formats.front();
}

[[nodiscard]] VkPresentModeKHR choosePresentMode(const std::vector<VkPresentModeKHR>& modes, bool immediate) {
    const auto supports = [&](VkPresentModeKHR mode) {
        return std::ranges::find(modes, mode) != modes.end();
    };
    if (immediate && supports(VK_PRESENT_MODE_IMMEDIATE_KHR)) return VK_PRESENT_MODE_IMMEDIATE_KHR;
    return supports(VK_PRESENT_MODE_MAILBOX_KHR) ? VK_PRESENT_MODE_MAILBOX_KHR : VK_PRESENT_MODE_FIFO_KHR;
}

[[nodiscard]] const char* presentModeName(VkPresentModeKHR mode) {
    switch (mode) {
    case VK_PRESENT_MODE_IMMEDIATE_KHR: return "immediate";
    case VK_PRESENT_MODE_MAILBOX_KHR: return "mailbox";
    default: return "fifo";
    }
}

[[nodiscard]] VkExtent2D chooseExtent(const VkSurfaceCapabilitiesKHR& capabilities, int width, int height) {
    if (capabilities.currentExtent.width != std::numeric_limits<std::uint32_t>::max()) {
        VkExtent2D extent = capabilities.currentExtent;
        extent.width = std::max(1U, extent.width);
        extent.height = std::max(1U, extent.height);
        return extent;
    }

    VkExtent2D extent{
        static_cast<std::uint32_t>(std::max(1, width)),
        static_cast<std::uint32_t>(std::max(1, height)),
    };
    extent.width = std::clamp(extent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
    extent.height = std::clamp(extent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);
    return extent;
}

#endif

} // namespace

struct VulkanBackend::Impl final {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    VulkanUiRenderer uiRenderer;
    std::unique_ptr<detail::VulkanFrameCapture<kMaxFramesInFlight, GpuBuffer>> frameCapture;
    std::size_t lastUiGeometryDrawCount = 0;
    bool uiGeometryReady = false;
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    platform::Window* ownerWindow = nullptr;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    bool materialSamplerAnisotropyEnabled = false;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue graphicsQueue = VK_NULL_HANDLE;
    VkQueue presentQueue = VK_NULL_HANDLE;
    std::uint32_t graphicsFamily = 0;
    std::uint32_t presentFamily = 0;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkFormat swapchainFormat = VK_FORMAT_UNDEFINED;
    VkExtent2D swapchainExtent{};
    std::uint64_t checkedDrawableRevision = 0;
    std::vector<VkImage> swapchainImages;
    std::vector<VkImageView> swapchainImageViews;
    std::vector<VkImageLayout> imageLayouts;
    VkRenderPass renderPass = VK_NULL_HANDLE;
    VkFormat depthFormat = VK_FORMAT_D32_SFLOAT;
    VkImage depthImage = VK_NULL_HANDLE;
    VkDeviceMemory depthMemory = VK_NULL_HANDLE;
    VkImageView depthImageView = VK_NULL_HANDLE;
    std::vector<VkFramebuffer> framebuffers;
    VkPipelineLayout skyPipelineLayout = VK_NULL_HANDLE;
    VkPipeline skyPipeline = VK_NULL_HANDLE;
    VulkanBloom bloom;
    VkPipelineLayout bloomPipelineLayout = VK_NULL_HANDLE;
    VkPipeline bloomPipeline = VK_NULL_HANDLE;
    VkRenderPass overlayPass = VK_NULL_HANDLE;
    bool canReadSceneColor = false;
    bool triedBloom = false;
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
    bool materialTextureOwnerInitialized = false;
    bool materialTexturesPrepared = false;
    bool materialTexturesReady = false;
    bool attemptedMaterialPipelines = false;
    bool attemptedShadowMaterialPipelines = false;
    VkPipeline worldMeshTexturedPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldMeshTexturedPipelineLayout = VK_NULL_HANDLE;
    VkPipeline worldMeshTexturedShadowedPipeline = VK_NULL_HANDLE;
    VkPipelineLayout worldMeshTexturedShadowedPipelineLayout = VK_NULL_HANDLE;
    std::size_t lastMaterialTextureDrawCount = 0;
    std::size_t lastMaterialFallbackDrawCount = 0;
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
    detail::SwapchainPresentSemaphores<VkSemaphore> renderFinished;
    std::array<VkFence, kMaxFramesInFlight> inFlight{};
    detail::VulkanGpuTimers<kMaxFramesInFlight> gpuTimers;
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    detail::VulkanPresentTiming presentTiming;
#endif
    RenderCpuTimings cpuTimings{};
    std::uint64_t measuredCpuFrameCount = 0;
    VkDescriptorSetLayout skinningDescriptors = VK_NULL_HANDLE;
    VkPipelineLayout skinningLayout = VK_NULL_HANDLE;
    VkPipeline skinningPipeline = VK_NULL_HANDLE;
    bool triedSkinning = false;
    VkDeviceSize gpuSkinningBudgetBytes = 0;
    VkDeviceSize gpuSkinningResidentBytes = 0;
    std::uint32_t skinningMaxBufferRange = 0;
    std::uint32_t skinningMaxWorkgroups = 0;
    std::vector<MeshResourceHandle> pendingGpuSkinning;
    std::size_t lastGpuSkinningDispatchCount = 0;
    std::size_t lastGpuSkinnedVertexCount = 0;
    std::uint64_t gpuSkinningFallbackCount = 0;
    std::unordered_map<std::uint64_t, GpuMeshAsset> gpuMeshes;
    std::unordered_map<const assets::GltfPrimitiveData::IndexLods*, std::weak_ptr<const SharedGpuIndexLods>> gpuIndexLods;
    std::unordered_map<const assets::GltfPrimitiveData*, std::weak_ptr<const SharedGpuBindStream>> gpuBindStreams;
    detail::GpuMeshResidency gpuMeshResidency;
    std::vector<PendingMeshUpload> pendingMeshUploads;
    std::vector<PendingDynamicMeshUpdate> pendingDynamicMeshUpdates;
    std::vector<VulkanMeshVertex> dynamicVertexScratch;
    std::vector<DeferredGpuMeshDestroy> deferredMeshDestroys;
    std::uint64_t frameSerial = 0;
    std::uint32_t currentFrame = 0;
    std::uint32_t acquiredImageIndex = 0;
    std::uint64_t submittedFrameCount = 0;
    std::uint64_t skippedFrameCount = 0;
    std::uint64_t swapchainRecreateCount = 0;
    std::uint64_t swapchainExtentMismatchCount = 0;
    std::uint64_t debugObjectNameCount = 0;
    std::uint64_t debugRegionCount = 0;
    std::uint64_t pipelineCreateAttemptCount = 0;
    std::uint64_t pipelineCreateSuccessCount = 0;
    std::uint64_t pipelineCreateFailureCount = 0;
    std::uint64_t pipelineCreateSkippedCount = 0;
    std::uint64_t gpuUploadAttemptCount = 0;
    std::uint64_t gpuUploadSuccessCount = 0;
    std::uint64_t gpuUploadFailureCount = 0;
    std::uint64_t gpuUploadQueueProcessedCount = 0;
    std::uint64_t gpuUploadRetireCount = 0;
    std::uint64_t gpuUploadDestroyedCount = 0;
    std::uint64_t dynamicVertexUpdateAttemptCount = 0;
    std::uint64_t dynamicVertexUpdateSuccessCount = 0;
    std::uint64_t dynamicVertexUpdateFailureCount = 0;
    std::uint32_t requestedSwapchainWidth = 0;
    std::uint32_t requestedSwapchainHeight = 0;
    std::size_t lastSkyDrawCount = 0;
    std::size_t lastContactShadowCount = 0;
    std::size_t lastWorldBoxCount = 0;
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
    bool debugUtilsRequested = false;
    bool debugLabelsAvailable = false;
    PFN_vkSetDebugUtilsObjectNameEXT setDebugUtilsObjectName = nullptr;
    PFN_vkCmdBeginDebugUtilsLabelEXT cmdBeginDebugUtilsLabel = nullptr;
    PFN_vkCmdEndDebugUtilsLabelEXT cmdEndDebugUtilsLabel = nullptr;
#endif
    std::array<float, 4> clearColor{0.03F, 0.04F, 0.06F, 1.0F};
    std::string selectedDeviceName = "none";
    bool isReady = false;

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    void loadDebugUtils() {
        if (!debugUtilsRequested || device == VK_NULL_HANDLE) {
            return;
        }

        setDebugUtilsObjectName = reinterpret_cast<PFN_vkSetDebugUtilsObjectNameEXT>(
            vkGetDeviceProcAddr(device, "vkSetDebugUtilsObjectNameEXT"));
        cmdBeginDebugUtilsLabel = reinterpret_cast<PFN_vkCmdBeginDebugUtilsLabelEXT>(
            vkGetDeviceProcAddr(device, "vkCmdBeginDebugUtilsLabelEXT"));
        cmdEndDebugUtilsLabel = reinterpret_cast<PFN_vkCmdEndDebugUtilsLabelEXT>(
            vkGetDeviceProcAddr(device, "vkCmdEndDebugUtilsLabelEXT"));
        debugLabelsAvailable =
            setDebugUtilsObjectName != nullptr &&
            cmdBeginDebugUtilsLabel != nullptr &&
            cmdEndDebugUtilsLabel != nullptr;
        if (debugLabelsAvailable) {
            core::logInfo("render", "Vulkan debug labels available");
        }
    }

    void setObjectName(std::uint64_t handle, VkObjectType type, std::string_view name) {
        if (!debugLabelsAvailable || setDebugUtilsObjectName == nullptr || handle == 0 || name.empty()) {
            return;
        }

        const std::string ownedName{name};
        VkDebugUtilsObjectNameInfoEXT info{};
        info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
        info.objectType = type;
        info.objectHandle = handle;
        info.pObjectName = ownedName.c_str();
        if (setDebugUtilsObjectName(device, &info) == VK_SUCCESS) {
            ++debugObjectNameCount;
        }
    }

    void beginDebugRegion(
        VkCommandBuffer commandBuffer,
        std::string_view name,
        std::array<float, 4> color) {
        if (!debugLabelsAvailable || cmdBeginDebugUtilsLabel == nullptr || commandBuffer == VK_NULL_HANDLE || name.empty()) {
            return;
        }

        const std::string ownedName{name};
        VkDebugUtilsLabelEXT label{};
        label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
        label.pLabelName = ownedName.c_str();
        label.color[0] = color[0];
        label.color[1] = color[1];
        label.color[2] = color[2];
        label.color[3] = color[3];
        cmdBeginDebugUtilsLabel(commandBuffer, &label);
        ++debugRegionCount;
    }

    void endDebugRegion(VkCommandBuffer commandBuffer) const {
        if (!debugLabelsAvailable || cmdEndDebugUtilsLabel == nullptr || commandBuffer == VK_NULL_HANDLE) {
            return;
        }
        cmdEndDebugUtilsLabel(commandBuffer);
    }

    [[nodiscard]] std::optional<VkExtent2D> desiredSwapchainExtentForWindow() {
        if (ownerWindow == nullptr || physicalDevice == VK_NULL_HANDLE || surface == VK_NULL_HANDLE) {
            return std::nullopt;
        }

        // SDL reports size/DPI/display changes. Acquire and present also report
        // changes initiated by the window system independently of SDL events.
        if (checkedDrawableRevision == ownerWindow->drawableRevision()) return swapchainExtent;
        VkSurfaceCapabilitiesKHR capabilities{};
        if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &capabilities) != VK_SUCCESS) {
            return std::nullopt;
        }
        const auto extent = chooseExtent(capabilities, ownerWindow->width(), ownerWindow->height());
        if (extent.width == swapchainExtent.width && extent.height == swapchainExtent.height) {
            checkedDrawableRevision = ownerWindow->drawableRevision();
        }
        return extent;
    }

    void beginPipelineCreate() {
        ++pipelineCreateAttemptCount;
    }

    void skipPipelineCreate() {
        ++pipelineCreateSkippedCount;
    }

    void finishPipelineCreate(bool success) {
        if (success) {
            ++pipelineCreateSuccessCount;
        } else {
            ++pipelineCreateFailureCount;
        }
    }

    [[nodiscard]] bool createInstance() {
        std::uint32_t extensionCount = 0;
        const char* const* sdlExtensions = SDL_Vulkan_GetInstanceExtensions(&extensionCount);
        if (sdlExtensions == nullptr || extensionCount == 0) {
            core::logWarning("render", "SDL did not provide Vulkan instance extensions: " + std::string(SDL_GetError()));
            return false;
        }

        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "NovaCore";
        appInfo.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
        appInfo.pEngineName = "NovaCore";
        appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
        appInfo.apiVersion = VK_API_VERSION_1_2;

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;
        std::vector<const char*> extensions(sdlExtensions, sdlExtensions + extensionCount);
        if (hasInstanceExtension(VK_EXT_DEBUG_UTILS_EXTENSION_NAME)) {
            extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
            debugUtilsRequested = true;
        }
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
        presentTiming.addInstanceExtensions(extensions, hasInstanceExtension);
#endif
        createInfo.enabledExtensionCount = static_cast<std::uint32_t>(extensions.size());
        createInfo.ppEnabledExtensionNames = extensions.data();

        return vkOk(vkCreateInstance(&createInfo, nullptr, &instance), "vkCreateInstance");
    }

    [[nodiscard]] bool createSurface(platform::Window& window) {
        auto* sdlWindow = static_cast<SDL_Window*>(window.nativeHandle());
        if (sdlWindow == nullptr) {
            core::logWarning("render", "Cannot create Vulkan surface without an SDL window");
            return false;
        }

        if (!SDL_Vulkan_CreateSurface(sdlWindow, instance, nullptr, &surface)) {
            core::logWarning("render", "SDL_Vulkan_CreateSurface failed: " + std::string(SDL_GetError()));
            return false;
        }
        return true;
    }

    [[nodiscard]] bool selectPhysicalDevice() {
        std::uint32_t deviceCount = 0;
        if (!vkOk(vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr), "vkEnumeratePhysicalDevices")) {
            return false;
        }
        if (deviceCount == 0) {
            core::logWarning("render", "No Vulkan physical devices found");
            return false;
        }

        std::vector<VkPhysicalDevice> devices(deviceCount);
        vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

        int bestScore = -1;
        VkPhysicalDevice bestDevice = VK_NULL_HANDLE;
        QueueFamilySelection bestQueues{};
        std::string bestName;
        std::string bestType;

        for (const auto candidate : devices) {
            VkPhysicalDeviceProperties properties{};
            vkGetPhysicalDeviceProperties(candidate, &properties);

            const auto queues = findQueueFamilies(candidate, surface);
            const bool extensionsOk = hasRequiredDeviceExtensions(candidate);
            const auto swapSupport = extensionsOk ? querySwapchainSupport(candidate, surface) : SwapchainSupport{};
            if (!queues.complete() || !extensionsOk || !swapSupport.usable()) {
                continue;
            }

            int score = 10;
            if (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
                score += 1000;
            } else if (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) {
                score += 500;
            }
            score += static_cast<int>(properties.limits.maxImageDimension2D / 1024U);

            if (score > bestScore) {
                bestScore = score;
                bestDevice = candidate;
                bestQueues = queues;
                bestName = properties.deviceName;
                bestType = deviceTypeName(properties.deviceType);
            }
        }

        if (bestDevice == VK_NULL_HANDLE || !bestQueues.complete()) {
            core::logWarning("render", "No suitable Vulkan physical device supports graphics, present and swapchain");
            return false;
        }

        physicalDevice = bestDevice;
        graphicsFamily = *bestQueues.graphics;
        presentFamily = *bestQueues.present;
        selectedDeviceName = bestName;
        core::logInfo("render", "Vulkan physical device selected: " + bestName + " (" + bestType + ")");
        return true;
    }

    [[nodiscard]] bool createLogicalDevice() {
        const float queuePriority = 1.0F;
        std::array<std::uint32_t, 2> uniqueFamilies{graphicsFamily, presentFamily};
        std::uint32_t queueCreateInfoCount = 1;
        if (graphicsFamily != presentFamily) {
            queueCreateInfoCount = 2;
        }

        std::array<VkDeviceQueueCreateInfo, 2> queueCreateInfos{};
        for (std::uint32_t index = 0; index < queueCreateInfoCount; ++index) {
            queueCreateInfos[index].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfos[index].queueFamilyIndex = uniqueFamilies[index];
            queueCreateInfos[index].queueCount = 1;
            queueCreateInfos[index].pQueuePriorities = &queuePriority;
        }

        VkPhysicalDeviceFeatures supportedFeatures{};
        vkGetPhysicalDeviceFeatures(physicalDevice, &supportedFeatures);
        VkPhysicalDeviceFeatures features{};
        features.samplerAnisotropy = supportedFeatures.samplerAnisotropy;
        std::array<const char*, 4> deviceExtensions{VK_KHR_SWAPCHAIN_EXTENSION_NAME};

        VkDeviceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        createInfo.queueCreateInfoCount = queueCreateInfoCount;
        createInfo.pQueueCreateInfos = queueCreateInfos.data();
        createInfo.pEnabledFeatures = &features;
        createInfo.enabledExtensionCount = 1;
        createInfo.ppEnabledExtensionNames = deviceExtensions.data();

#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
        if (presentTiming.prepareDevice(physicalDevice)) {
            std::ranges::copy(detail::VulkanPresentTiming::deviceExtensions, deviceExtensions.begin() + 1);
            createInfo.enabledExtensionCount = static_cast<std::uint32_t>(deviceExtensions.size());
            createInfo.pNext = presentTiming.enabledFeatures();
        }
#endif
        auto deviceResult = vkCreateDevice(physicalDevice, &createInfo, nullptr, &device);
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
        if (deviceResult != VK_SUCCESS && createInfo.pNext) {
            core::logWarning("render", "Present timing device creation failed; retrying without capture extensions");
            presentTiming.disableDevice();
            createInfo.enabledExtensionCount = 1;
            createInfo.pNext = nullptr;
            deviceResult = vkCreateDevice(physicalDevice, &createInfo, nullptr, &device);
        }
#endif
        if (!vkOk(deviceResult, "vkCreateDevice")) {
            return false;
        }
        materialSamplerAnisotropyEnabled = features.samplerAnisotropy != VK_FALSE;

        vkGetDeviceQueue(device, graphicsFamily, 0, &graphicsQueue);
        vkGetDeviceQueue(device, presentFamily, 0, &presentQueue);
        loadDebugUtils();
        setObjectName(vulkanObjectHandle(device), VK_OBJECT_TYPE_DEVICE, "NovaCore Logical Device");
        return true;
    }

    [[nodiscard]] bool createSwapchain(platform::Window& window) {
        const auto support = querySwapchainSupport(physicalDevice, surface);
        if (!support.usable()) {
            core::logWarning("render", "Selected Vulkan device lost swapchain support during creation");
            return false;
        }

        const auto surfaceFormat = chooseSurfaceFormat(support.formats);
        const char* preference = SDL_getenv("NOVACORE_PRESENT_MODE");
        const bool immediate = preference && std::strcmp(preference, "immediate") == 0;
        const auto presentMode = choosePresentMode(support.presentModes, immediate);
        const auto extent = chooseExtent(support.capabilities, window.width(), window.height());

        std::uint32_t imageCount = support.capabilities.minImageCount + 1U;
        if (support.capabilities.maxImageCount > 0 && imageCount > support.capabilities.maxImageCount) {
            imageCount = support.capabilities.maxImageCount;
        }

        VkSwapchainCreateInfoKHR createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        createInfo.surface = surface;
        createInfo.minImageCount = imageCount;
        createInfo.imageFormat = surfaceFormat.format;
        createInfo.imageColorSpace = surfaceFormat.colorSpace;
        createInfo.imageExtent = extent;
        createInfo.imageArrayLayers = 1;
        createInfo.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        canReadSceneColor = (support.capabilities.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT) != 0;
        if (canReadSceneColor) createInfo.imageUsage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;

        const std::array<std::uint32_t, 2> queueFamilyIndices{graphicsFamily, presentFamily};
        if (graphicsFamily != presentFamily) {
            createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            createInfo.queueFamilyIndexCount = static_cast<std::uint32_t>(queueFamilyIndices.size());
            createInfo.pQueueFamilyIndices = queueFamilyIndices.data();
        } else {
            createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        }

        createInfo.preTransform = support.capabilities.currentTransform;
        createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        createInfo.presentMode = presentMode;
        createInfo.clipped = VK_TRUE;
        createInfo.oldSwapchain = VK_NULL_HANDLE;

#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
        createInfo.flags = presentTiming.swapchainFlags(instance, physicalDevice, surface, presentMode);
#endif
        auto swapchainResult = vkCreateSwapchainKHR(device, &createInfo, nullptr, &swapchain);
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
        if (swapchainResult != VK_SUCCESS && createInfo.flags) {
            core::logWarning("render", "Present timing swapchain creation failed; retrying without capture flags");
            createInfo.flags = 0;
            swapchainResult = vkCreateSwapchainKHR(device, &createInfo, nullptr, &swapchain);
        }
#endif
        if (!vkOk(swapchainResult, "vkCreateSwapchainKHR")) {
            return false;
        }
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
        presentTiming.beginSwapchain(device, swapchain, createInfo.flags);
#endif
        setObjectName(vulkanObjectHandle(swapchain), VK_OBJECT_TYPE_SWAPCHAIN_KHR, "NovaCore Swapchain");

        if (!querySwapchainImages()) {
            return false;
        }
        const auto actualImageCount = swapchainImages.size();

        swapchainFormat = surfaceFormat.format;
        swapchainExtent = extent;
        checkedDrawableRevision = window.drawableRevision();
        requestedSwapchainWidth = extent.width;
        requestedSwapchainHeight = extent.height;
        imageLayouts.assign(actualImageCount, VK_IMAGE_LAYOUT_UNDEFINED);

        core::logInfo(
            "render",
            "Vulkan swapchain created: " + std::to_string(extent.width) + "x" + std::to_string(extent.height) +
                " images=" + std::to_string(actualImageCount) +
                " present=" + presentModeName(presentMode) +
                " requested=" + (immediate ? "immediate" : "auto"));
        return true;
    }

    [[nodiscard]] bool querySwapchainImages() {
        for (int attempt = 0; attempt < 3; ++attempt) {
            std::uint32_t count = 0;
            if (!vkOk(vkGetSwapchainImagesKHR(device, swapchain, &count, nullptr), "vkGetSwapchainImagesKHR(count)") ||
                count == 0) {
                break;
            }
            swapchainImages.resize(count);
            const auto result = vkGetSwapchainImagesKHR(device, swapchain, &count, swapchainImages.data());
            if (result == VK_INCOMPLETE) {
                continue;
            }
            if (vkOk(result, "vkGetSwapchainImagesKHR(images)") && count != 0) {
                swapchainImages.resize(count);
                return true;
            }
            break;
        }
        core::logWarning("render", "Unable to enumerate a complete Vulkan swapchain image list");
        return false;
    }

    [[nodiscard]] bool createPresentSemaphores() {
        VkSemaphoreCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        const auto create = [&]() -> VkSemaphore {
            VkSemaphore semaphore = VK_NULL_HANDLE;
            return vkOk(vkCreateSemaphore(device, &info, nullptr, &semaphore), "vkCreateSemaphore(present)")
                ? semaphore : VK_NULL_HANDLE;
        };
        if (!renderFinished.create(swapchainImages.size(), create,
                                  [&](VkSemaphore semaphore) { vkDestroySemaphore(device, semaphore, nullptr); })) {
            return false;
        }
        for (std::size_t image = 0; image < swapchainImages.size(); ++image) {
            setObjectName(vulkanObjectHandle(renderFinished.forImage(image)), VK_OBJECT_TYPE_SEMAPHORE,
                          "NovaCore Present Wait Semaphore " + std::to_string(image));
        }
        return true;
    }

    [[nodiscard]] bool createImageViews() {
        swapchainImageViews.resize(swapchainImages.size());
        for (std::size_t index = 0; index < swapchainImages.size(); ++index) {
            VkImageViewCreateInfo createInfo{};
            createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            createInfo.image = swapchainImages[index];
            createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            createInfo.format = swapchainFormat;
            createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            createInfo.subresourceRange.baseMipLevel = 0;
            createInfo.subresourceRange.levelCount = 1;
            createInfo.subresourceRange.baseArrayLayer = 0;
            createInfo.subresourceRange.layerCount = 1;

            if (!vkOk(vkCreateImageView(device, &createInfo, nullptr, &swapchainImageViews[index]), "vkCreateImageView")) {
                return false;
            }
            setObjectName(
                vulkanObjectHandle(swapchainImageViews[index]),
                VK_OBJECT_TYPE_IMAGE_VIEW,
                "NovaCore Swapchain ImageView " + std::to_string(index));
        }
        return true;
    }

    [[nodiscard]] std::optional<std::uint32_t> findMemoryType(
        std::uint32_t typeFilter,
        VkMemoryPropertyFlags properties) const {
        VkPhysicalDeviceMemoryProperties memoryProperties{};
        vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memoryProperties);

        for (std::uint32_t index = 0; index < memoryProperties.memoryTypeCount; ++index) {
            if ((typeFilter & (1U << index)) != 0 &&
                (memoryProperties.memoryTypes[index].propertyFlags & properties) == properties) {
                return index;
            }
        }
        return std::nullopt;
    }

    [[nodiscard]] bool createDepthResources() {
        VkImageCreateInfo imageInfo{};
        imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.extent.width = swapchainExtent.width;
        imageInfo.extent.height = swapchainExtent.height;
        imageInfo.extent.depth = 1;
        imageInfo.mipLevels = 1;
        imageInfo.arrayLayers = 1;
        imageInfo.format = depthFormat;
        imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        imageInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        if (!vkOk(vkCreateImage(device, &imageInfo, nullptr, &depthImage), "vkCreateImage(depth)")) {
            return false;
        }
        setObjectName(vulkanObjectHandle(depthImage), VK_OBJECT_TYPE_IMAGE, "NovaCore Depth Image");

        VkMemoryRequirements memoryRequirements{};
        vkGetImageMemoryRequirements(device, depthImage, &memoryRequirements);
        const auto memoryType = findMemoryType(memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        if (!memoryType.has_value()) {
            core::logWarning("render", "No suitable memory type for Vulkan depth image");
            return false;
        }

        VkMemoryAllocateInfo allocateInfo{};
        allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocateInfo.allocationSize = memoryRequirements.size;
        allocateInfo.memoryTypeIndex = *memoryType;

        if (!vkOk(vkAllocateMemory(device, &allocateInfo, nullptr, &depthMemory), "vkAllocateMemory(depth)")) {
            return false;
        }
        setObjectName(vulkanObjectHandle(depthMemory), VK_OBJECT_TYPE_DEVICE_MEMORY, "NovaCore Depth Memory");
        if (!vkOk(vkBindImageMemory(device, depthImage, depthMemory, 0), "vkBindImageMemory(depth)")) {
            return false;
        }

        VkImageViewCreateInfo viewInfo{};
        viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewInfo.image = depthImage;
        viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewInfo.format = depthFormat;
        viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.levelCount = 1;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;

        if (!vkOk(vkCreateImageView(device, &viewInfo, nullptr, &depthImageView), "vkCreateImageView(depth)")) {
            return false;
        }
        setObjectName(vulkanObjectHandle(depthImageView), VK_OBJECT_TYPE_IMAGE_VIEW, "NovaCore Depth ImageView");
        return true;
    }

    [[nodiscard]] bool createRenderPass(bool overlay = false) {
        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = swapchainFormat;
        colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        colorAttachment.loadOp = overlay ? VK_ATTACHMENT_LOAD_OP_LOAD : VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachment.initialLayout = overlay ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference colorReference{};
        colorReference.attachment = 0;
        colorReference.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkAttachmentDescription depthAttachment{};
        depthAttachment.format = depthFormat;
        depthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        depthAttachment.loadOp = overlay ? VK_ATTACHMENT_LOAD_OP_DONT_CARE : VK_ATTACHMENT_LOAD_OP_CLEAR;
        depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        depthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        VkAttachmentReference depthReference{};
        depthReference.attachment = 1;
        depthReference.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorReference;
        subpass.pDepthStencilAttachment = &depthReference;

        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask =
            VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        // The HUD continuation and the next submitted frame share this depth
        // image. Even a DONT_CARE store is an attachment write before its reuse.
        dependency.srcAccessMask =
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        dependency.dstStageMask = dependency.srcStageMask;
        dependency.dstAccessMask =
            VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        dependency.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

        const std::array<VkAttachmentDescription, 2> attachments{colorAttachment, depthAttachment};

        VkRenderPassCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        createInfo.attachmentCount = static_cast<std::uint32_t>(attachments.size());
        createInfo.pAttachments = attachments.data();
        createInfo.subpassCount = 1;
        createInfo.pSubpasses = &subpass;
        createInfo.dependencyCount = 1;
        createInfo.pDependencies = &dependency;

        auto& handle = overlay ? overlayPass : renderPass;
        if (!vkOk(vkCreateRenderPass(device, &createInfo, nullptr, &handle), "vkCreateRenderPass")) {
            return false;
        }
        setObjectName(vulkanObjectHandle(handle), VK_OBJECT_TYPE_RENDER_PASS, overlay ? "NovaCore HUD continuation" : "NovaCore World RenderPass");
        return true;
    }

    [[nodiscard]] bool createFramebuffers() {
        framebuffers.resize(swapchainImageViews.size());
        for (std::size_t index = 0; index < swapchainImageViews.size(); ++index) {
            const std::array<VkImageView, 2> attachments{swapchainImageViews[index], depthImageView};

            VkFramebufferCreateInfo createInfo{};
            createInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            createInfo.renderPass = renderPass;
            createInfo.attachmentCount = static_cast<std::uint32_t>(attachments.size());
            createInfo.pAttachments = attachments.data();
            createInfo.width = swapchainExtent.width;
            createInfo.height = swapchainExtent.height;
            createInfo.layers = 1;

            if (!vkOk(vkCreateFramebuffer(device, &createInfo, nullptr, &framebuffers[index]), "vkCreateFramebuffer")) {
                return false;
            }
            setObjectName(
                vulkanObjectHandle(framebuffers[index]),
                VK_OBJECT_TYPE_FRAMEBUFFER,
                "NovaCore Framebuffer " + std::to_string(index));
        }
        return true;
    }

    [[nodiscard]] VkShaderModule createShaderModule(const std::vector<char>& bytes) {
        if (bytes.empty() || (bytes.size() % sizeof(std::uint32_t)) != 0) {
            core::logWarning("render", "Invalid SPIR-V bytecode size");
            return VK_NULL_HANDLE;
        }

        VkShaderModuleCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        createInfo.codeSize = bytes.size();
        createInfo.pCode = reinterpret_cast<const std::uint32_t*>(bytes.data());

        VkShaderModule module = VK_NULL_HANDLE;
        if (!vkOk(vkCreateShaderModule(device, &createInfo, nullptr, &module), "vkCreateShaderModule")) {
            return VK_NULL_HANDLE;
        }
        return module;
    }

    void destroySkinningPipeline() {
        if (skinningPipeline) vkDestroyPipeline(device, skinningPipeline, nullptr);
        if (skinningLayout) vkDestroyPipelineLayout(device, skinningLayout, nullptr);
        if (skinningDescriptors) vkDestroyDescriptorSetLayout(device, skinningDescriptors, nullptr);
        skinningPipeline = VK_NULL_HANDLE;
        skinningLayout = VK_NULL_HANDLE;
        skinningDescriptors = VK_NULL_HANDLE;
    }

    [[nodiscard]] bool ensureSkinningPipeline() {
        if (triedSkinning) return skinningPipeline != VK_NULL_HANDLE;
        triedSkinning = true;
        std::uint32_t familyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &familyCount, nullptr);
        std::vector<VkQueueFamilyProperties> families(familyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &familyCount, families.data());
        if (graphicsFamily >= familyCount || !(families[graphicsFamily].queueFlags & VK_QUEUE_COMPUTE_BIT)) return false;

        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(physicalDevice, &properties);
        const auto& limits = properties.limits;
        if (limits.maxPerStageDescriptorStorageBuffers < 3 || limits.maxDescriptorSetStorageBuffers < 3 ||
            limits.maxComputeWorkGroupInvocations < detail::kSkinningWorkgroupSize ||
            limits.maxComputeWorkGroupSize[0] < detail::kSkinningWorkgroupSize) return false;
        skinningMaxBufferRange = limits.maxStorageBufferRange;
        skinningMaxWorkgroups = limits.maxComputeWorkGroupCount[0];
        VkPhysicalDeviceMemoryProperties memory{};
        vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memory);
        VkDeviceSize deviceLocalHeap = 0;
        for (std::uint32_t i = 0; i < memory.memoryHeapCount; ++i) {
            if (memory.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) {
                deviceLocalHeap = std::max(deviceLocalHeap, memory.memoryHeaps[i].size);
            }
        }
        constexpr VkDeviceSize maxBudget = 192ULL * 1024 * 1024;
        gpuSkinningBudgetBytes = std::min(maxBudget, deviceLocalHeap / 32);
        if (gpuSkinningBudgetBytes == 0) return false;

        const auto shaderFile = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR) / "skin_mesh.comp.spv";
        const auto shader = createShaderModule(readBinaryFile(shaderFile));
        if (!shader) return false;

        std::array<VkDescriptorSetLayoutBinding, 3> bindings{};
        for (std::uint32_t i = 0; i < bindings.size(); ++i) {
            bindings[i].binding = i;
            bindings[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
            bindings[i].descriptorCount = 1;
            bindings[i].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
        }
        VkDescriptorSetLayoutCreateInfo descriptorInfo{};
        descriptorInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        descriptorInfo.bindingCount = static_cast<std::uint32_t>(bindings.size());
        descriptorInfo.pBindings = bindings.data();
        const VkPushConstantRange pushConstants{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(std::uint32_t)};
        VkPipelineLayoutCreateInfo layoutInfo{};
        layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        layoutInfo.setLayoutCount = 1;
        layoutInfo.pSetLayouts = &skinningDescriptors;
        layoutInfo.pushConstantRangeCount = 1;
        layoutInfo.pPushConstantRanges = &pushConstants;

        VkComputePipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
        pipelineInfo.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        pipelineInfo.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
        pipelineInfo.stage.module = shader;
        pipelineInfo.stage.pName = "main";
        const bool created = vkOk(vkCreateDescriptorSetLayout(device, &descriptorInfo, nullptr, &skinningDescriptors),
                                  "vkCreateDescriptorSetLayout(skinning)") &&
            vkOk(vkCreatePipelineLayout(device, &layoutInfo, nullptr, &skinningLayout), "vkCreatePipelineLayout(skinning)") &&
            ([&] {
                pipelineInfo.layout = skinningLayout;
                return vkOk(vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &skinningPipeline),
                            "vkCreateComputePipelines(skinning)");
            })();
        vkDestroyShaderModule(device, shader, nullptr);
        if (!created) destroySkinningPipeline();
        return created;
    }

    [[nodiscard]] bool createFullscreenPipeline(bool forBloom = false) {
        beginPipelineCreate();
        auto& pipeline = forBloom ? bloomPipeline : skyPipeline;
        auto& layout = forBloom ? bloomPipelineLayout : skyPipelineLayout;
        const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
        const auto vertexShaderBytes = readBinaryFile(shaderDirectory / "sky.vert.spv");
        const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / (forBloom ? "bloom.frag.spv" : "sky.frag.spv"));
        if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
            skipPipelineCreate();
            core::logWarning("render", "Fullscreen pipeline skipped because shader binaries are missing");
            return false;
        }

        const VkShaderModule vertexShader = createShaderModule(vertexShaderBytes);
        const VkShaderModule fragmentShader = createShaderModule(fragmentShaderBytes);
        if (vertexShader == VK_NULL_HANDLE || fragmentShader == VK_NULL_HANDLE) {
            if (vertexShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, vertexShader, nullptr);
            }
            if (fragmentShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, fragmentShader, nullptr);
            }
            finishPipelineCreate(false);
            return false;
        }

        VkPipelineShaderStageCreateInfo vertexStage{};
        vertexStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        vertexStage.stage = VK_SHADER_STAGE_VERTEX_BIT;
        vertexStage.module = vertexShader;
        vertexStage.pName = "main";

        VkPipelineShaderStageCreateInfo fragmentStage{};
        fragmentStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        fragmentStage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        fragmentStage.module = fragmentShader;
        fragmentStage.pName = "main";

        const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

        VkPipelineVertexInputStateCreateInfo vertexInput{};
        vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        inputAssembly.primitiveRestartEnable = VK_FALSE;

        VkViewport viewport{};
        viewport.x = 0.0F;
        viewport.y = 0.0F;
        viewport.width = static_cast<float>(swapchainExtent.width);
        viewport.height = static_cast<float>(swapchainExtent.height);
        viewport.minDepth = 0.0F;
        viewport.maxDepth = 1.0F;

        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = swapchainExtent;

        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;

        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.lineWidth = 1.0F;
        rasterizer.cullMode = VK_CULL_MODE_NONE;
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
        rasterizer.depthBiasEnable = VK_FALSE;

        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT |
            VK_COLOR_COMPONENT_G_BIT |
            VK_COLOR_COMPONENT_B_BIT |
            VK_COLOR_COMPONENT_A_BIT;
        colorBlendAttachment.blendEnable = forBloom;
        if (forBloom) {
            colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
            colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE;
            colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
            colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        }

        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.logicOpEnable = VK_FALSE;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorBlendAttachment;

        VkPipelineDepthStencilStateCreateInfo depthStencil{};
        depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        depthStencil.depthTestEnable = forBloom ? VK_FALSE : VK_TRUE;
        depthStencil.depthWriteEnable = VK_FALSE;
        depthStencil.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
        depthStencil.depthBoundsTestEnable = VK_FALSE;
        depthStencil.stencilTestEnable = VK_FALSE;

        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        if (forBloom) pushConstantRange.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.size = forBloom ? 2U * sizeof(float) : static_cast<std::uint32_t>(sizeof(SkyPushConstants));

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
        const auto descriptor = bloom.descriptorLayout();
        if (forBloom) {
            pipelineLayoutInfo.setLayoutCount = 1;
            pipelineLayoutInfo.pSetLayouts = &descriptor;
        }
        if (!vkOk(vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &layout), "vkCreatePipelineLayout(fullscreen)")) {
            vkDestroyShaderModule(device, fragmentShader, nullptr);
            vkDestroyShaderModule(device, vertexShader, nullptr);
            finishPipelineCreate(false);
            return false;
        }
        setObjectName(vulkanObjectHandle(layout), VK_OBJECT_TYPE_PIPELINE_LAYOUT, forBloom ? "NovaCore Bloom Layout" : "NovaCore Sky Layout");

        VkGraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = 2;
        pipelineInfo.pStages = shaderStages;
        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizer;
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pDepthStencilState = &depthStencil;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.layout = layout;
        pipelineInfo.renderPass = renderPass;
        pipelineInfo.subpass = 0;

        const bool success = vkOk(
            vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &pipeline),
            "vkCreateGraphicsPipelines(fullscreen)");

        vkDestroyShaderModule(device, fragmentShader, nullptr);
        vkDestroyShaderModule(device, vertexShader, nullptr);

        if (success) {
            setObjectName(vulkanObjectHandle(pipeline), VK_OBJECT_TYPE_PIPELINE, forBloom ? "NovaCore Bloom Pipeline" : "NovaCore Sky Pipeline");
            core::logInfo("render", forBloom ? "Vulkan SDR bloom pipeline created" : "Vulkan sky graphics pipeline created");
        }
        finishPipelineCreate(success);
        return success;
    }

    [[nodiscard]] bool createContactShadowPipeline() {
        beginPipelineCreate();
        const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
        const auto vertexShaderBytes = readBinaryFile(shaderDirectory / "contact_shadow.vert.spv");
        const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / "contact_shadow.frag.spv");
        if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
            skipPipelineCreate();
            core::logWarning("render", "Vulkan contact shadow pipeline skipped because shader binaries are missing");
            return false;
        }

        const VkShaderModule vertexShader = createShaderModule(vertexShaderBytes);
        const VkShaderModule fragmentShader = createShaderModule(fragmentShaderBytes);
        if (vertexShader == VK_NULL_HANDLE || fragmentShader == VK_NULL_HANDLE) {
            if (vertexShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, vertexShader, nullptr);
            }
            if (fragmentShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, fragmentShader, nullptr);
            }
            finishPipelineCreate(false);
            return false;
        }

        std::array<VkPipelineShaderStageCreateInfo, 2> stages{};
        stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
        stages[0].module = vertexShader;
        stages[0].pName = "main";
        stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[1].module = fragmentShader;
        stages[1].pName = "main";

        VkPipelineVertexInputStateCreateInfo vertexInput{};
        vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

        VkViewport viewport{};
        viewport.width = static_cast<float>(swapchainExtent.width);
        viewport.height = static_cast<float>(swapchainExtent.height);
        viewport.maxDepth = 1.0F;
        VkRect2D scissor{{0, 0}, swapchainExtent};
        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;

        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.lineWidth = 1.0F;
        rasterizer.cullMode = VK_CULL_MODE_NONE;
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
        rasterizer.depthBiasEnable = VK_TRUE;
        rasterizer.depthBiasConstantFactor = -1.0F;
        rasterizer.depthBiasSlopeFactor = -1.0F;

        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        VkPipelineColorBlendAttachmentState blendAttachment{};
        blendAttachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
            VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        blendAttachment.blendEnable = VK_TRUE;
        blendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        blendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        blendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
        blendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        blendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        blendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &blendAttachment;

        VkPipelineDepthStencilStateCreateInfo depthStencil{};
        depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        depthStencil.depthTestEnable = VK_TRUE;
        depthStencil.depthWriteEnable = VK_FALSE;
        depthStencil.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;

        VkPushConstantRange pushRange{};
        pushRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushRange.size = static_cast<std::uint32_t>(sizeof(TranslucentQuadPushConstants));
        VkPipelineLayoutCreateInfo layoutInfo{};
        layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        layoutInfo.pushConstantRangeCount = 1;
        layoutInfo.pPushConstantRanges = &pushRange;
        if (!vkOk(
                vkCreatePipelineLayout(device, &layoutInfo, nullptr, &contactShadowPipelineLayout),
                "vkCreatePipelineLayout(contactShadow)")) {
            vkDestroyShaderModule(device, fragmentShader, nullptr);
            vkDestroyShaderModule(device, vertexShader, nullptr);
            finishPipelineCreate(false);
            return false;
        }

        VkGraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = static_cast<std::uint32_t>(stages.size());
        pipelineInfo.pStages = stages.data();
        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizer;
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pDepthStencilState = &depthStencil;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.layout = contactShadowPipelineLayout;
        pipelineInfo.renderPass = renderPass;
        const bool success = vkOk(
            vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &contactShadowPipeline),
            "vkCreateGraphicsPipelines(contactShadow)");

        vkDestroyShaderModule(device, fragmentShader, nullptr);
        vkDestroyShaderModule(device, vertexShader, nullptr);
        if (success) {
            setObjectName(vulkanObjectHandle(contactShadowPipeline), VK_OBJECT_TYPE_PIPELINE, "NovaCore Contact Shadow Pipeline");
            setObjectName(vulkanObjectHandle(contactShadowPipelineLayout), VK_OBJECT_TYPE_PIPELINE_LAYOUT, "NovaCore Contact Shadow PipelineLayout");
            core::logInfo("render", "Vulkan contact shadow graphics pipeline created");
        }
        finishPipelineCreate(success);
        return success;
    }

    [[nodiscard]] bool createWorldBoxPipeline(bool shadowed = false) {
        auto& outputLayout = shadowed ? worldBoxShadowedPipelineLayout : worldBoxPipelineLayout;
        auto& outputPipeline = shadowed ? worldBoxShadowedPipeline : worldBoxPipeline;
        beginPipelineCreate();
        const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
        const auto vertexShaderBytes =
            readBinaryFile(shaderDirectory / (shadowed ? "world_box_shadowed.vert.spv" : "world_box.vert.spv"));
        const auto fragmentShaderBytes =
            readBinaryFile(shaderDirectory / (shadowed ? "world_box_shadowed.frag.spv" : "world_box.frag.spv"));
        if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
            skipPipelineCreate();
            core::logWarning("render", "Vulkan world box pipeline skipped because shader binaries are missing");
            return false;
        }

        const VkShaderModule vertexShader = createShaderModule(vertexShaderBytes);
        const VkShaderModule fragmentShader = createShaderModule(fragmentShaderBytes);
        if (vertexShader == VK_NULL_HANDLE || fragmentShader == VK_NULL_HANDLE) {
            if (vertexShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, vertexShader, nullptr);
            }
            if (fragmentShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, fragmentShader, nullptr);
            }
            finishPipelineCreate(false);
            return false;
        }

        VkPipelineShaderStageCreateInfo vertexStage{};
        vertexStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        vertexStage.stage = VK_SHADER_STAGE_VERTEX_BIT;
        vertexStage.module = vertexShader;
        vertexStage.pName = "main";

        VkPipelineShaderStageCreateInfo fragmentStage{};
        fragmentStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        fragmentStage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        fragmentStage.module = fragmentShader;
        fragmentStage.pName = "main";

        const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

        VkPipelineVertexInputStateCreateInfo vertexInput{};
        vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        inputAssembly.primitiveRestartEnable = VK_FALSE;

        VkViewport viewport{};
        viewport.x = 0.0F;
        viewport.y = 0.0F;
        viewport.width = static_cast<float>(swapchainExtent.width);
        viewport.height = static_cast<float>(swapchainExtent.height);
        viewport.minDepth = 0.0F;
        viewport.maxDepth = 1.0F;

        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = swapchainExtent;

        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;

        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.lineWidth = 1.0F;
        rasterizer.cullMode = VK_CULL_MODE_NONE;
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
        rasterizer.depthBiasEnable = VK_FALSE;

        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT |
            VK_COLOR_COMPONENT_G_BIT |
            VK_COLOR_COMPONENT_B_BIT |
            VK_COLOR_COMPONENT_A_BIT;
        colorBlendAttachment.blendEnable = VK_FALSE;

        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.logicOpEnable = VK_FALSE;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorBlendAttachment;

        VkPipelineDepthStencilStateCreateInfo depthStencil{};
        depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        depthStencil.depthTestEnable = VK_TRUE;
        depthStencil.depthWriteEnable = VK_TRUE;
        depthStencil.depthCompareOp = VK_COMPARE_OP_LESS;
        depthStencil.depthBoundsTestEnable = VK_FALSE;
        depthStencil.stencilTestEnable = VK_FALSE;

        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = static_cast<std::uint32_t>(sizeof(WorldBoxPushConstants));

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        const std::array layouts{shadowed ? directionalShadowMap.receiverLayout() : materialTextureOwner.emptyLayout(),
                                 materialTextureOwner.frameLayout()};
        pipelineLayoutInfo.setLayoutCount = static_cast<std::uint32_t>(layouts.size());
        pipelineLayoutInfo.pSetLayouts = layouts.data();
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
        if (!vkOk(vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &outputLayout),
                  "vkCreatePipelineLayout(worldBox)")) {
            vkDestroyShaderModule(device, fragmentShader, nullptr);
            vkDestroyShaderModule(device, vertexShader, nullptr);
            finishPipelineCreate(false);
            return false;
        }
        setObjectName(vulkanObjectHandle(outputLayout), VK_OBJECT_TYPE_PIPELINE_LAYOUT,
                      "NovaCore WorldBox PipelineLayout");

        VkGraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = 2;
        pipelineInfo.pStages = shaderStages;
        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizer;
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pDepthStencilState = &depthStencil;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.layout = outputLayout;
        pipelineInfo.renderPass = renderPass;
        pipelineInfo.subpass = 0;

        const bool success =
            vkOk(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &outputPipeline),
                 "vkCreateGraphicsPipelines(worldBox)");

        vkDestroyShaderModule(device, fragmentShader, nullptr);
        vkDestroyShaderModule(device, vertexShader, nullptr);

        if (success) {
            setObjectName(vulkanObjectHandle(outputPipeline), VK_OBJECT_TYPE_PIPELINE, "NovaCore WorldBox Pipeline");
            core::logInfo("render", "Vulkan world box graphics pipeline created");
        }
        if (!success) {
            vkDestroyPipelineLayout(device, outputLayout, nullptr);
            outputLayout = VK_NULL_HANDLE;
        }
        finishPipelineCreate(success);
        return success;
    }

    [[nodiscard]] bool createWorldLinePipeline() {
        beginPipelineCreate();
        const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
        const auto vertexShaderBytes = readBinaryFile(shaderDirectory / "world_line.vert.spv");
        const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / "world_line.frag.spv");
        if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
            skipPipelineCreate();
            core::logWarning("render", "Vulkan world line pipeline skipped because shader binaries are missing");
            return false;
        }

        const VkShaderModule vertexShader = createShaderModule(vertexShaderBytes);
        const VkShaderModule fragmentShader = createShaderModule(fragmentShaderBytes);
        if (vertexShader == VK_NULL_HANDLE || fragmentShader == VK_NULL_HANDLE) {
            if (vertexShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, vertexShader, nullptr);
            }
            if (fragmentShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, fragmentShader, nullptr);
            }
            finishPipelineCreate(false);
            return false;
        }

        VkPipelineShaderStageCreateInfo vertexStage{};
        vertexStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        vertexStage.stage = VK_SHADER_STAGE_VERTEX_BIT;
        vertexStage.module = vertexShader;
        vertexStage.pName = "main";

        VkPipelineShaderStageCreateInfo fragmentStage{};
        fragmentStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        fragmentStage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        fragmentStage.module = fragmentShader;
        fragmentStage.pName = "main";

        const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

        VkPipelineVertexInputStateCreateInfo vertexInput{};
        vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
        inputAssembly.primitiveRestartEnable = VK_FALSE;

        VkViewport viewport{};
        viewport.x = 0.0F;
        viewport.y = 0.0F;
        viewport.width = static_cast<float>(swapchainExtent.width);
        viewport.height = static_cast<float>(swapchainExtent.height);
        viewport.minDepth = 0.0F;
        viewport.maxDepth = 1.0F;

        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = swapchainExtent;

        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;

        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.lineWidth = 1.0F;
        rasterizer.cullMode = VK_CULL_MODE_NONE;
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
        rasterizer.depthBiasEnable = VK_FALSE;

        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT |
            VK_COLOR_COMPONENT_G_BIT |
            VK_COLOR_COMPONENT_B_BIT |
            VK_COLOR_COMPONENT_A_BIT;
        colorBlendAttachment.blendEnable = VK_FALSE;

        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.logicOpEnable = VK_FALSE;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorBlendAttachment;

        VkPipelineDepthStencilStateCreateInfo depthStencil{};
        depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        depthStencil.depthTestEnable = VK_TRUE;
        depthStencil.depthWriteEnable = VK_FALSE;
        depthStencil.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
        depthStencil.depthBoundsTestEnable = VK_FALSE;
        depthStencil.stencilTestEnable = VK_FALSE;

        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = static_cast<std::uint32_t>(sizeof(WorldLinePushConstants));

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
        if (!vkOk(vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &worldLinePipelineLayout), "vkCreatePipelineLayout(worldLine)")) {
            vkDestroyShaderModule(device, fragmentShader, nullptr);
            vkDestroyShaderModule(device, vertexShader, nullptr);
            finishPipelineCreate(false);
            return false;
        }
        setObjectName(
            vulkanObjectHandle(worldLinePipelineLayout),
            VK_OBJECT_TYPE_PIPELINE_LAYOUT,
            "NovaCore WorldLine PipelineLayout");

        VkGraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = 2;
        pipelineInfo.pStages = shaderStages;
        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizer;
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pDepthStencilState = &depthStencil;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.layout = worldLinePipelineLayout;
        pipelineInfo.renderPass = renderPass;
        pipelineInfo.subpass = 0;

        const bool success = vkOk(
            vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &worldLinePipeline),
            "vkCreateGraphicsPipelines(worldLine)");

        vkDestroyShaderModule(device, fragmentShader, nullptr);
        vkDestroyShaderModule(device, vertexShader, nullptr);

        if (success) {
            setObjectName(vulkanObjectHandle(worldLinePipeline), VK_OBJECT_TYPE_PIPELINE, "NovaCore WorldLine Pipeline");
            core::logInfo("render", "Vulkan world line graphics pipeline created");
        }
        finishPipelineCreate(success);
        return success;
    }

    [[nodiscard]] bool createWorldMeshPipeline(bool shadowed = false, bool textured = false, bool environment = false) {
        auto& outputLayout =
            environment ? (shadowed ? worldMeshEnvironmentShadowedPipelineLayout : worldMeshEnvironmentPipelineLayout) :
            textured ? (shadowed ? worldMeshTexturedShadowedPipelineLayout : worldMeshTexturedPipelineLayout)
                     : (shadowed ? worldMeshShadowedPipelineLayout : worldMeshPipelineLayout);
        auto& outputPipeline = environment ? (shadowed ? worldMeshEnvironmentShadowedPipeline : worldMeshEnvironmentPipeline) :
                               textured ? (shadowed ? worldMeshTexturedShadowedPipeline : worldMeshTexturedPipeline)
                                        : (shadowed ? worldMeshShadowedPipeline : worldMeshPipeline);
        beginPipelineCreate();
        const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
        const std::string stem = textured ? (shadowed ? "world_mesh_textured_shadowed" : "world_mesh_textured")
                                          : (shadowed ? "world_mesh_shadowed" : "world_mesh");
        const auto vertexShaderBytes = readBinaryFile(shaderDirectory / (stem + ".vert.spv"));
        const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / (stem + (environment ? "_environment.frag.spv" : ".frag.spv")));
        if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
            skipPipelineCreate();
            core::logWarning("render", "Vulkan world mesh pipeline skipped because shader binaries are missing");
            return false;
        }

        const VkShaderModule vertexShader = createShaderModule(vertexShaderBytes);
        const VkShaderModule fragmentShader = createShaderModule(fragmentShaderBytes);
        if (vertexShader == VK_NULL_HANDLE || fragmentShader == VK_NULL_HANDLE) {
            if (vertexShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, vertexShader, nullptr);
            }
            if (fragmentShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, fragmentShader, nullptr);
            }
            finishPipelineCreate(false);
            return false;
        }

        VkPipelineShaderStageCreateInfo vertexStage{};
        vertexStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        vertexStage.stage = VK_SHADER_STAGE_VERTEX_BIT;
        vertexStage.module = vertexShader;
        vertexStage.pName = "main";

        VkPipelineShaderStageCreateInfo fragmentStage{};
        fragmentStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        fragmentStage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        fragmentStage.module = fragmentShader;
        fragmentStage.pName = "main";

        const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

        VkVertexInputBindingDescription vertexBinding{};
        vertexBinding.binding = 0;
        vertexBinding.stride = sizeof(VulkanMeshVertex);
        vertexBinding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

        std::array<VkVertexInputAttributeDescription, 4> vertexAttributes{};
        vertexAttributes[0].binding = 0;
        vertexAttributes[0].location = 0;
        vertexAttributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
        vertexAttributes[0].offset = offsetof(VulkanMeshVertex, position);
        vertexAttributes[1].binding = 0;
        vertexAttributes[1].location = 1;
        vertexAttributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
        vertexAttributes[1].offset = offsetof(VulkanMeshVertex, normal);
        vertexAttributes[2].binding = 0;
        vertexAttributes[2].location = 2;
        vertexAttributes[2].format = VK_FORMAT_R32G32_SFLOAT;
        vertexAttributes[2].offset = offsetof(VulkanMeshVertex, texcoord);
        vertexAttributes[3] = {3, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(VulkanMeshVertex, texcoord1)};

        VkPipelineVertexInputStateCreateInfo vertexInput{};
        vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        vertexInput.vertexBindingDescriptionCount = 1;
        vertexInput.pVertexBindingDescriptions = &vertexBinding;
        vertexInput.vertexAttributeDescriptionCount = textured ? 4U : 3U;
        vertexInput.pVertexAttributeDescriptions = vertexAttributes.data();

        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        inputAssembly.primitiveRestartEnable = VK_FALSE;

        VkViewport viewport{};
        viewport.x = 0.0F;
        viewport.y = 0.0F;
        viewport.width = static_cast<float>(swapchainExtent.width);
        viewport.height = static_cast<float>(swapchainExtent.height);
        viewport.minDepth = 0.0F;
        viewport.maxDepth = 1.0F;

        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = swapchainExtent;

        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;

        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.lineWidth = 1.0F;
        rasterizer.cullMode = VK_CULL_MODE_NONE;
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
        rasterizer.depthBiasEnable = VK_FALSE;

        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT |
            VK_COLOR_COMPONENT_G_BIT |
            VK_COLOR_COMPONENT_B_BIT |
            VK_COLOR_COMPONENT_A_BIT;
        colorBlendAttachment.blendEnable = VK_FALSE;

        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.logicOpEnable = VK_FALSE;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorBlendAttachment;

        VkPipelineDepthStencilStateCreateInfo depthStencil{};
        depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        depthStencil.depthTestEnable = VK_TRUE;
        depthStencil.depthWriteEnable = VK_TRUE;
        depthStencil.depthCompareOp = VK_COMPARE_OP_LESS;
        depthStencil.depthBoundsTestEnable = VK_FALSE;
        depthStencil.stencilTestEnable = VK_FALSE;

        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = static_cast<std::uint32_t>(sizeof(WorldMeshPushConstants));

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        const std::array layouts{shadowed ? directionalShadowMap.receiverLayout() : materialTextureOwner.emptyLayout(),
                                 textured ? materialTextureOwner.layout() : materialTextureOwner.frameLayout(),
                                 materialTextureOwner.environmentLayout()};
        pipelineLayoutInfo.setLayoutCount = environment ? 3U : 2U;
        pipelineLayoutInfo.pSetLayouts = layouts.data();
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
        if (!vkOk(vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &outputLayout),
                  "vkCreatePipelineLayout(worldMesh)")) {
            vkDestroyShaderModule(device, fragmentShader, nullptr);
            vkDestroyShaderModule(device, vertexShader, nullptr);
            finishPipelineCreate(false);
            return false;
        }
        setObjectName(vulkanObjectHandle(outputLayout), VK_OBJECT_TYPE_PIPELINE_LAYOUT,
                      "NovaCore WorldMesh PipelineLayout");

        VkGraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = 2;
        pipelineInfo.pStages = shaderStages;
        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizer;
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pDepthStencilState = &depthStencil;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.layout = outputLayout;
        pipelineInfo.renderPass = renderPass;
        pipelineInfo.subpass = 0;

        const bool success =
            vkOk(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &outputPipeline),
                 "vkCreateGraphicsPipelines(worldMesh)");

        vkDestroyShaderModule(device, fragmentShader, nullptr);
        vkDestroyShaderModule(device, vertexShader, nullptr);

        if (success) {
            setObjectName(vulkanObjectHandle(outputPipeline), VK_OBJECT_TYPE_PIPELINE, "NovaCore WorldMesh Pipeline");
            core::logInfo("render", "Vulkan world mesh graphics pipeline created");
        }
        if (!success) {
            vkDestroyPipelineLayout(device, outputLayout, nullptr);
            outputLayout = VK_NULL_HANDLE;
        }
        finishPipelineCreate(success);
        return success;
    }

    [[nodiscard]] bool createUiPipeline(
        std::string_view vertexShaderName,
        VkPrimitiveTopology topology,
        VkPipelineLayout& outPipelineLayout,
        VkPipeline& outPipeline,
        std::string_view label) {
        beginPipelineCreate();
        const auto shaderDirectory = std::filesystem::path(NOVACORE_SHADER_BINARY_DIR);
        const auto vertexShaderBytes = readBinaryFile(shaderDirectory / std::string(vertexShaderName));
        const auto fragmentShaderBytes = readBinaryFile(shaderDirectory / "ui_flat.frag.spv");
        if (vertexShaderBytes.empty() || fragmentShaderBytes.empty()) {
            skipPipelineCreate();
            core::logWarning("render", "Vulkan " + std::string(label) + " pipeline skipped because shader binaries are missing");
            return false;
        }

        const VkShaderModule vertexShader = createShaderModule(vertexShaderBytes);
        const VkShaderModule fragmentShader = createShaderModule(fragmentShaderBytes);
        if (vertexShader == VK_NULL_HANDLE || fragmentShader == VK_NULL_HANDLE) {
            if (vertexShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, vertexShader, nullptr);
            }
            if (fragmentShader != VK_NULL_HANDLE) {
                vkDestroyShaderModule(device, fragmentShader, nullptr);
            }
            finishPipelineCreate(false);
            return false;
        }

        VkPipelineShaderStageCreateInfo vertexStage{};
        vertexStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        vertexStage.stage = VK_SHADER_STAGE_VERTEX_BIT;
        vertexStage.module = vertexShader;
        vertexStage.pName = "main";

        VkPipelineShaderStageCreateInfo fragmentStage{};
        fragmentStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        fragmentStage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        fragmentStage.module = fragmentShader;
        fragmentStage.pName = "main";

        const VkPipelineShaderStageCreateInfo shaderStages[] = {vertexStage, fragmentStage};

        VkPipelineVertexInputStateCreateInfo vertexInput{};
        vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = topology;
        inputAssembly.primitiveRestartEnable = VK_FALSE;

        VkViewport viewport{};
        viewport.x = 0.0F;
        viewport.y = 0.0F;
        viewport.width = static_cast<float>(swapchainExtent.width);
        viewport.height = static_cast<float>(swapchainExtent.height);
        viewport.minDepth = 0.0F;
        viewport.maxDepth = 1.0F;

        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = swapchainExtent;

        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;

        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.lineWidth = 1.0F;
        rasterizer.cullMode = VK_CULL_MODE_NONE;
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
        rasterizer.depthBiasEnable = VK_FALSE;

        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT |
            VK_COLOR_COMPONENT_G_BIT |
            VK_COLOR_COMPONENT_B_BIT |
            VK_COLOR_COMPONENT_A_BIT;
        colorBlendAttachment.blendEnable = VK_TRUE;
        colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
        colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
        colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;

        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.logicOpEnable = VK_FALSE;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorBlendAttachment;

        VkPipelineDepthStencilStateCreateInfo depthStencil{};
        depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        depthStencil.depthTestEnable = VK_FALSE;
        depthStencil.depthWriteEnable = VK_FALSE;
        depthStencil.depthCompareOp = VK_COMPARE_OP_ALWAYS;
        depthStencil.depthBoundsTestEnable = VK_FALSE;
        depthStencil.stencilTestEnable = VK_FALSE;

        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = static_cast<std::uint32_t>(sizeof(UiPushConstants));

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
        if (!vkOk(vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &outPipelineLayout), "vkCreatePipelineLayout(" + std::string(label) + ")")) {
            vkDestroyShaderModule(device, fragmentShader, nullptr);
            vkDestroyShaderModule(device, vertexShader, nullptr);
            finishPipelineCreate(false);
            return false;
        }
        setObjectName(
            vulkanObjectHandle(outPipelineLayout),
            VK_OBJECT_TYPE_PIPELINE_LAYOUT,
            "NovaCore " + std::string(label) + " PipelineLayout");

        VkGraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = 2;
        pipelineInfo.pStages = shaderStages;
        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizer;
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pDepthStencilState = &depthStencil;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.layout = outPipelineLayout;
        pipelineInfo.renderPass = renderPass;
        pipelineInfo.subpass = 0;

        const bool success = vkOk(
            vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &outPipeline),
            "vkCreateGraphicsPipelines(" + std::string(label) + ")");

        vkDestroyShaderModule(device, fragmentShader, nullptr);
        vkDestroyShaderModule(device, vertexShader, nullptr);

        if (success) {
            setObjectName(
                vulkanObjectHandle(outPipeline),
                VK_OBJECT_TYPE_PIPELINE,
                "NovaCore " + std::string(label) + " Pipeline");
            core::logInfo("render", "Vulkan " + std::string(label) + " graphics pipeline created");
        }
        finishPipelineCreate(success);
        return success;
    }

    [[nodiscard]] bool createUiRectPipeline() {
        return createUiPipeline(
            "ui_rect.vert.spv",
            VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
            uiRectPipelineLayout,
            uiRectPipeline,
            "ui rect");
    }

    [[nodiscard]] bool createUiLinePipeline() {
        return createUiPipeline(
            "ui_line.vert.spv",
            VK_PRIMITIVE_TOPOLOGY_LINE_LIST,
            uiLinePipelineLayout,
            uiLinePipeline,
            "ui line");
    }

    [[nodiscard]] bool createCommandPoolAndBuffers() {
        VkCommandPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        poolInfo.queueFamilyIndex = graphicsFamily;

        if (!vkOk(vkCreateCommandPool(device, &poolInfo, nullptr, &commandPool), "vkCreateCommandPool")) {
            return false;
        }
        setObjectName(vulkanObjectHandle(commandPool), VK_OBJECT_TYPE_COMMAND_POOL, "NovaCore CommandPool");

        VkCommandBufferAllocateInfo allocateInfo{};
        allocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocateInfo.commandPool = commandPool;
        allocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocateInfo.commandBufferCount = static_cast<std::uint32_t>(commandBuffers.size());

        if (!vkOk(vkAllocateCommandBuffers(device, &allocateInfo, commandBuffers.data()), "vkAllocateCommandBuffers")) {
            return false;
        }
        for (std::size_t index = 0; index < commandBuffers.size(); ++index) {
            setObjectName(
                vulkanObjectHandle(commandBuffers[index]),
                VK_OBJECT_TYPE_COMMAND_BUFFER,
                "NovaCore CommandBuffer " + std::to_string(index));
        }
        return true;
    }

    void destroyBuffer(GpuBuffer& buffer) {
        if (buffer.persistentMapping != nullptr) {
            vkUnmapMemory(device, buffer.memory);
            buffer.persistentMapping = nullptr;
        }
        if (buffer.buffer != VK_NULL_HANDLE) {
            vkDestroyBuffer(device, buffer.buffer, nullptr);
            buffer.buffer = VK_NULL_HANDLE;
        }
        if (buffer.memory != VK_NULL_HANDLE) {
            vkFreeMemory(device, buffer.memory, nullptr);
            buffer.memory = VK_NULL_HANDLE;
        }
        buffer.size = 0;
        buffer.allocationBytes = 0;
    }

    [[nodiscard]] bool createBuffer(
        VkDeviceSize size,
        VkBufferUsageFlags usage,
        VkMemoryPropertyFlags properties,
        GpuBuffer& outBuffer,
        VkDeviceSize allocationLimit = std::numeric_limits<VkDeviceSize>::max()) {
        if (size == 0) {
            core::logWarning("render", "Refusing to create zero-byte Vulkan buffer");
            return false;
        }

        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = size;
        bufferInfo.usage = usage;
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        if (!vkOk(vkCreateBuffer(device, &bufferInfo, nullptr, &outBuffer.buffer), "vkCreateBuffer")) {
            return false;
        }
        setObjectName(vulkanObjectHandle(outBuffer.buffer), VK_OBJECT_TYPE_BUFFER, "NovaCore GPU Buffer");

        VkMemoryRequirements memoryRequirements{};
        vkGetBufferMemoryRequirements(device, outBuffer.buffer, &memoryRequirements);
        if (memoryRequirements.size > allocationLimit) {
            destroyBuffer(outBuffer);
            return false;
        }
        const auto memoryType = findMemoryType(memoryRequirements.memoryTypeBits, properties);
        if (!memoryType.has_value()) {
            core::logWarning("render", "No suitable memory type for Vulkan buffer");
            destroyBuffer(outBuffer);
            return false;
        }

        VkMemoryAllocateInfo allocateInfo{};
        allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocateInfo.allocationSize = memoryRequirements.size;
        allocateInfo.memoryTypeIndex = *memoryType;

        if (!vkOk(vkAllocateMemory(device, &allocateInfo, nullptr, &outBuffer.memory), "vkAllocateMemory(buffer)")) {
            destroyBuffer(outBuffer);
            return false;
        }
        setObjectName(vulkanObjectHandle(outBuffer.memory), VK_OBJECT_TYPE_DEVICE_MEMORY, "NovaCore GPU Buffer Memory");
        if (!vkOk(vkBindBufferMemory(device, outBuffer.buffer, outBuffer.memory, 0), "vkBindBufferMemory")) {
            destroyBuffer(outBuffer);
            return false;
        }

        outBuffer.size = size;
        outBuffer.allocationBytes = memoryRequirements.size;
        return true;
    }

    [[nodiscard]] bool startFrameCapture() {
        const char* path = SDL_getenv("NOVACORE_CAPTURE_BGRA");
        if (!path) return true;
        frameCapture = std::make_unique<detail::VulkanFrameCapture<kMaxFramesInFlight, GpuBuffer>>();
        if (!frameCapture->open(path, SDL_getenv("NOVACORE_CAPTURE_FRAMES"), swapchainExtent,
                                swapchainFormat, canReadSceneColor, SDL_getenv("NOVACORE_CAPTURE_HZ"),
                                SDL_getenv("NOVACORE_CAPTURE_DELAY_MS"),
                                SDL_getenv("NOVACORE_CAPTURE_MIN_FRAMES"))) return false;
        constexpr VkMemoryPropertyFlags host = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
        for (auto& buffer : frameCapture->buffers) {
            const auto bytes = frameCapture->frameBytes;
            if (!createBuffer(bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT, host | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, buffer) &&
                !createBuffer(bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT, host, buffer)) return false;
            if (!vkOk(vkMapMemory(device, buffer.memory, 0, bytes, 0, &buffer.persistentMapping),
                      "vkMapMemory(frame capture)")) return false;
        }
        frameCapture->start();
        return true;
    }

    [[nodiscard]] bool writeHostVisibleBuffer(const void* data, VkDeviceSize size, const GpuBuffer& buffer) {
        void* mapped = nullptr;
        if (!vkOk(vkMapMemory(device, buffer.memory, 0, size, 0, &mapped), "vkMapMemory")) {
            return false;
        }

        std::memcpy(mapped, data, static_cast<std::size_t>(size));
        vkUnmapMemory(device, buffer.memory);
        return true;
    }

    [[nodiscard]] bool initializeDynamicVertexBuffer(
        std::span<const VulkanMeshVertex> vertices, GpuBuffer& buffer) {
        const auto packed = std::as_bytes(vertices);
        if (!createBuffer(packed.size(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                          VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, buffer)) {
            return false;
        }
        void* mapped = nullptr;
        if (!vkOk(vkMapMemory(device, buffer.memory, 0, buffer.size, 0, &mapped), "vkMapMemory(dynamic vertices)")) {
            return false;
        }
        buffer.persistentMapping = mapped;
        return detail::copyMappedDynamicVertices(buffer.persistentMapping, buffer.size, packed);
    }

    [[nodiscard]] std::optional<VkCommandBuffer> beginSingleTimeCommands() {
        VkCommandBufferAllocateInfo allocateInfo{};
        allocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocateInfo.commandPool = commandPool;
        allocateInfo.commandBufferCount = 1;

        VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
        if (!vkOk(vkAllocateCommandBuffers(device, &allocateInfo, &commandBuffer), "vkAllocateCommandBuffers(singleTime)")) {
            return std::nullopt;
        }

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        if (!vkOk(vkBeginCommandBuffer(commandBuffer, &beginInfo), "vkBeginCommandBuffer(singleTime)")) {
            vkFreeCommandBuffers(device, commandPool, 1, &commandBuffer);
            return std::nullopt;
        }
        return commandBuffer;
    }

    [[nodiscard]] bool endSingleTimeCommands(VkCommandBuffer commandBuffer) {
        if (!vkOk(vkEndCommandBuffer(commandBuffer), "vkEndCommandBuffer(singleTime)")) {
            vkFreeCommandBuffers(device, commandPool, 1, &commandBuffer);
            return false;
        }

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        const bool submitted = vkOk(vkQueueSubmit(graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE), "vkQueueSubmit(singleTime)");
        if (submitted) {
            (void)vkQueueWaitIdle(graphicsQueue);
        }
        vkFreeCommandBuffers(device, commandPool, 1, &commandBuffer);
        return submitted;
    }

    [[nodiscard]] bool copyBuffer(VkBuffer source, VkBuffer destination, VkDeviceSize size, bool computeInput) {
        const auto commandBuffer = beginSingleTimeCommands();
        if (!commandBuffer.has_value()) {
            return false;
        }

        VkBufferCopy copyRegion{};
        copyRegion.size = size;
        vkCmdCopyBuffer(*commandBuffer, source, destination, 1, &copyRegion);
        if (computeInput) {
            VkBufferMemoryBarrier barrier{};
            barrier.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
            barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
            barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.buffer = destination;
            barrier.size = size;
            vkCmdPipelineBarrier(*commandBuffer, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                                 0, 0, nullptr, 1, &barrier, 0, nullptr);
        }
        return endSingleTimeCommands(*commandBuffer);
    }

    [[nodiscard]] bool uploadDeviceLocalBuffer(
        const void* data,
        VkDeviceSize size,
        VkBufferUsageFlags finalUsage,
        GpuBuffer& outBuffer,
        VkDeviceSize allocationLimit = std::numeric_limits<VkDeviceSize>::max()) {
        GpuBuffer staging{};
        if (!createBuffer(
                size,
                VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                staging)) {
            return false;
        }

        if (!writeHostVisibleBuffer(data, size, staging)) {
            destroyBuffer(staging);
            return false;
        }

        if (!createBuffer(
                size,
                finalUsage | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                outBuffer, allocationLimit)) {
            destroyBuffer(staging);
            return false;
        }

        const bool copied = copyBuffer(staging.buffer, outBuffer.buffer, size,
                                       (finalUsage & VK_BUFFER_USAGE_STORAGE_BUFFER_BIT) != 0);
        destroyBuffer(staging);
        if (!copied) {
            destroyBuffer(outBuffer);
            return false;
        }
        return true;
    }

    [[nodiscard]] std::vector<VulkanMeshVertex> buildVertices(const assets::GltfPrimitiveData& primitive,
                                                              detail::MeshBounds& bounds) const {
        std::vector<VulkanMeshVertex> vertices;
        vertices.reserve(primitive.positions.size());
        for (std::size_t index = 0; index < primitive.positions.size(); ++index) {
            const auto position = primitive.positions[index];
            bounds.include(position);
            const auto normal = index < primitive.normals.size()
                ? normalized(primitive.normals[index])
                : novacore::math::Vec3{0.0F, 1.0F, 0.0F};
            const auto texcoord = index < primitive.texcoords.size()
                ? primitive.texcoords[index]
                : novacore::math::Vec2{position.x, position.z};
            const auto uv1 = index < primitive.texcoords1.size() ? primitive.texcoords1[index] : math::Vec2{};
            vertices.push_back(VulkanMeshVertex{
                {position.x, position.y, position.z},
                {normal.x, normal.y, normal.z},
                {texcoord.x, texcoord.y},
                {uv1.x, uv1.y},
            });
        }
        return vertices;
    }

    [[nodiscard]] std::shared_ptr<const SharedGpuIndexLods> uploadSharedIndexLods(
        const assets::GltfPrimitiveData& source) {
        if (!source.indexLods) return {};
        const auto* key = source.indexLods.get();
        if (const auto found = gpuIndexLods.find(key); found != gpuIndexLods.end()) {
            if (auto shared = found->second.lock()) {
                if (shared->baseIndexCount == source.indices.size() && shared->vertexCount == source.positions.size()) {
                    return shared;
                }
                return {};
            }
        }
        const auto release = [this, key](SharedGpuIndexLods* shared) {
            for (auto& buffer : shared->buffers) destroyBuffer(buffer);
            gpuIndexLods.erase(key);
            delete shared;
        };
        const auto shared = std::shared_ptr<SharedGpuIndexLods>(new SharedGpuIndexLods{}, release);
        shared->baseIndexCount = source.indices.size();
        shared->vertexCount = source.positions.size();
        std::size_t precedingCount = source.indices.size();
        for (std::size_t level = 0; level < key->size(); ++level) {
            const auto& indices = (*key)[level];
            if (indices.empty()) break;
            if (indices.size() > std::numeric_limits<std::uint32_t>::max() ||
                indices.size() % 3 || indices.size() >= precedingCount ||
                std::ranges::any_of(indices, [&](auto index) { return index >= source.positions.size(); })) return {};
            if (!uploadDeviceLocalBuffer(indices.data(), indices.size() * sizeof(indices.front()),
                    VK_BUFFER_USAGE_INDEX_BUFFER_BIT, shared->buffers[level])) return {};
            shared->counts[level] = static_cast<std::uint32_t>(indices.size());
            precedingCount = indices.size();
        }
        gpuIndexLods[key] = shared;
        return shared;
    }

    [[nodiscard]] bool uploadMeshPrimitive(
        const assets::GltfPrimitiveData& source,
        MeshResourceUsage usage,
        bool opaque,
        GpuMeshPrimitive& outPrimitive) {
        if (source.positions.empty() || source.indices.empty()) {
            core::logWarning("render", "Skipping empty glTF primitive during Vulkan upload");
            return false;
        }

        detail::MeshBounds bounds{};
        const auto vertices = buildVertices(source, bounds);
        outPrimitive.bounds.fill(bounds);
        const VkDeviceSize vertexBytes = sizeof(VulkanMeshVertex) * vertices.size();
        const VkDeviceSize indexBytes = sizeof(std::uint32_t) * source.indices.size();

        outPrimitive.dynamicVertices = usage == MeshResourceUsage::DynamicVertices;
        if (!outPrimitive.dynamicVertices && opaque && source.skinIndex < 0) {
            outPrimitive.spatialIndexRanges = detail::buildSpatialIndexRanges(source.positions, source.indices, bounds);
        }
        outPrimitive.materialIndex = source.materialIndex;
        outPrimitive.texcoords = source.texcoords;
        outPrimitive.texcoords1 = source.texcoords1;
        if (outPrimitive.texcoords.size() != source.positions.size()) {
            outPrimitive.texcoords.clear();
            outPrimitive.texcoords.reserve(source.positions.size());
            for (const auto& position : source.positions) {
                outPrimitive.texcoords.push_back(math::Vec2{position.x, position.z});
            }
        }
        outPrimitive.vertexCount = vertices.size();
        if (outPrimitive.dynamicVertices) {
            for (auto& buffer : outPrimitive.vertexBuffers) {
                if (!initializeDynamicVertexBuffer(vertices, buffer)) {
                    for (auto& created : outPrimitive.vertexBuffers) {
                        destroyBuffer(created);
                    }
                    return false;
                }
            }
        } else if (!uploadDeviceLocalBuffer(
                       vertices.data(),
                       vertexBytes,
                       VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                       outPrimitive.vertexBuffers.front())) {
            return false;
        }
        outPrimitive.sharedIndexLods = uploadSharedIndexLods(source);
        if (!uploadDeviceLocalBuffer(
                source.indices.data(),
                indexBytes,
                VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                outPrimitive.indexBuffer)) {
            for (auto& buffer : outPrimitive.vertexBuffers) {
                destroyBuffer(buffer);
            }
            return false;
        }

        outPrimitive.indexCount = static_cast<std::uint32_t>(std::min<std::size_t>(
            source.indices.size(),
            std::numeric_limits<std::uint32_t>::max()));
        return true;
    }

    void destroySkinningAsset(GpuSkinningAsset& skin) {
        if (skin.descriptorPool) vkDestroyDescriptorPool(device, skin.descriptorPool, nullptr);
        for (auto& primitive : skin.primitives) {
            primitive.bindStream.reset();
            for (auto& output : primitive.outputVertices) destroyBuffer(output);
        }
        for (auto& palette : skin.paletteBuffers) destroyBuffer(palette);
    }

    [[nodiscard]] bool allocateSkinningDescriptors(GpuSkinningAsset& skin, std::uint32_t setCount) {
        const VkDescriptorPoolSize descriptorCount{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, setCount * 3};
        VkDescriptorPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        poolInfo.maxSets = setCount;
        poolInfo.poolSizeCount = 1;
        poolInfo.pPoolSizes = &descriptorCount;
        return vkOk(vkCreateDescriptorPool(device, &poolInfo, nullptr, &skin.descriptorPool),
                    "vkCreateDescriptorPool(skinning)");
    }

    [[nodiscard]] bool writeSkinningDescriptors(const GpuSkinningAsset& skin, GpuSkinningPrimitive& primitive) {
        std::array<VkDescriptorSetLayout, kMaxFramesInFlight> layouts{};
        layouts.fill(skinningDescriptors);
        VkDescriptorSetAllocateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        info.descriptorPool = skin.descriptorPool;
        info.descriptorSetCount = kMaxFramesInFlight;
        info.pSetLayouts = layouts.data();
        if (!vkOk(vkAllocateDescriptorSets(device, &info, primitive.descriptors.data()),
                  "vkAllocateDescriptorSets(skinning)")) return false;

        for (std::uint32_t slot = 0; slot < kMaxFramesInFlight; ++slot) {
            const auto& input = primitive.bindStream->buffer;
            const auto& palette = skin.paletteBuffers[slot];
            const auto& output = primitive.outputVertices[slot];
            const std::array<VkDescriptorBufferInfo, 3> buffers{{
                {input.buffer, 0, input.size}, {palette.buffer, 0, palette.size}, {output.buffer, 0, output.size},
            }};
            std::array<VkWriteDescriptorSet, 3> writes{};
            for (std::uint32_t binding = 0; binding < writes.size(); ++binding) {
                auto& write = writes[binding];
                write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
                write.dstSet = primitive.descriptors[slot];
                write.dstBinding = binding;
                write.descriptorCount = 1;
                write.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
                write.pBufferInfo = &buffers[binding];
            }
            vkUpdateDescriptorSets(device, static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
        }
        return true;
    }

    [[nodiscard]] std::shared_ptr<const SharedGpuBindStream> acquireBindStream(
        const std::shared_ptr<const assets::GltfMeshData>& mesh, std::size_t index, VkDeviceSize available) {
        const auto& source = mesh->primitives[index];
        if (const auto found = gpuBindStreams.find(&source); found != gpuBindStreams.end()) {
            if (auto shared = found->second.lock()) return shared;
        }
        std::vector<detail::GpuBindSkinVertex> vertices;
        const auto requiredJoints = detail::packGpuSkinningVertices(source, vertices);
        if (!requiredJoints) return {};
        const auto release = [this](SharedGpuBindStream* stream) {
            gpuBindStreams.erase(stream->source.get());
            gpuSkinningResidentBytes -= stream->buffer.allocationBytes;
            destroyBuffer(stream->buffer);
            delete stream;
        };
        auto stream = std::shared_ptr<SharedGpuBindStream>(new SharedGpuBindStream{}, release);
        stream->source = std::shared_ptr<const assets::GltfPrimitiveData>(mesh, &source);
        stream->requiredJoints = *requiredJoints;
        if (!uploadDeviceLocalBuffer(vertices.data(), vertices.size() * sizeof(vertices.front()),
                VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, stream->buffer, available)) return {};
        gpuSkinningResidentBytes += stream->buffer.allocationBytes;
        gpuBindStreams[&source] = stream;
        return stream;
    }

    [[nodiscard]] bool uploadSkinningAsset(const GpuMeshAsset& asset, GpuSkinningAsset& skin) {
        const auto& sources = asset.textureSource->primitives;
        const auto remaining = [&] { return gpuSkinningBudgetBytes - gpuSkinningResidentBytes - skin.allocationBytes; };
        const auto paletteBytes = static_cast<VkDeviceSize>(skin.palette.size() * sizeof(animation::Mat4));
        VkDeviceSize requiredBytes = paletteBytes * kMaxFramesInFlight;
        std::size_t skinnedPrimitiveCount = 0;
        for (const auto& source : sources) {
            if (source.skinIndex < 0 || static_cast<std::size_t>(source.skinIndex) != skin.skinIndex) continue;
            const auto count = source.positions.size();
            if (!detail::hasGpuSkinningInputs(source) || count > skinningMaxBufferRange / sizeof(detail::GpuBindSkinVertex) ||
                (count + detail::kSkinningWorkgroupSize - 1) / detail::kSkinningWorkgroupSize > skinningMaxWorkgroups) {
                return false;
            }
            requiredBytes += count * sizeof(VulkanMeshVertex) * kMaxFramesInFlight;
            if (!gpuBindStreams.contains(&source)) requiredBytes += count * sizeof(detail::GpuBindSkinVertex);
            if (requiredBytes > remaining()) return false;
            ++skinnedPrimitiveCount;
        }
        if (!skinnedPrimitiveCount || paletteBytes > skinningMaxBufferRange || requiredBytes > remaining() ||
            skinnedPrimitiveCount > std::numeric_limits<std::uint32_t>::max() / (3 * kMaxFramesInFlight)) return false;

        skin.primitives.resize(sources.size());
        if (!allocateSkinningDescriptors(skin, static_cast<std::uint32_t>(skinnedPrimitiveCount) * kMaxFramesInFlight)) {
            return false;
        }
        for (auto& palette : skin.paletteBuffers) {
            if (!createBuffer(paletteBytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                    VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT, palette, remaining())) {
                return false;
            }
            skin.allocationBytes += palette.allocationBytes;
            if (!vkOk(vkMapMemory(device, palette.memory, 0, palette.size, 0, &palette.persistentMapping),
                      "vkMapMemory(skinning palette)")) return false;
        }
        for (std::size_t i = 0; i < sources.size(); ++i) {
            const auto& source = sources[i];
            if (source.skinIndex < 0 || static_cast<std::size_t>(source.skinIndex) != skin.skinIndex) continue;
            auto& primitive = skin.primitives[i];
            primitive.bindStream = acquireBindStream(asset.textureSource, i, remaining());
            if (!primitive.bindStream || primitive.bindStream->requiredJoints > skin.palette.size()) return false;
            skin.requiredJointCount = std::max(skin.requiredJointCount, primitive.bindStream->requiredJoints);
            primitive.vertexCount = static_cast<std::uint32_t>(source.positions.size());
            for (auto& output : primitive.outputVertices) {
                if (!createBuffer(source.positions.size() * sizeof(VulkanMeshVertex), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, output, remaining())) {
                    return false;
                }
                skin.allocationBytes += output.allocationBytes;
            }
            if (!writeSkinningDescriptors(skin, primitive)) return false;
        }
        return true;
    }

    void destroyGpuMeshAsset(GpuMeshAsset& asset) {
        if (asset.skinning) {
            gpuSkinningResidentBytes -= asset.skinning->allocationBytes;
            destroySkinningAsset(*asset.skinning);
            asset.skinning.reset();
        }
        for (auto& primitive : asset.primitives) {
            for (auto& buffer : primitive.vertexBuffers) {
                destroyBuffer(buffer);
            }
            destroyBuffer(primitive.indexBuffer);
            primitive.vertexCount = 0;
            primitive.indexCount = 0;
        }
        asset.primitives.clear();
        asset.materialTextures.reset();
        asset.textureSource.reset();
        asset.materials.clear();
        asset.vertexCount = 0;
        asset.indexCount = 0;
    }

    void destroyGpuMeshes() {
        for (auto& [_, asset] : gpuMeshes) {
            destroyGpuMeshAsset(asset);
        }
        gpuMeshes.clear();
        gpuMeshResidency = {};
        pendingMeshUploads.clear();
        pendingDynamicMeshUpdates.clear();
        pendingGpuSkinning.clear();
        std::vector<VulkanMeshVertex>{}.swap(dynamicVertexScratch);
        for (auto& item : deferredMeshDestroys) {
            destroyGpuMeshAsset(item.asset);
        }
        deferredMeshDestroys.clear();
        gpuIndexLods.clear();
        gpuBindStreams.clear();
    }

    void registerMeshResource(const MeshResourceView& resource) {
        if (!resource.handle.isValid() || resource.assetId.empty() || resource.meshData == nullptr) {
            return;
        }

        const auto key = resourceKey(resource.handle);
        const auto existing = gpuMeshes.find(key);
        if (existing != gpuMeshes.end()) {
            existing->second.lastTouchedFrame = frameSerial;
            if (existing->second.state != GpuMeshState::Failed) {
                return;
            }
        }

        const auto pending = std::ranges::find_if(
            pendingMeshUploads,
            [key](const PendingMeshUpload& upload) {
                return resourceKey(upload.resource.handle) == key;
            });
        if (pending != pendingMeshUploads.end()) {
            return;
        }

        GpuMeshAsset placeholder{};
        placeholder.handle = resource.handle;
        placeholder.assetId = std::string(resource.assetId);
        placeholder.usage = resource.usage;
        placeholder.state = GpuMeshState::PendingUpload;
        placeholder.lastTouchedFrame = frameSerial;
        const auto [entry, inserted] = gpuMeshes.try_emplace(key, std::move(placeholder));
        try {
            pendingMeshUploads.push_back(PendingMeshUpload{resource, frameSerial});
        } catch (...) {
            if (inserted) {
                gpuMeshes.erase(entry);
            }
            throw;
        }
        if (!inserted) {
            entry->second = std::move(placeholder);
        }
        gpuMeshResidency.queued(!inserted);
    }

    void releaseMeshResource(MeshResourceHandle handle) {
        if (!handle.isValid()) {
            return;
        }

        const auto key = resourceKey(handle);
        std::erase_if(
            pendingMeshUploads,
            [key](const PendingMeshUpload& upload) {
                return resourceKey(upload.resource.handle) == key;
            });
        detail::discardPendingDynamicMeshUpdate(pendingDynamicMeshUpdates, handle);
        std::erase(pendingGpuSkinning, handle);

        const auto it = gpuMeshes.find(key);
        if (it == gpuMeshes.end()) {
            return;
        }

        const auto state = it->second.state;
        const auto shape = it->second.shape();
        if (state == GpuMeshState::Resident) {
            // Grow the queue before relinquishing the live entry's GPU handles.
            auto& deferred = deferredMeshDestroys.emplace_back();
            deferred.asset = std::move(it->second);
            deferred.retireAfterFrame = frameSerial + kMaxFramesInFlight + 1U;
            ++gpuUploadRetireCount;
        } else {
            destroyGpuMeshAsset(it->second);
        }
        gpuMeshResidency.removed(state, shape);
        gpuMeshes.erase(it);
    }

    [[nodiscard]] bool uploadMeshResource(const PendingMeshUpload& upload) {
        ++gpuUploadAttemptCount;
        const auto key = resourceKey(upload.resource.handle);
        auto assetIt = gpuMeshes.find(key);
        if (assetIt == gpuMeshes.end()) {
            ++gpuUploadFailureCount;
            return false;
        }
        const auto failPendingUpload = [&] {
            assetIt->second.state = GpuMeshState::Failed;
            gpuMeshResidency.uploadFailed();
            ++gpuUploadFailureCount;
            return false;
        };
        if (upload.resource.meshData == nullptr || upload.resource.meshData->primitives.empty()) {
            return failPendingUpload();
        }

        GpuMeshAsset asset{};
        asset.handle = upload.resource.handle;
        asset.assetId = std::string(upload.resource.assetId);
        asset.usage = upload.resource.usage;
        asset.primitives.reserve(upload.resource.meshData->primitives.size());
        asset.materials = upload.resource.meshData->materials;
        asset.textureSource = upload.resource.meshData;
        asset.state = GpuMeshState::PendingUpload;
        asset.lastTouchedFrame = frameSerial;

        for (const auto& primitiveData : upload.resource.meshData->primitives) {
            GpuMeshPrimitive gpuPrimitive{};
            const auto materialIndex = static_cast<std::size_t>(primitiveData.materialIndex);
            const bool opaque = materialIndex >= asset.materials.size() || asset.materials[materialIndex].alphaMode == "OPAQUE";
            if (!uploadMeshPrimitive(primitiveData, upload.resource.usage, opaque, gpuPrimitive)) {
                destroyGpuMeshAsset(asset);
                return failPendingUpload();
            }
            asset.vertexCount += primitiveData.positions.size();
            asset.indexCount += primitiveData.indices.size();
            asset.hasSpatialIndexRanges |= !gpuPrimitive.spatialIndexRanges.empty();
            asset.primitives.push_back(std::move(gpuPrimitive));
        }

        if (asset.primitives.empty()) {
            return failPendingUpload();
        }
        asset.state = GpuMeshState::Resident;
        asset.refreshCameraBounds(0);
        asset.cameraBounds.fill(asset.cameraBounds.front());

        assetIt->second = std::move(asset);
        const auto& resident = assetIt->second;
        gpuMeshResidency.uploaded(resident.shape());
        ++gpuUploadSuccessCount;
        core::logInfo(
            "render",
            "Vulkan mesh resident: " + resident.assetId +
                " primitives=" + std::to_string(resident.primitives.size()) +
                " vertices=" + std::to_string(resident.vertexCount) +
                " indices=" + std::to_string(resident.indexCount));
        return true;
    }

    [[nodiscard]] bool queueDynamicMeshUpdate(
        MeshResourceHandle handle,
        const assets::GltfMeshData& meshData) {
        ++dynamicVertexUpdateAttemptCount;
        const auto key = resourceKey(handle);
        const auto asset = gpuMeshes.find(key);
        if (asset == gpuMeshes.end() || asset->second.usage != MeshResourceUsage::DynamicVertices ||
            asset->second.state == GpuMeshState::Failed ||
            (asset->second.state == GpuMeshState::Resident &&
                asset->second.primitives.size() != meshData.primitives.size())) {
            ++dynamicVertexUpdateFailureCount;
            return false;
        }

        PendingDynamicMeshUpdate replacement{};
        replacement.handle = handle;
        replacement.primitives.reserve(meshData.primitives.size());
        for (const auto& primitive : meshData.primitives) {
            replacement.primitives.push_back(PendingDynamicPrimitiveUpdate{
                primitive.positions,
                primitive.normals,
            });
        }

        detail::queuePendingDynamicMeshUpdate(pendingDynamicMeshUpdates, std::move(replacement));
        if (auto* skin = asset->second.skinning.get(); skin && skin->pendingSlots) {
            std::erase(pendingGpuSkinning, handle);
            skin->pendingSlots = 0;
        }
        return true;
    }

    [[nodiscard]] bool queueSkinnedMeshUpdate(MeshResourceHandle handle, std::size_t skinIndex,
                                              std::span<const animation::Mat4> palette) {
        const auto reject = [&] {
            ++gpuSkinningFallbackCount;
            return false;
        };
        const auto found = gpuMeshes.find(resourceKey(handle));
        if (found == gpuMeshes.end() || found->second.state != GpuMeshState::Resident ||
            found->second.usage != MeshResourceUsage::DynamicVertices || found->second.gpuSkinningRejected ||
            !ensureSkinningPipeline() || palette.size() > skinningMaxBufferRange / sizeof(animation::Mat4) ||
            !detail::validGpuSkinningPalette(palette)) return reject();
        auto& asset = found->second;
        if (!asset.skinning) {
            if (!std::ranges::any_of(asset.textureSource->primitives, [skinIndex](const auto& primitive) {
                    return primitive.skinIndex >= 0 && static_cast<std::size_t>(primitive.skinIndex) == skinIndex;
                })) return reject();
            auto skin = std::make_unique<GpuSkinningAsset>();
            skin->skinIndex = skinIndex;
            skin->palette.resize(palette.size());
            if (!uploadSkinningAsset(asset, *skin)) {
                destroySkinningAsset(*skin);
                asset.gpuSkinningRejected = true;
                core::logWarning("render", "GPU skinning unavailable for " + asset.assetId + "; using CPU fallback");
                return reject();
            }
            gpuSkinningResidentBytes += skin->allocationBytes;
            asset.skinning = std::move(skin);
        }
        auto& skin = *asset.skinning;
        if (skin.skinIndex != skinIndex || palette.size() != skin.palette.size() ||
            palette.size() < skin.requiredJointCount) return reject();

        if (!skin.pendingSlots) pendingGpuSkinning.push_back(handle);
        std::ranges::copy(palette, skin.palette.begin());
        static_assert(kMaxFramesInFlight < 32);
        skin.pendingSlots = (1U << kMaxFramesInFlight) - 1U;
        detail::discardPendingDynamicMeshUpdate(pendingDynamicMeshUpdates, handle);
        return true;
    }

    void recordGpuSkinning(VkCommandBuffer command) {
        lastGpuSkinningDispatchCount = 0;
        lastGpuSkinnedVertexCount = 0;
        if (pendingGpuSkinning.empty()) return;

        const auto slotBit = 1U << currentFrame;
        std::erase_if(pendingGpuSkinning, [&](MeshResourceHandle handle) {
            const auto found = gpuMeshes.find(resourceKey(handle));
            if (found == gpuMeshes.end() || !found->second.skinning) return true;
            auto& skin = *found->second.skinning;
            if (!(skin.pendingSlots & slotBit)) return false;
            const auto& target = skin.paletteBuffers[currentFrame];
            std::memcpy(target.persistentMapping, skin.palette.data(), static_cast<std::size_t>(target.size));
            if (!lastGpuSkinningDispatchCount) {
                beginDebugRegion(command, "Mesh Skinning", {0.32F, 0.65F, 0.40F, 1.0F});
                vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_COMPUTE, skinningPipeline);
            }
            for (const auto& primitive : skin.primitives) {
                if (!primitive.vertexCount) continue;
                vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_COMPUTE, skinningLayout, 0, 1,
                                        &primitive.descriptors[currentFrame], 0, nullptr);
                vkCmdPushConstants(command, skinningLayout, VK_SHADER_STAGE_COMPUTE_BIT, 0,
                                   sizeof(primitive.vertexCount), &primitive.vertexCount);
                constexpr auto group = detail::kSkinningWorkgroupSize;
                vkCmdDispatch(command, (primitive.vertexCount + group - 1) / group, 1, 1);
                ++lastGpuSkinningDispatchCount;
                lastGpuSkinnedVertexCount += primitive.vertexCount;
            }
            skin.computedSlots[currentFrame] = true;
            skin.pendingSlots &= ~slotBit;
            return !skin.pendingSlots;
        });
        if (lastGpuSkinningDispatchCount) {
            const VkMemoryBarrier barrier{VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr,
                                          VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT};
            vkCmdPipelineBarrier(command, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
                                 0, 1, &barrier, 0, nullptr, 0, nullptr);
            endDebugRegion(command);
        }
    }

    void processDynamicMeshUpdates() {
        if (pendingDynamicMeshUpdates.empty()) {
            return;
        }

        const auto upload = [&](const PendingDynamicMeshUpdate& update, std::size_t safeFrameSlot) {
            using detail::DynamicMeshUploadResult;
            const auto assetIt = gpuMeshes.find(resourceKey(update.handle));
            if (assetIt != gpuMeshes.end() && assetIt->second.state == GpuMeshState::PendingUpload) {
                return DynamicMeshUploadResult::Retry;
            }
            if (assetIt == gpuMeshes.end() || assetIt->second.state != GpuMeshState::Resident ||
                assetIt->second.usage != MeshResourceUsage::DynamicVertices ||
                assetIt->second.primitives.size() != update.primitives.size()) {
                ++dynamicVertexUpdateFailureCount;
                return DynamicMeshUploadResult::Discard;
            }

            bool updated = true;
            for (std::size_t primitiveIndex = 0;
                 primitiveIndex < assetIt->second.primitives.size();
                 ++primitiveIndex) {
                auto& destination = assetIt->second.primitives[primitiveIndex];
                const auto& source = update.primitives[primitiveIndex];
                if (!destination.dynamicVertices || destination.vertexCount != source.positions.size()) {
                    updated = false;
                    break;
                }

                detail::MeshBounds bounds{};
                auto& vertices = dynamicVertexScratch;
                vertices.clear();
                vertices.reserve(source.positions.size());
                for (std::size_t vertexIndex = 0; vertexIndex < source.positions.size(); ++vertexIndex) {
                    const auto position = source.positions[vertexIndex];
                    bounds.include(position);
                    const auto normal = vertexIndex < source.normals.size()
                        ? normalized(source.normals[vertexIndex])
                        : math::Vec3{0.0F, 1.0F, 0.0F};
                    const auto texcoord = vertexIndex < destination.texcoords.size()
                        ? destination.texcoords[vertexIndex]
                        : math::Vec2{position.x, position.z};
                    const auto uv1 = vertexIndex < destination.texcoords1.size() ? destination.texcoords1[vertexIndex]
                                                                                 : math::Vec2{};
                    vertices.push_back(VulkanMeshVertex{
                        {position.x, position.y, position.z},
                        {normal.x, normal.y, normal.z},
                        {texcoord.x, texcoord.y},
                        {uv1.x, uv1.y},
                    });
                }
                const auto& buffer = destination.vertexBuffers[safeFrameSlot];
                if (!detail::copyMappedDynamicVertices(buffer.persistentMapping, buffer.size,
                                                       std::as_bytes(std::span{vertices}))) {
                    updated = false;
                    break;
                }
                destination.bounds[safeFrameSlot] = bounds;
            }

            // A later invalid primitive can leave earlier ones already updated.
            // Keep every bound tied to the vertices actually copied to the slot.
            assetIt->second.refreshCameraBounds(safeFrameSlot);
            if (updated) {
                if (assetIt->second.skinning) assetIt->second.skinning->computedSlots[safeFrameSlot] = false;
                ++dynamicVertexUpdateSuccessCount;
                return DynamicMeshUploadResult::Uploaded;
            } else {
                ++dynamicVertexUpdateFailureCount;
                return DynamicMeshUploadResult::Retry;
            }
        };
        detail::processPendingDynamicMeshUpdates(pendingDynamicMeshUpdates, currentFrame, upload);
    }

    void processMeshUploadQueue(std::size_t maxUploadsPerFrame) {
        if (worldMeshPipeline == VK_NULL_HANDLE || pendingMeshUploads.empty() || maxUploadsPerFrame == 0) {
            return;
        }

        std::size_t processed = 0;
        while (!pendingMeshUploads.empty() && processed < maxUploadsPerFrame) {
            auto upload = pendingMeshUploads.front();
            pendingMeshUploads.erase(pendingMeshUploads.begin());
            (void)uploadMeshResource(upload);
            ++gpuUploadQueueProcessedCount;
            ++processed;
        }
    }

    void processDeferredMeshDestroys() {
        if (deferredMeshDestroys.empty()) {
            return;
        }

        std::erase_if(
            deferredMeshDestroys,
            [this](DeferredGpuMeshDestroy& item) {
                if (item.retireAfterFrame > frameSerial) {
                    return false;
                }
                destroyGpuMeshAsset(item.asset);
                ++gpuUploadDestroyedCount;
                return true;
            });
    }

    [[nodiscard]] MeshResourceStats meshStats() const {
        auto stats = gpuMeshResidency.stats();
        stats.uploadQueueLength = pendingMeshUploads.size();
        stats.deferredDestroyCount = deferredMeshDestroys.size();
        stats.gpuUploadAttemptCount = gpuUploadAttemptCount;
        stats.gpuUploadSuccessCount = gpuUploadSuccessCount;
        stats.gpuUploadFailureCount = gpuUploadFailureCount;
        stats.gpuUploadQueueProcessedCount = gpuUploadQueueProcessedCount;
        stats.gpuUploadRetireCount = gpuUploadRetireCount;
        stats.gpuUploadDestroyedCount = gpuUploadDestroyedCount;
        stats.dynamicVertexUpdateAttemptCount = dynamicVertexUpdateAttemptCount;
        stats.dynamicVertexUpdateSuccessCount = dynamicVertexUpdateSuccessCount;
        stats.dynamicVertexUpdateFailureCount = dynamicVertexUpdateFailureCount;

        return stats;
    }

    [[nodiscard]] bool createSyncObjects() {
        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        for (std::size_t index = 0; index < kMaxFramesInFlight; ++index) {
            VkSemaphore acquireSemaphore = VK_NULL_HANDLE;
            if (!vkOk(vkCreateSemaphore(device, &semaphoreInfo, nullptr, &acquireSemaphore),
                      "vkCreateSemaphore(imageAvailable)")) {
                return false;
            }
            imageAvailable[index] = acquireSemaphore;
            VkFence fence = VK_NULL_HANDLE;
            if (!vkOk(vkCreateFence(device, &fenceInfo, nullptr, &fence), "vkCreateFence")) {
                return false;
            }
            inFlight[index] = fence;
            setObjectName(
                vulkanObjectHandle(imageAvailable[index]),
                VK_OBJECT_TYPE_SEMAPHORE,
                "NovaCore ImageAvailable Semaphore " + std::to_string(index));
            setObjectName(
                vulkanObjectHandle(inFlight[index]),
                VK_OBJECT_TYPE_FENCE,
                "NovaCore InFlight Fence " + std::to_string(index));
        }
        return true;
    }

    [[nodiscard]] UiPushConstants uiConstants(std::array<float, 4> rectOrLine, std::array<float, 4> color) const {
        return UiPushConstants{
            {
                static_cast<float>(std::max<std::uint32_t>(swapchainExtent.width, 1U)),
                static_cast<float>(std::max<std::uint32_t>(swapchainExtent.height, 1U)),
            },
            {},
            rectOrLine,
            color,
        };
    }

    void drawUiRect(VkCommandBuffer commandBuffer, const DebugRect& rect,
                    std::array<std::uint32_t, 2> glyphMask = {}) const {
        if (rect.width <= 0.0F || rect.height <= 0.0F) {
            return;
        }
        auto constants = uiConstants({rect.x, rect.y, rect.width, rect.height}, rect.color);
        constants.glyphRows = glyphMask;
        vkCmdPushConstants(
            commandBuffer,
            uiRectPipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            static_cast<std::uint32_t>(sizeof(UiPushConstants)),
            &constants);
        const auto instances = (glyphMask[0] | glyphMask[1]) != 0 ? 35U : 1U;
        vkCmdDraw(commandBuffer, 6, instances, 0, 0);
    }

    void drawUiLine(VkCommandBuffer commandBuffer, const DebugLine& line) const {
        const auto constants = uiConstants({line.x0, line.y0, line.x1, line.y1}, line.color);
        vkCmdPushConstants(
            commandBuffer,
            uiLinePipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            static_cast<std::uint32_t>(sizeof(UiPushConstants)),
            &constants);
        vkCmdDraw(commandBuffer, 2, 1, 0, 0);
    }

    void drawUiText(VkCommandBuffer commandBuffer, const DebugText& text) const {
        const float pixel = std::max(1.0F, text.scale);
        const float step = pixel * 6.0F;
        float cursorX = text.x;

        for (const char c : text.text) {
            if (c == ' ') {
                cursorX += step;
                continue;
            }

            const auto rows = glyphRows(c);
            std::array<std::uint32_t, 2> mask{};
            for (std::size_t row = 0; row < rows.size(); ++row) {
                mask[row / 4] |= static_cast<std::uint32_t>(rows[row]) << (5 * (row % 4));
            }
            if ((mask[0] | mask[1]) != 0) {
                drawUiRect(commandBuffer, {cursorX, text.y, pixel, pixel, text.color}, mask);
            }
            cursorX += step;
        }
    }

    void prepareDirectionalShadows(const RenderFrameInfo& frame) {
        directionalShadowsPrepared = directionalShadowMap.prepare(currentFrame, frame, swapchainExtent);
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
        materialTexturesPrepared = materialTextureOwner.prepare(frame, swapchainFormat, commandPool, graphicsQueue,
                                                                skyPipeline != VK_NULL_HANDLE);
        if (frame.camera3D.enabled) {
            materialTextureOwner.updateFrame(currentFrame, frame, swapchainExtent, swapchainFormat);
        }
        materialTexturesReady = false;
        lastMaterialTextureDrawCount = 0;
        lastMaterialFallbackDrawCount = 0;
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
        for (const auto& mesh : frame.worldMeshes) {
            if (!mesh.mesh.isValid()) {
                continue;
            }
            const auto found = gpuMeshes.find(resourceKey(mesh.mesh));
            if (found == gpuMeshes.end() || found->second.state != GpuMeshState::Resident) {
                continue;
            }
            auto& asset = found->second;
            if (!asset.attemptedMaterialUpload && asset.textureSource) {
                asset.attemptedMaterialUpload = true;
                asset.materialTextures = materialTextureOwner.upload(*asset.textureSource, commandPool, graphicsQueue);
                if (!asset.materialTextures) {
                    core::logWarning("render",
                                     "Mesh material upload failed; retaining factor rendering for " + asset.assetId);
                    // A pending upload may have suspended all new image work.
                    // Leave later assets unattempted for the next safe prepare.
                    break;
                }
            }
        }
    }

    void recordDirectionalShadows(VkCommandBuffer command, const RenderFrameInfo& frame) {
        directionalShadowsReady = false;
        lastDirectionalShadowCasterDrawCount = 0;
        lastDirectionalShadowDynamicCasterDrawCount = 0;
        lastDirectionalShadowMeshIndexCount = 0;
        lastDirectionalShadowLodReducedIndices = 0;
        if (!directionalShadowsPrepared) {
            return;
        }
        const auto& lightFromWorld = directionalShadowMap.lightCamera().viewProjection;
        beginDebugRegion(command, "Directional Shadow Depth", {0.40F, 0.36F, 0.18F, 1.0F});
        directionalShadowMap.begin(command, currentFrame);
        for (const auto& box : frame.worldBoxes) {
            if (!box.castsShadow || !detail::shadowCasterBoxVisible(lightFromWorld, box.center, box.halfExtents)) {
                continue;
            }
            directionalShadowMap.drawBox(command, box);
            ++lastDirectionalShadowCasterDrawCount;
        }
        float lodPixelsAtOneMeter = 0.0F;
        for (const auto& mesh : frame.worldMeshes) {
            if (!mesh.castsShadow || mesh.layer != RenderMeshLayer::World || !mesh.mesh.isValid() ||
                !detail::finiteVec3(mesh.position) || !detail::meshNormalTransform(mesh)) {
                continue;
            }
            const auto uploaded = gpuMeshes.find(resourceKey(mesh.mesh));
            if (uploaded == gpuMeshes.end() || uploaded->second.state != GpuMeshState::Resident) {
                continue;
            }
            const auto lightFromLocal = detail::multiply(lightFromWorld, modelMatrixForMesh(mesh));
            const auto& asset = uploaded->second;
            const bool useRanges = frame.worldMeshRangeCulling && asset.hasSpatialIndexRanges;
            const auto lightFrustum = useRanges ? detail::cameraFrustum(lightFromLocal) : detail::CameraFrustum{};
            const auto lod = geometryLodForMesh(mesh, frame.camera3D, swapchainExtent, true, lodPixelsAtOneMeter);
            for (std::size_t index = 0; index < asset.primitives.size(); ++index) {
                const auto& primitive = asset.primitives[index];
                const auto& vertices = asset.drawVertices(index, currentFrame);
                const auto indices = primitive.drawIndices(lod);
                if (vertices.buffer == VK_NULL_HANDLE || indices.buffer == VK_NULL_HANDLE || indices.count == 0 ||
                    (!asset.hasGpuPrimitive(index, currentFrame) &&
                     !detail::shadowCasterBoundsVisible(lightFromLocal, primitive.bounds[currentFrame]))) {
                    continue;
                }
                auto visible = detail::VisibleMeshIndexRanges::full(indices.count);
                // Upload creates these bounds only for static, opaque full-detail index streams.
                // Evaluate the caster in light clip space, independently of the viewing direction.
                if (useRanges && indices.count == primitive.indexCount && !primitive.spatialIndexRanges.empty() &&
                    lightFrustum.classify(detail::cameraBounds(primitive.bounds[currentFrame])) == detail::FrustumRelation::Intersecting) {
                    visible = detail::selectVisibleIndexRanges(primitive.spatialIndexRanges, lightFrustum);
                    if (visible.drawCount == 0) continue;
                }
                directionalShadowMap.drawMesh(command, lightFromLocal, vertices.buffer, indices.buffer, visible);
                lastDirectionalShadowMeshIndexCount += visible.submittedIndices;
                lastDirectionalShadowLodReducedIndices += primitive.indexCount - indices.count;
                uploaded->second.lastTouchedFrame = frameSerial;
                lastDirectionalShadowCasterDrawCount += visible.drawCount;
                if (primitive.dynamicVertices) {
                    lastDirectionalShadowDynamicCasterDrawCount += visible.drawCount;
                }
            }
        }
        directionalShadowMap.end(command);
        endDebugRegion(command);
        directionalShadowsReady = true;
    }

    void drawMeshLayer(
        VkCommandBuffer commandBuffer,
        const RenderFrameInfo& frame,
        RenderMeshLayer layer,
        const Mat4& viewProjection) {
        const bool shadowed = directionalShadowsPrepared && layer == RenderMeshLayer::World;
        const bool world = layer == RenderMeshLayer::World;
        const bool cull = world && frame.worldMeshFrustumCulling;
        const auto worldFrustum = cull ? detail::cameraFrustum(viewProjection) : detail::CameraFrustum{};
        detail::VulkanMeshBindings bindings;
        float lodPixelsAtOneMeter = 0.0F;
        for (const auto& mesh : frame.worldMeshes) {
            if (mesh.layer != layer || !mesh.mesh.isValid()) {
                continue;
            }
            const auto normalTransform = detail::meshNormalTransform(mesh);
            if (!normalTransform) {
                if (!loggedInvalidMeshTransform) {
                    core::logWarning(
                        "render", "Mesh draw skipped: non-finite rotation or singular/non-finite instance scale");
                    loggedInvalidMeshTransform = true;
                }
                continue;
            }

            const auto uploaded = gpuMeshes.find(resourceKey(mesh.mesh));
            if (uploaded == gpuMeshes.end() || uploaded->second.state != GpuMeshState::Resident) {
                continue;
            }
            const auto model = modelMatrixForMesh(mesh);
            const auto& asset = uploaded->second;
            // Bind and older CPU bounds cannot enclose a newly computed palette.
            const auto relation = cull && !asset.hasGpuPose(currentFrame)
                ? worldFrustum.classify(detail::worldCameraBounds(asset.cameraBounds[currentFrame], model))
                : detail::FrustumRelation::Inside;
            if (world) {
                ++worldMeshVisibility.residentInstances;
                worldMeshVisibility.candidatePrimitives += asset.primitives.size();
                if (relation == detail::FrustumRelation::Outside) {
                    ++worldMeshVisibility.culledInstances;
                    worldMeshVisibility.culledPrimitives += asset.primitives.size();
                    continue;
                }
            }
            const auto clip = multiply(viewProjection, model);
            // Resolve partial, multi-primitive assets in local space. All
            // primitives share these planes and the MVP used by the shader.
            const bool testPrimitives = relation == detail::FrustumRelation::Intersecting &&
                (asset.primitives.size() > 1 || (frame.worldMeshRangeCulling && asset.hasSpatialIndexRanges));
            const auto localFrustum = testPrimitives ? detail::cameraFrustum(clip) : detail::CameraFrustum{};
            const auto culledBefore = worldMeshVisibility.culledPrimitives;
            uploaded->second.lastTouchedFrame = frameSerial;
            const auto& materials = uploaded->second.materialTextures;
            const bool prepared = materialTexturesPrepared && materials;
            const auto lod = world ? geometryLodForMesh(mesh, frame.camera3D, swapchainExtent, false, lodPixelsAtOneMeter)
                                   : detail::GeometryLod::Full;

            for (std::size_t index = 0; index < asset.primitives.size(); ++index) {
                const auto& primitive = asset.primitives[index];
                const auto& vertexBuffer = asset.drawVertices(index, currentFrame);
                const auto indices = primitive.drawIndices(lod);
                if (vertexBuffer.buffer == VK_NULL_HANDLE || indices.buffer == VK_NULL_HANDLE || indices.count == 0) {
                    continue;
                }
                const auto primitiveRelation = testPrimitives
                    ? localFrustum.classify(detail::cameraBounds(primitive.bounds[currentFrame]))
                    : detail::FrustumRelation::Inside;
                if (primitiveRelation == detail::FrustumRelation::Outside) {
                    ++worldMeshVisibility.culledPrimitives;
                    continue;
                }
                detail::VisibleMeshIndexRanges visible;
                if (indices.count == primitive.indexCount && primitiveRelation == detail::FrustumRelation::Intersecting &&
                    frame.worldMeshRangeCulling && !primitive.spatialIndexRanges.empty() && mesh.color[3] >= 1.0F) {
                    visible = detail::selectVisibleIndexRanges(primitive.spatialIndexRanges, localFrustum);
                    worldMeshVisibility.culledRangeIndices += primitive.indexCount - visible.submittedIndices;
                    if (visible.drawCount == 0) {
                        ++worldMeshVisibility.culledPrimitives;
                        continue;
                    }
                } else {
                    visible = detail::VisibleMeshIndexRanges::full(indices.count);
                }

                const bool hasMaps = prepared && materialTextureOwner.hasTextures(*materials, primitive.materialIndex);
                // Keep factor-only arms, sights and unsupported viewmodel materials on their existing presentation.
                const bool textured = prepared && (layer == RenderMeshLayer::World || hasMaps);
                const bool environment = textured && skyEnvironmentPrepared;
                const auto layout =
                    environment ? (shadowed ? worldMeshEnvironmentShadowedPipelineLayout : worldMeshEnvironmentPipelineLayout) :
                    textured ? (shadowed ? worldMeshTexturedShadowedPipelineLayout : worldMeshTexturedPipelineLayout)
                             : (shadowed ? worldMeshShadowedPipelineLayout : worldMeshPipelineLayout);
                const auto pipeline =
                    environment ? (shadowed ? worldMeshEnvironmentShadowedPipeline : worldMeshEnvironmentPipeline) :
                    textured ? (shadowed ? worldMeshTexturedShadowedPipeline : worldMeshTexturedPipeline)
                             : (shadowed ? worldMeshShadowedPipeline : worldMeshPipeline);
                bindings.apply(commandBuffer, currentFrame, layer, pipeline, layout, materialTextureOwner,
                               directionalShadowMap, environment, shadowed, textured ? materials.get() : nullptr,
                               primitive.materialIndex, mesh);
                const assets::GltfMaterialData* gltfMaterial = nullptr;
                auto primitiveColor = mesh.color;
                if (primitive.materialIndex >= 0 &&
                    static_cast<std::size_t>(primitive.materialIndex) < uploaded->second.materials.size()) {
                    gltfMaterial = &uploaded->second.materials[static_cast<std::size_t>(primitive.materialIndex)];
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
                    primitiveColor,
                    gltfMaterial);
                vkCmdPushConstants(commandBuffer, layout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                                   static_cast<std::uint32_t>(sizeof(WorldMeshPushConstants)), &constants);

                const VkBuffer vertexBuffers[] = {vertexBuffer.buffer};
                const VkDeviceSize offsets[] = {0};
                vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets);
                vkCmdBindIndexBuffer(commandBuffer, indices.buffer, 0, VK_INDEX_TYPE_UINT32);
                for (std::size_t draw = 0; draw < visible.drawCount; ++draw) {
                    const auto& range = visible.ranges[draw];
                    vkCmdDrawIndexed(commandBuffer, range.indexCount, 1, range.firstIndex, 0, 0);
                }
                if (world) worldMeshVisibility.lodReducedIndices += primitive.indexCount - indices.count;
                if (world) {
                    worldMeshVisibility.indexedDraws += visible.drawCount;
                    worldMeshVisibility.submittedIndices += visible.submittedIndices;
                }
                if (environment) {
                    lastSkyEnvironmentDrawCount += visible.drawCount;
                }
                if (frame.materialTexturesEnabled) {
                    if (hasMaps) {
                        lastMaterialTextureDrawCount += visible.drawCount;
                        if (layer == RenderMeshLayer::ViewModel && !loggedTexturedViewModel) {
                            core::logInfo("render", "Vulkan textured viewmodel draw: " + uploaded->second.assetId);
                            loggedTexturedViewModel = true;
                        }
                    }
                    if (!textured || materialTextureOwner.usesFallback(*uploaded->second.materialTextures,
                                                                       primitive.materialIndex)) {
                        lastMaterialFallbackDrawCount += visible.drawCount;
                    }
                }
            }
            if (testPrimitives && worldMeshVisibility.culledPrimitives - culledBefore == asset.primitives.size()) {
                ++worldMeshVisibility.culledInstances;
            }
        }
        if (world) {
            worldMeshVisibility.pipelineBinds = bindings.pipelineBinds;
            worldMeshVisibility.descriptorBinds = bindings.descriptorBinds;
        }
    }

    void recordSky(VkCommandBuffer commandBuffer, const RenderFrameInfo& frame) {
        if (!skyPipeline || !frame.sky.enabled) return;
        if (!loggedSkySubmission) {
            core::logInfo("render", "Vulkan sky draw submission active");
            loggedSkySubmission = true;
        }
        beginDebugRegion(commandBuffer, "Sky", {0.08F, 0.32F, 0.92F, 1.0F});
        const auto constants = pushConstantsForSky(frame.sky, frame.camera3D, frame.lighting, swapchainExtent);
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, skyPipeline);
        vkCmdPushConstants(
            commandBuffer,
            skyPipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            static_cast<std::uint32_t>(sizeof(SkyPushConstants)),
            &constants);
        vkCmdDraw(commandBuffer, 3, 1, 0, 0);
        endDebugRegion(commandBuffer);
    }

    void drawTranslucentQuad(VkCommandBuffer commandBuffer, const TranslucentQuadPushConstants& constants) {
        vkCmdPushConstants(
            commandBuffer,
            contactShadowPipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            static_cast<std::uint32_t>(sizeof(TranslucentQuadPushConstants)),
            &constants);
        vkCmdDraw(commandBuffer, 6, 1, 0, 0);
    }

    void recordContactShadows(VkCommandBuffer commandBuffer, const RenderFrameInfo& frame) {
        if (lastContactShadowCount == 0) return;
        if (!loggedContactShadowSubmission) {
            core::logInfo(
                "render",
                "Vulkan contact shadow submission active: shadows=" + std::to_string(frame.contactShadows.size()));
            loggedContactShadowSubmission = true;
        }
        beginDebugRegion(commandBuffer, "Contact Shadows", {0.28F, 0.24F, 0.36F, 1.0F});
        const auto viewProjection = viewProjectionForCamera(frame.camera3D, swapchainExtent);
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, contactShadowPipeline);
        for (const auto& shadow : frame.contactShadows) {
            drawTranslucentQuad(commandBuffer, pushConstantsForContactShadow(viewProjection, shadow, frame.lighting));
        }
        endDebugRegion(commandBuffer);
    }

    void recordLightImpulses(VkCommandBuffer commandBuffer, const RenderFrameInfo& frame,
                             const RenderCamera3D& camera, RenderMeshLayer layer) {
        if (frame.debugView != RenderDebugView::Lit || !contactShadowPipeline || !camera.enabled ||
            frame.lightImpulses.empty()) return;
        const auto first = std::ranges::find(frame.lightImpulses, layer, &RenderLightImpulse3D::layer);
        if (first == frame.lightImpulses.end()) return;
        const auto basis = detail::cameraFrame(camera);
        const auto projection = detail::cameraProjection(camera, swapchainExtent.width, swapchainExtent.height);
        const auto viewProjection = viewProjectionForCamera(camera, swapchainExtent);
        bool drewImpulse = false;
        for (auto current = first; current != frame.lightImpulses.end(); ++current) {
            const auto& impulse = *current;
            if (impulse.layer != layer || !(impulse.emission[3] > 0.0F) ||
                !(impulse.halfExtents.x > 0.0F && impulse.halfExtents.y > 0.0F)) continue;
            const auto toCenter = impulse.center - camera.position;
            const float depth = toCenter.x * basis.forward.x + toCenter.y * basis.forward.y +
                                toCenter.z * basis.forward.z;
            if (!(depth > projection.nearPlane && depth < projection.farPlane)) continue;
            // Bound screen coverage even if a socket gets pushed almost to the near plane.
            const float maxHalfExtent = depth * 0.065F * std::min(projection.horizontalRayScale, projection.verticalRayScale);
            const auto right = basis.right * std::min(impulse.halfExtents.x, maxHalfExtent);
            const auto up = basis.up * std::min(impulse.halfExtents.y, maxHalfExtent);
            if (!drewImpulse) {
                beginDebugRegion(commandBuffer, "Light Impulses", {0.94F, 0.58F, 0.20F, 1.0F});
                vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, contactShadowPipeline);
                drewImpulse = true;
            }
            drawTranslucentQuad(commandBuffer, {
                viewProjection.value,
                {impulse.center.x, impulse.center.y, impulse.center.z, -1.0F},
                {right.x, right.y, right.z, 0.0F},
                {up.x, up.y, up.z, 0.0F},
                impulse.emission,
            });
        }
        if (drewImpulse) endDebugRegion(commandBuffer);
    }

    void recordViewModel(VkCommandBuffer commandBuffer, const RenderFrameInfo& frame) {
        if (!worldMeshPipeline || !frame.camera3D.enabled) return;
        const bool hasViewModel = std::ranges::any_of(frame.worldMeshes, [](const RenderMesh3D& mesh) {
            return mesh.layer == RenderMeshLayer::ViewModel;
        });
        if (!hasViewModel && !std::ranges::any_of(frame.lightImpulses, [](const RenderLightImpulse3D& impulse) {
                return impulse.layer == RenderMeshLayer::ViewModel;
            })) return;
        beginDebugRegion(commandBuffer, "View Model", {0.94F, 0.62F, 0.20F, 1.0F});
        VkClearAttachment depthClear{};
        depthClear.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        depthClear.clearValue.depthStencil = {1.0F, 0};
        VkClearRect clearRect{};
        clearRect.rect = VkRect2D{{0, 0}, swapchainExtent};
        clearRect.layerCount = 1;
        vkCmdClearAttachments(commandBuffer, 1, &depthClear, 1, &clearRect);

        const auto camera = detail::viewModelCamera(frame.camera3D);
        if (hasViewModel) {
            drawMeshLayer(commandBuffer, frame, RenderMeshLayer::ViewModel, viewProjectionForCamera(camera, swapchainExtent));
        }
        recordLightImpulses(commandBuffer, frame, camera, RenderMeshLayer::ViewModel);
        endDebugRegion(commandBuffer);
    }

    void recordCommandBuffer(VkCommandBuffer commandBuffer, std::uint32_t imageIndex, const RenderFrameInfo& frame) {
        lastSkyEnvironmentDrawCount = 0;
        skyEnvironmentReflectionsReady = false;
        lastMaterialTextureDrawCount = 0;
        lastMaterialFallbackDrawCount = 0;
        materialTexturesReady = false;
        lastSkyDrawCount = (skyPipeline != VK_NULL_HANDLE && frame.sky.enabled) ? 1U : 0U;
        lastContactShadowCount = frame.debugView == RenderDebugView::Lit && contactShadowPipeline &&
            frame.camera3D.enabled && frame.lighting.contactShadowsEnabled
            ? frame.contactShadows.size()
            : 0U;
        lastWorldBoxCount = frame.worldBoxes.size();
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
        gpuTimers.begin(commandBuffer, currentFrame, frame.gpuTimingEnabled);
        recordGpuSkinning(commandBuffer);
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterSkinning);
        recordDirectionalShadows(commandBuffer, frame);
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterShadow);

        std::array<VkClearValue, 2> clearValues{};
        clearValues[0].color = {{frame.clearColor[0], frame.clearColor[1], frame.clearColor[2], frame.clearColor[3]}};
        clearValues[1].depthStencil = {1.0F, 0};

        VkRenderPassBeginInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassInfo.renderPass = renderPass;
        renderPassInfo.framebuffer = framebuffers[imageIndex];
        renderPassInfo.renderArea.offset = {0, 0};
        renderPassInfo.renderArea.extent = swapchainExtent;
        renderPassInfo.clearValueCount = static_cast<std::uint32_t>(clearValues.size());
        renderPassInfo.pClearValues = clearValues.data();

        vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
        beginDebugRegion(commandBuffer, "World Render Pass", {0.18F, 0.42F, 0.75F, 1.0F});

        if (worldBoxPipeline != VK_NULL_HANDLE && frame.camera3D.enabled && !frame.worldBoxes.empty()) {
            if (!loggedWorldDrawSubmission) {
                core::logInfo(
                    "render",
                    "Vulkan world box draw submission active: boxes=" + std::to_string(frame.worldBoxes.size()));
                loggedWorldDrawSubmission = true;
            }
            beginDebugRegion(commandBuffer, "World Boxes", {0.24F, 0.72F, 0.42F, 1.0F});
            const auto viewProjection = viewProjectionForCamera(frame.camera3D, swapchainExtent);
            const auto boxLayout = directionalShadowsPrepared ? worldBoxShadowedPipelineLayout : worldBoxPipelineLayout;
            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                              directionalShadowsPrepared ? worldBoxShadowedPipeline : worldBoxPipeline);
            materialTextureOwner.bindFrame(commandBuffer, boxLayout, currentFrame, RenderMeshLayer::World);
            for (const auto& box : frame.worldBoxes) {
                if (directionalShadowsPrepared) {
                    directionalShadowMap.bindReceiver(commandBuffer, boxLayout, currentFrame, box.receivesShadow);
                }
                const auto constants = pushConstantsForBox(viewProjection, box, frame.lighting);
                vkCmdPushConstants(commandBuffer, boxLayout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                                   0, static_cast<std::uint32_t>(sizeof(WorldBoxPushConstants)), &constants);
                vkCmdDraw(commandBuffer, 36, 1, 0, 0);
            }
            endDebugRegion(commandBuffer);
        }

        if (worldMeshPipeline != VK_NULL_HANDLE && frame.camera3D.enabled && !frame.worldMeshes.empty()) {
            if (!loggedWorldMeshSubmission) {
                core::logInfo(
                    "render",
                    "Vulkan world mesh draw submission active: meshes=" + std::to_string(frame.worldMeshes.size()));
                loggedWorldMeshSubmission = true;
            }

            beginDebugRegion(commandBuffer, "World Meshes", {0.94F, 0.62F, 0.20F, 1.0F});
            const auto viewProjection = viewProjectionForCamera(frame.camera3D, swapchainExtent);
            drawMeshLayer(commandBuffer, frame, RenderMeshLayer::World, viewProjection);

            endDebugRegion(commandBuffer);
        }

        // Keep world depth for the background and projected shadows until the viewmodel resets it.
        recordSky(commandBuffer, frame);
        recordContactShadows(commandBuffer, frame);
        recordLightImpulses(commandBuffer, frame, frame.camera3D, RenderMeshLayer::World);
        recordViewModel(commandBuffer, frame);

        if (worldLinePipeline != VK_NULL_HANDLE && frame.camera3D.enabled && !frame.worldLines.empty()) {
            if (!loggedWorldLineSubmission) {
                core::logInfo(
                    "render",
                    "Vulkan world line draw submission active: lines=" + std::to_string(frame.worldLines.size()));
                loggedWorldLineSubmission = true;
            }

            beginDebugRegion(commandBuffer, "World Lines", {0.66F, 0.44F, 0.96F, 1.0F});
            const auto viewProjection = viewProjectionForCamera(frame.camera3D, swapchainExtent);
            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, worldLinePipeline);
            for (const auto& line : frame.worldLines) {
                const auto constants = pushConstantsForLine(viewProjection, line);
                vkCmdPushConstants(
                    commandBuffer,
                    worldLinePipelineLayout,
                    VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                    0,
                    static_cast<std::uint32_t>(sizeof(WorldLinePushConstants)),
                    &constants);
                vkCmdDraw(commandBuffer, 2, 1, 0, 0);
            }
            endDebugRegion(commandBuffer);
        }

        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterWorld);
        if (bloomPipeline && frame.debugView == RenderDebugView::Lit && frame.camera3D.enabled && std::isfinite(frame.bloomStrength) &&
            frame.bloomStrength > 0.0F && std::isfinite(frame.bloomThreshold)) {
            vkCmdEndRenderPass(commandBuffer);
            bloom.downsample(commandBuffer, currentFrame, swapchainImages[imageIndex], VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
            renderPassInfo.renderPass = overlayPass;
            renderPassInfo.clearValueCount = 0;
            renderPassInfo.pClearValues = nullptr;
            vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
            bloom.composite(commandBuffer, currentFrame, bloomPipeline, bloomPipelineLayout,
                           std::clamp(frame.bloomStrength, 0.0F, 1.0F), std::clamp(frame.bloomThreshold, 0.0F, 0.99F));
        }
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::AfterPost);
        if (uiRectPipeline != VK_NULL_HANDLE && (!frame.debugRects.empty() || !frame.debugTexts.empty())) {
            if (!loggedUiSubmission) {
                core::logInfo(
                    "render",
                    "Vulkan UI draw submission active: rects=" + std::to_string(frame.debugRects.size()) +
                        " texts=" + std::to_string(frame.debugTexts.size()) +
                        " lines=" + std::to_string(frame.debugLines.size()));
                loggedUiSubmission = true;
            }

            beginDebugRegion(commandBuffer, "UI Rects Text", {0.84F, 0.84F, 0.18F, 1.0F});
            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, uiRectPipeline);
            for (const auto& rect : frame.debugRects) {
                drawUiRect(commandBuffer, rect);
            }
            for (const auto& text : frame.debugTexts) {
                drawUiText(commandBuffer, text);
            }
            endDebugRegion(commandBuffer);
        }

        if (uiLinePipeline != VK_NULL_HANDLE && !frame.debugLines.empty()) {
            beginDebugRegion(commandBuffer, "UI Lines", {0.90F, 0.46F, 0.28F, 1.0F});
            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, uiLinePipeline);
            for (const auto& line : frame.debugLines) {
                drawUiLine(commandBuffer, line);
            }
            endDebugRegion(commandBuffer);
        }

        endDebugRegion(commandBuffer);
        materialTexturesReady = lastMaterialTextureDrawCount > 0;
        skyEnvironmentReflectionsReady = lastSkyEnvironmentDrawCount > 0;
        lastUiGeometryDrawCount = uiRenderer.record(commandBuffer, frame.ui, currentFrame, swapchainExtent);
        vkCmdEndRenderPass(commandBuffer);
        gpuTimers.mark(commandBuffer, decltype(gpuTimers)::End);

        if (frameCapture) frameCapture->record(commandBuffer, swapchainImages[imageIndex]);
        imageLayouts[imageIndex] = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        vkEndCommandBuffer(commandBuffer);
    }

    void destroySwapchainResources() {
        if (device == VK_NULL_HANDLE) {
            return;
        }
        vkDestroyPipeline(device, bloomPipeline, nullptr);
        vkDestroyPipelineLayout(device, bloomPipelineLayout, nullptr);
        vkDestroyRenderPass(device, overlayPass, nullptr);
        bloom.destroy(device);
        bloomPipeline = VK_NULL_HANDLE;
        bloomPipelineLayout = VK_NULL_HANDLE;
        overlayPass = VK_NULL_HANDLE;
        triedBloom = false;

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
        lastMaterialTextureDrawCount = 0;
        lastMaterialFallbackDrawCount = 0;
        for (auto* pipeline : {&worldMeshShadowedPipeline, &worldBoxShadowedPipeline, &worldMeshTexturedPipeline,
                               &worldMeshTexturedShadowedPipeline, &worldMeshEnvironmentPipeline,
                               &worldMeshEnvironmentShadowedPipeline}) {
            if (*pipeline != VK_NULL_HANDLE) {
                vkDestroyPipeline(device, *pipeline, nullptr);
                *pipeline = VK_NULL_HANDLE;
            }
        }
        for (auto* layout : {&worldMeshShadowedPipelineLayout, &worldBoxShadowedPipelineLayout,
                             &worldMeshTexturedPipelineLayout, &worldMeshTexturedShadowedPipelineLayout,
                             &worldMeshEnvironmentPipelineLayout, &worldMeshEnvironmentShadowedPipelineLayout}) {
            if (*layout != VK_NULL_HANDLE) {
                vkDestroyPipelineLayout(device, *layout, nullptr);
                *layout = VK_NULL_HANDLE;
            }
        }
        directionalShadowMap.shutdown();
        uiRenderer.shutdown();
        if (uiLinePipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(device, uiLinePipeline, nullptr);
            uiLinePipeline = VK_NULL_HANDLE;
        }

        if (uiLinePipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(device, uiLinePipelineLayout, nullptr);
            uiLinePipelineLayout = VK_NULL_HANDLE;
        }

        if (uiRectPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(device, uiRectPipeline, nullptr);
            uiRectPipeline = VK_NULL_HANDLE;
        }

        if (uiRectPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(device, uiRectPipelineLayout, nullptr);
            uiRectPipelineLayout = VK_NULL_HANDLE;
        }

        if (worldMeshPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(device, worldMeshPipeline, nullptr);
            worldMeshPipeline = VK_NULL_HANDLE;
        }

        if (worldMeshPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(device, worldMeshPipelineLayout, nullptr);
            worldMeshPipelineLayout = VK_NULL_HANDLE;
        }

        if (worldLinePipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(device, worldLinePipeline, nullptr);
            worldLinePipeline = VK_NULL_HANDLE;
        }

        if (worldLinePipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(device, worldLinePipelineLayout, nullptr);
            worldLinePipelineLayout = VK_NULL_HANDLE;
        }

        if (worldBoxPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(device, worldBoxPipeline, nullptr);
            worldBoxPipeline = VK_NULL_HANDLE;
        }

        if (worldBoxPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(device, worldBoxPipelineLayout, nullptr);
            worldBoxPipelineLayout = VK_NULL_HANDLE;
        }

        if (contactShadowPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(device, contactShadowPipeline, nullptr);
            contactShadowPipeline = VK_NULL_HANDLE;
        }

        if (contactShadowPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(device, contactShadowPipelineLayout, nullptr);
            contactShadowPipelineLayout = VK_NULL_HANDLE;
        }

        if (skyPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(device, skyPipeline, nullptr);
            skyPipeline = VK_NULL_HANDLE;
        }

        if (skyPipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(device, skyPipelineLayout, nullptr);
            skyPipelineLayout = VK_NULL_HANDLE;
        }

        for (auto framebuffer : framebuffers) {
            if (framebuffer != VK_NULL_HANDLE) {
                vkDestroyFramebuffer(device, framebuffer, nullptr);
            }
        }
        framebuffers.clear();

        if (renderPass != VK_NULL_HANDLE) {
            vkDestroyRenderPass(device, renderPass, nullptr);
            renderPass = VK_NULL_HANDLE;
        }

        if (depthImageView != VK_NULL_HANDLE) {
            vkDestroyImageView(device, depthImageView, nullptr);
            depthImageView = VK_NULL_HANDLE;
        }

        if (depthImage != VK_NULL_HANDLE) {
            vkDestroyImage(device, depthImage, nullptr);
            depthImage = VK_NULL_HANDLE;
        }

        if (depthMemory != VK_NULL_HANDLE) {
            vkFreeMemory(device, depthMemory, nullptr);
            depthMemory = VK_NULL_HANDLE;
        }

        for (auto imageView : swapchainImageViews) {
            if (imageView != VK_NULL_HANDLE) {
                vkDestroyImageView(device, imageView, nullptr);
            }
        }
        swapchainImageViews.clear();
        renderFinished.clear([&](VkSemaphore semaphore) { vkDestroySemaphore(device, semaphore, nullptr); });
        swapchainImages.clear();
        imageLayouts.clear();

        if (swapchain != VK_NULL_HANDLE) {
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
            presentTiming.endSwapchain(device, swapchain);
#endif
            vkDestroySwapchainKHR(device, swapchain, nullptr);
            swapchain = VK_NULL_HANDLE;
        }
    }

    [[nodiscard]] bool createSwapchainResources(platform::Window& window) {
        if (!createSwapchain(window) ||
            !createPresentSemaphores() ||
            !createImageViews() ||
            !createRenderPass() ||
            !createDepthResources() ||
            !createFramebuffers()) {
            destroySwapchainResources();
            return false;
        }

        if (!materialTextureOwnerInitialized) {
            if (!materialTextureOwner.create(physicalDevice, device, kMaxFramesInFlight,
                                             materialSamplerAnisotropyEnabled)) {
                core::logWarning("render", "Vulkan world frame descriptors could not be created");
                destroySwapchainResources();
                return false;
            }
            materialTextureOwnerInitialized = true;
        }
        (void)directionalShadowMap.create(physicalDevice, device, kMaxFramesInFlight);
        (void)createFullscreenPipeline();
        (void)createWorldBoxPipeline();
        (void)createContactShadowPipeline();
        (void)createWorldLinePipeline();
        (void)createWorldMeshPipeline();
        (void)createUiRectPipeline();
        (void)createUiLinePipeline();
        uiGeometryReady = uiRenderer.create(physicalDevice, device, renderPass, swapchainFormat);
        return true;
    }

    [[nodiscard]] bool recreateSwapchain() {
        const ScopedCpuTiming timer(cpuTimings, &RenderCpuTimings::swapchainRecreateMs);
        if (device == VK_NULL_HANDLE || ownerWindow == nullptr) {
            return false;
        }

        frameActive = false;
        materialTextureOwner.finishPendingUpload();
        if (!vkOk(vkDeviceWaitIdle(device), "vkDeviceWaitIdle(recreateSwapchain)")) {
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

        if (frameCapture) frameCapture->checkSurface(swapchainExtent, swapchainFormat, canReadSceneColor);
        ++swapchainRecreateCount;
        core::logInfo(
            "render",
            "Vulkan swapchain recreated: " + std::to_string(swapchainExtent.width) + "x" +
                std::to_string(swapchainExtent.height) + " count=" + std::to_string(swapchainRecreateCount));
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
VulkanBackend& VulkanBackend::operator=(VulkanBackend&&) noexcept = default;

bool VulkanBackend::create(platform::Window& window, std::array<float, 4> clearColor) {
    impl_->clearColor = clearColor;

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    impl_->ownerWindow = &window;
    if (window.isHeadless()) {
        core::logWarning("render", "Vulkan backend skipped because the window is headless");
        return false;
    }

    if (!impl_->createInstance() ||
        !impl_->createSurface(window) ||
        !impl_->selectPhysicalDevice() ||
        !impl_->createLogicalDevice() ||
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
    if (!impl_->isReady || impl_->device == VK_NULL_HANDLE || impl_->swapchain == VK_NULL_HANDLE) {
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
        return impl_->desiredSwapchainExtentForWindow();
    });
    if (desired && (desired->width != impl_->swapchainExtent.width || desired->height != impl_->swapchainExtent.height)) {
        const auto stress = evaluateRenderSwapchainExtentStress(
                impl_->swapchainExtent.width,
                impl_->swapchainExtent.height,
                desired->width,
                desired->height);
        impl_->requestedSwapchainWidth = stress.requestedWidth;
        impl_->requestedSwapchainHeight = stress.requestedHeight;
        ++impl_->swapchainExtentMismatchCount;
        ++impl_->skippedFrameCount;
        core::logWarning(
            "render",
            "Vulkan swapchain extent mismatch: current=" +
                std::to_string(impl_->swapchainExtent.width) + "x" +
                std::to_string(impl_->swapchainExtent.height) + " requested=" +
                std::to_string(impl_->requestedSwapchainWidth) + "x" +
                std::to_string(impl_->requestedSwapchainHeight));
        (void)impl_->recreateSwapchain();
        impl_->frameActive = false;
        return;
    }

    const VkResult fenceResult = timeCpuCall(timings, &RenderCpuTimings::fenceWaitMs, [&] {
        return vkWaitForFences(impl_->device, 1, &impl_->inFlight[impl_->currentFrame], VK_TRUE, UINT64_MAX);
    });
    if (!vkOk(fenceResult, "vkWaitForFences(frame)")) {
        impl_->isReady = false;
        ++impl_->skippedFrameCount;
        return;
    }
    {
        const ScopedCpuTiming prepareTime(timings, &RenderCpuTimings::prepareMs);
        if (frame.gpuTimingEnabled) impl_->gpuTimers.initialize(impl_->physicalDevice, impl_->device, impl_->graphicsFamily);
        if (impl_->frameCapture) impl_->frameCapture->retire(impl_->currentFrame);
        impl_->gpuTimers.retire(impl_->device, impl_->currentFrame);
        impl_->processDeferredMeshDestroys();
        impl_->processMeshUploadQueue(32);
        impl_->processDynamicMeshUpdates();
        impl_->prepareDirectionalShadows(frame);
        impl_->prepareMaterialTextures(frame);
        if (frame.camera3D.enabled && frame.debugView == RenderDebugView::Lit && frame.bloomStrength > 0.0F && !impl_->triedBloom) {
            impl_->triedBloom = true;
            if (!(impl_->canReadSceneColor && impl_->bloom.create(impl_->physicalDevice, impl_->device, impl_->swapchainFormat,
                      impl_->swapchainExtent, kMaxFramesInFlight) && impl_->createRenderPass(true) && impl_->createFullscreenPipeline(true))) {
                impl_->bloom.destroy(impl_->device);
                core::logWarning("render", "SDR bloom unavailable on this swapchain; continuing with the world pass");
            }
        }
        (void)impl_->uiRenderer.prepare(frame.ui, impl_->currentFrame, impl_->commandPool, impl_->graphicsQueue);
    }

    const VkResult acquireResult = timeCpuCall(timings, &RenderCpuTimings::acquireMs, [&] {
        return vkAcquireNextImageKHR(
            impl_->device, impl_->swapchain, UINT64_MAX, impl_->imageAvailable[impl_->currentFrame],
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
    if (!impl_->isReady || !impl_->frameActive) {
        return;
    }
    auto& timings = impl_->cpuTimings;
    const ScopedCpuTiming backendTime(timings, &RenderCpuTimings::backendMs);

    const VkSemaphore waitSemaphores[] = {impl_->imageAvailable[impl_->currentFrame]};
    const VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
    const VkSemaphore signalSemaphores[] = {impl_->renderFinished.forImage(impl_->acquiredImageIndex)};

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
            return vkQueueSubmit(impl_->graphicsQueue, 1, &submitInfo, impl_->inFlight[impl_->currentFrame]);
        });
    };
    if (!vkOk(vkResetFences(impl_->device, 1, &impl_->inFlight[impl_->currentFrame]), "vkResetFences(frame)") ||
        !vkOk(submit(), "vkQueueSubmit")) {
        // An unsuccessful submission cannot signal this fence.
        impl_->isReady = false;
        ++impl_->skippedFrameCount;
        impl_->frameActive = false;
        return;
    }

    const auto submittedFrame = impl_->submittedFrameCount + 1;
    if (timings.measured) timings.submittedFrame = submittedFrame;
    if (impl_->frameCapture) impl_->frameCapture->submitted(impl_->currentFrame);
    impl_->gpuTimers.submitted(impl_->currentFrame, submittedFrame);
    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores = signalSemaphores;
    presentInfo.swapchainCount = 1;
    presentInfo.pSwapchains = &impl_->swapchain;
    presentInfo.pImageIndices = &impl_->acquiredImageIndex;

#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    std::optional<detail::VulkanPresentTiming::Request> timingRequest;
    if (impl_->presentTiming.requested()) {
        timingRequest.emplace();
        impl_->presentTiming.prepare(impl_->device, impl_->swapchain, submittedFrame, presentInfo, *timingRequest);
    }
#endif
    const VkResult presentResult = timeCpuCall(timings, &RenderCpuTimings::presentMs, [&] {
        return vkQueuePresentKHR(impl_->presentQueue, &presentInfo);
    });
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    if (timingRequest) impl_->presentTiming.finish(*timingRequest, presentResult);
#endif
    if (timings.measured) timings.presentAccepted = presentResult == VK_SUCCESS || presentResult == VK_SUBOPTIMAL_KHR;
    bool recreateSwapchain = impl_->rebuildAfterPresent;
    if (presentResult == VK_ERROR_OUT_OF_DATE_KHR || presentResult == VK_SUBOPTIMAL_KHR) {
        core::logWarning("render", "Vulkan present requested swapchain rebuild: " + vkResultName(presentResult));
        recreateSwapchain = true;
    } else if (presentResult != VK_SUCCESS) {
        core::logWarning("render", "vkQueuePresentKHR failed: " + vkResultName(presentResult));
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
    if (recreateSwapchain) {
        (void)impl_->recreateSwapchain();
    }
#endif
}

void VulkanBackend::registerMeshResource(const MeshResourceView& resource) {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (!impl_->isReady || impl_->device == VK_NULL_HANDLE) {
        return;
    }
    impl_->registerMeshResource(resource);
#else
    (void)resource;
#endif
}

bool VulkanBackend::updateMeshResourceVertices(
    MeshResourceHandle handle,
    const assets::GltfMeshData& meshData) {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (!impl_->isReady || impl_->device == VK_NULL_HANDLE) {
        return false;
    }
    return impl_->queueDynamicMeshUpdate(handle, meshData);
#else
    (void)handle;
    (void)meshData;
    return true;
#endif
}

bool VulkanBackend::supportsGpuSkinning() const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return impl_->isReady && impl_->device != VK_NULL_HANDLE && impl_->ensureSkinningPipeline();
#else
    return false;
#endif
}

bool VulkanBackend::updateSkinnedMeshResource(MeshResourceHandle handle, std::size_t skinIndex,
                                              std::span<const animation::Mat4> palette) {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return impl_->isReady && impl_->device != VK_NULL_HANDLE && impl_->queueSkinnedMeshUpdate(handle, skinIndex, palette);
#else
    (void)handle;
    (void)skinIndex;
    (void)palette;
    return false;
#endif
}

void VulkanBackend::releaseMeshResource(MeshResourceHandle handle) {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (!impl_->isReady || impl_->device == VK_NULL_HANDLE) {
        return;
    }
    impl_->releaseMeshResource(handle);
#else
    (void)handle;
#endif
}

MeshResourceStats VulkanBackend::meshResourceStats() const {
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    return impl_->meshStats();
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
    stats.gpuSkinningResidentBytes = impl_->gpuSkinningResidentBytes;
    stats.gpuSkinningBudgetBytes = impl_->gpuSkinningBudgetBytes;
    stats.gpuSkinningFallbackCount = impl_->gpuSkinningFallbackCount;
    stats.lastUiGeometryDrawCount = impl_->lastUiGeometryDrawCount;
    stats.submittedFrames = impl_->submittedFrameCount;
    stats.skippedFrames = impl_->skippedFrameCount;
    stats.swapchainRecreateCount = impl_->swapchainRecreateCount;
    stats.swapchainExtentMismatchCount = impl_->swapchainExtentMismatchCount;
    stats.debugObjectNameCount = impl_->debugObjectNameCount;
    stats.debugRegionCount = impl_->debugRegionCount;
    stats.pipelineCreateAttemptCount = impl_->pipelineCreateAttemptCount;
    stats.pipelineCreateSuccessCount = impl_->pipelineCreateSuccessCount;
    stats.pipelineCreateFailureCount = impl_->pipelineCreateFailureCount;
    stats.pipelineCreateSkippedCount = impl_->pipelineCreateSkippedCount;
    stats.swapchainWidth = impl_->swapchainExtent.width;
    stats.swapchainHeight = impl_->swapchainExtent.height;
    stats.requestedSwapchainWidth = impl_->requestedSwapchainWidth;
    stats.requestedSwapchainHeight = impl_->requestedSwapchainHeight;
    stats.lastSkyDrawCount = impl_->lastSkyDrawCount;
    stats.lastContactShadowCount = impl_->lastContactShadowCount;
    stats.lastWorldBoxCount = impl_->lastWorldBoxCount;
    stats.lastWorldMeshCount = impl_->lastWorldMeshCount;
    stats.worldMeshVisibility = impl_->worldMeshVisibility;
    stats.lastWorldLineCount = impl_->lastWorldLineCount;
    stats.lastUiRectCount = impl_->lastUiRectCount;
    stats.lastUiLineCount = impl_->lastUiLineCount;
    stats.lastUiTextCount = impl_->lastUiTextCount;
    stats.swapchainReady = impl_->isReady && impl_->swapchain != VK_NULL_HANDLE;
    stats.debugLabelsAvailable = impl_->debugLabelsAvailable;
    stats.materialTexturesReady = impl_->materialTexturesReady;
    stats.residentMaterialImageCount = impl_->materialTextureOwner.residentImageCount();
    stats.residentMaterialImageBytes = impl_->materialTextureOwner.residentImageBytes();
    stats.materialImageBudgetBytes = impl_->materialTextureOwner.imageBudgetBytes();
    stats.materialImageBudgetRejectCount = impl_->materialTextureOwner.imageBudgetRejectCount();
    stats.lastMaterialTextureDrawCount = impl_->lastMaterialTextureDrawCount;
    stats.lastMaterialFallbackDrawCount = impl_->lastMaterialFallbackDrawCount;
    stats.skyEnvironmentReflectionsReady = impl_->skyEnvironmentReflectionsReady;
    stats.lastSkyEnvironmentDrawCount = impl_->lastSkyEnvironmentDrawCount;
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
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (impl_->device != VK_NULL_HANDLE) {
        impl_->materialTextureOwner.finishPendingUpload();
        const auto completion = vkDeviceWaitIdle(impl_->device);
        if (completion != VK_SUCCESS && completion != VK_ERROR_DEVICE_LOST) {
            std::fprintf(stderr, "Vulkan device idle during shutdown returned %d\n", static_cast<int>(completion));
        }
        if (impl_->frameCapture) {
            impl_->frameCapture->finish(completion == VK_SUCCESS);
            for (auto& buffer : impl_->frameCapture->buffers) impl_->destroyBuffer(buffer);
            impl_->frameCapture.reset();
        }
        impl_->gpuTimers.shutdown(impl_->device);
    }

    impl_->destroySwapchainResources();
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    impl_->presentTiming.write(impl_->submittedFrameCount);
#endif
    impl_->destroyGpuMeshes();
    impl_->destroySkinningPipeline();
    impl_->materialTextureOwner.shutdown();
    impl_->materialTextureOwnerInitialized = false;

    if (impl_->device != VK_NULL_HANDLE) {
        for (std::size_t index = 0; index < kMaxFramesInFlight; ++index) {
            if (impl_->imageAvailable[index] != VK_NULL_HANDLE) {
                vkDestroySemaphore(impl_->device, impl_->imageAvailable[index], nullptr);
                impl_->imageAvailable[index] = VK_NULL_HANDLE;
            }
            if (impl_->inFlight[index] != VK_NULL_HANDLE) {
                vkDestroyFence(impl_->device, impl_->inFlight[index], nullptr);
                impl_->inFlight[index] = VK_NULL_HANDLE;
            }
        }

        if (impl_->commandPool != VK_NULL_HANDLE) {
            vkDestroyCommandPool(impl_->device, impl_->commandPool, nullptr);
            impl_->commandPool = VK_NULL_HANDLE;
        }

        vkDestroyDevice(impl_->device, nullptr);
        impl_->device = VK_NULL_HANDLE;
    }

    if (impl_->surface != VK_NULL_HANDLE && impl_->instance != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(impl_->instance, impl_->surface, nullptr);
        impl_->surface = VK_NULL_HANDLE;
    }

    if (impl_->instance != VK_NULL_HANDLE) {
        vkDestroyInstance(impl_->instance, nullptr);
        impl_->instance = VK_NULL_HANDLE;
    }

    impl_->physicalDevice = VK_NULL_HANDLE;
    impl_->ownerWindow = nullptr;
    impl_->graphicsQueue = VK_NULL_HANDLE;
    impl_->presentQueue = VK_NULL_HANDLE;
    impl_->commandBuffers = {};
    impl_->currentFrame = 0;
    impl_->frameSerial = 0;
    impl_->acquiredImageIndex = 0;
    impl_->submittedFrameCount = 0;
    impl_->cpuTimings = {};
    impl_->measuredCpuFrameCount = 0;
    impl_->triedSkinning = false;
    impl_->gpuSkinningBudgetBytes = 0;
    impl_->gpuSkinningFallbackCount = 0;
    impl_->lastGpuSkinningDispatchCount = 0;
    impl_->lastGpuSkinnedVertexCount = 0;
    impl_->skippedFrameCount = 0;
    impl_->swapchainRecreateCount = 0;
    impl_->swapchainExtentMismatchCount = 0;
    impl_->debugObjectNameCount = 0;
    impl_->debugRegionCount = 0;
    impl_->pipelineCreateAttemptCount = 0;
    impl_->pipelineCreateSuccessCount = 0;
    impl_->pipelineCreateFailureCount = 0;
    impl_->pipelineCreateSkippedCount = 0;
    impl_->gpuUploadAttemptCount = 0;
    impl_->gpuUploadSuccessCount = 0;
    impl_->gpuUploadFailureCount = 0;
    impl_->gpuUploadQueueProcessedCount = 0;
    impl_->gpuUploadRetireCount = 0;
    impl_->gpuUploadDestroyedCount = 0;
    impl_->requestedSwapchainWidth = 0;
    impl_->requestedSwapchainHeight = 0;
    impl_->lastSkyDrawCount = 0;
    impl_->lastWorldBoxCount = 0;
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
    impl_->debugUtilsRequested = false;
    impl_->debugLabelsAvailable = false;
    impl_->setDebugUtilsObjectName = nullptr;
    impl_->cmdBeginDebugUtilsLabel = nullptr;
    impl_->cmdEndDebugUtilsLabel = nullptr;
#endif

    impl_->isReady = false;
    impl_->selectedDeviceName = "none";
}

bool VulkanBackend::ready() const {
    return impl_->isReady;
}

std::string_view VulkanBackend::deviceName() const {
    return impl_->selectedDeviceName;
}

} // namespace novacore::render
