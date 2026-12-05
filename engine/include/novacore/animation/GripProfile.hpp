#pragma once

#include "novacore/animation/AnimationTypes.hpp"

#include <filesystem>
#include <optional>

namespace novacore::animation {

struct GripProfile final {
    std::string characterAsset, weaponAsset, handJoint, weaponSocket, clip;
    math::Vec3 translation{}, rotationDegrees{};
};

[[nodiscard]] std::optional<std::string> loadGripProfile(const std::filesystem::path&, GripProfile&);
[[nodiscard]] std::optional<std::string> saveGripProfile(const std::filesystem::path&, const GripProfile&);
[[nodiscard]] Mat4 gripCorrection(const GripProfile&);
// Align the weapon's socket to the animated hand in the character's coordinate
// system.
[[nodiscard]] std::optional<Mat4> gripAttachmentPose(const Mat4& handAnchor, const Mat4& weaponMarker,
                                                     const GripProfile&);

} // namespace novacore::animation
