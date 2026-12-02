#include <novacore/animation/CompressedAnimation.hpp>
#include <novacore/assets/GltfAnimationBridge.hpp>
#include <acl/compression/compress.h>
#include <acl/core/ansi_allocator.h>
#include <acl/core/track_writer.h>
#include <acl/decompression/decompress.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace novacore;
using namespace novacore::animation;
constexpr float sampleRate = 30;
constexpr float shellRadius = 0.1F;
constexpr float maxError = 0.001F;
void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct AclClip {
    acl::ansi_allocator allocator;
    acl::compressed_tracks* packed{};
    acl::decompression_context<acl::debug_transform_decompression_settings> context;
    ~AclClip() {
        context.reset();
        if (packed) allocator.deallocate(packed, packed->get_size());
    }
};

struct Writer : acl::track_writer {
    LocalPose& pose;
    explicit Writer(LocalPose& out) : pose(out) {}
    void RTM_SIMD_CALL write_rotation(uint32_t j, rtm::quatf_arg0 q) {
        float v[4]; rtm::quat_store(q, v);
        pose.joints[j].rotation = {v[0], v[1], v[2], v[3]};
    }
    void RTM_SIMD_CALL write_translation(uint32_t j, rtm::vector4f_arg0 x) {
        float v[3]; rtm::vector_store3(x, v);
        pose.joints[j].translation = {v[0], v[1], v[2]};
    }
    void RTM_SIMD_CALL write_scale(uint32_t j, rtm::vector4f_arg0 x) {
        float v[3]; rtm::vector_store3(x, v);
        pose.joints[j].scale = {v[0], v[1], v[2]};
    }
};

AnimationClip resample(const Skeleton& skeleton, const AnimationClip& source, AclClip& aclClip, const std::string& mode) {
    const auto count = static_cast<uint32_t>(skeleton.joints.size());
    const auto intervals = static_cast<uint32_t>(std::max(1.0F, std::round(source.duration * sampleRate)));
    AnimationClip uniform{source.name, float(intervals) / sampleRate, {}};
    acl::track_array_vqvf raw(aclClip.allocator, count);
    for (uint32_t j = 0; j < count; ++j) {
        uniform.tracks.emplace_back(j);
        acl::track_desc_transformf desc;
        desc.output_index = j;
        desc.parent_index = static_cast<uint32_t>(skeleton.joints[j].parent);
        desc.precision = mode == "full" ? 0 : (mode == "tight" ? maxError * 0.005F : maxError * 0.5F);
        desc.shell_distance = shellRadius;
        raw[j] = acl::track_vqvf::make_reserve(desc, aclClip.allocator, intervals + 1, sampleRate);
    }
    LocalPose pose;
    for (uint32_t frame = 0; frame <= intervals; ++frame) {
        const float time = float(frame) / sampleRate;
        require(sampleClip(source, skeleton, source.duration * (float(frame) / float(intervals)), WrapMode::Clamp, pose),
            "Native GLB sampling failed");
        for (uint32_t j = 0; j < count; ++j) {
            const auto& [t, r, s] = pose.joints[j];
            uniform.tracks[j].translation.keys.push_back({time, t});
            uniform.tracks[j].rotation.keys.push_back({time, r});
            uniform.tracks[j].scale.keys.push_back({time, s});
            raw[j][frame] = rtm::vqv_set(rtm::quat_set(r.x, r.y, r.z, r.w),
                rtm::vector_set(t.x, t.y, t.z), rtm::vector_set(s.x, s.y, s.z));
        }
    }
    auto settings = mode == "full" ? acl::compression_settings{} : acl::get_default_compression_settings();
    if (mode == "legacy") settings.rotation_format = acl::rotation_format8::quatf_drop_w_variable;
    if (mode == "no-strip") settings.keyframe_stripping.strip_trivial = false;
    settings.optimize_loops = false;
    acl::output_stats stats;
    auto error = acl::compress_track_list(aclClip.allocator, raw, settings, aclClip.packed, stats);
    require(error.empty(), error.c_str());
    require(aclClip.context.initialize(*aclClip.packed), "ACL decoder rejected compressed tracks");
    return uniform;
}

float errorInModelSpace(const Skeleton& skeleton, const LocalPose& reference, const LocalPose& candidate) {
    GlobalPose a, b;
    require(evaluateGlobalPose(skeleton, reference, a) && evaluateGlobalPose(skeleton, candidate, b),
        "Model space transform failed");
    constexpr std::array<math::Vec3, 4> probes{{{}, {shellRadius, 0, 0}, {0, shellRadius, 0}, {0, 0, shellRadius}}};
    float worst = 0;
    for (size_t j = 0; j < a.joints.size(); ++j) {
        for (auto point : probes) {
            auto delta = transformPoint(a.joints[j], point) - transformPoint(b.joints[j], point);
            const float distance = std::sqrt(delta.lengthSquared());
            require(std::isfinite(distance), "Nonfinite decoder output");
            worst = std::max(worst, distance);
        }
    }
    return worst;
}

template <class Decode>
double timeDecoder(Decode&& decode, const std::vector<float>& times, LocalPose& out, double& checksum) {
    constexpr int cycles = 128;
    const auto start = std::chrono::steady_clock::now();
    for (int c = 0; c < cycles; ++c) {
        for (size_t i = 0; i < times.size(); ++i) {
            decode(times[i]);
            std::atomic_signal_fence(std::memory_order_seq_cst);
            checksum += out.joints[i % out.joints.size()].rotation.w;
        }
    }
    const auto ns = std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count();
    return ns / (cycles * times.size());
}

