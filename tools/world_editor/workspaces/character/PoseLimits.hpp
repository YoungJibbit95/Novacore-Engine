#pragma once

#include "novacore/animation/Skeleton.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <string_view>

namespace novacore::editor {

// Limits apply to the correction over a trusted sampled pose, not to the
// imported rotation itself. In particular a gripping hand can be almost
// opposite its rest orientation. Axis values are signed local half-angle
// tangents expressed in degrees, not a sequence of Euler rotations.
struct PoseLimits {
    bool locked=false;
    math::Vec3 low{},high{};
    bool fixed() const { return locked && high.lengthSquared()==0; }
    math::Vec3 clamp(math::Vec3 a) const {
        return {std::clamp(a.x,low.x,high.x),std::clamp(a.y,low.y,high.y),std::clamp(a.z,low.z,high.z)};
    }
    static constexpr float rad=std::numbers::pi_v<float>/360.F;
    static math::Vec3 angles(math::Quat source,math::Quat value) {
        auto q=animation::multiply(animation::conjugate(source),value);
        const float k=q.w<0?-1.F:1.F;
        return {std::atan2(k*q.x,k*q.w)/rad,std::atan2(k*q.y,k*q.w)/rad,std::atan2(k*q.z,k*q.w)/rad};
    }
    math::Quat rotate(math::Quat source,math::Vec3 a) const {
        a=clamp(a);
        const math::Quat d{std::tan(a.x*rad),std::tan(a.y*rad),std::tan(a.z*rad),1.F};
        return animation::normalize(animation::multiply(source,d));
    }
    bool permits(const animation::Transform& base,const animation::Transform& value) const {
        if (!locked) return true;
        const auto equal=[](math::Vec3 a,math::Vec3 b){return a.x==b.x && a.y==b.y && a.z==b.z;};
        if (!equal(base.translation,value.translation) || !equal(base.scale,value.scale)) return false;
        const auto a=angles(base.rotation,value.rotation);
        // All boxes are inside a 90 degree cone about the same source.
        // SLERP uses positive weights there. Component / w therefore stays
        // between the endpoints, even between frames or for antipodal keys.
        return (a-clamp(a)).lengthSquared()<1.e-6F;
    }
};

inline bool humanoidRig(const animation::Skeleton& rig) {
    return std::ranges::any_of(rig.joints,[](const animation::Joint& joint){
        const std::string_view n=joint.name;
        return n.starts_with("DEF-") || n.starts_with("upper_arm.") || n.starts_with("lower_arm.") ||
               n.starts_with("thigh.") || n.starts_with("hand.") || n.starts_with("mixamorig:") ||
               n=="LeftArm" || n=="RightArm" || n=="spine" || n=="pelvis";
    });
}

inline PoseLimits poseLimits(std::string_view name,bool humanoid) {
    if (!humanoid) return {};
    const auto range=[](float x,float y,float z) { return PoseLimits{true,{-x,-y,-z},{x,y,z}}; };
    if (name.starts_with("DEF-")) name.remove_prefix(4);
    if (name.starts_with("mixamorig:")) name.remove_prefix(10);
    if (name.ends_with(".L.001") || name.ends_with(".R.001")) return range(3,14,3);
    if (name.ends_with(".L") || name.ends_with(".R")) name.remove_suffix(2);
    if (name.starts_with("Left")) name.remove_prefix(4);
    else if (name.starts_with("Right")) name.remove_prefix(5);
    if (name.starts_with("thumb") || name.starts_with("HandThumb")) return range(19,12,16);
    if (name.starts_with("f_") || name.starts_with("index.") || name.starts_with("middle.") ||
        name.starts_with("ring.") || name.starts_with("pinky.") || (name.starts_with("Hand") && name!="Hand"))
        return {true,{-10,-4,-7},{29,4,7}};
    if (name=="hand" || name=="Hand") return range(27,14,18);
    if (name=="upper_arm" || name=="Arm") return range(42,32,38);
    if (name=="forearm" || name=="lower_arm" || name=="ForeArm") return {true,{-17,-24,-6},{48,24,6}};
    if (name=="shoulder" || name=="Shoulder") return range(13,11,15);
    if (name=="thigh" || name=="UpLeg") return range(39,20,23);
    if (name=="shin" || name=="calf" || name=="Leg") return {true,{-52,-6,-5},{7,6,5}};
    if (name=="foot" || name=="Foot") return range(22,9,10);
    if (name=="toe" || name=="ToeBase") return range(14,3,3);
    if (name=="neck" || name=="head" || name=="Neck" || name=="Head" || name=="spine.006")
        return range(19,32,15);
    if (name.starts_with("spine") || name.starts_with("Spine") || name=="chest" ||
        name=="hips" || name=="Hips" || name=="pelvis") return range(11,14,9);
    // Control bones and attachment helpers must follow the deform chain.
    return {true,{}, {}};
}
} // namespace novacore::editor
