#include "novacore/physics/AuthoredCollision.hpp"
#include "novacore/physics/RigidBodyWorld.hpp"
#include "novacore/world/WorldDocument.hpp"

#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <string_view>
#include <stdexcept>

using namespace novacore;
using namespace novacore::physics;

namespace {
int failures = 0;
void expect(bool condition, std::string_view what) {
    if (!condition) { ++failures; std::cerr << "FAIL: " << what << '\n'; }
}
bool near(float a, float b) { return std::abs(a-b) < 0.001F; }
bool same(math::Vec3 a, math::Vec3 b) { return near(a.x,b.x) && near(a.y,b.y) && near(a.z,b.z); }

void testAuthoredCompoundAndRuntime() {
    world::WorldObject object{"building","Building",{10,0,4},
        world::WorldMeshInstance{"modular-wall",{0,90,0},{2,1,3}}};
    const std::array proxies{
        AuthoredMeshBoxProxy{"wall",{1,1,0.5F},{0.5F,1,0.25F},SurfaceKind::Wall,true},
        AuthoredMeshBoxProxy{"marker",{-1,1,-1},{0.25F,0.25F,0.25F},SurfaceKind::Trigger,false}
    };
    std::vector<StaticCollider> colliders;
    expect(!buildAuthoredMeshBoxColliders(object,proxies,colliders),"valid explicit compound");
    if (colliders.size()!=2) { expect(false,"both proxies published"); return; }
    expect(colliders[0].id=="building/wall" && colliders[1].id=="building/marker",
        "stable per-instance identities");
    expect(same(colliders[0].center,{11.5F,1,2}) && same(colliders[0].halfExtents,{0.75F,1,1}),
        "local offset, nonuniform scale and quarter-turn produce exact box");
    expect(!colliders[1].blocksMovement && same(colliders[1].center,{7,1,6}),
        "second explicit nonblocking proxy retains its own transform and filtering");
    PhysicsWorld physics;
    physics.setImplicitBoundaryCollision(false);
    for (const auto& collider:colliders) physics.addStaticCollider(collider);
    CharacterSweepQuery query{};
    query.startPosition={8,0,2}; query.desiredDisplacement={6,0,0};
    query.enableStepUp=false; query.enableGroundSnap=false;
    const auto sweep=physics.sweepCharacter(query);
    expect(sweep.hit && sweep.hitColliderId=="building/wall" &&
        sweep.hitNormal.x < -0.99F && sweep.resolve.position.x < 10.35F,
        "actual KCC high-speed sweep stops on exact transformed wall");
    query.startPosition={5,0,6}; query.desiredDisplacement={4,0,0};
    expect(!physics.sweepCharacter(query).hit,"explicit nonblocking proxy does not obstruct KCC");

    if (RigidBodyWorld::backendAvailable()) {
        RigidBodyWorld rigid;
        std::string error;
        if (!rigid.initialize({},error)) { expect(false,error); return; }
        const auto step=rigid.step(physics,1);
        expect(step.stepped && step.staticBodiesCreated==1,"Jolt mirrors same blocking canonical box only");
        const auto hit=rigid.raycast({8,1,2},{6,0,0});
        expect(hit && hit->canonicalCollider && hit->id=="building/wall" &&
            near(hit->position.x,10.75F) && hit->normal.x < -0.99F,
            "Jolt ray hits same transformed wall and outward normal");
        expect(!rigid.raycast({5,1,6},{4,0,0}),"nonblocking proxy is not a hidden rigid collider");
    }

    // Reject unsupported inputs transactionally, never publish an AABB
    // approximation of the requested non-orthogonal shape.
    auto& mesh=std::get<world::WorldMeshInstance>(object.data);
    mesh.rotationDegrees={15,15,0};
    expect(buildAuthoredMeshBoxColliders(object,proxies,colliders).has_value(),"non-orthogonal pitch rejected");
    expect(colliders.size()==2 && same(colliders[0].center,{11.5F,1,2}),"rejection leaves prior output unchanged");
    mesh.rotationDegrees={0,90,0}; mesh.scale.x=-1;
    expect(buildAuthoredMeshBoxColliders(object,proxies,colliders).has_value(),"negative scale rejected");
    mesh.scale.x=2;
    auto duplicate=proxies; duplicate[1].id=duplicate[0].id;
    expect(buildAuthoredMeshBoxColliders(object,duplicate,colliders).has_value(),"duplicate proxy identity rejected");
    auto invalid=proxies; invalid[0].localHalfExtents.x=std::numeric_limits<float>::quiet_NaN();
    expect(buildAuthoredMeshBoxColliders(object,invalid,colliders).has_value(),"nonfinite dimensions rejected");
    mesh.rotationDegrees={90,90,90}; mesh.scale={1,1,1}; object.position={};
    const std::array one{AuthoredMeshBoxProxy{"axis",{1,2,3},{0.25F,0.5F,0.75F}}};
    expect(!buildAuthoredMeshBoxColliders(object,one,colliders) && colliders.size()==1 &&
        same(colliders[0].center,{1,-3,2}) && same(colliders[0].halfExtents,{0.25F,0.75F,0.5F}),
        "combined Z/X/Y quarter-turn order matches renderer convention");
}
void testUprightYawBoxes() {
    constexpr float q=0.7071067811865475F;
    const auto w=[](math::Vec3 p){return math::Vec3{q*(p.x+p.z),p.y,q*(p.z-p.x)};};
    world::WorldObject object{"rotated","Rotated",{0,0,0},
        world::WorldMeshInstance{"wall",{0,45,0},{2,1,1}}};
    const std::array boxes{
        AuthoredMeshBoxProxy{"wall",{0,1,0},{0.05F,1,2},SurfaceKind::WallRun,true},
        AuthoredMeshBoxProxy{"offset",{2,1,0},{0.25F,1,0.25F},SurfaceKind::Wall,true}};
    std::vector<StaticCollider> colliders;
    expect(!buildAuthoredMeshBoxColliders(object,boxes,colliders),"arbitrary upright yaw accepted");
    if (colliders.size()!=2) {expect(false,"compound published");return;}
    expect(near(colliders[0].yawDegrees,45) && same(colliders[0].halfExtents,{0.1F,1,2}) &&
        same(colliders[1].center,w({4,1,0})),"true local half extents and scaled rotated offset");
    PhysicsWorld physics;
    physics.setImplicitBoundaryCollision(false);
    physics.addStaticCollider(colliders[0]);
    CharacterSweepQuery query{};
    query.startPosition=w({-5,0,0});query.desiredDisplacement=w({10,0,0});
    query.enableGroundSnap=false;query.enableStepUp=false;
    const auto hit=physics.sweepCharacter(query);
    expect(hit.hit && hit.hitColliderId=="rotated/wall" && same(hit.hitNormal,w({-1,0,0})) &&
        hit.firstHitFraction>0.44F && hit.firstHitFraction<0.46F,"thin rotated wall catches high-speed sweep");
    query.startPosition=w({-0.75F,0,-1});query.desiredDisplacement=w({0.5F,0,2});
    const auto slide=physics.sweepCharacter(query);
    expect(slide.hit && same(slide.hitNormal,w({-1,0,0})) &&
        slide.appliedDisplacement.x>0.6F,"motion clips against rotated normal and keeps tangent");
    query.startPosition=w({-1.5F,0,-1});query.desiredDisplacement=w({0,0,2});
    expect(!physics.sweepCharacter(query).hit,"empty corner of world AABB does not block");
    CharacterQuery overlap{};overlap.position=w({0,0,0});
    overlap.enableGroundSnap=false;overlap.enableStepUp=false;
    const auto resolved=physics.resolveCharacter(overlap);
    expect(resolved.blocked && resolved.depenetrationIterations>0 &&
        std::abs(resolved.position.x*q-resolved.position.z*q)>0.51F,"initial overlap resolves along oriented face");
    WallProbe wall{};wall.position=w({-0.8F,0,0});
    const auto wallHit=physics.probeWall(wall);
    expect(wallHit.hit && same(wallHit.normal,w({-1,0,0})) &&
        same(wallHit.point,w({-0.1F,0,0})),"wall probe returns actual world-space face");
    PhysicsWorld reversed;
    reversed.setImplicitBoundaryCollision(false);
    auto other=colliders[0];other.id="z-wall";
    physics.addStaticCollider(other);reversed.addStaticCollider(other);reversed.addStaticCollider(colliders[0]);
    query.startPosition=w({-5,0,0});query.desiredDisplacement=w({10,0,0});
    expect(physics.sweepCharacter(query).contactHash==reversed.sweepCharacter(query).contactHash,
        "oriented manifold remains insertion-order independent");

    PhysicsWorld ledgeWorld;ledgeWorld.setImplicitBoundaryCollision(false);
    StaticCollider ledge{"ledge",SurfaceKind::Ledge,{0,0.5F,0},{1,0.5F,1},true};
    ledge.yawDegrees=45;ledgeWorld.addStaticCollider(ledge);
    MantleProbe mantle{};mantle.position=w({-2,0,0});mantle.forward=w({1,0,0});
    const auto m=ledgeWorld.probeMantle(mantle);
    expect(m.hit && same(m.normal,w({-1,0,0})) && near(m.targetPosition.y,1),
        "mantle landing uses actual rotated ledge");
    CharacterSweepQuery fall{};fall.startPosition=w({0,3,0});fall.desiredDisplacement={0,-4,0};
    expect(ledgeWorld.sweepCharacter(fall).resolve.groundColliderId=="ledge","rotated top supports KCC");
    fall.startPosition={1.3F,3,1.3F};
    expect(!ledgeWorld.sweepCharacter(fall).hit,"no support in empty corner of broad box");

    bool rejected=false;
    try { auto ramp=ledge;ramp.kind=SurfaceKind::Ramp;ledgeWorld.addStaticCollider(ramp); }
    catch(const std::invalid_argument&) {rejected=true;}
    expect(rejected,"unsupported rotated ramp explicitly rejected");

    if (RigidBodyWorld::backendAvailable()) {
        PhysicsWorld canonical;canonical.setImplicitBoundaryCollision(false);canonical.addStaticCollider(colliders[0]);
        RigidBodyWorld rigid;std::string error;
        if (!rigid.initialize({},error)) {expect(false,error);return;}
        expect(rigid.step(canonical,1).stepped,"sync rotated canonical box");
        const auto ray=rigid.raycast(w({-5,1,0}),w({10,0,0}));
        expect(ray && ray->canonicalCollider && near(ray->fraction,0.49F) &&
            same(ray->normal,w({-1,0,0})),"Jolt ray matches actual oriented face");
        expect(!rigid.raycast(w({-1.5F,1,-1}),w({0,0,2})),"Jolt also misses broad-phase-only space");
        RigidBodyQueryShape shape;shape.shape=RigidBodyShape::Sphere;shape.radius=0.2F;shape.position={0,1,0};
        const auto overlapHit=rigid.overlapShape(shape,8);
        expect(overlapHit.queried && overlapHit.hits.size()==1,"native overlap sees actual rotated box");
        shape.position=w({-1.5F,1,0});
        const auto miss=rigid.overlapShape(shape,8);
        expect(miss.queried && miss.hits.empty(),"native overlap misses empty broad box");
        canonical.clearStaticColliders();auto changed=colliders[0];changed.yawDegrees=0;canonical.addStaticCollider(changed);
        const auto replaced=rigid.step(canonical,2);
        expect(replaced.stepped && replaced.staticBodiesCreated==1 && replaced.staticBodiesRemoved==1,
            "orientation change replaces canonical shape and wakes near bodies");
    }
}
}
int main() {
    testAuthoredCompoundAndRuntime();
    testUprightYawBoxes();
    if (failures) return 1;
    std::cout << "Authored collision contracts passed (Jolt=" << RigidBodyWorld::backendAvailable() << ")\n";
    return 0;
}
