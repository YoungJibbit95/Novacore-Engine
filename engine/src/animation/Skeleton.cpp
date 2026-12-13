#include "novacore/animation/Skeleton.hpp"

#include <algorithm>
#include <cmath>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace novacore::animation {

namespace {

constexpr float kScaleEpsilon = 1.0e-8F;
constexpr float kQuaternionEpsilon = 1.0e-12F;

[[nodiscard]] bool finiteMatrix(const Mat4& matrix) {
    return std::ranges::all_of(matrix.values, [](float value) { return std::isfinite(value); });
}

struct TransformErrors final {
    bool nonFinite, rotation, scale;
    [[nodiscard]] bool any() const { return nonFinite || rotation || scale; }
};

[[nodiscard]] TransformErrors transformErrors(const Transform& transform) {
    if (!isFinite(transform)) return {true, false, false};
    const auto lengthSquared = quaternionLengthSquared(transform.rotation);
    return {false, !std::isfinite(lengthSquared) || lengthSquared <= kQuaternionEpsilon,
            std::abs(transform.scale.x) <= kScaleEpsilon || std::abs(transform.scale.y) <= kScaleEpsilon ||
            std::abs(transform.scale.z) <= kScaleEpsilon};
}

void reportTransformErrors(TransformErrors errors, std::string path, ValidationResult& result) {
    if (errors.nonFinite) {
        result.addError(std::move(path), "transform contains a non-finite component");
        return;
    }
    if (errors.rotation) {
        result.addError(path + ".rotation", "quaternion must have a finite, non-zero squared length");
    }
    if (errors.scale) {
        result.addError(path + ".scale", "scale components must be non-zero");
    }
}

[[nodiscard]] ValidationResult validatePoseCount(std::size_t jointCount, const LocalPose& pose) {
    ValidationResult result;
    if (pose.joints.size() != jointCount) {
        result.addError("joints", "pose joint count does not match the skeleton");
        return result;
    }
    for (std::size_t index = 0; index < jointCount; ++index) {
        const auto errors = transformErrors(pose.joints[index]);
        if (errors.any()) {
            reportTransformErrors(errors, "joints[" + std::to_string(index) + "]", result);
        }
    }
    return result;
}

} // namespace

