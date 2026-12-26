#pragma once

#include "workspaces/character/PoseTake.hpp"
#include <array>
#include <optional>

namespace novacore::editor::anchor {
using animation::JointIndex;
using math::Vec3;
inline float dot(Vec3 a,Vec3 b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
inline Vec3 cross(Vec3 a,Vec3 b) {
    return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}

// Invert the complete linear basis. Nonuniform scales, reflections and shear
// from composed parents survive import, even when each local key is TRS.
inline std::optional<Vec3> parentDirection(const animation::Mat4& parent,Vec3 world) {
    const auto x=animation::transformDirection(parent,{1,0,0});
    const auto y=animation::transformDirection(parent,{0,1,0});
    const auto z=animation::transformDirection(parent,{0,0,1});
    const auto yz=cross(y,z);
    const float determinant=dot(x,yz);
    if (!std::isfinite(determinant)||std::abs(determinant)<=
        1e-6F*math::length(x)*math::length(y)*math::length(z)) return {};
    const Vec3 local{dot(world,yz)/determinant,dot(world,cross(z,x))/determinant,
                     dot(world,cross(x,y))/determinant};
    if (!animation::isFinite(local)) return {};
    return local;
}

// A drag is always solved from its press pose. Keep the two nearest movable
// pivots, including the intervening twist bones in FK but never bending them
// instead of the elbow. Fixed helpers stop the chain before it reaches the torso.
struct Move {
    animation::LocalPose start;
    std::array<JointIndex,5> path{};
    std::array<JointIndex,2> keys{};
    std::array<std::size_t,2> pivots{};
    std::array<PoseLimits,2> limits{};
    std::array<math::Quat,2> reference{};
    std::size_t count=0,length=0;
    animation::Mat4 base;
    Vec3 origin;

    [[nodiscard]] std::span<const JointIndex> affected() const { return {keys.data(),count}; }
    static std::optional<Move> plan(const animation::Skeleton& rig,JointIndex point) {
        const auto size=rig.joints.size();
        if (point>=size) return {};
        Move move;
        move.path[move.length++]=point;
        const bool humanoid=humanoidRig(rig);
        auto parent=rig.joints[point].parent;
        if (!humanoid) {
            move.keys[move.count++]=point;
        } else {
            const auto& name=rig.joints[point].name;
            if (poseLimits(name,true).fixed() && !name.starts_with("socket_")) return {};
            while (parent>=0 && move.count<move.keys.size() && move.length<move.path.size()) {
                const auto i=static_cast<JointIndex>(parent);
                if (i>=size) return {};
                const auto& joint=rig.joints[i];
                const auto limit=poseLimits(joint.name,true);
                if (limit.fixed()) break;
                move.path[move.length++]=i;
                parent=joint.parent;
                if (joint.name.ends_with(".001")) continue;
                move.pivots[move.count]=move.length-1;
                move.keys[move.count]=i;
                move.limits[move.count++]=limit;
            }
        }
        if (!move.count) return {};
        return move;
    }

    static std::optional<Move> begin(const animation::Skeleton& rig,JointIndex point,
        const animation::LocalPose& local,const animation::GlobalPose& global,
        const animation::LocalPose& imported,const PoseTake* take) {
        const auto size=rig.joints.size();
        if (point>=size || global.joints.size()!=size || local.joints.size()!=size ||
            imported.joints.size()!=size) return {};
        auto chain=plan(rig,point);
        if (!chain) return {};
        auto& move=*chain;
        move.origin=animation::matrixTranslation(global.joints[point]);
        for (std::size_t k=0;k<move.count;++k) {
            const auto i=move.keys[k];
            move.reference[k]=(take?take->reference(i):imported.joints[i]).rotation;
        }
        const auto parent=rig.joints[move.path[move.length-1]].parent;
        if (parent>=0) {
            if (static_cast<std::size_t>(parent)>=size) return {};
            move.base=global.joints[parent];
        }
        if (!parentDirection(move.base,{1,0,0})) return {};
        move.start=local;
        return chain;
    }

    bool solve(Vec3 delta,animation::LocalPose& pose) const {
        if (!count || !animation::isFinite(delta)) return false;
        pose=start;
        if (delta.lengthSquared()==0) return true;
        if (keys[0]==path[0]) {
            const auto local=parentDirection(base,delta);
            if (!local) return false;
            auto& target=pose.joints[path[0]];
            target.translation=target.translation+*local;
            return animation::isFinite(target);
        }
        std::array<animation::Mat4,5> parents;
        const auto evaluate=[&] {
            auto m=base;
            for (std::size_t i=length;i-->0;) {
                parents[i]=m;
                m=animation::multiply(m,animation::matrixFromTransform(pose.joints[path[i]]));
            }
            return animation::matrixTranslation(m);
        };
        // Bounded cyclic coordinate descent. Clamp each swing to the original
        // sampled pose, then keep it only if model-space error decreases.
        const auto goal=origin+delta;
        auto point=evaluate();
        for (int pass=0;pass<12;++pass) {
            const float before=(goal-point).lengthSquared();
            if (before<1.e-10F) break;
            for (std::size_t k=0;k<count;++k) {
                const auto& parent=parents[pivots[k]];
                auto& local=pose.joints[keys[k]];
                const auto pivot=animation::transformPoint(parent,local.translation);
                auto a=parentDirection(parent,point-pivot),b=parentDirection(parent,goal-pivot);
                if (!a || !b) return false;
                const float la=math::length(*a),lb=math::length(*b);
                if (!(la>1.e-7F && lb>1.e-7F)) continue;
                *a=*a*(1.F/la);
                *b=*b*(1.F/lb);
                const auto axis=cross(*a,*b);
                const float w=1.F+dot(*a,*b);
                if (w<1.e-6F) continue;
                const auto swing=animation::normalize({axis.x,axis.y,axis.z,w});
                const auto old=local.rotation;
                const auto angles=PoseLimits::angles(reference[k],animation::multiply(swing,old));
                local.rotation=limits[k].rotate(reference[k],angles);
                const auto next=evaluate();
                if ((goal-next).lengthSquared()<(goal-point).lengthSquared()) point=next;
                else {
                    local.rotation=old;
                    (void)evaluate();
                }
            }
            if (before-(goal-point).lengthSquared()<1.e-12F) break;
        }
        return animation::isFinite(point);
    }
};
} // namespace novacore::editor::anchor
