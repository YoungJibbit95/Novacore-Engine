#pragma once
#include "document/WalkRoute.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace novacore::editor::route {
namespace probe_detail {

inline bool finitePoint(Vec3 p) {
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);
}

// Keep the full vertical stack. The KCC chooses the reachable support, including
// the underside of an upper storey when testing whether the player can stand.
inline physics::PhysicsWorld corridor(const std::vector<Obstacle>& obstacles,Vec3 a,Vec3 b,float radius) {
    physics::PhysicsWorld world;
    world.setImplicitBoundaryCollision(false);
    const float pad=radius+physics::CharacterSweepQuery{}.skinWidth;
    for (const auto& o:obstacles) {
        const float reach=o.yawDegrees==0.F?0.F:std::hypot(o.half.x,o.half.z);
        const float x=std::max(o.half.x,reach)+pad, z=std::max(o.half.z,reach)+pad;
        if (o.center.x+x<std::min(a.x,b.x)||o.center.x-x>std::max(a.x,b.x)||
            o.center.z+z<std::min(a.z,b.z)||o.center.z-z>std::max(a.z,b.z)) continue;
        physics::StaticCollider shape{o.id,o.kind,o.center,o.half};
        shape.yawDegrees=o.yawDegrees;
        world.addStaticCollider(std::move(shape));
    }
    return world;
}

inline std::string penetration(const physics::CharacterResolveResult& result) {
    // The KCC merges repeat contacts on a wall. A narrow gap can replace
    // iteration zero. lastColliderId is the first correction unless the
    // ground snap preceded it. A proximity-only wall is never an obstruction.
    if (!result.depenetrationIterations) return {};
    for (const auto& contact:result.contacts)
        if (contact.penetrationDepth>0.F&&contact.iteration==0) return contact.colliderId;
    for (const auto& contact:result.contacts)
        if (contact.penetrationDepth>0.F&&contact.colliderId==result.lastColliderId) return contact.colliderId;
    return result.wallColliderId;
}

inline std::string obstruction(const physics::CharacterSweepResult& result) {
    if (result.hit) return result.hitColliderId;
    return penetration(result.resolve);
}

inline Sample start(const physics::PhysicsWorld& world,const Profile& profile,Vec3 feet) {
    // A sweep resolves initial overlaps internally and would lose the cause.
    physics::CharacterQuery query{feet,profile.radius,profile.standing,profile.step,profile.snapDown};
    query.maxDepenetrationIterations=1;
    auto contact=world.resolveCharacter(query);
    auto overhead=penetration(contact);
    if (!overhead.empty()) {
        query.height=profile.crouching;
        contact=world.resolveCharacter(query);
        if (auto id=penetration(contact);!id.empty()) return {feet,Kind::Blocked,std::move(id)};
    }
    if (!contact.grounded) return {feet,Kind::Fall,{}};
    if (!overhead.empty()) return {contact.position,Kind::Crouch,std::move(overhead)};
    return {contact.position,contact.stepped?Kind::Step:Kind::Walk,contact.groundColliderId};
}

inline Sample advance(const physics::PhysicsWorld& world,const Profile& profile,Vec3 feet,
                      Vec3 target,std::size_t segment,bool& crouched) {
    physics::CharacterSweepQuery query;
    query.startPosition=feet;
    query.radius=profile.radius;
    query.maxStepHeight=profile.step;
    query.snapDownDistance=profile.snapDown;
    std::string overhead;
    if (crouched) {
        // Test the extra headroom without changing the foot position.
        auto clearance=query;
        clearance.height=profile.crouching;
        clearance.desiredDisplacement.y=profile.standing-profile.crouching;
        clearance.enableStepUp=clearance.enableGroundSnap=false;
        const auto rise=world.sweepCharacter(clearance);
        if (rise.ceilingHit) overhead=rise.hitColliderId;
    }
    query.desiredDisplacement={target.x-feet.x,0.F,target.z-feet.z};
    query.height=overhead.empty()?profile.standing:profile.crouching;
    auto sweep=world.sweepCharacter(query);
    if (overhead.empty()) {
        overhead=obstruction(sweep);
        if (!overhead.empty()) {
            query.height=profile.crouching;
            sweep=world.sweepCharacter(query); // retry from exactly the same feet
        }
    }
    crouched=!overhead.empty();
    const auto& result=sweep.resolve;
    if (auto id=obstruction(sweep);!id.empty()) {
        // The motor may slide along the wall. Mark the first contact on the
        // requested line, never continue along the deflected trajectory.
        const auto stop=feet+query.desiredDisplacement*sweep.firstHitFraction;
        return {stop,Kind::Blocked,std::move(id),segment};
    }
    if (!result.grounded) return {result.position,Kind::Fall,{},segment};
    if (result.stepped||std::abs(result.position.y-feet.y)>.001F)
        return {result.position,Kind::Step,result.groundColliderId,segment};
    if (crouched) return {result.position,Kind::Crouch,std::move(overhead),segment};
    return {result.position,Kind::Walk,result.groundColliderId,segment};
}

} // namespace probe_detail

