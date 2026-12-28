#pragma once
#include "../../../camera/CameraMath.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "MeshLodHistory.hpp"
#include "../../../visibility/GeometryLod.hpp"
#include "../../resources/mesh/GpuMeshResources.hpp"
#include <vulkan/vulkan.h>
#endif
#include <cmath>

namespace novacore::render::detail::mesh_draw {

// Shared instance transforms and LOD dispatch for color and shadow passes.
[[nodiscard]] inline Mat4 translation(novacore::math::Vec3 value) {
    Mat4 result = identity();
    result.at(0, 3) = value.x;
    result.at(1, 3) = value.y;
    result.at(2, 3) = value.z;
    return result;
}

[[nodiscard]] inline Mat4 scale(novacore::math::Vec3 value) {
    Mat4 result{};
    result.at(0, 0) = value.x;
    result.at(1, 1) = value.y;
    result.at(2, 2) = value.z;
    result.at(3, 3) = 1.0F;
    return result;
}

[[nodiscard]] inline Mat4 rotationY(float yawDegrees) {
    const float yaw = detail::renderDegreesToRadians(yawDegrees);
    const float s = std::sin(yaw);
    const float c = std::cos(yaw);

    Mat4 result = identity();
    result.at(0, 0) = c;
    result.at(0, 2) = s;
    result.at(2, 0) = -s;
    result.at(2, 2) = c;
    return result;
}

[[nodiscard]] inline Mat4 rotationX(float pitchDegrees) {
    const float pitch = detail::renderDegreesToRadians(pitchDegrees);
    const float s = std::sin(pitch);
    const float c = std::cos(pitch);

    Mat4 result = identity();
    result.at(1, 1) = c;
    result.at(1, 2) = -s;
    result.at(2, 1) = s;
    result.at(2, 2) = c;
    return result;
}

[[nodiscard]] inline Mat4 rotationZ(float rollDegrees) {
    const float roll = detail::renderDegreesToRadians(rollDegrees);
    const float s = std::sin(roll);
    const float c = std::cos(roll);

    Mat4 result = identity();
    result.at(0, 0) = c;
    result.at(0, 1) = -s;
    result.at(1, 0) = s;
    result.at(1, 1) = c;
    return result;
}

[[nodiscard]] inline Mat4 meshRotation(const RenderMesh3D& mesh) {
    return multiply(
        rotationY(mesh.yawDegrees),
        multiply(rotationX(mesh.pitchDegrees), rotationZ(mesh.rollDegrees)));
}

[[nodiscard]] inline Mat4 modelMatrixForMesh(const RenderMesh3D& mesh) {
    // Both mesh passes validate rotation and scale before calling. For upright
    // geometry each TRS matrix element has at most one nonzero product.
    if (mesh.pitchDegrees == 0.0F && mesh.rollDegrees == 0.0F && finiteVec3(mesh.position)) {
        Mat4 result{};
        if (mesh.yawDegrees == 0.0F) {
            result.at(0, 0) = mesh.scale.x;
            result.at(2, 2) = mesh.scale.z;
        } else {
            const float yaw = renderDegreesToRadians(mesh.yawDegrees);
            const float s = std::sin(yaw), c = std::cos(yaw);
            // Preserve multiply()'s positive zero after a product underflows,
            // including on targets that contract multiply-add operations.
            const auto canonicalZero = [](float value) { return value == 0.0F ? 0.0F : value; };
            result.at(0, 0) = canonicalZero(c * mesh.scale.x);
            result.at(2, 0) = canonicalZero(-s * mesh.scale.x);
            result.at(0, 2) = canonicalZero(s * mesh.scale.z);
            result.at(2, 2) = canonicalZero(c * mesh.scale.z);
        }
        result.at(1, 1) = mesh.scale.y;
        result.at(0, 3) = 0.0F + mesh.position.x;
        result.at(1, 3) = 0.0F + mesh.position.y;
        result.at(2, 3) = 0.0F + mesh.position.z;
        result.at(3, 3) = 1.0F;
        return result;
    }
    return multiply(translation(mesh.position), multiply(meshRotation(mesh), scale(mesh.scale)));
}

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
[[nodiscard]] inline detail::GeometryLod geometryLodForMesh(const RenderMesh3D& mesh, const RenderCamera3D& camera,
    const GpuMeshAsset& asset, const Mat4& model, std::size_t slot, VkExtent2D extent,
    const Mat4* cameraClip, float& pixelsAtOneMeter, VkExtent2D displayExtent = {},
    MeshLodHistory* history = nullptr) {
    const bool nominal = mesh.geometryLodHeightMeters > 0.0F;
    const bool fromBounds = mesh.geometryLodFromBounds && asset.usage == MeshResourceUsage::Static && !asset.hasGpuPose(slot);
    const bool ribbon = cameraClip && asset.hasRibbonLods && fromBounds && !nominal;
    if ((!asset.hasIndexLods && !ribbon) || (!nominal && !fromBounds)) return detail::GeometryLod::Full;
    if (!nominal && cameraClip) {
        const auto choice = screenLodChoice(asset.cameraBounds[slot], *cameraClip,
                                            displayExtent.width, displayExtent.height);
        return history ? history->select(mesh, choice) : choice.target;
    }
    if (pixelsAtOneMeter == 0.0F) {
        const auto projection = detail::cameraProjection(camera, extent.width, extent.height);
        pixelsAtOneMeter = static_cast<float>(extent.height) / (2.0F * projection.verticalRayScale);
    }
    if (!nominal) return geometryLodForShadowBounds(asset.cameraBounds[slot], model, mesh.scale,
                                                     camera.position, pixelsAtOneMeter);
    const auto center = mesh.position + math::Vec3{0.0F, mesh.geometryLodHeightMeters * 0.5F, 0.0F};
    return detail::geometryLodForCoverage(center - camera.position, mesh.geometryLodHeightMeters,
                                          pixelsAtOneMeter, cameraClip == nullptr);
}

#endif

} // namespace novacore::render::detail::mesh_draw
