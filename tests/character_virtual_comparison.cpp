#include "novacore/physics/CharacterController.hpp"

#include <Jolt/Jolt.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Character/CharacterVirtual.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/RegisterTypes.h>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <optional>

namespace {
constexpr float tick = 1.0F / 60.0F;
constexpr float radius = 0.42F;
constexpr float height = 1.8F;
constexpr float skin = 0.003F;
using novacore::math::Vec3;
using namespace novacore::physics;

// Only static geometry is queried in this isolated executable. Both solvers see
// identical foot origins, obstacles and per-tick velocity commands.
class StaticLayer final : public JPH::BroadPhaseLayerInterface {
public:
    JPH::uint GetNumBroadPhaseLayers() const override { return 1; }
    JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer) const override {
        return JPH::BroadPhaseLayer(0);
    }
#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
    const char* GetBroadPhaseLayerName(JPH::BroadPhaseLayer) const override { return "Static"; }
#endif
};

struct JoltRuntime {
    JoltRuntime() {
        if (!JPH::VerifyJoltVersionID()) throw std::runtime_error("Jolt ABI mismatch");
        JPH::RegisterDefaultAllocator();
        JPH::Factory::sInstance = new JPH::Factory;
        JPH::RegisterTypes();
    }
    ~JoltRuntime() {
        JPH::UnregisterTypes();
        delete JPH::Factory::sInstance;
        JPH::Factory::sInstance = nullptr;
    }
};

struct Course {
    StaticLayer layers;
    JPH::ObjectVsBroadPhaseLayerFilter broadFilter;
    JPH::ObjectLayerPairFilter pairFilter;
    JPH::PhysicsSystem jolt;
    JPH::TempAllocatorImpl temp{4U * 1024U * 1024U};
    PhysicsWorld native;

    Course() {
        jolt.Init(16, 0, 32, 32, layers, broadFilter, pairFilter);
        native.setImplicitBoundaryCollision(false);
        addBox("floor", SurfaceKind::Floor, {0, -0.5F, 0}, {12, 0.5F, 12});
        addBox("wall", SurfaceKind::Wall, {3, 1, 0}, {0.1F, 1, 8});
    }

    void addBox(const char* id, SurfaceKind kind, Vec3 center, Vec3 half) {
        native.addStaticCollider({id, kind, center, half, true});
        JPH::BodyCreationSettings settings(new JPH::BoxShape({half.x, half.y, half.z}),
            {center.x, center.y, center.z}, JPH::Quat::sIdentity(), JPH::EMotionType::Static, 0);
        auto body = jolt.GetBodyInterface().CreateAndAddBody(settings, JPH::EActivation::DontActivate);
        if (body.IsInvalid()) throw std::runtime_error("Course exceeded static body capacity");
    }
};

bool compare(Course& course, const char* route, float speedX, float speedZ,
             int ticks, Vec3 expected, bool steps = false, std::optional<Vec3> knownJoltEndpoint = {}) {
    JPH::CharacterVirtualSettings settings;
    settings.mShape = new JPH::CapsuleShape(height * 0.5F - radius, radius);
    settings.mShapeOffset = {0, height * 0.5F, 0};
    settings.mCharacterPadding = skin;
    JPH::CharacterVirtual character(&settings, JPH::RVec3::sZero(), JPH::Quat::sIdentity(), &course.jolt);

    CharacterSweepQuery query;
    query.radius = radius;
    query.height = height;
    query.skinWidth = skin;
    query.enableStepUp = steps;
    query.deltaSeconds = tick;
    query.desiredDisplacement = {speedX * tick, -1.0F * tick, speedZ * tick};

    JPH::CharacterVirtual::ExtendedUpdateSettings stepSettings;
    stepSettings.mWalkStairsStepUp = {0, query.maxStepHeight, 0};
    stepSettings.mStickToFloorStepDown = {0, -query.snapDownDistance, 0};
    Vec3 nativePosition{};
    bool nativeGround = false;
    float maxDifference = 0;
    int firstDivergentTick = 0;
    constexpr float tolerance = 0.035F;
    for (int i = 0; i < ticks; ++i) {
        query.startPosition = nativePosition;
        const auto result = course.native.sweepCharacter(query);
        nativePosition = result.resolve.position;
        nativeGround = result.resolve.grounded;
        character.SetLinearVelocity({speedX, -1.0F, speedZ});
        if (steps) {
            character.ExtendedUpdate(tick, course.jolt.GetGravity(), stepSettings, {}, {}, {}, {}, course.temp);
        } else {
            character.Update(tick, course.jolt.GetGravity(), {}, {}, {}, {}, course.temp);
        }
        auto p = character.GetPosition();
        const float delta = std::hypot(float(p.GetX()) - nativePosition.x,
            float(p.GetY()) - nativePosition.y, float(p.GetZ()) - nativePosition.z);
        if (!std::isfinite(delta)) return false;
        maxDifference = std::max(maxDifference, delta);
        if (delta > tolerance && firstDivergentTick == 0) firstDivergentTick = i + 1;
    }
    const auto p = character.GetPosition();
    const bool joltGround = character.GetGroundState() == JPH::CharacterBase::EGroundState::OnGround;
    std::cout << route << " ticks=" << ticks << " native=(" << nativePosition.x << ',' << nativePosition.y
              << ',' << nativePosition.z << ") jolt=(" << p.GetX() << ',' << p.GetY() << ',' << p.GetZ()
              << ") grounded=" << nativeGround << '/' << joltGround << " peak_delta_m=" << maxDifference
              << " first_tick_over_35mm=" << firstDivergentTick << '\n';
    // The curb is a recorded adoption blocker. Detect a change to this
    // specific mismatch so the movement team can rerun and revisit parity.
    const Vec3 joltExpected = knownJoltEndpoint.value_or(expected);
    const bool expectedRoute = knownJoltEndpoint
        ? firstDivergentTick != 0 && maxDifference <= query.maxStepHeight + tolerance
        : firstDivergentTick == 0;
    return expectedRoute && nativeGround && joltGround &&
           std::hypot(nativePosition.x - expected.x, nativePosition.y - expected.y, nativePosition.z - expected.z) <= tolerance &&
           std::hypot(float(p.GetX()) - joltExpected.x, float(p.GetY()) - joltExpected.y, float(p.GetZ()) - joltExpected.z) <= tolerance;
}
}

int main() {
    JoltRuntime runtime;
    Course course;
    bool ok = compare(course, "level floor", 2, 0, 30, {1, 0, 0});
    ok &= compare(course, "wall stop", 6, 0, 60, {2.9F - radius, 0, 0});
    ok &= compare(course, "glancing wall", 6, 2, 60, {2.9F - radius, 0, 2});
    Course stairs;
    stairs.addBox("curb", SurfaceKind::Ledge, {0, 0.16F, 4}, {2, 0.16F, 2});
    ok &= compare(stairs, "0.32 m curb", 0, 4, 60, {0, 0.32F, 4}, true, Vec3{0, 0.32F, 3.865F});
    Course barrier;
    barrier.addBox("barrier", SurfaceKind::Wall, {0, 0.5F, 4}, {2, 0.5F, 2});
    ok &= compare(barrier, "1 m barrier", 0, 4, 60, {0, 0, 2 - radius}, true);
    return ok ? 0 : 1;
}
