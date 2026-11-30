#include "novacore/physics/AuthoredCollision.hpp"
#include "novacore/physics/RigidBodyWorld.hpp"
#include "novacore/world/WorldDocument.hpp"

#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <string_view>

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
    mesh.rotationDegrees.y=15;
    expect(buildAuthoredMeshBoxColliders(object,proxies,colliders).has_value(),"arbitrary yaw rejected");
    expect(colliders.size()==2 && same(colliders[0].center,{11.5F,1,2}),"rejection leaves prior output unchanged");
    mesh.rotationDegrees.y=90; mesh.scale.x=-1;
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
}
int main() {
    testAuthoredCompoundAndRuntime();
    if (failures) return 1;
    std::cout << "Authored collision contracts passed (Jolt=" << RigidBodyWorld::backendAvailable() << ")\n";
    return 0;
}