ValidationResult validateSkeleton(const Skeleton& skeleton, const SkeletonValidationLimits& limits) {
    ValidationResult result;
    if (skeleton.joints.empty()) {
        result.addError("joints", "skeleton must contain at least one joint");
        return result;
    }
    if (skeleton.joints.size() > limits.maxJoints) {
        result.addError("joints", "joint count exceeds the configured validation limit");
    }
    if (skeleton.sockets.size() > limits.maxSockets) {
        result.addError("sockets", "socket count exceeds the configured validation limit");
    }

    std::unordered_map<std::string_view, JointIndex> jointNames;
    jointNames.reserve(skeleton.joints.size());
    for (std::size_t index = 0; index < skeleton.joints.size(); ++index) {
        const auto& joint = skeleton.joints[index];
        const auto path = "joints[" + std::to_string(index) + "]";
        if (joint.name.empty()) {
            result.addError(path + ".name", "joint name must not be empty");
        } else if (!jointNames.emplace(joint.name, static_cast<JointIndex>(index)).second) {
            result.addError(path + ".name", "joint name must be unique");
        }
        if (joint.parent < -1 ||
            (joint.parent >= 0 && static_cast<std::size_t>(joint.parent) >= skeleton.joints.size())) {
            result.addError(path + ".parent", "parent index is outside the skeleton");
        }
        if (joint.parent == static_cast<std::int32_t>(index)) {
            result.addError(path + ".parent", "joint cannot parent itself");
        }
        const auto errors = transformErrors(joint.bindLocal);
        if (errors.any()) reportTransformErrors(errors, path + ".bindLocal", result);
    }

    bool cycleReported = false;
    bool depthReported = false;
    // Parent indices are dense. Stamp each visit with its starting joint to
    // reuse the same storage for every walk while checking depth in walk order.
    std::vector<std::size_t> visitedFrom(skeleton.joints.size(), skeleton.joints.size());
    for (std::size_t start = 0; start < skeleton.joints.size(); ++start) {
        std::size_t cursor = start;
        std::size_t depth = 0U;
        while (cursor < skeleton.joints.size()) {
            if (visitedFrom[cursor] == start) {
                if (!cycleReported) {
                    result.addError("joints[" + std::to_string(start) + "].parent", "hierarchy contains a cycle");
                    cycleReported = true;
                }
                break;
            }
            visitedFrom[cursor] = start;
            if (++depth > limits.maxHierarchyDepth) {
                if (!depthReported) {
                    result.addError("joints", "hierarchy exceeds the configured maximum depth");
                    depthReported = true;
                }
                break;
            }
            const auto parent = skeleton.joints[cursor].parent;
            if (parent < 0 || static_cast<std::size_t>(parent) >= skeleton.joints.size()) {
                break;
            }
            cursor = static_cast<std::size_t>(parent);
        }
    }

    std::unordered_set<std::string_view> socketNames;
    socketNames.reserve(skeleton.sockets.size());
    for (std::size_t index = 0; index < skeleton.sockets.size(); ++index) {
        const auto& socket = skeleton.sockets[index];
        const auto path = "sockets[" + std::to_string(index) + "]";
        if (socket.name.empty()) {
            result.addError(path + ".name", "socket name must not be empty");
        } else if (!socketNames.insert(socket.name).second) {
            result.addError(path + ".name", "socket name must be unique");
        }
        if (static_cast<std::size_t>(socket.joint) >= skeleton.joints.size()) {
            result.addError(path + ".joint", "socket joint index is outside the skeleton");
        }
        const auto errors = transformErrors(socket.local);
        if (errors.any()) reportTransformErrors(errors, path + ".local", result);
    }
    return result;
}

std::optional<JointIndex> findJoint(const Skeleton& skeleton, std::string_view name) {
    for (std::size_t index = 0; index < skeleton.joints.size(); ++index) {
        if (skeleton.joints[index].name == name) {
            return static_cast<JointIndex>(index);
        }
    }
    return std::nullopt;
}

std::optional<std::size_t> findSocket(const Skeleton& skeleton, std::string_view name) {
    for (std::size_t index = 0; index < skeleton.sockets.size(); ++index) {
        if (skeleton.sockets[index].name == name) {
            return index;
        }
    }
    return std::nullopt;
}

LocalPose makeBindPose(const Skeleton& skeleton) {
    LocalPose pose;
    pose.joints.reserve(skeleton.joints.size());
    for (const auto& joint : skeleton.joints) {
        pose.joints.push_back(joint.bindLocal);
    }
    return pose;
}

ValidationResult validatePose(const Skeleton& skeleton, const LocalPose& pose) {
    return validatePoseCount(skeleton.joints.size(), pose);
}

bool evaluateGlobalPose(const Skeleton& skeleton, const LocalPose& localPose, GlobalPose& outGlobalPose,
                        ValidationResult* validation) {
    ValidationResult result = validateSkeleton(skeleton);
    result.append(validatePose(skeleton, localPose), "pose");
    if (!result.valid()) {
        if (validation != nullptr) {
            *validation = std::move(result);
        }
        return false;
    }

    GlobalPose evaluated;
    evaluated.joints.resize(skeleton.joints.size());
    std::vector<std::uint8_t> state(skeleton.joints.size(), 0U);
    std::function<bool(std::size_t)> evaluateJoint = [&](std::size_t index) {
        if (state[index] == 2U) {
            return true;
        }
        if (state[index] == 1U) {
            return false;
        }
        state[index] = 1U;
        const auto local = matrixFromTransform(localPose.joints[index]);
        const auto parent = skeleton.joints[index].parent;
        if (parent >= 0) {
            const auto parentIndex = static_cast<std::size_t>(parent);
            if (!evaluateJoint(parentIndex)) {
                return false;
            }
            evaluated.joints[index] = multiply(evaluated.joints[parentIndex], local);
        } else {
            evaluated.joints[index] = local;
        }
        state[index] = 2U;
        return true;
    };

    for (std::size_t index = 0; index < skeleton.joints.size(); ++index) {
        if (!evaluateJoint(index)) {
            result.addError("joints", "hierarchy could not be evaluated");
            if (validation != nullptr) {
                *validation = std::move(result);
            }
            return false;
        }
    }
    outGlobalPose = std::move(evaluated);
    if (validation != nullptr) {
        *validation = std::move(result);
    }
    return true;
}