// This is a supported walk. No jump, mantle, ballistic prediction or
// re-anchoring to the next picked floor after losing contact.
[[nodiscard]] inline Report probe(const Route& route,const Profile& profile,const std::vector<Obstacle>& obstacles) {
    Report report;
    const auto& points=route.points;
    if (points.size()<2||points.size()>maxPoints||!std::ranges::all_of(points,probe_detail::finitePoint)) {
        report.error="Choose at least two valid route points.";
        return report;
    }
    if (!std::isfinite(profile.radius)||!std::isfinite(profile.standing)||!std::isfinite(profile.crouching)||
        !std::isfinite(profile.step)||!std::isfinite(profile.snapDown)||profile.radius<.01F||
        profile.crouching<2.F*profile.radius||profile.standing<profile.crouching||
        profile.step<0.F||profile.step>profile.standing||profile.snapDown<0.F||profile.snapDown>profile.standing) {
        report.error="Invalid walk profile.";
        return report;
    }
    for (const auto& o:obstacles) {
        if (o.id.empty()||!probe_detail::finitePoint(o.center)||!probe_detail::finitePoint(o.half)||
            std::min({o.half.x,o.half.y,o.half.z})<.001F||!std::isfinite(o.yawDegrees)||std::abs(o.yawDegrees)>360.F) {
            report.error="Invalid route collider: "+o.id;
            return report;
        }
    }
    const float stride=std::min(.10F,profile.radius*.25F);
    for (std::size_t i=1;i<points.size();++i) {
        const auto d=points[i]-points[i-1];
        report.distance+=std::hypot(d.x,d.z);
    }
    if (report.distance>stride*32768.F) {
        report.error="Route too long. Check a shorter section.";
        return report;
    }
    bool crouched=false;
    const auto record=[&](Sample sample) {
        if (sample.kind==Kind::Blocked) report.firstBlocker=sample.object;
        const bool accessible=sample.kind!=Kind::Blocked&&sample.kind!=Kind::Fall;
        report.samples.push_back(std::move(sample));
        return accessible;
    };
    for (std::size_t segment=0;segment+1<points.size();++segment) {
        const Vec3 a=points[segment],b=points[segment+1];
        const auto world=probe_detail::corridor(obstacles,a,b,profile.radius);
        if (segment==0) {
            if (!record(probe_detail::start(world,profile,a))) return report;
            crouched=report.samples.back().kind==Kind::Crouch;
        }
        const int steps=std::max(1,static_cast<int>(std::ceil(std::hypot(b.x-a.x,b.z-a.z)/stride)));
        for (int i=1;i<=steps;++i) {
            const auto target=i==steps?b:a+(b-a)*(static_cast<float>(i)/static_cast<float>(steps));
            if (!record(probe_detail::advance(world,profile,report.samples.back().feet,target,segment,crouched)))
                return report;
        }
        // A point on a different storey is a failed destination even if its
        // projection on the current floor is unobstructed.
        const float delta=b.y-report.samples.back().feet.y;
        if (delta>profile.step+.001F||delta<-profile.snapDown-.001F) {
            report.samples.back().kind=Kind::Blocked;
            report.samples.back().object.clear();
            report.error="Cannot reach the selected height at point "+std::to_string(segment+2)+".";
            return report;
        }
    }
    return report;
}
} // namespace novacore::editor::route
