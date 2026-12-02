#include "novacore/animation/InverseKinematics.hpp"

#include "ozz/animation/runtime/ik_aim_job.h"
#include "ozz/animation/runtime/ik_two_bone_job.h"
#include "ozz/base/maths/simd_quaternion.h"

#include <algorithm>
#include <cmath>

namespace novacore::animation {
namespace {
bool invertibleAffine(const Mat4& m) {
    if (!std::ranges::all_of(m.values, [](float v) { return std::isfinite(v); }) ||
        m.at(3, 0) != 0 || m.at(3, 1) != 0 || m.at(3, 2) != 0 || m.at(3, 3) != 1) return false;
    const auto determinant = m.at(0, 0) * (m.at(1, 1) * m.at(2, 2) - m.at(1, 2) * m.at(2, 1)) -
        m.at(0, 1) * (m.at(1, 0) * m.at(2, 2) - m.at(1, 2) * m.at(2, 0)) +
        m.at(0, 2) * (m.at(1, 0) * m.at(2, 1) - m.at(1, 1) * m.at(2, 0));
    return std::isfinite(determinant) && std::abs(determinant) > 1e-8F;
}

ozz::math::Float4x4 toOzz(const Mat4& m) {
    ozz::math::Float4x4 result;
    for (std::size_t column = 0; column < 4; ++column) {
        result.cols[column] = ozz::math::simd_float4::Load(m.at(0, column), m.at(1, column),
                                                           m.at(2, column), m.at(3, column));
    }
    return result;
}

ozz::math::SimdFloat4 toOzz(math::Vec3 v) {
    return ozz::math::simd_float4::Load(v.x, v.y, v.z, 0);
}

math::Quat fromOzz(const ozz::math::SimdQuaternion& q) {
    float elements[4];
    ozz::math::StorePtrU(q.xyzw, elements);
    return {elements[0], elements[1], elements[2], elements[3]};
}

bool direction(math::Vec3 v) {
    return std::isfinite(v.lengthSquared()) && v.lengthSquared() > 1e-10F;
}
bool normalized(math::Vec3 v) {
    return std::abs(v.lengthSquared() - 1.0F) < 1e-5F;
}
} // namespace

bool solveTwoBoneIk(const TwoBoneIkInput& input, TwoBoneIkResult& output) {
    if (!invertibleAffine(input.start) || !invertibleAffine(input.middle) || !invertibleAffine(input.end) ||
        !isFinite(input.target) || !normalized(input.middleAxis) || !direction(input.pole) ||
        !direction(matrixTranslation(input.start) - matrixTranslation(input.middle)) ||
        !direction(matrixTranslation(input.middle) - matrixTranslation(input.end))) return false;
    const auto start = toOzz(input.start);
    const auto middle = toOzz(input.middle);
    const auto end = toOzz(input.end);
    ozz::math::SimdQuaternion startResult, middleResult;
    ozz::animation::IKTwoBoneJob job;
    job.start_joint = &start;
    job.mid_joint = &middle;
    job.end_joint = &end;
    job.target = toOzz(input.target);
    job.mid_axis = toOzz(input.middleAxis);
    job.pole_vector = toOzz(input.pole);
    job.start_joint_correction = &startResult;
    job.mid_joint_correction = &middleResult;
    bool reached = false;
    job.reached = &reached;
    if (!job.Run()) return false;
    TwoBoneIkResult candidate{fromOzz(startResult), fromOzz(middleResult), reached};
    if (!isFinite(candidate.startCorrection) || !isFinite(candidate.middleCorrection)) return false;
    output = candidate;
    return true;
}

bool solveAimIk(const AimIkInput& input, math::Quat& localCorrection) {
    if (!invertibleAffine(input.joint) || !normalized(input.forward) || !normalized(input.up) ||
        !direction(input.pole) || !direction(input.target - matrixTranslation(input.joint))) return false;
    const auto joint = toOzz(input.joint);
    ozz::math::SimdQuaternion aim;
    ozz::animation::IKAimJob job;
    job.joint = &joint;
    job.target = toOzz(input.target);
    job.forward = toOzz(input.forward);
    job.up = toOzz(input.up);
    job.pole_vector = toOzz(input.pole);
    job.joint_correction = &aim;
    if (!job.Run()) return false;
    const auto candidate = fromOzz(aim);
    if (!isFinite(candidate)) return false;
    localCorrection = candidate;
    return true;
}
} // namespace novacore::animation
