#pragma once

#include "novacore/animation/AnimationTypes.hpp"
#include "ozz/base/maths/soa_transform.h"

#include <array>
#include <span>

namespace novacore::animation::ozz_detail {

inline ozz::math::SoaTransform pack(const std::array<Transform, 4>& joints) {
    using namespace ozz::math;
    SimdFloat4 translations[4], rotations[4], scales[4];
    for (std::size_t i = 0; i < joints.size(); ++i) {
        const auto& t = joints[i].translation;
        const auto& r = joints[i].rotation;
        const auto& s = joints[i].scale;
        translations[i] = simd_float4::Load(t.x, t.y, t.z, 0);
        rotations[i] = simd_float4::Load(r.x, r.y, r.z, r.w);
        scales[i] = simd_float4::Load(s.x, s.y, s.z, 0);
    }
    SimdFloat4 t[3], r[4], s[3];
    Transpose4x3(translations, t);
    Transpose4x4(rotations, r);
    Transpose4x3(scales, s);
    return {{t[0], t[1], t[2]}, {r[0], r[1], r[2], r[3]}, {s[0], s[1], s[2]}};
}

inline void unpack(const ozz::math::SoaTransform& group, std::span<Transform> joints) {
    float tx[4], ty[4], tz[4], qx[4], qy[4], qz[4], qw[4], sx[4], sy[4], sz[4];
    using ozz::math::StorePtrU;
    StorePtrU(group.translation.x, tx);
    StorePtrU(group.translation.y, ty);
    StorePtrU(group.translation.z, tz);
    StorePtrU(group.rotation.x, qx);
    StorePtrU(group.rotation.y, qy);
    StorePtrU(group.rotation.z, qz);
    StorePtrU(group.rotation.w, qw);
    StorePtrU(group.scale.x, sx);
    StorePtrU(group.scale.y, sy);
    StorePtrU(group.scale.z, sz);
    for (std::size_t i = 0; i < joints.size(); ++i) {
        joints[i] = {{tx[i], ty[i], tz[i]}, {qx[i], qy[i], qz[i], qw[i]}, {sx[i], sy[i], sz[i]}};
    }
}
} // namespace novacore::animation::ozz_detail
