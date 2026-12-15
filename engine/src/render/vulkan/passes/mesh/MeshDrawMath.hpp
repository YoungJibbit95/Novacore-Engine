#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../../CameraMath.hpp"
#include "../../../visibility/GeometryLod.hpp"
#include "../../resources/mesh/GpuMeshResources.hpp"
#include <vulkan/vulkan.h>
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
    return multiply(translation(mesh.position), multiply(meshRotation(mesh), scale(mesh.scale)));
}

[[nodiscard]] inline detail::GeometryLod geometryLodForMesh(const RenderMesh3D& mesh, const RenderCamera3D& camera,
    const GpuMeshAsset& asset, const Mat4& model, std::size_t slot, VkExtent2D extent,
    const Mat4* cameraClip, float& pixelsAtOneMeter) {
    const bool nominal = mesh.geometryLodHeightMeters > 0.0F;
    const bool fromBounds = mesh.geometryLodFromBounds && asset.usage == MeshResourceUsage::Static && !asset.hasGpuPose(slot);
    if (!asset.hasIndexLods || (!nominal && !fromBounds)) return detail::GeometryLod::Full;
    if (!nominal && cameraClip) {
        return geometryLodForScreenBounds(asset.cameraBounds[slot], *cameraClip, extent.width, extent.height);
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


} // namespace novacore::render::detail::mesh_draw
#endif
