#include "novacore/animation/OzzPoseEvaluator.hpp"

#include "PosePacking.hpp"
#include "ozz/animation/offline/raw_skeleton.h"
#include "ozz/animation/offline/skeleton_builder.h"
#include "ozz/animation/runtime/blending_job.h"
#include "ozz/animation/runtime/local_to_model_job.h"
#include "ozz/animation/runtime/skeleton.h"

#include <algorithm>
#include <cmath>

namespace novacore::animation {
namespace {
bool usable(const Transform& t) {
    const auto length = quaternionLengthSquared(t.rotation);
    return isFinite(t) && std::isfinite(length) && length > 1e-12F &&
           std::abs(t.scale.x) > 1e-8F && std::abs(t.scale.y) > 1e-8F && std::abs(t.scale.z) > 1e-8F;
}
} // namespace

struct OzzPoseEvaluator::State {
    ozz::unique_ptr<ozz::animation::Skeleton> skeleton;
    std::vector<std::size_t> sourceIndex;
    std::vector<ozz::math::SoaTransform> base, layer, blended;
    std::vector<ozz::math::Float4x4> models;
    LocalPose localOutput;
    GlobalPose globalOutput;

    bool load(const LocalPose& pose, std::vector<ozz::math::SoaTransform>& dest) const {
        if (pose.joints.size() != sourceIndex.size()) return false;
        for (std::size_t group = 0; group < dest.size(); ++group) {
            std::array<Transform, 4> lanes{};
            for (std::size_t lane = 0; lane < lanes.size(); ++lane) {
                const auto i = group * 4 + lane;
                if (i == sourceIndex.size()) break;
                lanes[lane] = pose.joints[sourceIndex[i]];
                if (!usable(lanes[lane])) return false;
                lanes[lane].rotation = normalize(lanes[lane].rotation);
            }
            dest[group] = ozz_detail::pack(lanes);
        }
        return true;
    }
};

OzzPoseEvaluator::OzzPoseEvaluator() = default;
OzzPoseEvaluator::~OzzPoseEvaluator() = default;

ValidationResult OzzPoseEvaluator::prepare(const Skeleton& source) {
    SkeletonValidationLimits limits;
    limits.maxJoints = ozz::animation::Skeleton::kMaxJoints;
    auto validation = validateSkeleton(source, limits);
    if (!validation.valid()) return validation;
    const auto count = source.joints.size();
    std::vector<std::vector<std::size_t>> children(count);
    std::vector<std::size_t> roots;
    for (std::size_t i = 0; i < count; ++i) {
        const auto& joint = source.joints[i];
        if (!usable(joint.bindLocal) || joint.name.find('\0') != std::string::npos) {
            validation.addError("joint", "unsupported bind transform or embedded null in joint name");
            return validation;
        }
        (joint.parent < 0 ? roots : children[joint.parent]).push_back(i);
    }
    auto candidate = std::make_unique<State>();
    ozz::animation::offline::RawSkeleton raw;
    auto append = [&](auto&& self, const std::vector<std::size_t>& indices, auto& siblings) -> void {
        siblings.resize(indices.size());
        for (std::size_t k = 0; k < indices.size(); ++k) {
            const auto idx = indices[k];
            const auto& joint = source.joints[idx];
            const auto& t = joint.bindLocal;
            const auto rotation = normalize(t.rotation);
            auto& dst = siblings[k];
            dst.name.assign(joint.name.c_str());
            dst.transform.translation = {t.translation.x, t.translation.y, t.translation.z};
            dst.transform.rotation = {rotation.x, rotation.y, rotation.z, rotation.w};
            dst.transform.scale = {t.scale.x, t.scale.y, t.scale.z};
            candidate->sourceIndex.push_back(idx);
            self(self, children[idx], dst.children);
        }
    };
    append(append, roots, raw.roots);
    candidate->skeleton = ozz::animation::offline::SkeletonBuilder{}(raw);
    if (!candidate->skeleton || static_cast<std::size_t>(candidate->skeleton->num_joints()) != count) {
        validation.addError("skeleton", "Ozz skeleton builder rejected the hierarchy");
        return validation;
    }
    const auto names = candidate->skeleton->joint_names();
    for (std::size_t i = 0; i < count; ++i) {
        if (source.joints[candidate->sourceIndex[i]].name != names[i]) {
            validation.addError("skeleton", "Ozz joint mapping differs from the prepared hierarchy");
            return validation;
        }
    }
    const auto groups = candidate->skeleton->num_soa_joints();
    candidate->base.resize(groups);
    candidate->layer.resize(groups);
    candidate->blended.resize(groups);
    candidate->models.resize(count);
    candidate->localOutput.joints.resize(count);
    candidate->globalOutput.joints.resize(count);
    state_ = std::move(candidate);
    return validation;
}

bool OzzPoseEvaluator::localToModel(const LocalPose& pose, GlobalPose& output) {
    if (!state_ || !state_->load(pose, state_->base)) return false;
    ozz::animation::LocalToModelJob job;
    job.skeleton = state_->skeleton.get();
    job.input = ozz::make_span(state_->base);
    job.output = ozz::make_span(state_->models);
    if (!job.Run()) return false;
    for (std::size_t i = 0; i < state_->models.size(); ++i) {
        auto& dst = state_->globalOutput.joints[state_->sourceIndex[i]];
        for (std::size_t c = 0; c < 4; ++c) {
            float values[4];
            ozz::math::StorePtrU(state_->models[i].cols[c], values);
            for (std::size_t row = 0; row < 4; ++row) {
                if (!std::isfinite(values[row])) return false;
                dst.at(row, c) = values[row];
            }
        }
    }
    output.joints = state_->globalOutput.joints;
    return true;
}

bool OzzPoseEvaluator::blend(const LocalPose& base, const LocalPose& layer, float weight,
                             PoseBlendMode mode, LocalPose& output) {
    if (!state_ || !std::isfinite(weight) || weight < 0 || weight > 1 ||
        (mode != PoseBlendMode::Interpolate && mode != PoseBlendMode::Additive) ||
        !state_->load(base, state_->base) || !state_->load(layer, state_->layer)) return false;
    using Job = ozz::animation::BlendingJob;
    Job::Layer layers[2];
    layers[0].transform = ozz::make_span(state_->base);
    layers[1].transform = ozz::make_span(state_->layer);
    layers[1].weight = weight;
    Job job;
    if (mode == PoseBlendMode::Additive) {
        layers[0].weight = 1;
        job.layers = {layers, 1};
        job.additive_layers = {layers + 1, 1};
    } else {
        layers[0].weight = 1 - weight;
        job.layers = ozz::make_span(layers);
    }
    job.rest_pose = state_->skeleton->joint_rest_poses();
    job.output = ozz::make_span(state_->blended);
    if (!job.Run()) return false;
    for (std::size_t i = 0; i < state_->blended.size(); ++i) {
        std::array<Transform, 4> unpacked;
        ozz_detail::unpack(state_->blended[i], unpacked);
        for (std::size_t lane = 0; lane < 4; ++lane) {
            const auto idx = i * 4 + lane;
            if (idx == state_->sourceIndex.size()) break;
            if (!usable(unpacked[lane])) return false;
            state_->localOutput.joints[state_->sourceIndex[idx]] = unpacked[lane];
        }
    }
    output.joints = state_->localOutput.joints;
    return true;
}
} // namespace novacore::animation
