#pragma once

#include "novacore/animation/AnimationClip.hpp"

#include <memory>

namespace novacore::animation {

// Immutable compressed local tracks in the source skeleton's joint order.
// The optional Novacore::OzzAnimation target implements this interface.
class CompressedAnimation final {
public:
    // Rejects unsupported curves and values. Leaves the previous clip intact on failure.
    [[nodiscard]] ValidationResult cook(const Skeleton& skeleton, const AnimationClip& source);
    [[nodiscard]] std::size_t runtimeBytes() const;

private:
    struct Data;
    std::shared_ptr<const Data> data_;
    friend class CompressedAnimationSampler;
};

// Each independently playing actor owns a sampler. It retains the cooked clip even
// if the caller recooks or destroys the source object.
class CompressedAnimationSampler final {
public:
    explicit CompressedAnimationSampler(const CompressedAnimation& clip);
    ~CompressedAnimationSampler();
    [[nodiscard]] bool sample(float seconds, WrapMode wrap, LocalPose& output);

private:
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace novacore::animation
