#include "novacore/animation/CompressedAnimation.hpp"

#include "PosePacking.hpp"
#include "ozz/animation/offline/animation_builder.h"
#include "ozz/animation/offline/raw_animation.h"
#include "ozz/animation/runtime/animation.h"
#include "ozz/animation/runtime/sampling_job.h"
#include "ozz/base/maths/soa_transform.h"

#include <algorithm>
#include <cmath>

namespace novacore::animation {
namespace {
using RawAnimation = ozz::animation::offline::RawAnimation;

ozz::math::Float3 convert(math::Vec3 value) {
    return {value.x, value.y, value.z};
}

ozz::math::Quaternion convert(math::Quat value) {
    value = normalize(value);
    return {value.x, value.y, value.z, value.w};
}

// Ozz stores translations and scales in half precision.
bool representable(math::Vec3 value) {
    constexpr float limit = 65504.0F;
    return std::abs(value.x) <= limit && std::abs(value.y) <= limit && std::abs(value.z) <= limit;
}
bool representable(math::Quat value) {
    return std::isfinite(quaternionLengthSquared(value));
}

template <class Track, class Value, class Keys>
bool copyChannel(const Track* track, Value bind, Keys& out) {
    if (!track || track->keys.empty()) {
        if (!representable(bind)) return false;
        out.push_back({0.0F, convert(bind)});
        return true;
    }
    if (track->interpolation == InterpolationMode::Step) {
        // Discontinuous channels are sampled exactly from the retained native keys.
        // This placeholder gives Ozz a valid track; it is overwritten after sampling.
        out.push_back({0.0F, convert(Value{})});
        return true;
    }
    out.reserve(track->keys.size());
    for (const auto& key : track->keys) {
        if (!representable(key.value)) return false;
        out.push_back({key.time, convert(key.value)});
    }
    return true;
}

bool copyRotations(const QuatTrack* track, math::Quat bind, ozz::vector<RawAnimation::RotationKey>& out) {
    if (!track || track->keys.size() < 2 || track->interpolation == InterpolationMode::Step) return copyChannel(track, bind, out);
    if (track->interpolation != InterpolationMode::Linear) return false;
    const auto& first = track->keys.front();
    if (!representable(first.value)) return false;
    auto previous = normalize(first.value);
    float previousTime = first.time;
    out.push_back({previousTime, convert(previous)});
    // NovaCore uses spherical interpolation; Ozz uses normalized linear interpolation.
    // Split rotations into arcs of at most 30 degrees before quantizing the keys.
    constexpr float maxArcRadians = 0.5235987756F;
    for (std::size_t i = 1; i < track->keys.size(); ++i) {
        const auto& key = track->keys[i];
        if (!representable(key.value)) return false;
        const auto next = normalize(key.value);
        const float dot = previous.x * next.x + previous.y * next.y + previous.z * next.z + previous.w * next.w;
        const auto angle = 2.0F * std::acos(std::min(std::abs(dot), 1.0F));
        const int steps = std::max(1, static_cast<int>(std::ceil(angle / maxArcRadians)));
        for (int step = 1; step < steps; ++step) {
            const float ratio = static_cast<float>(step) / static_cast<float>(steps);
            const auto time = std::lerp(previousTime, key.time, ratio);
            if (time <= out.back().time || time >= key.time) return false;
            out.push_back({time, convert(slerp(previous, next, ratio))});
        }
        out.push_back({key.time, convert(next)});
        previousTime = key.time;
        previous = next;
    }
    return true;
}

bool scaleRepresentable(math::Vec3 v) {
    constexpr float minHalfMagnitude = 0x1p-24F;
    return std::abs(v.x) >= minHalfMagnitude && std::abs(v.y) >= minHalfMagnitude &&
           std::abs(v.z) >= minHalfMagnitude && representable(v);
}

template <class Keys>
bool cookVector(const Vec3Track* source, math::Vec3 bind, bool scale, Keys& dest, Vec3Track& retained) {
    // Translation/scale roundoff on large transforms can magnify down the hierarchy.
    constexpr float maxKeyError = 0.001F;
    bool useNative = source && source->interpolation == InterpolationMode::Step;
    auto inspect = [&](math::Vec3 value) {
        if (!(scale ? scaleRepresentable(value) : representable(value))) return false;
        for (const float v : {value.x, value.y, value.z}) {
            if (std::abs(v - ozz::math::HalfToFloat(ozz::math::FloatToHalf(v))) > maxKeyError) useNative = true;
        }
        return true;
    };
    if (source && !source->keys.empty()) {
        for (const auto& key : source->keys) if (!inspect(key.value)) return false;
    } else if (!inspect(bind)) {
        return false;
    }
    if (!useNative) return copyChannel(source, bind, dest);
    if (source && !source->keys.empty()) retained = *source;
    else retained.keys.push_back({0, bind});
    dest.push_back({0, convert(scale ? math::Vec3{1, 1, 1} : math::Vec3{})});
    return true;
}
} // namespace

struct CompressedAnimation::Data {
    ozz::unique_ptr<ozz::animation::Animation> animation;
    std::vector<JointTrack> nativeChannels;
};

ValidationResult CompressedAnimation::cook(const Skeleton& skeleton, const AnimationClip& source) {
    auto result = validateClip(source, skeleton);
    if (!result.valid()) return result;
    if (!std::isfinite(1.0F / source.duration)) {
        result.addError("duration", "clip duration is too short for normalized sample time");
        return result;
    }
    auto data = std::make_shared<Data>();
    RawAnimation raw;
    raw.duration = source.duration;
    raw.name.assign(source.name.data(), source.name.size());
    raw.tracks.resize(skeleton.joints.size());
    std::vector<const JointTrack*> tracks(raw.tracks.size());
    for (const auto& track : source.tracks) tracks[track.joint] = &track;
    for (std::size_t i = 0; i < raw.tracks.size(); ++i) {
        const auto* track = tracks[i];
        const auto& bind = skeleton.joints[i].bindLocal;
        auto& dst = raw.tracks[i];
        JointTrack retained(static_cast<JointIndex>(i));
        if (track && track->rotation.interpolation == InterpolationMode::Step) retained.rotation = track->rotation;
        if (!cookVector(track ? &track->translation : nullptr, bind.translation, false, dst.translations, retained.translation) ||
            !copyRotations(track ? &track->rotation : nullptr, bind.rotation, dst.rotations) ||
            !cookVector(track ? &track->scale : nullptr, bind.scale, true, dst.scales, retained.scale)) {
            result.addError("tracks[" + std::to_string(i) + "]", "unsupported interpolation or compressed value range");
            return result;
        }
        if (!retained.empty()) data->nativeChannels.push_back(std::move(retained));
    }
    data->animation = ozz::animation::offline::AnimationBuilder{}(raw);
    if (!data->animation) {
        result.addError("clip", "Ozz rejected the clip duration, track count or key data");
        return result;
    }
    data_ = std::move(data);
    return result;
}

std::size_t CompressedAnimation::runtimeBytes() const {
    if (!data_) return 0;
    auto bytes = data_->animation->size() + data_->nativeChannels.capacity() * sizeof(JointTrack);
    for (const auto& track : data_->nativeChannels) {
        bytes += (track.translation.keys.capacity() + track.scale.keys.capacity()) * sizeof(Vec3Key);
        bytes += track.rotation.keys.capacity() * sizeof(QuatKey);
    }
    return bytes;
}

struct CompressedAnimationSampler::State {
    explicit State(std::shared_ptr<const CompressedAnimation::Data> clip)
        : data(std::move(clip)), context(data->animation->num_tracks()), groups(data->animation->num_soa_tracks()) {}
    std::shared_ptr<const CompressedAnimation::Data> data;
    ozz::animation::SamplingJob::Context context;
    std::vector<ozz::math::SoaTransform> groups;
};

CompressedAnimationSampler::CompressedAnimationSampler(const CompressedAnimation& clip) {
    if (clip.data_) state_ = std::make_unique<State>(clip.data_);
}
CompressedAnimationSampler::~CompressedAnimationSampler() = default;

bool CompressedAnimationSampler::sample(float seconds, WrapMode wrap, LocalPose& output) {
    if (!state_ || !std::isfinite(seconds)) return false;
    const auto& animation = *state_->data->animation;
    ozz::animation::SamplingJob job;
    job.animation = &animation;
    job.context = &state_->context;
    const auto time = normalizeSampleTime(seconds, animation.duration(), wrap);
    job.ratio = time / animation.duration();
    job.output = {state_->groups.data(), state_->groups.size()};
    if (!job.Run()) return false;
    output.joints.resize(animation.num_tracks());
    auto remaining = std::span(output.joints);
    for (const auto& group : state_->groups) {
        auto joints = remaining.first(std::min<std::size_t>(4, remaining.size()));
        ozz_detail::unpack(group, joints);
        remaining = remaining.subspan(joints.size());
    }
    for (const auto& track : state_->data->nativeChannels) {
        auto& joint = output.joints[track.joint];
        if (!track.translation.keys.empty()) joint.translation = sampleVec3Track(track.translation, time, joint.translation);
        if (!track.rotation.keys.empty()) joint.rotation = sampleQuatTrack(track.rotation, time, joint.rotation);
        if (!track.scale.keys.empty()) joint.scale = sampleVec3Track(track.scale, time, joint.scale);
    }
    return true;
}
} // namespace novacore::animation