void compare(const Skeleton& skeleton, const AnimationClip& clip, const std::string& mode) {
    AclClip aclClip;
    const auto uniform = resample(skeleton, clip, aclClip, mode);
    CompressedAnimation ozz;
    AnimationClip ozzSource = uniform;
    // Remove redundant equal keys in the uniform input. Their value at all
    // interpolation times is identical; this avoids charging Ozz for an
    // entire flat channel while ACL encodes the same channel as a constant.
    auto compactConstant = [](auto& keys, auto equal) {
        if (std::all_of(keys.begin() + 1, keys.end(), [&](const auto& k) { return equal(k.value, keys.front().value); }))
            keys.resize(1);
    };
    auto sameVector = [](math::Vec3 a, math::Vec3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; };
    auto sameRotation = [](math::Quat a, math::Quat b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; };
    for (auto& track : ozzSource.tracks) {
        compactConstant(track.translation.keys, sameVector);
        compactConstant(track.scale.keys, sameVector);
        compactConstant(track.rotation.keys, sameRotation);
    }
    require(ozz.cook(skeleton, ozzSource).valid(), "Ozz rejected uniformly sampled tracks");
    CompressedAnimationSampler sampler(ozz);
    LocalPose baseline, fromAcl, fromOzz;
    fromAcl.joints.resize(skeleton.joints.size());
    Writer writer(fromAcl);
    auto decodeAcl = [&](float t) {
        aclClip.context.seek(t, acl::sample_rounding_policy::none);
        aclClip.context.decompress_tracks(writer);
    };
    auto decodeOzz = [&](float t) { require(sampler.sample(t, WrapMode::Clamp, fromOzz), "Ozz sampling failed"); };
    std::vector<float> times;
    const auto quarterFrames = (uniform.tracks.front().rotation.keys.size() - 1) * 4;
    float aclError = 0, ozzError = 0, aclKeyError = 0;
    auto angularDifference = [](math::Quat a, math::Quat b) {
        const double dot = double(a.x) * b.x + double(a.y) * b.y + double(a.z) * b.z + double(a.w) * b.w;
        const double aa = double(a.x)*a.x + double(a.y)*a.y + double(a.z)*a.z + double(a.w)*a.w;
        const double bb = double(b.x)*b.x + double(b.y)*b.y + double(b.z)*b.z + double(b.w)*b.w;
        return 2.0 * std::acos(std::clamp(std::abs(dot) / std::sqrt(aa * bb), 0.0, 1.0)) * 57.29577951308232;
    };
    double aclDegrees = 0, ozzDegrees = 0;
    for (size_t i = 0; i <= quarterFrames; ++i) {
        const float t = std::min(float(i) / (sampleRate * 4), uniform.duration);
        times.push_back(t);
        require(sampleClip(uniform, skeleton, t, WrapMode::Clamp, baseline), "Common reference sampling failed");
        decodeAcl(t); decodeOzz(t);
        for (size_t j = 0; j < skeleton.joints.size(); ++j) {
            aclDegrees = std::max(aclDegrees, angularDifference(baseline.joints[j].rotation, fromAcl.joints[j].rotation));
            ozzDegrees = std::max(ozzDegrees, angularDifference(baseline.joints[j].rotation, fromOzz.joints[j].rotation));
        }
        const auto error = errorInModelSpace(skeleton, baseline, fromAcl);
        aclError = std::max(aclError, error);
        if (i % 4 == 0) aclKeyError = std::max(aclKeyError, error);
        ozzError = std::max(ozzError, errorInModelSpace(skeleton, baseline, fromOzz));
    }
    double sumAcl = 0, sumOzz = 0;
    std::array<double, 9> aclNs{}, ozzNs{};
    for (size_t i = 0; i < aclNs.size(); ++i) {
        auto a = [&] { aclNs[i] = timeDecoder(decodeAcl, times, fromAcl, sumAcl); };
        auto o = [&] { ozzNs[i] = timeDecoder(decodeOzz, times, fromOzz, sumOzz); };
        if (i % 2 == 0) { a(); o(); } else { o(); a(); }
    }
    std::sort(aclNs.begin(), aclNs.end());
    std::sort(ozzNs.begin(), ozzNs.end());
    std::cout << "clip=" << clip.name << " joints=" << skeleton.joints.size()
              << " input_frames=" << uniform.tracks.front().rotation.keys.size() << " checked_poses=" << times.size() << '\n'
              << "ACL mode=" << mode << " bytes=" << aclClip.packed->get_size() << " key_peak_m=" << aclKeyError << " max_local_deg=" << aclDegrees << " peak_m=" << aclError << " ns_per_pose_p50=" << aclNs[4]
              << " min=" << aclNs.front() << " max=" << aclNs.back() << " checksum=" << sumAcl << '\n'
              << "Ozz bytes=" << ozz.runtimeBytes() << " max_local_deg=" << ozzDegrees << " peak_m=" << ozzError << " ns_per_pose_p50=" << ozzNs[4]
              << " min=" << ozzNs.front() << " max=" << ozzNs.back() << " checksum=" << sumOzz << '\n';
    require(aclError <= maxError && ozzError <= maxError, "Codec exceeded shared 1 mm error bound");
}
}

int main(int argc, char** argv) {
    try {
        require(argc == 4, "Usage: acl_ozz_compare <GLB> <clip-index> <variable|tight|legacy|no-strip|full>");
        const std::string mode(argv[3]);
        require(mode == "variable" || mode == "tight" || mode == "legacy" || mode == "no-strip" || mode == "full", "Unknown ACL settings");
        assets::GltfMeshData mesh;
        assets::GltfAnimationAsset input;
        require(assets::loadGltfMeshData(argv[1], mesh).ok() && mesh.animationData &&
            assets::buildGltfAnimationAsset(*mesh.animationData, 0, input).ok(), "GLB skin 0 import failed");
        compare(input.skeleton, input.clips.at(std::stoul(argv[2])), mode);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
