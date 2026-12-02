#pragma once

#include "novacore/animation/Skeleton.hpp"

#include <memory>

namespace novacore::animation {

enum class PoseBlendMode {
    // Linear translation and scale; shortest-path normalized linear rotation.
    // Wide rotation arcs away from their midpoint can differ from native spherical blending.
    Interpolate,
    // Layer contains translation offsets, unit quaternion deltas and scale ratios.
    // Postmultiplies the base rotation by the weighted local delta.
    Additive,
};

// One evaluator per concurrent actor. prepare() owns a topology snapshot and
// sizes the scratch buffers. Subsequent calls reuse them and the caller's output
// capacity. Bone indices in input and output always follow the NovaCore skeleton.
class OzzPoseEvaluator final {
public:
    OzzPoseEvaluator();
    ~OzzPoseEvaluator();
    [[nodiscard]] ValidationResult prepare(const Skeleton& skeleton);
    [[nodiscard]] bool localToModel(const LocalPose& pose, GlobalPose& output);
    // Weight must be finite and in [0, 1]. Invalid inputs preserve output.
    [[nodiscard]] bool blend(const LocalPose& base, const LocalPose& layer, float weight,
                             PoseBlendMode mode, LocalPose& output);

private:
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace novacore::animation
