#include "novacore/animation/AnimationRuntime.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>

namespace novacore::animation {

namespace {

constexpr float kQuaternionEpsilon = 1.0e-12F;
constexpr float kScaleEpsilon = 1.0e-8F;

[[nodiscard]] float sanitizedMaskWeight(float value, float fallback) {
    return std::isfinite(value) ? std::clamp(value, 0.0F, 1.0F) : fallback;
}

[[nodiscard]] bool blendable(const Transform& transform) {
    const auto lengthSquared = quaternionLengthSquared(transform.rotation);
    return isFinite(transform) && std::isfinite(lengthSquared) && lengthSquared > kQuaternionEpsilon &&
           std::abs(transform.scale.x) > kScaleEpsilon && std::abs(transform.scale.y) > kScaleEpsilon &&
           std::abs(transform.scale.z) > kScaleEpsilon;
}

[[nodiscard]] bool finitePose(const GlobalPose& pose) {
    return std::ranges::all_of(pose.joints, [](const Mat4& joint) {
        return std::ranges::all_of(joint.values, [](float value) { return std::isfinite(value); });
    });
}

// May write incomplete data to scratch. Callers publish only after success.
[[nodiscard]] PoseEvaluationStatus evaluateStagedPose(const Skeleton& skeleton, const GlobalPoseEvaluator* evaluator,
                                                     const LocalPose& pose, GlobalPose& scratch,
                                                     ValidationResult* validation) {
    const bool evaluated = evaluator ? evaluator->evaluate(pose, scratch, validation)
                                     : evaluateGlobalPose(skeleton, pose, scratch, validation);
    if (!evaluated) return PoseEvaluationStatus::InvalidPose;
    if (!finitePose(scratch)) {
        if (validation) validation->addError("pose", "pose evaluation produced a non-finite global matrix");
        return PoseEvaluationStatus::NumericOverflow;
    }
    return PoseEvaluationStatus::Committed;
}

[[nodiscard]] bool validWrapMode(WrapMode mode) {
    return mode == WrapMode::Loop || mode == WrapMode::Clamp;
}

void copyBindPose(const Skeleton& skeleton, LocalPose& pose) {
    pose.joints.resize(skeleton.joints.size());
    std::ranges::transform(skeleton.joints, pose.joints.begin(), &Joint::bindLocal);
}

// Output may alias an input when the caller owns the scratch pose.
[[nodiscard]] bool blendPoseInto(const LocalPose& from, const LocalPose& to, float weight, LocalPose& out,
                                 const LayerMask* mask = nullptr) {
    if (from.joints.size() != to.joints.size() || !std::isfinite(weight) ||
        (mask && !mask->weights.empty() && mask->weights.size() != from.joints.size())) {
        return false;
    }
    out.joints.resize(from.joints.size());
    const float baseWeight = std::clamp(weight, 0.0F, 1.0F);
    for (std::size_t index = 0; index < from.joints.size(); ++index) {
        const auto maskWeight = mask ? mask->weight(static_cast<JointIndex>(index)) : 1.0F;
        if (!blendable(from.joints[index]) || !blendable(to.joints[index]) ||
            !std::isfinite(maskWeight) || maskWeight < 0.0F || maskWeight > 1.0F) {
            return false;
        }
        const auto blended = blend(from.joints[index], to.joints[index], baseWeight * maskWeight);
        if (!blendable(blended)) return false;
        out.joints[index] = blended;
    }
    return true;
}

[[nodiscard]] bool finiteMotion(const RootMotionDelta& motion) {
    return isFinite(motion.translation) && isFinite(motion.rotation);
}

[[nodiscard]] bool advanceTime(float& time, float delta, float rate) {
    const float advance = delta * rate;
    if (!std::isfinite(advance)) return false;
    time += advance;
    return std::isfinite(time);
}

[[nodiscard]] RootMotionDelta composeRootMotion(const RootMotionDelta& lhs, const RootMotionDelta& rhs) {
    return {
        lhs.translation + rotate(lhs.rotation, rhs.translation),
        multiply(lhs.rotation, rhs.rotation),
    };
}

[[nodiscard]] RootMotionDelta inverseRootMotion(const RootMotionDelta& value) {
    const auto inverseRotation = conjugate(normalize(value.rotation));
    return {
        rotate(inverseRotation, value.translation * -1.0F),
        inverseRotation,
    };
}

[[nodiscard]] RootMotionDelta relativeRootMotion(const RootMotionDelta& from, const RootMotionDelta& to) {
    return composeRootMotion(inverseRootMotion(from), to);
}

[[nodiscard]] RootMotionDelta rootMotionPower(RootMotionDelta value, std::int64_t exponent) {
    if (exponent < 0) {
        value = inverseRootMotion(value);
    }
    std::uint64_t remaining =
        exponent < 0 ? static_cast<std::uint64_t>(-(exponent + 1)) + 1U : static_cast<std::uint64_t>(exponent);
    RootMotionDelta result{};
    while (remaining > 0U) {
        if ((remaining & 1U) != 0U) {
            result = composeRootMotion(result, value);
        }
        value = composeRootMotion(value, value);
        remaining >>= 1U;
    }
    return result;
}

[[nodiscard]] Transform sampleRootTransform(const AnimationClip& clip, const Skeleton& skeleton, JointIndex rootJoint,
                                            float time) {
    Transform root = skeleton.joints[rootJoint].bindLocal;
    for (const auto& track : clip.tracks) {
        if (track.joint != rootJoint) {
            continue;
        }
        root.translation = sampleVec3Track(track.translation, time, root.translation);
        root.rotation = sampleQuatTrack(track.rotation, time, root.rotation);
        break;
    }
    root.rotation = normalize(root.rotation);
    return root;
}

[[nodiscard]] RootMotionDelta asRootMotion(const Transform& transform) {
    return {transform.translation, normalize(transform.rotation)};
}

[[nodiscard]] std::optional<RootMotionDelta> extendedRootMotion(const AnimationClip& clip, const Skeleton& skeleton,
                                                               JointIndex rootJoint, float time) {
    const double duration = static_cast<double>(clip.duration);
    const double inputTime = static_cast<double>(time);
    const double cyclesAsDouble = std::floor(inputTime / duration);
    constexpr double kCycleLimit = 1'000'000'000.0;
    if (std::abs(cyclesAsDouble) > kCycleLimit) return std::nullopt;
    const auto cycles = static_cast<std::int64_t>(cyclesAsDouble);

    const auto start = asRootMotion(sampleRootTransform(clip, skeleton, rootJoint, 0.0F));
    const auto end = asRootMotion(sampleRootTransform(clip, skeleton, rootJoint, clip.duration));
    const auto cycle = relativeRootMotion(start, end);

    double phase = inputTime - (static_cast<double>(cycles) * duration);
    phase = std::clamp(phase, 0.0, duration);

    const auto phaseTransform = asRootMotion(sampleRootTransform(clip, skeleton, rootJoint, static_cast<float>(phase)));
    return composeRootMotion(rootMotionPower(cycle, cycles), relativeRootMotion(start, phaseTransform));
}

[[nodiscard]] std::optional<RootMotionDelta> extractValidatedRootMotionDelta(const AnimationClip& clip,
                                                                            const Skeleton& skeleton,
                                                                            JointIndex rootJoint, float previousTime,
                                                                            float currentTime, WrapMode wrapMode) {
    if (wrapMode == WrapMode::Loop) {
        const auto previous = extendedRootMotion(clip, skeleton, rootJoint, previousTime);
        const auto current = extendedRootMotion(clip, skeleton, rootJoint, currentTime);
        if (!previous || !current) return std::nullopt;
        const auto motion = relativeRootMotion(*previous, *current);
        return finiteMotion(motion) ? std::optional{motion} : std::nullopt;
    }
    const float previousSample = normalizeSampleTime(previousTime, clip.duration, WrapMode::Clamp);
    const float currentSample = normalizeSampleTime(currentTime, clip.duration, WrapMode::Clamp);
    const auto previous = asRootMotion(sampleRootTransform(clip, skeleton, rootJoint, previousSample));
    const auto current = asRootMotion(sampleRootTransform(clip, skeleton, rootJoint, currentSample));
    const auto motion = relativeRootMotion(previous, current);
    return finiteMotion(motion) ? std::optional{motion} : std::nullopt;
}

[[nodiscard]] bool sampleValidatedPlayback(const Skeleton& skeleton, const AnimationClip* clip, float time,
                                           WrapMode wrapMode, LocalPose& outPose) {
    if (!clip || !std::isfinite(time) || !std::isfinite(clip->duration) || clip->duration <= 0.0F) {
        return false;
    }
    copyBindPose(skeleton, outPose);
    const float sampleTime = normalizeSampleTime(time, clip->duration, wrapMode);
    for (const auto& track : clip->tracks) {
        if (static_cast<std::size_t>(track.joint) >= outPose.joints.size()) return false;
        auto& joint = outPose.joints[track.joint];
        joint.translation = sampleVec3Track(track.translation, sampleTime, joint.translation);
        joint.rotation = sampleQuatTrack(track.rotation, sampleTime, joint.rotation);
        joint.scale = sampleVec3Track(track.scale, sampleTime, joint.scale);
    }
    return std::ranges::all_of(outPose.joints, blendable);
}

void compactPlaybackTime(const AnimationClip* clip, float& time, WrapMode wrapMode) {
    if (clip == nullptr) {
        return;
    }
    time = normalizeSampleTime(time, clip->duration, wrapMode);
}

[[nodiscard]] std::string firstError(const ValidationResult& validation) {
    for (const auto& issue : validation.issues) {
        if (issue.severity == ValidationSeverity::Error) {
            return issue.path.empty() ? issue.message : issue.path + ": " + issue.message;
        }
    }
    return {};
}

} // namespace

float LayerMask::weight(JointIndex joint) const {
    if (weights.empty()) {
        return 1.0F;
    }
    return static_cast<std::size_t>(joint) < weights.size() ? weights[joint] : 0.0F;
}

ValidationResult validateLayerMask(const LayerMask& mask, const Skeleton& skeleton) {
    ValidationResult result;
    if (!mask.weights.empty() && mask.weights.size() != skeleton.joints.size()) {
        result.addError("weights", "layer mask must be empty or contain one weight per joint");
        return result;
    }
    for (std::size_t index = 0; index < mask.weights.size(); ++index) {
        if (!std::isfinite(mask.weights[index]) || mask.weights[index] < 0.0F || mask.weights[index] > 1.0F) {
            result.addError("weights[" + std::to_string(index) + "]", "layer weight must be finite and inside [0, 1]");
        }
    }
    return result;
}

LayerMask makeDescendantMask(const Skeleton& skeleton, JointIndex root, float includedWeight, float excludedWeight) {
    LayerMask mask;
    mask.weights.assign(skeleton.joints.size(), sanitizedMaskWeight(excludedWeight, 0.0F));
    if (static_cast<std::size_t>(root) >= skeleton.joints.size()) {
        return mask;
    }
    includedWeight = sanitizedMaskWeight(includedWeight, 1.0F);
    mask.weights[root] = includedWeight;
    for (std::size_t index = 0; index < skeleton.joints.size(); ++index) {
        std::int32_t parent = static_cast<std::int32_t>(index);
        std::size_t traversed = 0U;
        while (parent >= 0 && traversed++ <= skeleton.joints.size()) {
            if (static_cast<JointIndex>(parent) == root) {
                mask.weights[index] = includedWeight;
                break;
            }
            if (static_cast<std::size_t>(parent) >= skeleton.joints.size()) {
                break;
            }
            parent = skeleton.joints[static_cast<std::size_t>(parent)].parent;
        }
    }
    return mask;
}

bool blendPoses(const LocalPose& from, const LocalPose& to, float weight, LocalPose& outPose, const LayerMask* mask) {
    LocalPose blended;
    if (!blendPoseInto(from, to, weight, blended, mask)) return false;
    outPose = std::move(blended);
    return true;
}

RootMotionDelta extractRootMotionDelta(const AnimationClip& clip, const Skeleton& skeleton, JointIndex rootJoint,
                                       float previousTime, float currentTime, WrapMode wrapMode) {
    if (static_cast<std::size_t>(rootJoint) >= skeleton.joints.size() || !std::isfinite(previousTime) ||
        !std::isfinite(currentTime) || !std::isfinite(clip.duration) || clip.duration <= 0.0F) {
        return {};
    }
    if (!validateClip(clip, skeleton).valid()) {
        return {};
    }
    return extractValidatedRootMotionDelta(clip, skeleton, rootJoint, previousTime, currentTime, wrapMode)
        .value_or(RootMotionDelta{});
}

ValidationResult AnimationRuntime::setSkeleton(const Skeleton& skeleton) {
    return bindSkeleton(skeleton, false);
}

ValidationResult AnimationRuntime::setImmutableSkeleton(const Skeleton& skeleton) {
    return bindSkeleton(skeleton, true);
}

ValidationResult AnimationRuntime::bindSkeleton(const Skeleton& skeleton, bool immutable) {
    std::optional<GlobalPoseEvaluator> evaluator;
    if (immutable) evaluator.emplace();
    auto result = evaluator ? evaluator->prepare(skeleton) : validateSkeleton(skeleton);
    if (!result.valid()) {
        fail(PoseEvaluationStatus::InvalidInput, firstError(result));
        return result;
    }

    copyBindPose(skeleton, candidateLocal_);
    const auto status = evaluateStagedPose(skeleton, evaluator ? &*evaluator : nullptr,
                                           candidateLocal_, candidateGlobal_, &result);
    if (status != PoseEvaluationStatus::Committed) {
        fail(status, firstError(result));
        return result;
    }

    skeleton_ = &skeleton;
    evaluator_ = std::move(evaluator);
    base_ = {};
    transition_.reset();
    layers_.clear();
    rootMotionJoint_.reset();
    for (std::size_t index = 0; index < skeleton.joints.size(); ++index) {
        if (skeleton.joints[index].parent < 0) {
            rootMotionJoint_ = static_cast<JointIndex>(index);
            break;
        }
    }
    publishPose({});
    return result;
}

bool AnimationRuntime::evaluatePose(const LocalPose& pose, GlobalPose& out, ValidationResult* validation) const {
    if (!skeleton_) {
        if (validation) {
            *validation = {};
            validation->addError("skeleton", "runtime requires a valid skeleton before evaluating a pose");
        }
        return false;
    }
    // This const utility has no runtime-owned work buffer. Independent callers can
    // evaluate corrections concurrently and keep their original output on failure.
    GlobalPose scratch;
    if (evaluateStagedPose(*skeleton_, globalPoseEvaluator(), pose, scratch, validation) !=
        PoseEvaluationStatus::Committed) {
        return false;
    }
    out = std::move(scratch);
    return true;
}

ValidationResult AnimationRuntime::play(const AnimationClip& clip, WrapMode wrapMode, float startTime,
                                        float playbackRate) {
    ValidationResult result;
    if (skeleton_ == nullptr) {
        result.addError("skeleton", "runtime requires a valid skeleton before playing a clip");
    } else {
        result.append(validateClip(clip, *skeleton_), "clip");
    }
    if (!std::isfinite(startTime)) {
        result.addError("startTime", "start time must be finite");
    }
    if (!std::isfinite(playbackRate)) {
        result.addError("playbackRate", "playback rate must be finite");
    }
    if (!validWrapMode(wrapMode)) {
        result.addError("wrapMode", "unsupported animation wrap mode");
    }
    if (!result.valid()) {
        fail(PoseEvaluationStatus::InvalidInput, firstError(result));
        return result;
    }

    const Playback next{&clip, startTime, playbackRate, wrapMode};
    const auto layers = stageLayers();
    if (!evaluateCandidate(next, std::nullopt, std::span{layers}.first(layers_.size()))) {
        result.addError("clip", lastError_);
        return result;
    }
    base_ = next;
    transition_.reset();
    publishPose({});
    return result;
}

ValidationResult AnimationRuntime::crossFade(const AnimationClip& clip, float durationSeconds, WrapMode wrapMode,
                                             float startTime, float playbackRate) {
    ValidationResult result;
    if (skeleton_ == nullptr || base_.clip == nullptr) {
        result.addError("runtime", "crossfade requires an active skeleton and base clip");
    } else {
        result.append(validateClip(clip, *skeleton_), "clip");
    }
    if (transition_.has_value()) {
        result.addError("transition", "an active crossfade must finish before starting another");
    }
    if (!std::isfinite(durationSeconds) || durationSeconds <= 0.0F) {
        result.addError("durationSeconds", "crossfade duration must be finite and greater than zero");
    }
    if (!std::isfinite(startTime)) {
        result.addError("startTime", "start time must be finite");
    }
    if (!std::isfinite(playbackRate)) {
        result.addError("playbackRate", "playback rate must be finite");
    }
    if (!validWrapMode(wrapMode)) {
        result.addError("wrapMode", "unsupported animation wrap mode");
    }
    if (!result.valid()) {
        fail(PoseEvaluationStatus::InvalidInput, firstError(result));
        return result;
    }

    const Transition next{
        base_,
        Playback{&clip, startTime, playbackRate, wrapMode},
        0.0F,
        durationSeconds,
    };
    const auto layers = stageLayers();
    if (!evaluateCandidate(base_, next, std::span{layers}.first(layers_.size()))) {
        result.addError("transition", lastError_);
        return result;
    }
    transition_ = next;
    rootMotionDelta_ = {};
    setEvaluationStatus(PoseEvaluationStatus::Unchanged);
    return result;
}

ValidationResult AnimationRuntime::setLayer(std::size_t slot, const AnimationLayerDesc& layer) {
    ValidationResult result;
    if (skeleton_ == nullptr) {
        result.addError("skeleton", "runtime requires a valid skeleton before adding a layer");
    } else {
        result.append(validateLayerMask(layer.mask, *skeleton_), "mask");
        if (layer.clip == nullptr) {
            result.addError("clip", "layer clip must not be null");
        } else {
            result.append(validateClip(*layer.clip, *skeleton_), "clip");
        }
    }
    if (slot >= kMaxRuntimeLayers) {
        result.addError("slot", "layer slot exceeds the runtime layer limit");
    }
    if (!std::isfinite(layer.time)) {
        result.addError("time", "layer time must be finite");
    }
    if (!std::isfinite(layer.playbackRate)) {
        result.addError("playbackRate", "layer playback rate must be finite");
    }
    if (!std::isfinite(layer.weight) || layer.weight < 0.0F || layer.weight > 1.0F) {
        result.addError("weight", "layer weight must be finite and inside [0, 1]");
    }
    if (!validWrapMode(layer.wrapMode)) {
        result.addError("wrapMode", "unsupported animation wrap mode");
    }
    if (!result.valid()) {
        fail(PoseEvaluationStatus::InvalidInput, firstError(result));
        return result;
    }

    auto next = layer;
    const auto count = std::max(layers_.size(), slot + 1U);
    const bool hasPlayback = base_.clip != nullptr;
    if (hasPlayback) {
        auto layers = stageLayers();
        layers[slot] = {&next, next.time};
        if (!evaluateCandidate(base_, transition_, std::span{layers}.first(count))) {
            result.addError("layer", lastError_);
            return result;
        }
    } else if (next.weight > 0.0F &&
               !sampleValidatedPlayback(*skeleton_, next.clip, next.time, next.wrapMode, blendScratch_)) {
        result.addError("layer", "animation layer could not be sampled");
        fail(PoseEvaluationStatus::InvalidPose, firstError(result));
        return result;
    }

    layers_.resize(count);
    layers_[slot] = std::move(next);
    if (hasPlayback) publishPose(rootMotionDelta_);
    else setEvaluationStatus(PoseEvaluationStatus::Unchanged);
    return result;
}

void AnimationRuntime::clearLayer(std::size_t slot) {
    if (slot >= layers_.size() || !layers_[slot]) {
        setEvaluationStatus(PoseEvaluationStatus::Unchanged);
        return;
    }
    const bool hasPlayback = base_.clip != nullptr;
    if (hasPlayback) {
        auto layers = stageLayers();
        layers[slot] = {};
        if (!evaluateCandidate(base_, transition_, std::span{layers}.first(layers_.size()))) return;
    }
    layers_[slot].reset();
    if (hasPlayback) publishPose(rootMotionDelta_);
    else setEvaluationStatus(PoseEvaluationStatus::Unchanged);
}

void AnimationRuntime::clearLayers() {
    const bool hasLayers = std::ranges::any_of(layers_, [](const auto& layer) { return layer.has_value(); });
    const bool changesPose = hasLayers && base_.clip;
    if (changesPose && !evaluateCandidate(base_, transition_, {})) return;
    layers_.clear();
    if (changesPose) publishPose(rootMotionDelta_);
    else setEvaluationStatus(PoseEvaluationStatus::Unchanged);
}

ValidationResult AnimationRuntime::setRootMotionJoint(std::optional<JointIndex> joint) {
    ValidationResult result;
    if (joint.has_value() && (skeleton_ == nullptr || static_cast<std::size_t>(*joint) >= skeleton_->joints.size())) {
        result.addError("joint", "root motion joint index is outside the active skeleton");
        fail(PoseEvaluationStatus::InvalidInput, firstError(result));
        return result;
    }
    rootMotionJoint_ = joint;
    rootMotionDelta_ = {};
    setEvaluationStatus(PoseEvaluationStatus::Unchanged);
    return result;
}

bool AnimationRuntime::update(float deltaSeconds) {
    if (!skeleton_ || !base_.clip) {
        return fail(PoseEvaluationStatus::InvalidInput, "runtime has no active skeleton and clip");
    }
    if (!std::isfinite(deltaSeconds) || deltaSeconds < 0.0F) {
        return fail(PoseEvaluationStatus::InvalidInput, "delta seconds must be finite and non-negative");
    }
    if (rootMotionJoint_ && static_cast<std::size_t>(*rootMotionJoint_) >= skeleton_->joints.size()) {
        return fail(PoseEvaluationStatus::InvalidInput, "root motion joint is outside the current skeleton");
    }

    auto base = base_;
    auto transition = transition_;
    auto layers = stageLayers();
    auto activeLayers = std::span{layers}.first(layers_.size());
    if (transition) {
        if (!advanceTime(transition->from.time, deltaSeconds, transition->from.playbackRate) ||
            !advanceTime(transition->to.time, deltaSeconds, transition->to.playbackRate)) {
            return fail(PoseEvaluationStatus::NumericOverflow, "crossfade playback time overflowed");
        }
        // Clamp the step to the remaining interval before adding it.
        transition->elapsed = deltaSeconds >= transition->duration - transition->elapsed
            ? transition->duration : transition->elapsed + deltaSeconds;
    } else if (!advanceTime(base.time, deltaSeconds, base.playbackRate)) {
        return fail(PoseEvaluationStatus::NumericOverflow, "base playback time overflowed");
    }
    for (auto& sample : activeLayers) {
        if (sample.layer && !advanceTime(sample.time, deltaSeconds, sample.layer->playbackRate)) {
            return fail(PoseEvaluationStatus::NumericOverflow, "layer playback time overflowed");
        }
    }

    if (!evaluateCandidate(base, transition, activeLayers)) return false;

    RootMotionDelta motion;
    if (rootMotionJoint_) {
        const auto extract = [&](const Playback& previous, const Playback& next) {
            return extractValidatedRootMotionDelta(*next.clip, *skeleton_, *rootMotionJoint_,
                                                  previous.time, next.time, next.wrapMode);
        };
        if (transition) {
            const auto from = extract(transition_->from, transition->from);
            const auto to = extract(transition_->to, transition->to);
            if (!from || !to) {
                return fail(PoseEvaluationStatus::NumericOverflow, "crossfade root motion overflowed");
            }
            const auto weight = transition->elapsed / transition->duration;
            motion = {lerp(from->translation, to->translation, weight), slerp(from->rotation, to->rotation, weight)};
            if (!finiteMotion(motion)) {
                return fail(PoseEvaluationStatus::NumericOverflow, "blended root motion overflowed");
            }
        } else {
            const auto delta = extract(base_, base);
            if (!delta) return fail(PoseEvaluationStatus::NumericOverflow, "root motion overflowed");
            motion = *delta;
        }
    }

    if (transition && transition->elapsed >= transition->duration) {
        base = transition->to;
        transition.reset();
    }
    compactPlaybackTime(base.clip, base.time, base.wrapMode);
    if (transition) {
        compactPlaybackTime(transition->from.clip, transition->from.time, transition->from.wrapMode);
        compactPlaybackTime(transition->to.clip, transition->to.time, transition->to.wrapMode);
    }
    for (std::size_t slot = 0U; slot < activeLayers.size(); ++slot) {
        if (auto& layer = layers_[slot]) {
            layer->time = normalizeSampleTime(activeLayers[slot].time, layer->clip->duration, layer->wrapMode);
        }
    }
    base_ = base;
    transition_ = transition;
    publishPose(motion);
    return true;
}

bool AnimationRuntime::socketTransform(std::string_view name, Mat4& outTransform) const {
    return skeleton_ != nullptr && evaluateSocket(*skeleton_, globalPose_, name, outTransform);
}

AnimationRuntime::LayerSamples AnimationRuntime::stageLayers() const {
    LayerSamples samples{};
    for (std::size_t slot = 0U; slot < layers_.size(); ++slot) {
        if (const auto& layer = layers_[slot]) {
            samples[slot] = {&*layer, layer->time};
        }
    }
    return samples;
}

bool AnimationRuntime::evaluateCandidate(const Playback& base, const std::optional<Transition>& transition,
                                         std::span<const LayerSample> layers) {
    // All output writes before publishPose target reusable scratch storage.
    const auto sample = [&](const Playback& playback, LocalPose& pose) {
        return sampleValidatedPlayback(*skeleton_, playback.clip, playback.time, playback.wrapMode, pose);
    };
    if (transition) {
        if (!sample(transition->from, candidateLocal_) || !sample(transition->to, blendScratch_)) {
            return fail(PoseEvaluationStatus::InvalidPose, "crossfade clip could not be sampled");
        }
        const float weight = transition->elapsed / transition->duration;
        if (!blendPoseInto(candidateLocal_, blendScratch_, weight, candidateLocal_)) {
            return fail(PoseEvaluationStatus::InvalidPose, "crossfade produced an invalid pose");
        }
    } else if (!sample(base, candidateLocal_)) {
        return fail(PoseEvaluationStatus::InvalidPose, "base clip could not be sampled");
    }

    for (const auto& [layer, time] : layers) {
        if (!layer || layer->weight <= 0.0F) continue;
        if (!sampleValidatedPlayback(*skeleton_, layer->clip, time, layer->wrapMode, blendScratch_) ||
            !blendPoseInto(candidateLocal_, blendScratch_, layer->weight, candidateLocal_, &layer->mask)) {
            return fail(PoseEvaluationStatus::InvalidPose, "animation layer produced an invalid pose");
        }
    }

    ValidationResult validation;
    const auto status = evaluateStagedPose(*skeleton_, globalPoseEvaluator(), candidateLocal_, candidateGlobal_,
                                           &validation);
    if (status != PoseEvaluationStatus::Committed) {
        return fail(status, firstError(validation));
    }
    return true;
}

void AnimationRuntime::publishPose(RootMotionDelta motion) {
    std::swap(localPose_, candidateLocal_);
    std::swap(globalPose_, candidateGlobal_);
    rootMotionDelta_ = motion;
    ++poseRevision_;
    if (poseRevision_ == 0U) ++poseRevision_;
    setEvaluationStatus(PoseEvaluationStatus::Committed);
}

bool AnimationRuntime::fail(PoseEvaluationStatus status, std::string message) {
    lastEvaluationStatus_ = status;
    lastError_ = std::move(message);
    return false;
}

void AnimationRuntime::setEvaluationStatus(PoseEvaluationStatus status) {
    lastEvaluationStatus_ = status;
    lastError_.clear();
}

} // namespace novacore::animation