ValidationResult GlobalPoseEvaluator::prepare(const Skeleton& skeleton) {
    source_ = nullptr;
    steps_.clear();
    auto result = validateSkeleton(skeleton);
    if (!result.valid()) return result;

    const auto count = skeleton.joints.size();
    steps_.reserve(count);
    std::vector<bool> emitted(count, false);
    std::vector<JointIndex> chain;
    for (std::size_t index = 0; index < count; ++index) {
        for (auto joint = static_cast<std::int32_t>(index); joint >= 0 && !emitted[static_cast<std::size_t>(joint)];
             joint = skeleton.joints[static_cast<std::size_t>(joint)].parent) {
            chain.push_back(static_cast<JointIndex>(joint));
        }
        for (auto it = chain.rbegin(); it != chain.rend(); ++it) {
            steps_.push_back({*it, skeleton.joints[*it].parent});
            emitted[*it] = true;
        }
        chain.clear();
    }
    source_ = &skeleton;
    return result;
}

bool GlobalPoseEvaluator::matches(const Skeleton& skeleton) const {
    return source_ == &skeleton && !steps_.empty() && steps_.size() == skeleton.joints.size();
}

bool GlobalPoseEvaluator::evaluate(const LocalPose& pose, GlobalPose& out, ValidationResult* validation) const {
    ValidationResult result;
    if (steps_.empty()) {
        result.addError("skeleton", "global pose evaluator has no prepared skeleton");
    } else {
        result.append(validatePoseCount(steps_.size(), pose), "pose");
    }
    if (!result.valid()) {
        if (validation) *validation = std::move(result);
        return false;
    }
    out.joints.resize(steps_.size());
    for (const auto& step : steps_) {
        const auto local = matrixFromTransform(pose.joints[step.joint]);
        out.joints[step.joint] = step.parent < 0
            ? local : multiply(out.joints[static_cast<std::size_t>(step.parent)], local);
    }
    if (validation) *validation = std::move(result);
    return true;
}

bool evaluateSocket(const Skeleton& skeleton, const GlobalPose& globalPose, std::size_t socketIndex,
                    Mat4& outTransform) {
    if (socketIndex >= skeleton.sockets.size() || globalPose.joints.size() != skeleton.joints.size()) {
        return false;
    }
    const auto& socket = skeleton.sockets[socketIndex];
    if (static_cast<std::size_t>(socket.joint) >= globalPose.joints.size() || !isFinite(socket.local) ||
        quaternionLengthSquared(socket.local.rotation) <= kQuaternionEpsilon ||
        std::abs(socket.local.scale.x) <= kScaleEpsilon || std::abs(socket.local.scale.y) <= kScaleEpsilon ||
        std::abs(socket.local.scale.z) <= kScaleEpsilon || !finiteMatrix(globalPose.joints[socket.joint])) {
        return false;
    }
    const auto evaluated = multiply(globalPose.joints[socket.joint], matrixFromTransform(socket.local));
    if (!finiteMatrix(evaluated)) {
        return false;
    }
    outTransform = evaluated;
    return true;
}

bool evaluateSocket(const Skeleton& skeleton, const GlobalPose& globalPose, std::string_view socketName,
                    Mat4& outTransform) {
    const auto index = findSocket(skeleton, socketName);
    return index.has_value() && evaluateSocket(skeleton, globalPose, *index, outTransform);
}

} // namespace novacore::animation
