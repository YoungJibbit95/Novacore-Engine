#pragma once

#include "novacore/animation/AnimationClip.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::animation {

struct LayerMask final {
    std::vector<float> weights;

    [[nodiscard]] float weight(JointIndex joint) const;
};

struct RootMotionDelta final {
    math::Vec3 translation{};
    math::Quat rotation{};
};

[[nodiscard]] ValidationResult validateLayerMask(const LayerMask& mask, const Skeleton& skeleton);
[[nodiscard]] LayerMask makeDescendantMask(const Skeleton& skeleton, JointIndex root, float includedWeight = 1.0F,
                                           float excludedWeight = 0.0F);
[[nodiscard]] bool blendPoses(const LocalPose& from, const LocalPose& to, float weight, LocalPose& outPose,
                              const LayerMask* mask = nullptr);
[[nodiscard]] RootMotionDelta extractRootMotionDelta(const AnimationClip& clip, const Skeleton& skeleton,
                                                     JointIndex rootJoint, float previousTime, float currentTime,
                                                     WrapMode wrapMode);

struct AnimationLayerDesc final {
    const AnimationClip* clip = nullptr;
    LayerMask mask;
    float time = 0.0F;
    float playbackRate = 1.0F;
    float weight = 1.0F;
    WrapMode wrapMode = WrapMode::Loop;
};

enum class PoseEvaluationStatus {
    Unchanged,
    Committed,
    InvalidInput,
    InvalidPose,
    NumericOverflow,
};

class AnimationRuntime final {
  public:
    // Both skeleton bindings borrow their source. Keep its address stable until rebinding.
    [[nodiscard]] ValidationResult setSkeleton(const Skeleton& skeleton);
    // The supplied skeleton must remain unchanged and outlive this runtime binding.
    [[nodiscard]] ValidationResult setImmutableSkeleton(const Skeleton& skeleton);
    [[nodiscard]] const GlobalPoseEvaluator* globalPoseEvaluator() const { return evaluator_ ? &*evaluator_ : nullptr; }
    // Evaluate a caller-supplied pose without changing the runtime or overwriting output on failure.
    [[nodiscard]] bool evaluatePose(const LocalPose& pose, GlobalPose& out, ValidationResult* validation = nullptr) const;
    // Bound clips must remain immutable and outlive their playback, transition, or layer.
    [[nodiscard]] ValidationResult play(const AnimationClip& clip, WrapMode wrapMode = WrapMode::Loop,
                                        float startTime = 0.0F, float playbackRate = 1.0F);
    [[nodiscard]] ValidationResult crossFade(const AnimationClip& clip, float durationSeconds,
                                             WrapMode wrapMode = WrapMode::Loop, float startTime = 0.0F,
                                             float playbackRate = 1.0F);
    [[nodiscard]] ValidationResult setLayer(std::size_t slot, const AnimationLayerDesc& layer);
    void clearLayer(std::size_t slot);
    void clearLayers();
    [[nodiscard]] ValidationResult setRootMotionJoint(std::optional<JointIndex> joint);

    [[nodiscard]] bool update(float deltaSeconds);
    // Local and global poses are published together. Revision zero means no pose yet.
    // A caller deriving a skin palette can associate it with this runtime and revision
    // after its own successful evaluation. Borrowed poses are for use until the next publication.
    [[nodiscard]] std::uint64_t poseRevision() const { return poseRevision_; }
    // The last mutation's status. Failure leaves the previous publication and playback intact.
    [[nodiscard]] PoseEvaluationStatus lastEvaluationStatus() const { return lastEvaluationStatus_; }
    [[nodiscard]] const LocalPose& localPose() const { return localPose_; }
    [[nodiscard]] const GlobalPose& globalPose() const { return globalPose_; }
    [[nodiscard]] const RootMotionDelta& rootMotionDelta() const { return rootMotionDelta_; }
    [[nodiscard]] bool socketTransform(std::string_view name, Mat4& outTransform) const;
    [[nodiscard]] bool transitioning() const { return transition_.has_value(); }
    [[nodiscard]] std::string_view lastError() const { return lastError_; }

  private:
    struct Playback final {
        const AnimationClip* clip = nullptr;
        float time = 0.0F;
        float playbackRate = 1.0F;
        WrapMode wrapMode = WrapMode::Loop;
    };

    struct Transition final {
        Playback from;
        Playback to;
        float elapsed = 0.0F;
        float duration = 0.0F;
    };

    struct LayerSample final {
        const AnimationLayerDesc* layer = nullptr;
        float time = 0.0F;
    };

    static constexpr std::size_t kMaxRuntimeLayers = 64U;
    using LayerSamples = std::array<LayerSample, kMaxRuntimeLayers>;

    [[nodiscard]] LayerSamples stageLayers() const;
    [[nodiscard]] bool evaluateCandidate(const Playback& base, const std::optional<Transition>& transition,
                                         std::span<const LayerSample> layers);
    void publishPose(RootMotionDelta motion);
    bool fail(PoseEvaluationStatus status, std::string message);
    void setEvaluationStatus(PoseEvaluationStatus status);
    [[nodiscard]] ValidationResult bindSkeleton(const Skeleton& skeleton, bool immutable);

    const Skeleton* skeleton_ = nullptr;
    std::optional<GlobalPoseEvaluator> evaluator_;
    Playback base_{};
    std::optional<Transition> transition_;
    std::vector<std::optional<AnimationLayerDesc>> layers_;
    std::optional<JointIndex> rootMotionJoint_;
    LocalPose localPose_;
    GlobalPose globalPose_;
    LocalPose candidateLocal_;
    GlobalPose candidateGlobal_;
    LocalPose blendScratch_;
    RootMotionDelta rootMotionDelta_{};
    std::uint64_t poseRevision_ = 0U;
    PoseEvaluationStatus lastEvaluationStatus_ = PoseEvaluationStatus::Unchanged;
    std::string lastError_;
};

} // namespace novacore::animation
