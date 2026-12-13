#include "novacore/animation/AnimationRuntime.hpp"
#include "novacore/animation/GripProfile.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <chrono>
#include <fstream>
#include <limits>
#include <string_view>
#include <utility>

namespace {

using namespace novacore;
using namespace novacore::animation;

int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}

void expectNear(float actual, float expected, std::string_view message, float tolerance = 1.0e-4F) {
    expect(std::abs(actual - expected) <= tolerance, message);
}

[[nodiscard]] math::Quat axisAngle(math::Vec3 axis, float radians) {
    const float halfAngle = radians * 0.5F;
    const float sine = std::sin(halfAngle);
    return normalize({axis.x * sine, axis.y * sine, axis.z * sine, std::cos(halfAngle)});
}

[[nodiscard]] Skeleton makeSkeleton() {
    Skeleton skeleton;
    skeleton.name = "runtime_test_rig";
    skeleton.joints = {
        Joint{"root", -1, {}},
        Joint{"spine", 0, Transform{{0.0F, 1.0F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}},
        Joint{"hand", 1, Transform{{1.0F, 0.0F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}},
    };
    skeleton.sockets = {
        Socket{"muzzle", 2U, Transform{{0.0F, 0.0F, 2.0F}, {}, {1.0F, 1.0F, 1.0F}}},
    };
    return skeleton;
}

[[nodiscard]] AnimationClip makeWalkClip() {
    AnimationClip clip;
    clip.name = "walk";
    clip.duration = 2.0F;
    JointTrack root;
    root.joint = 0U;
    root.translation.keys = {
        {0.0F, {0.0F, 0.0F, 0.0F}},
        {2.0F, {0.0F, 0.0F, 4.0F}},
    };
    clip.tracks.push_back(std::move(root));
    return clip;
}

[[nodiscard]] AnimationClip makeStandingClip(float rootZ) {
    AnimationClip clip;
    clip.name = "standing";
    clip.duration = 2.0F;
    JointTrack root;
    root.joint = 0U;
    root.translation.keys = {
        {0.0F, {0.0F, 0.0F, rootZ}},
        {2.0F, {0.0F, 0.0F, rootZ}},
    };
    clip.tracks.push_back(std::move(root));
    return clip;
}

[[nodiscard]] AnimationClip makeHandLayerClip() {
    AnimationClip clip;
    clip.name = "hand_override";
    clip.duration = 1.0F;
    JointTrack hand;
    hand.joint = 2U;
    hand.translation.keys = {
        {0.0F, {1.0F, 0.0F, 0.0F}},
        {1.0F, {3.0F, 0.0F, 0.0F}},
    };
    clip.tracks.push_back(std::move(hand));
    return clip;
}

void testMathAndGlobalHierarchy() {
    const auto quarterTurn = axisAngle({0.0F, 1.0F, 0.0F}, 3.1415926535F * 0.5F);
    const auto rotated = rotate(quarterTurn, {0.0F, 0.0F, 1.0F});
    expectNear(rotated.x, 1.0F, "quaternion rotates forward onto positive X");
    expectNear(rotated.z, 0.0F, "quaternion rotation clears original forward axis");

    const auto halfway = slerp({}, axisAngle({0.0F, 1.0F, 0.0F}, 3.1415926535F), 0.5F);
    const auto halfwayForward = rotate(halfway, {0.0F, 0.0F, 1.0F});
    expectNear(std::abs(halfwayForward.x), 1.0F, "slerp uses spherical quaternion interpolation");

    Skeleton scaled;
    scaled.joints = {
        Joint{"root", -1, Transform{{1.0F, 2.0F, 3.0F}, {}, {2.0F, 3.0F, 4.0F}}},
        Joint{"child", 0, Transform{{1.0F, 1.0F, 1.0F}, {}, {1.0F, 1.0F, 1.0F}}},
    };
    auto pose = makeBindPose(scaled);
    GlobalPose global;
    expect(evaluateGlobalPose(scaled, pose, global), "valid hierarchy evaluates globally");
    const auto childPosition = matrixTranslation(global.joints[1]);
    expectNear(childPosition.x, 3.0F, "parent X scale affects child translation");
    expectNear(childPosition.y, 5.0F, "parent Y scale affects child translation");
    expectNear(childPosition.z, 7.0F, "parent Z scale affects child translation");

    Skeleton unordered;
    unordered.joints = {
        Joint{"child", 1, Transform{{0.0F, 2.0F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}},
        Joint{"root", -1, Transform{{4.0F, 0.0F, 0.0F}, {}, {1.0F, 1.0F, 1.0F}}},
    };
    expect(evaluateGlobalPose(unordered, makeBindPose(unordered), global), "parent may appear after child in storage");
    expectNear(matrixTranslation(global.joints[0]).x, 4.0F, "unordered hierarchy resolves parent transform");
    expectNear(matrixTranslation(global.joints[0]).y, 2.0F, "unordered hierarchy keeps child transform");
}

void testPreparedGlobalPose() {
    Skeleton skeleton;
    skeleton.joints = {
        Joint{"hand", 2, Transform{{1, 2, 3}, {}, {1, 1, 1}}},
        Joint{"other_root", -1, Transform{{-2, 0, 1}, {}, {1, 1, 1}}},
        Joint{"body", 3, Transform{{0, 4, 0}, axisAngle({0, 0, 1}, 0.4F), {1, 2, 1}}},
        Joint{"root", -1, Transform{{4, 0, 0}, {}, {2, 1, 1}}},
    };
    auto local = makeBindPose(skeleton);
    GlobalPoseEvaluator prepared;
    const Skeleton other = skeleton;
    expect(prepared.prepare(skeleton).valid() && prepared.matches(skeleton) && !prepared.matches(other),
           "prepared evaluation is tied to the same immutable rig for trusted call sites");
    GlobalPose checked, cached;
    for (const auto offset : {0.0F, 0.5F, 1.0F}) {
        local.joints[3].translation.z = offset;
        expect(evaluateGlobalPose(skeleton, local, checked) && prepared.evaluate(local, cached),
               "both paths accept unsorted storage, two roots and nonuniform scale");
        for (std::size_t index = 0; index < checked.joints.size(); ++index) {
            expect(cached.joints[index].values == checked.joints[index].values,
                   "topological evaluation preserves exact joint matrices and authored indices");
        }
    }
    const auto* outputStorage = cached.joints.data();
    const auto lastValid = cached.joints[0].values;
    expect(prepared.evaluate(local, cached) && cached.joints.data() == outputStorage,
           "valid prepared evaluation reuses global pose storage");

    auto invalid = local;
    invalid.joints[0].rotation = {0, 0, 0, 0};
    invalid.joints[0].scale.x = 0;
    invalid.joints[2].translation.z = std::numeric_limits<float>::quiet_NaN();
    ValidationResult errors;
    expect(!prepared.evaluate(invalid, cached, &errors) && errors.errorCount() == 3 &&
        errors.issues[0].path == "pose.joints[0].rotation" && errors.issues[1].path == "pose.joints[0].scale" &&
        errors.issues[2].path == "pose.joints[2]", "failed fast validation retains all input diagnostics");
    expect(cached.joints.data() == outputStorage && cached.joints[0].values == lastValid,
           "invalid transforms leave the previous output untouched");
    invalid.joints.pop_back();
    expect(!prepared.evaluate(invalid, cached, &errors) && errors.errorCount() == 1 &&
        errors.issues[0].path == "pose.joints", "prepared evaluation rejects a short pose");

    AnimationRuntime live;
    expect(live.setImmutableSkeleton(skeleton).valid() && live.globalPoseEvaluator() &&
        live.evaluatePose(local, cached) && cached.joints[0].values == lastValid,
        "immutable runtime uses the prepared path for its sampled and corrected poses");
    auto mutableRig = skeleton;
    AnimationRuntime dynamic;
    expect(dynamic.setSkeleton(mutableRig).valid() && !dynamic.globalPoseEvaluator(),
           "ordinary runtime binding keeps validation of mutable hierarchies");
    mutableRig.joints[3].parent = 0;
    expect(!dynamic.evaluatePose(local, cached, &errors) && errors.errorCount() > 0,
           "mutable runtime still detects a cycle introduced after binding");
    expect(!prepared.prepare(mutableRig).valid() && !prepared.matches(skeleton) &&
        !prepared.evaluate(local, cached, &errors) && cached.joints[0].values == lastValid,
        "a failed prepare cannot reuse stale topology or mutate global output");
}

void testSkeletonValidationAndSockets() {
    auto skeleton = makeSkeleton();
    expect(validateSkeleton(skeleton).valid(), "well-formed skeleton validates");
    expect(findJoint(skeleton, "hand") == 2U, "joint lookup returns stable index");
    expect(!findJoint(skeleton, "missing").has_value(), "missing joint lookup is explicit");

    auto pose = makeBindPose(skeleton);
    pose.joints[0].translation = {5.0F, 0.0F, 0.0F};
    GlobalPose global;
    expect(evaluateGlobalPose(skeleton, pose, global), "socket source pose evaluates");
    Mat4 socketTransform;
    expect(evaluateSocket(skeleton, global, "muzzle", socketTransform), "named socket evaluates");
    const auto socketPosition = matrixTranslation(socketTransform);
    expectNear(socketPosition.x, 6.0F, "socket inherits complete joint hierarchy on X");
    expectNear(socketPosition.y, 1.0F, "socket inherits complete joint hierarchy on Y");
    expectNear(socketPosition.z, 2.0F, "socket applies local attachment offset");
    expect(!evaluateSocket(skeleton, global, "missing", socketTransform), "missing socket fails without fallback");
    global.joints[2].at(0, 0) = std::numeric_limits<float>::quiet_NaN();
    expect(!evaluateSocket(skeleton, global, "muzzle", socketTransform),
           "socket evaluation rejects non-finite global transforms");

    auto cyclic = skeleton;
    cyclic.joints[0].parent = 2;
    const auto hasOnlyError = [](const ValidationResult& result, std::string_view path, std::string_view message) {
        return result.issues.size() == 1 && result.issues.front().severity == ValidationSeverity::Error &&
               result.issues.front().path == path && result.issues.front().message == message;
    };
    expect(hasOnlyError(validateSkeleton(cyclic), "joints[0].parent", "hierarchy contains a cycle"),
           "cycle is reported once at the first starting joint that reaches it");

    auto invalidParent = skeleton;
    for (const auto index : {99, -2}) {
        invalidParent.joints[1].parent = index;
        expect(hasOnlyError(validateSkeleton(invalidParent), "joints[1].parent", "parent index is outside the skeleton"),
               "out-of-range parent is rejected without walking to it");
    }

    SkeletonValidationLimits limits;
    limits.maxHierarchyDepth = 3;
    expect(validateSkeleton(skeleton, limits).valid(), "ancestors shared by several walks fit the exact depth limit");
    limits.maxHierarchyDepth = 2;
    for (const auto* tooDeep : {&skeleton, &cyclic}) {
        expect(hasOnlyError(validateSkeleton(*tooDeep, limits), "joints", "hierarchy exceeds the configured maximum depth"),
               "depth diagnostic still takes precedence when a walk reaches the limit before revisiting a joint");
    }

    auto duplicateNames = skeleton;
    duplicateNames.joints[2].name = "spine";
    duplicateNames.sockets.push_back(duplicateNames.sockets.front());
    expect(validateSkeleton(duplicateNames).errorCount() >= 2U, "duplicate joint and socket names are rejected");

    auto invalidTransforms = skeleton;
    invalidTransforms.joints[0].bindLocal.rotation = {0.0F, 0.0F, 0.0F, 0.0F};
    invalidTransforms.sockets[0].local.scale.y = 0.0F;
    expect(validateSkeleton(invalidTransforms).errorCount() >= 2U, "zero quaternion and zero scale are rejected");

    LocalPose shortPose;
    shortPose.joints.resize(1U);
    expect(!validatePose(skeleton, shortPose).valid(), "pose count mismatch is rejected");
}

void testClipValidationAndSampling() {
    const auto skeleton = makeSkeleton();
    auto walk = makeWalkClip();
    expect(validateClip(walk, skeleton).valid(), "valid sparse clip validates");

    LocalPose pose;
    expect(sampleClip(walk, skeleton, 0.5F, WrapMode::Clamp, pose), "clamped clip samples");
    expectNear(pose.joints[0].translation.z, 1.0F, "Vec3 channel interpolates linearly");
    expectNear(pose.joints[1].translation.y, 1.0F, "missing channel preserves bind pose");

    expect(sampleClip(walk, skeleton, 2.5F, WrapMode::Loop, pose), "looped clip samples");
    expectNear(pose.joints[0].translation.z, 1.0F, "loop sampling wraps by clip duration");
    expect(sampleClip(walk, skeleton, -0.5F, WrapMode::Loop, pose), "negative loop time samples");
    expectNear(pose.joints[0].translation.z, 3.0F, "negative time wraps to positive phase");
    expect(sampleClip(walk, skeleton, 9.0F, WrapMode::Clamp, pose), "late clamp time samples");
    expectNear(pose.joints[0].translation.z, 4.0F, "clamp sampling holds final key");

    Vec3Track step;
    step.interpolation = InterpolationMode::Step;
    step.keys = {{0.0F, {2.0F, 0.0F, 0.0F}}, {1.0F, {8.0F, 0.0F, 0.0F}}};
    expectNear(sampleVec3Track(step, 0.75F, {}).x, 2.0F, "step channel holds the previous key");

    AnimationClip turn;
    turn.name = "turn";
    turn.duration = 1.0F;
    JointTrack rootTurn;
    rootTurn.joint = 0U;
    rootTurn.rotation.keys = {
        {0.0F, {}},
        {1.0F, axisAngle({0.0F, 1.0F, 0.0F}, 3.1415926535F)},
    };
    turn.tracks.push_back(rootTurn);
    expect(sampleClip(turn, skeleton, 0.5F, WrapMode::Clamp, pose), "quaternion clip samples");
    const auto forward = rotate(pose.joints[0].rotation, {0.0F, 0.0F, 1.0F});
    expectNear(std::abs(forward.x), 1.0F, "quaternion channel uses shortest-path slerp");

    auto malformed = walk;
    malformed.duration = 1.0F;
    malformed.tracks.front().translation.keys = {
        {0.75F, {}},
        {0.25F, {}},
    };
    malformed.tracks.push_back(malformed.tracks.front());
    expect(validateClip(malformed, skeleton).errorCount() >= 2U,
           "unsorted keys and duplicate joint tracks are rejected");

    malformed = walk;
    malformed.tracks.front().rotation.keys = {{0.0F, {0.0F, 0.0F, 0.0F, 0.0F}}};
    expect(!validateClip(malformed, skeleton).valid(), "zero-length quaternion key is rejected");
    ValidationResult validation;
    expect(!sampleClip(malformed, skeleton, 0.0F, WrapMode::Clamp, pose, &validation), "invalid clip refuses sampling");
    expect(!validation.valid(), "failed sampling returns detailed validation");
}

void testClipKeyDiagnostics() {
    const auto skeleton = makeSkeleton();
    AnimationClip clip;
    clip.name = "key_diagnostics";
    clip.duration = 1.0F;
    auto& track = clip.tracks.emplace_back();
    track.joint = 0;
    const float nan = std::numeric_limits<float>::quiet_NaN();
    track.translation.keys = {{0, {}}, {2, {nan, 0, 0}}, {2, {}}, {nan, {}}};
    track.rotation.keys = {{0, {0, 0, 0, 0}}, {1, {0, 0, 0, 2}}};
    track.scale.keys = {{0, {1, 0, 1}}};

    const auto result = validateClip(clip, skeleton);
    const std::array expected{
        ValidationIssue{ValidationSeverity::Error, "tracks[0].translation.keys[1].time", "key time must be inside the clip duration"},
        ValidationIssue{ValidationSeverity::Error, "tracks[0].translation.keys[2].time", "key time must be inside the clip duration"},
        ValidationIssue{ValidationSeverity::Error, "tracks[0].translation.keys[2].time", "key times must be strictly increasing"},
        ValidationIssue{ValidationSeverity::Error, "tracks[0].translation.keys[3].time", "key time must be finite"},
        ValidationIssue{ValidationSeverity::Error, "tracks[0].translation.keys[1].value", "key value must be finite"},
        ValidationIssue{ValidationSeverity::Error, "tracks[0].rotation.keys[0].value", "quaternion key has zero length"},
        ValidationIssue{ValidationSeverity::Warning, "tracks[0].rotation.keys[1].value", "quaternion key will be normalized while sampling"},
        ValidationIssue{ValidationSeverity::Error, "tracks[0].scale.keys[0].value", "scale key components must be non-zero"},
    };
    expect(result.errorCount() == 7 && result.issues.size() == expected.size(),
           "clip validation emits every key error and normalization warning");
    for (std::size_t i = 0; i < std::min(result.issues.size(), expected.size()); ++i) {
        const auto& issue = result.issues[i];
        expect(issue.severity == expected[i].severity && issue.path == expected[i].path && issue.message == expected[i].message,
               "clip key diagnostics preserve the error path, severity, message and order");
    }
}

void testPoseBlendingAndMasks() {
    const auto skeleton = makeSkeleton();
    auto base = makeBindPose(skeleton);
    auto overlay = base;
    overlay.joints[0].translation = {10.0F, 0.0F, 0.0F};
    overlay.joints[1].translation = {0.0F, 5.0F, 0.0F};
    overlay.joints[2].translation = {5.0F, 0.0F, 0.0F};

    const auto handMask = makeDescendantMask(skeleton, 2U);
    expect(validateLayerMask(handMask, skeleton).valid(), "generated descendant mask validates");
    expectNear(handMask.weight(0U), 0.0F, "descendant mask excludes ancestors");
    expectNear(handMask.weight(2U), 1.0F, "descendant mask includes selected root");

    LocalPose blended;
    expect(blendPoses(base, overlay, 0.5F, blended, &handMask), "masked pose blend succeeds");
    expectNear(blended.joints[0].translation.x, 0.0F, "masked blend preserves excluded root");
    expectNear(blended.joints[1].translation.y, 1.0F, "masked blend preserves excluded spine");
    expectNear(blended.joints[2].translation.x, 3.0F, "masked blend weights included hand");

    LayerMask malformed{{0.0F, 1.0F}};
    expect(!validateLayerMask(malformed, skeleton).valid(), "wrong-sized layer mask is rejected");
    expect(!blendPoses(base, overlay, 1.0F, blended, &malformed), "wrong-sized mask cannot blend poses");

    LayerMask nonFinite{{0.0F, 1.0F, std::numeric_limits<float>::quiet_NaN()}};
    expect(!validateLayerMask(nonFinite, skeleton).valid(), "non-finite layer weight is rejected");
    expect(!blendPoses(base, overlay, 1.0F, blended, &nonFinite), "non-finite layer weight cannot reach blending math");

    auto invalidPose = overlay;
    invalidPose.joints[2].rotation = {0.0F, 0.0F, 0.0F, 0.0F};
    expect(!blendPoses(base, invalidPose, 0.5F, blended), "pose blending rejects zero-length quaternions");
}

void testRootMotion() {
    const auto skeleton = makeSkeleton();
    const auto walk = makeWalkClip();

    const auto simple = extractRootMotionDelta(walk, skeleton, 0U, 0.25F, 0.75F, WrapMode::Clamp);
    expectNear(simple.translation.z, 1.0F, "root motion extracts in-range translation delta");

    const auto loop = extractRootMotionDelta(walk, skeleton, 0U, 1.5F, 2.5F, WrapMode::Loop);
    expectNear(loop.translation.z, 2.0F, "root motion remains continuous over loop boundary");

    const auto multiLoop = extractRootMotionDelta(walk, skeleton, 0U, 0.5F, 4.5F, WrapMode::Loop);
    expectNear(multiLoop.translation.z, 8.0F, "root motion accumulates multiple complete loops");

    const auto reverse = extractRootMotionDelta(walk, skeleton, 0U, 2.5F, 1.5F, WrapMode::Loop);
    expectNear(reverse.translation.z, -2.0F, "root motion supports reverse playback");

    const auto clamped = extractRootMotionDelta(walk, skeleton, 0U, 1.5F, 5.0F, WrapMode::Clamp);
    expectNear(clamped.translation.z, 1.0F, "clamped root motion stops at clip end");

    const auto invalid = extractRootMotionDelta(walk, skeleton, 99U, 0.0F, 1.0F, WrapMode::Loop);
    expectNear(invalid.translation.lengthSquared(), 0.0F, "invalid root joint produces identity delta");

    auto malformed = walk;
    malformed.tracks.front().translation.keys[1].time = -1.0F;
    const auto malformedDelta = extractRootMotionDelta(malformed, skeleton, 0U, 0.0F, 1.0F, WrapMode::Loop);
    expectNear(malformedDelta.translation.lengthSquared(), 0.0F, "invalid root-motion clip produces identity delta");

    AnimationClip turning;
    turning.name = "turning_root_motion";
    turning.duration = 2.0F;
    JointTrack turningRoot{0U};
    turningRoot.translation.keys = {
        {0.0F, {0.0F, 0.0F, 0.0F}},
        {2.0F, {0.0F, 0.0F, 2.0F}},
    };
    turningRoot.rotation.keys = {
        {0.0F, {}},
        {2.0F, axisAngle({0.0F, 1.0F, 0.0F}, 3.1415926535F * 0.5F)},
    };
    turning.tracks.push_back(std::move(turningRoot));
    const auto twoTurningCycles = extractRootMotionDelta(turning, skeleton, 0U, 0.0F, 4.0F, WrapMode::Loop);
    expectNear(twoTurningCycles.translation.x, 2.0F, "root motion composes translation through cycle rotation");
    expectNear(twoTurningCycles.translation.z, 2.0F, "root motion preserves first cycle displacement");
    const auto turnedForward = rotate(twoTurningCycles.rotation, {0.0F, 0.0F, 1.0F});
    expectNear(turnedForward.z, -1.0F, "root motion accumulates rotational cycles");
}

void testAnimationRuntime() {
    const auto skeleton = makeSkeleton();
    const auto walk = makeWalkClip();
    const auto standing = makeStandingClip(10.0F);
    const auto handLayer = makeHandLayerClip();

    AnimationRuntime runtime;
    expect(runtime.setSkeleton(skeleton).valid(), "runtime accepts valid skeleton");
    expect(runtime.play(walk).valid(), "runtime starts validated base clip");
    expect(runtime.update(0.5F), "runtime advances base clip");
    expectNear(runtime.localPose().joints[0].translation.z, 1.0F, "runtime publishes sampled local pose");
    expectNear(runtime.rootMotionDelta().translation.z, 1.0F, "runtime publishes root motion delta");

    expect(runtime.crossFade(standing, 1.0F).valid(), "runtime starts crossfade");
    expect(runtime.transitioning(), "runtime reports active transition");
    expect(runtime.update(0.5F), "runtime advances crossfade");
    expectNear(runtime.localPose().joints[0].translation.z, 6.0F, "crossfade blends source and target poses");
    expect(!runtime.crossFade(walk, 1.0F).valid(), "runtime rejects overlapping crossfade requests");
    expect(runtime.update(0.5F), "runtime completes crossfade");
    expect(!runtime.transitioning(), "completed crossfade promotes target playback");
    expectNear(runtime.localPose().joints[0].translation.z, 10.0F, "completed crossfade reaches target pose");

    AnimationLayerDesc layer;
    layer.clip = &handLayer;
    layer.mask = makeDescendantMask(skeleton, 2U);
    layer.time = 1.0F;
    layer.playbackRate = 0.0F;
    layer.weight = 1.0F;
    layer.wrapMode = WrapMode::Clamp;
    expect(runtime.setLayer(0U, layer).valid(), "runtime installs validated masked layer");
    expectNear(runtime.localPose().joints[2].translation.x, 3.0F, "runtime layer overrides included hand");
    expectNear(runtime.localPose().joints[1].translation.y, 1.0F, "runtime layer preserves excluded spine");

    Mat4 socket;
    expect(runtime.socketTransform("muzzle", socket), "runtime evaluates socket from layered global pose");
    const auto socketPosition = matrixTranslation(socket);
    expectNear(socketPosition.x, 3.0F, "runtime socket inherits layered hand translation");
    expectNear(socketPosition.y, 1.0F, "runtime socket inherits spine translation");
    expectNear(socketPosition.z, 12.0F, "runtime socket inherits base root and local socket offset");

    expect(!runtime.update(-0.1F), "runtime rejects negative frame delta");
    expect(!runtime.lastError().empty(), "runtime exposes operation failure diagnostics");
    expect(!runtime.setRootMotionJoint(99U).valid(), "runtime rejects invalid root motion joint");
    expect(runtime.setRootMotionJoint(std::nullopt).valid(), "runtime can explicitly disable root motion");
    runtime.clearLayers();
    expectNear(runtime.localPose().joints[2].translation.x, 1.0F, "clearing layers restores base pose");
}

void testFailedUpdatePreservesPlaybackAndPose() {
    const auto skeleton = makeSkeleton();
    auto clip = makeWalkClip();
    clip.tracks[0].scale.keys = {
        {0.0F, {1.0F, 1.0F, 1.0F}},
        {2.0F, {-1.0F, 1.0F, 1.0F}},
    };
    AnimationRuntime runtime;
    expect(runtime.setImmutableSkeleton(skeleton).valid(), "bind update rollback fixture");
    const auto bindRevision = runtime.poseRevision();
    expect(bindRevision != 0U && runtime.lastEvaluationStatus() == PoseEvaluationStatus::Committed,
           "bind pose has a publication revision");
    expect(runtime.play(clip, WrapMode::Clamp).valid(), "play accepts valid scale endpoints");
    expect(runtime.update(0.5F), "publish a valid sample before singular scale");
    const auto published = runtime.poseRevision();
    expect(published == bindRevision + 2U, "play and update each publish one pose");

    expect(!runtime.update(0.5F), "reject interpolated zero scale");
    expect(runtime.poseRevision() == published && runtime.lastEvaluationStatus() == PoseEvaluationStatus::InvalidPose,
           "failed sample reports invalid pose without advancing revision");
    expectNear(runtime.localPose().joints[0].translation.z, 1.0F, "failed update retains local pose");
    expectNear(matrixTranslation(runtime.globalPose().joints[0]).z, 1.0F, "failed update retains global pose");
    expectNear(runtime.rootMotionDelta().translation.z, 1.0F, "failed update retains prior root motion");
    expect(runtime.update(0.25F), "a valid sample commits after rejected update");
    expect(runtime.poseRevision() == published + 1U &&
               runtime.lastEvaluationStatus() == PoseEvaluationStatus::Committed && runtime.lastError().empty(),
           "successful recovery advances revision once and clears diagnostics");
    expectNear(runtime.localPose().joints[0].translation.z, 1.5F, "recovery advances from committed playback time");
    expectNear(runtime.rootMotionDelta().translation.z, 0.5F, "recovery publishes its own root motion");
}

void testLayerReplacementRollback() {
    const auto skeleton = makeSkeleton();
    const auto base = makeWalkClip();
    const auto layerClip = makeHandLayerClip();
    auto badLayerClip = makeHandLayerClip();
    badLayerClip.tracks[0].scale.keys = {{0.0F, {-1.0F, 1.0F, 1.0F}}};

    AnimationRuntime runtime;
    expect(runtime.setImmutableSkeleton(skeleton).valid(), "bind layer rollback fixture");
    expect(runtime.play(base).valid(), "start layer rollback base clip");
    AnimationLayerDesc layer{&layerClip, makeDescendantMask(skeleton, 2U), 0.5F, 1.0F, 1.0F, WrapMode::Clamp};
    expect(runtime.setLayer(0U, layer).valid(), "install a valid hand layer");
    const auto published = runtime.poseRevision();

    layer.clip = &badLayerClip;
    layer.weight = 0.5F;
    expect(!runtime.setLayer(0U, layer).valid(), "reject layer replacement that produces zero scale");
    expect(runtime.poseRevision() == published && runtime.lastEvaluationStatus() == PoseEvaluationStatus::InvalidPose,
           "failed layer replacement retains the pose revision");
    expectNear(matrixTranslation(runtime.globalPose().joints[2]).x, 2.0F, "failed layer retains hand position");
    expect(runtime.update(0.25F), "failed replacement leaves the previous layer playable");
    expectNear(matrixTranslation(runtime.globalPose().joints[2]).x, 2.5F, "the previous layer advances normally");
}

void testGlobalOverflowDuringLayerRemoval() {
    auto skeleton = makeSkeleton();
    skeleton.joints[1].bindLocal.scale.x = 2.0F;
    auto base = makeWalkClip();
    base.tracks[0].scale.keys = {{0.0F, {std::numeric_limits<float>::max() * 0.75F, 1.0F, 1.0F}}};
    const auto layerClip = makeStandingClip(0.0F);
    const AnimationLayerDesc layer{&layerClip, {{1.0F, 0.0F, 0.0F}}, 0.0F, 1.0F, 0.5F, WrapMode::Clamp};

    for (const bool prepared : {false, true}) {
        AnimationRuntime runtime;
        expect((prepared ? runtime.setImmutableSkeleton(skeleton) : runtime.setSkeleton(skeleton)).valid(),
               "bind matrix overflow fixture");
        expect(runtime.setLayer(0U, layer).valid(), "stage a layer that keeps the global scale finite");
        expect(runtime.play(base).valid(), "publish finite layered matrices");
        const auto published = runtime.poseRevision();
        const auto scale = runtime.globalPose().joints[1].at(0U, 0U);
        expect(std::isfinite(scale), "fixture starts with a finite global matrix");

        runtime.clearLayer(0U);
        expect(runtime.poseRevision() == published &&
                   runtime.lastEvaluationStatus() == PoseEvaluationStatus::NumericOverflow && !runtime.lastError().empty(),
               "expose layer removal overflow through the void facade");
        expect(runtime.globalPose().joints[1].at(0U, 0U) == scale, "failed removal preserves the global matrix");
        runtime.clearLayers();
        expect(runtime.poseRevision() == published &&
                   runtime.lastEvaluationStatus() == PoseEvaluationStatus::NumericOverflow && !runtime.lastError().empty(),
               "expose clear-all overflow through the void facade");
        expect(runtime.update(0.25F), "failed removals retain the previously active layer");
        expect(runtime.globalPose().joints[1].at(0U, 0U) == scale, "the preserved layer still keeps scale finite");
    }
}

void testPlaybackTimeOverflow() {
    const auto skeleton = makeSkeleton();
    const auto clip = makeWalkClip();
    const auto hugeRate = std::numeric_limits<float>::max();
    AnimationRuntime runtime;
    expect(runtime.setImmutableSkeleton(skeleton).valid(), "bind time overflow fixture");
    expect(runtime.play(clip, WrapMode::Clamp, 0.5F, hugeRate).valid(), "accept a finite playback rate");
    expect(!runtime.update(2.0F), "reject time overflow before sampling");
    expect(runtime.lastEvaluationStatus() == PoseEvaluationStatus::NumericOverflow,
           "time overflow reports numeric failure");
    expect(runtime.update(0.0F), "evaluation recovers from rejected time arithmetic");
    expectNear(runtime.localPose().joints[0].translation.z, 1.0F, "time overflow leaves the committed start time intact");
}

void testFailedBindAndPlayKeepTheActiveTransition() {
    const auto skeleton = makeSkeleton();
    const auto walk = makeWalkClip();
    const auto standing = makeStandingClip(10.0F);
    auto invalidBind = skeleton;
    invalidBind.joints[0].bindLocal.scale.x = std::numeric_limits<float>::max();
    invalidBind.joints[1].bindLocal.scale.x = 2.0F;
    auto singular = makeStandingClip(5.0F);
    singular.tracks[0].scale.keys = {
        {0.0F, {1.0F, 1.0F, 1.0F}},
        {2.0F, {-1.0F, 1.0F, 1.0F}},
    };

    AnimationRuntime runtime;
    expect(runtime.setImmutableSkeleton(skeleton).valid(), "bind transition fixture");
    expect(runtime.play(walk).valid(), "play source clip");
    const auto published = runtime.poseRevision();
    expect(!runtime.crossFade(singular, 1.0F, WrapMode::Clamp, 1.0F).valid(),
           "crossfade rejects an invalid initial target sample");
    expect(!runtime.transitioning() && runtime.poseRevision() == published,
           "failed crossfade leaves the existing playback and pose intact");
    expect(runtime.crossFade(standing, 1.0F).valid(), "crossfade to a valid target after rejection");
    expect(runtime.update(0.5F), "publish the transition halfway pose");
    const auto blendRevision = runtime.poseRevision();

    expect(!runtime.play(singular, WrapMode::Clamp, 1.0F).valid(), "reject failed play during transition");
    expect(!runtime.setImmutableSkeleton(invalidBind).valid(), "reject bind pose with matrix overflow");
    expect(runtime.transitioning() && runtime.poseRevision() == blendRevision,
           "failed play and rebind preserve the in-progress transition");
    expect(runtime.update(0.5F) && !runtime.transitioning(), "previous transition completes after failed requests");
    expectNear(matrixTranslation(runtime.globalPose().joints[0]).z, 10.0F, "correct target pose is published");
}

void testRootMotionOverflow() {
    const auto skeleton = makeSkeleton();
    auto clip = makeWalkClip();
    clip.tracks[0].translation.keys[1].value.z = std::numeric_limits<float>::max() * 0.5F;
    AnimationRuntime runtime;
    expect(runtime.setImmutableSkeleton(skeleton).valid(), "bind root motion overflow fixture");
    expect(runtime.play(clip).valid(), "accept clip with large finite root travel");
    const auto published = runtime.poseRevision();
    expect(!runtime.update(8.0F), "reject root motion overflow even when wrapped pose is valid");
    expect(runtime.poseRevision() == published && runtime.lastEvaluationStatus() == PoseEvaluationStatus::NumericOverflow,
           "root motion overflow preserves the current publication");
    expect(runtime.update(0.5F), "small subsequent delta produces finite root motion");
    expect(runtime.poseRevision() == published + 1U &&
               std::isfinite(runtime.rootMotionDelta().translation.z) &&
               runtime.rootMotionDelta().translation.z == clip.tracks[0].translation.keys[1].value.z * 0.25F,
           "failed large delta does not affect a subsequent small delta");
}

void testQuaternionOverflowRejectsTheRequest() {
    const auto skeleton = makeSkeleton();
    const auto valid = makeWalkClip();
    const auto largest = std::numeric_limits<float>::max();
    auto invalidClip = makeWalkClip();
    invalidClip.tracks[0].rotation.keys = {{0.0F, {largest, 0.0F, 0.0F, 1.0F}}};
    auto invalidSkeleton = skeleton;
    invalidSkeleton.joints[0].bindLocal.rotation.x = largest;

    AnimationRuntime runtime;
    expect(runtime.setImmutableSkeleton(skeleton).valid() && runtime.play(valid).valid(), "publish valid input pose");
    const auto published = runtime.poseRevision();
    expect(!runtime.play(invalidClip).valid(), "reject a rotation key whose norm overflows");
    expect(!runtime.setImmutableSkeleton(invalidSkeleton).valid(), "reject a bind rotation whose norm overflows");
    expect(runtime.poseRevision() == published && runtime.lastEvaluationStatus() == PoseEvaluationStatus::InvalidInput,
           "overflowing quaternion input cannot replace the last valid pose");
    expect(runtime.update(0.25F), "valid playback continues after rejecting an overflowing quaternion");
}

void testCorrectedPoseOverflowLeavesItsOutputIntact() {
    auto skeleton = makeSkeleton();
    skeleton.joints[1].bindLocal.scale.x = 2.0F;
    auto corrected = makeBindPose(skeleton);
    corrected.joints[0].scale.x = std::numeric_limits<float>::max();
    for (const bool prepared : {false, true}) {
        AnimationRuntime runtime;
        expect((prepared ? runtime.setImmutableSkeleton(skeleton) : runtime.setSkeleton(skeleton)).valid(),
               "bind externally corrected pose fixture");
        auto output = runtime.globalPose();
        const auto published = runtime.poseRevision();
        ValidationResult validation;
        expect(!runtime.evaluatePose(corrected, output, &validation) && !validation.valid(),
               "reject non-finite global matrices from an externally corrected pose");
        expect(output.joints.size() == skeleton.joints.size() && output.joints[1].at(0U, 0U) == 2.0F,
               "corrected pose overflow leaves the output exactly at its previous scale");
        expect(runtime.poseRevision() == published, "evaluating an external correction never publishes a runtime pose");
        corrected.joints[0].scale.x = 3.0F;
        expect(runtime.evaluatePose(corrected, output, &validation) && validation.valid() &&
                   output.joints[1].at(0U, 0U) == 6.0F,
               "subsequent finite correction replaces output");
        corrected.joints[0].scale.x = std::numeric_limits<float>::max();
    }
}

void testUnrepresentableLoopRangePreservesPlayback() {
    const auto skeleton = makeSkeleton();
    auto clip = makeWalkClip();
    clip.duration = 1.0F;
    clip.tracks[0].translation.keys[1] = {1.0F, {0.0F, 0.0F, 1.0F}};
    AnimationRuntime runtime;
    expect(runtime.setImmutableSkeleton(skeleton).valid() && runtime.play(clip).valid(), "bind long loop fixture");
    const auto published = runtime.poseRevision();
    expect(!runtime.update(2.0e9F), "reject root motion outside the supported loop count");
    expect(runtime.poseRevision() == published && runtime.lastEvaluationStatus() == PoseEvaluationStatus::NumericOverflow,
           "unsupported loops cannot replace the last valid pose with truncated root travel");
    expect(runtime.update(0.25F), "a valid step after the rejected long loop commits");
    expectNear(runtime.rootMotionDelta().translation.z, 0.25F, "root motion after recovery is not saturated");
}

void testGripProfile() {
    const auto temp = std::filesystem::temp_directory_path() /
        ("novacore-grip-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    expect(std::filesystem::create_directory(temp), "create private profile test directory");
    const auto file = temp / "grip.json";
    GripProfile p{"operator","prop","hand","grip","walk", {0,2,0}, {90,90,0}};
    expect(!saveGripProfile(file,p), "write new grip");
    p.weaponAsset = "quoted\"asset";
    expect(!saveGripProfile(file,p), "replace existing grip");
    GripProfile loaded;
    expect(!loadGripProfile(file,loaded) && loaded.weaponAsset == p.weaponAsset && loaded.clip == p.clip,
           "load escaped name and clip");
    const auto anchor = matrixFromTransform({{3,0,0},{},{2,2,2}});
    const auto marker = matrixFromTransform({{0,0,1}});
    const auto pose = gripAttachmentPose(anchor,marker,loaded);
    expect(pose.has_value(),"attach prop to scaled animated hand");
    if (pose) {
        const auto origin = transformPoint(*pose,{0,0,1});
        expectNear(origin.x,3,"grip marker aligns with hand X");
        expectNear(origin.y,2,"hand scale does not multiply authored translation");
        expectNear(origin.z,0,"grip marker aligns with hand Z");
        expectNear(transformDirection(*pose,{0,1,0}).x,1,"rotate local X before Y");
    }
    expect(!gripAttachmentPose(matrixFromTransform({{}, {}, {1,0,1}}), marker, loaded),
           "reject degenerate attachment frame");
    p.translation.x = std::numeric_limits<float>::quiet_NaN();
    expect(saveGripProfile(file,p).has_value(), "reject invalid edits");
    expect(!loadGripProfile(file,loaded) && loaded.translation.y == 2, "previous file survives invalid edit");
    std::ofstream(file) << "{}";
    expect(loadGripProfile(file,loaded).has_value() && loaded.weaponAsset == p.weaponAsset,
           "malformed profile leaves caller state intact");
    std::filesystem::remove(file);
    std::filesystem::remove(temp);
}

} // namespace

int main() {
    testMathAndGlobalHierarchy();
    testGripProfile();
    testPreparedGlobalPose();
    testSkeletonValidationAndSockets();
    testClipValidationAndSampling();
    testClipKeyDiagnostics();
    testPoseBlendingAndMasks();
    testRootMotion();
    testAnimationRuntime();
    testFailedUpdatePreservesPlaybackAndPose();
    testLayerReplacementRollback();
    testGlobalOverflowDuringLayerRemoval();
    testPlaybackTimeOverflow();
    testFailedBindAndPlayKeepTheActiveTransition();
    testRootMotionOverflow();
    testQuaternionOverflowRejectsTheRequest();
    testCorrectedPoseOverflowLeavesItsOutputIntact();
    testUnrepresentableLoopRangePreservesPlayback();

    if (failures != 0) {
        std::cerr << failures << " animation runtime test(s) failed\n";
        return 1;
    }
    std::cout << "NovaCore animation runtime tests passed\n";
    return 0;
}
