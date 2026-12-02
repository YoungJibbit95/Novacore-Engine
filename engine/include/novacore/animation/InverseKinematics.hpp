#pragma once

#include "novacore/animation/AnimationTypes.hpp"

namespace novacore::animation {

// Model-space matrices and target. The bend axis is in the middle joint's local
// space. Postmultiply each local rotation by its returned correction.
struct TwoBoneIkInput final {
    Mat4 start;
    Mat4 middle;
    Mat4 end;
    math::Vec3 target;
    math::Vec3 middleAxis{0, 0, 1};
    math::Vec3 pole{0, 1, 0};
};

struct TwoBoneIkResult final {
    math::Quat startCorrection;
    math::Quat middleCorrection;
    bool reached = false;
};

struct AimIkInput final {
    Mat4 joint;
    math::Vec3 target;
    math::Vec3 forward{1, 0, 0};
    math::Vec3 up{0, 1, 0};
    math::Vec3 pole{0, 1, 0};
};

// Implemented by Novacore::OzzAnimation. Failure leaves output intact.
[[nodiscard]] bool solveTwoBoneIk(const TwoBoneIkInput& input, TwoBoneIkResult& output);
[[nodiscard]] bool solveAimIk(const AimIkInput& input, math::Quat& localCorrection);

} // namespace novacore::animation
