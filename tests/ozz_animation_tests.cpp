#include "novacore/animation/CompressedAnimation.hpp"
#include "novacore/assets/GltfAnimationBridge.hpp"
#include "novacore/animation/InverseKinematics.hpp"
#include "novacore/animation/OzzPoseEvaluator.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <limits>

using namespace novacore;

namespace {
bool failure(int line) {
    std::cerr << "Animation contract failed at line " << line << '\n';
    return false;
}
bool nearPose(const animation::GlobalPose& left, const animation::GlobalPose& right, float tolerance) {
    if (left.joints.size() != right.joints.size()) return false;
    for (std::size_t i = 0; i < left.joints.size(); ++i) {
        for (std::size_t k = 0; k < 16; ++k) {
            const auto delta = left.joints[i].values[k] - right.joints[i].values[k];
            if (!std::isfinite(delta) || std::abs(delta) > tolerance) return false;
        }
    }
    return true;
}

bool checkPoseJobs() {
    using namespace animation;
    Skeleton skeleton;
    skeleton.joints = {{"child", 2, {{0, 3, 0}}}, {"other", -1, {{-4, 0, 0}}},
                       {"parent", -1, {{2, 0, 0}, {0, 0, 0.7071068F, 0.7071068F}, {1, 2, 3}}}};
    OzzPoseEvaluator evaluator;
    if (!evaluator.prepare(skeleton).valid()) return failure(__LINE__);
    auto base = makeBindPose(skeleton);
    GlobalPose native, ozz;
    if (!evaluateGlobalPose(skeleton, base, native) || !evaluator.localToModel(base, ozz) ||
        !nearPose(native, ozz, 0.0001F)) return failure(__LINE__);
    auto layer = base;
    layer.joints[0].translation = {6, 9, 0};
    LocalPose mixed;
    if (!evaluator.blend(base, layer, 0.5F, PoseBlendMode::Interpolate, mixed) ||
        (mixed.joints[0].translation - math::Vec3{3, 6, 0}).lengthSquared() > 0.00001F) return failure(__LINE__);
    // Pin Ozz's normalized weighted quaternion blend on different axes away from the midpoint.
    layer.joints[2].rotation = {0.98480775F, 0, 0, 0.17364818F};
    if (!evaluator.blend(base, layer, 0.25F, PoseBlendMode::Interpolate, mixed)) return failure(__LINE__);
    const auto expected = normalize(math::Quat{0.25F * 0.98480775F, 0, 0.75F * 0.7071068F,
                                                0.75F * 0.7071068F + 0.25F * 0.17364818F});
    const math::Vec3 vector{0, 1, 0};
    if ((rotate(mixed.joints[2].rotation, vector) - rotate(expected, vector)).lengthSquared() > 0.000002F)
        return failure(__LINE__);
    LocalPose delta;
    delta.joints.resize(base.joints.size());
    delta.joints[2] = {{0, 1, 2}, {0.7071068F, 0, 0, 0.7071068F}, {2, 3, 4}};
    if (!evaluator.blend(base, delta, 1, PoseBlendMode::Additive, mixed)) return failure(__LINE__);
    const auto& parent = mixed.joints[2];
    if ((parent.translation - math::Vec3{2, 1, 2}).lengthSquared() > 1e-5F ||
        (parent.scale - math::Vec3{2, 6, 12}).lengthSquared() > 1e-5F ||
        (rotate(parent.rotation, {0, 0, 1}) - math::Vec3{1, 0, 0}).lengthSquared() > 1e-5F) return failure(__LINE__);
    const auto* memory = mixed.joints.data();
    if (!evaluator.blend(mixed, delta, 0.0F, PoseBlendMode::Additive, mixed) || mixed.joints.data() != memory)
        return failure(__LINE__);
    const auto retained = mixed.joints[2].scale;
    delta.joints[2].rotation.w = std::numeric_limits<float>::quiet_NaN();
    if (evaluator.blend(base, delta, 1.0F, PoseBlendMode::Additive, mixed) ||
        (mixed.joints[2].scale - retained).lengthSquared() != 0 || evaluator.localToModel(delta, ozz) ||
        !nearPose(native, ozz, 0.0001F)) return failure(__LINE__);
    skeleton.joints[2].parent = 0;
    return !evaluator.prepare(skeleton).valid() && evaluator.localToModel(base, ozz) && nearPose(native, ozz, 0.0001F);
}

bool checkRotationAndScaleLimits() {
    using namespace animation;
    Skeleton skeleton;
    skeleton.joints.push_back({"joint"});
    AnimationClip clip{"half-turn", 1.0F, {JointTrack{0}}};
    clip.tracks[0].rotation.keys = {{0, {0, 0, 0, 1}}, {1, {0, 0, 1, 0}}};
    CompressedAnimation packed;
    if (!packed.cook(skeleton, clip).valid()) return failure(__LINE__);
    CompressedAnimationSampler sampler(packed);
    for (const float t : {0.0F, 0.05F, 0.24F, 0.48F, 0.77F, 1.0F}) {
        LocalPose native, sampled;
        if (!sampleClip(clip, skeleton, t, WrapMode::Clamp, native) ||
            !sampler.sample(t, WrapMode::Clamp, sampled)) return failure(__LINE__);
        constexpr math::Vec3 direction{1, 0, 0};
        const auto error = rotate(native.joints[0].rotation, direction) - rotate(sampled.joints[0].rotation, direction);
        if (error.lengthSquared() > 0.000004F) return failure(__LINE__);
    }
    constexpr float longScale = 24.243231F;
    clip.tracks[0].scale.keys = {{0, {1, longScale, 1}}};
    if (!packed.cook(skeleton, clip).valid()) return failure(__LINE__);
    CompressedAnimationSampler scaled(packed);
    LocalPose exact;
    if (!scaled.sample(0, WrapMode::Clamp, exact) || exact.joints[0].scale.y != longScale) return failure(__LINE__);
    clip.tracks[0].scale.keys = {{0, {1, 2e-8F, 1}}};
    return !packed.cook(skeleton, clip).valid();
}

bool checkIk() {
    using namespace animation;
    AimIkInput aim;
    aim.joint.at(0, 3) = 2;
    aim.target = {2, 0, 3};
    math::Quat correction;
    if (!solveAimIk(aim, correction) || (rotate(correction, aim.forward) - math::Vec3{0, 0, 1}).lengthSquared() > 1e-5F) return failure(__LINE__);
    aim.joint.at(1, 1) = 0;
    if (solveAimIk(aim, correction)) return failure(__LINE__);
    TwoBoneIkInput arm;
    arm.middle.at(0, 3) = 1;
    arm.end.at(0, 3) = 2;
    arm.target = {1, 1, 0};
    TwoBoneIkResult solved;
    if (!solveTwoBoneIk(arm, solved) || !solved.reached) return failure(__LINE__);
    const math::Vec3 upper{1, 0, 0};
    const auto tip = rotate(solved.startCorrection, upper + rotate(solved.middleCorrection, upper));
    if ((tip - arm.target).lengthSquared() > 1e-5F) return failure(__LINE__);
    arm.target = {4, 0, 0};
    return solveTwoBoneIk(arm, solved) && !solved.reached;
}

bool runContract() {
    using namespace animation;
    Skeleton skeleton;
    skeleton.joints = {{"child", 1, {{0, 3, 0}}}, {"parent", -1, {{2, 0, 0}}}};
    AnimationClip clip{"linear", 2.0F, {JointTrack{1}}};
    clip.tracks[0].translation.keys = {{0, {2, 0, 0}}, {2, {6, 0, 0}}};
    CompressedAnimation packed;
    if (!packed.cook(skeleton, clip).valid() || !packed.runtimeBytes()) return failure(__LINE__);
    CompressedAnimationSampler first(packed);
    CompressedAnimationSampler second(packed);
    LocalPose a, b;
    if (!first.sample(1, WrapMode::Clamp, a) || !second.sample(-0.5F, WrapMode::Loop, b)) return failure(__LINE__);
    if (std::abs(a.joints[1].translation.x - 4.0F) > 0.001F ||
        std::abs(b.joints[1].translation.x - 5.0F) > 0.001F || a.joints[0].translation.y != 3.0F) return failure(__LINE__);
    GlobalPose global;
    if (!evaluateGlobalPose(skeleton, a, global) || std::abs(global.joints[0].at(0, 3) - 4.0F) > 0.001F) return failure(__LINE__);
    clip.tracks[0].translation.interpolation = InterpolationMode::Step;
    if (!packed.cook(skeleton, clip).valid()) return failure(__LINE__);
    CompressedAnimationSampler stepped(packed);
    if (!stepped.sample(1.999F, WrapMode::Clamp, a) || a.joints[1].translation.x != 2.0F) return failure(__LINE__);
    clip.duration = 0;
    if (packed.cook(skeleton, clip).valid()) return failure(__LINE__);
    clip.duration = 2;
    CompressedAnimationSampler afterFailure(packed);
    if (!afterFailure.sample(2, WrapMode::Clamp, a) || std::abs(a.joints[1].translation.x - 6.0F) > 0.001F) return failure(__LINE__);
    if (first.sample(std::numeric_limits<float>::infinity(), WrapMode::Clamp, a) ||
        std::abs(a.joints[1].translation.x - 6.0F) > 0.001F) return failure(__LINE__);
    clip.tracks[0].translation.interpolation = InterpolationMode::Linear;
    clip.tracks[0].translation.keys.back().value.x = 70000.0F;
    if (packed.cook(skeleton, clip).valid()) return failure(__LINE__);
    packed = {};
    return first.sample(2, WrapMode::Loop, a) && a.joints[1].translation.x == 2.0F;
}

bool measureClip(const animation::Skeleton& skeleton, const animation::AnimationClip& clip,
                 const animation::CompressedAnimation& packed) {
    animation::AnimationRuntime native;
    animation::GlobalPoseEvaluator hierarchy;
    if (!native.setSkeleton(skeleton).valid() || !native.play(clip).valid() || !hierarchy.prepare(skeleton).valid()) return failure(__LINE__);
    animation::CompressedAnimationSampler actor(packed);
    animation::LocalPose local;
    animation::GlobalPose global;
    constexpr int frames = 1000;
    constexpr float step = 1.0F / 165.0F;
    auto timeRun = [&](auto&& update) {
        for (int i = 0; i < 32; ++i) if (!update(i)) return -1.0;
        const auto start = std::chrono::steady_clock::now();
        for (int i = 32; i < frames + 32; ++i) if (!update(i)) return -1.0;
        return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / frames;
    };
    const auto nativeUs = timeRun([&](int) { return native.update(step); });
    const auto packedUs = timeRun([&](int frame) {
        return actor.sample((frame + 1) * step, animation::WrapMode::Loop, local) && hierarchy.evaluate(local, global);
    });
    std::cout << "clip=" << clip.name << " poseIterations=" << frames << " nativeUpdateMeanUs=" << nativeUs
              << " packedSamplingAndHierarchyMeanUs=" << packedUs << '\n';
    return nativeUs >= 0 && packedUs >= 0;
}

// Optional consumer mode uses a caller-owned GLB; CI has no game asset dependency.
bool checkAsset(const char* path) {
    assets::GltfMeshData mesh;
    assets::GltfAnimationAsset asset;
    if (!assets::loadGltfMeshData(path, mesh).ok() || !mesh.animationData ||
        !assets::buildGltfAnimationAsset(*mesh.animationData, 0, asset).ok() || asset.clips.empty()) return failure(__LINE__);
    animation::OzzPoseEvaluator poses;
    if (!poses.prepare(asset.skeleton).valid()) return failure(__LINE__);
    const auto rest = animation::makeBindPose(asset.skeleton);
    animation::LocalPose identityDelta;
    identityDelta.joints.resize(rest.joints.size());
    float worst = 0.0F;
    std::string worstClip;
    std::size_t worstJoint = 0, worstComponent = 0;
    float worstRatio = 0.0F;
    std::size_t packedBytes = 0;
    for (const auto& clip : asset.clips) {
        animation::CompressedAnimation packed;
        auto cooked = packed.cook(asset.skeleton, clip);
        if (!cooked.valid()) {
            for (const auto& issue : cooked.issues) std::cerr << issue.path << ' ' << issue.message << '\n';
            return failure(__LINE__);
        }
        packedBytes += packed.runtimeBytes();
        if (&clip == &asset.clips.front() && !measureClip(asset.skeleton, clip, packed)) return failure(__LINE__);
        animation::CompressedAnimationSampler actor(packed);
        for (const float ratio : {0.0F, 0.25F, 0.5F, 0.75F, 1.0F, 1.25F}) {
            const auto wrap = ratio <= 1.0F ? animation::WrapMode::Clamp : animation::WrapMode::Loop;
            animation::LocalPose native, sampled;
            animation::GlobalPose nativeGlobal, sampledGlobal;
            std::vector<animation::Mat4> baseline, candidate;
            if (!animation::sampleClip(clip, asset.skeleton, clip.duration * ratio, wrap, native) ||
                !actor.sample(clip.duration * ratio, wrap, sampled) ||
                !animation::evaluateGlobalPose(asset.skeleton, native, nativeGlobal) ||
                !animation::evaluateGlobalPose(asset.skeleton, sampled, sampledGlobal) ||
                !assets::buildGltfSkinPalette(asset, nativeGlobal, baseline).ok() ||
                !assets::buildGltfSkinPalette(asset, sampledGlobal, candidate).ok()) return failure(__LINE__);
            animation::GlobalPose ozzGlobal, blendGlobal, expectedGlobal;
            animation::LocalPose mixed, expected;
            if (!poses.localToModel(sampled, ozzGlobal) || !nearPose(ozzGlobal, sampledGlobal, 0.001F) ||
                !poses.blend(rest, sampled, 0.5F, animation::PoseBlendMode::Interpolate, mixed) ||
                !animation::blendPoses(rest, sampled, 0.5F, expected) ||
                !poses.localToModel(mixed, blendGlobal) || !animation::evaluateGlobalPose(asset.skeleton, expected, expectedGlobal) ||
                !nearPose(blendGlobal, expectedGlobal, 0.002F) ||
                !poses.blend(sampled, identityDelta, 1.0F, animation::PoseBlendMode::Additive, mixed) ||
                !poses.localToModel(mixed, blendGlobal) || !nearPose(ozzGlobal, blendGlobal, 0.002F)) return failure(__LINE__);
            for (std::size_t j = 0; j < candidate.size(); ++j) {
                for (std::size_t k = 0; k < 16; ++k) {
                    const auto error = std::abs(candidate[j].values[k] - baseline[j].values[k]);
                    if (!std::isfinite(error)) return failure(__LINE__);
                    if (error > worst) {
                        worst = error;
                        worstClip = clip.name;
                        worstJoint = j;
                        worstComponent = k;
                        worstRatio = ratio;
                    }
                }
            }
        }
    }
    std::cout << "skin=0 joints=" << asset.skeleton.joints.size() << " clips=" << asset.clips.size()
              << " compressedBytes=" << packedBytes << " maxPaletteComponentError=" << worst
              << " clip=" << worstClip << " joint=" << asset.skeleton.joints[worstJoint].name
              << " component=" << worstComponent << " ratio=" << worstRatio << '\n';
    return worst <= 0.01F;
}
} // namespace

int main(int argc, char** argv) {
    if (!runContract() || !checkPoseJobs() || !checkIk() || !checkRotationAndScaleLimits()) {
        std::cerr << "Compressed animation sampling contract failed\n";
        return 1;
    }
    return argc == 1 || (argc == 2 && checkAsset(argv[1])) ? 0 : 1;
}
