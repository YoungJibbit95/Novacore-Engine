#include "novacore/physics/CharacterController.hpp"
#include "novacore/physics/MovementSimulation.hpp"
#include "novacore/physics/PhysicsSystem.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>

namespace {

int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

[[nodiscard]] bool near(float lhs, float rhs, float epsilon = 0.002F) {
    return std::abs(lhs - rhs) <= epsilon;
}

[[nodiscard]] bool hasContact(
    const std::vector<novacore::physics::CharacterContact>& contacts,
    std::string_view colliderId,
    novacore::physics::CharacterContactRole role) {
    return std::any_of(contacts.begin(), contacts.end(), [&](const auto& contact) {
        return contact.colliderId == colliderId && contact.role == role;
    });
}

novacore::physics::PhysicsWorld makeCornerWorld(bool reverseInsertion) {
    using namespace novacore::physics;
    const StaticCollider wallX{
        "corner_x", SurfaceKind::Wall, {2.0F, 1.0F, 0.0F}, {0.10F, 1.0F, 4.0F}, true};
    const StaticCollider wallZ{
        "corner_z", SurfaceKind::Wall, {0.0F, 1.0F, 2.0F}, {4.0F, 1.0F, 0.10F}, true};
    PhysicsWorld world;
    world.setBounds({12.0F, 8.0F, 12.0F});
    if (reverseInsertion) {
        world.addStaticCollider(wallZ);
        world.addStaticCollider(wallX);
    } else {
        world.addStaticCollider(wallX);
        world.addStaticCollider(wallZ);
    }
    return world;
}

void testDeterministicCornerManifold() {
    using namespace novacore::physics;
    CharacterSweepQuery query{};
    query.startPosition = {0.0F, 0.0F, 0.0F};
    query.desiredDisplacement = {4.0F, 0.0F, 4.0F};
    query.radius = 0.42F;
    query.height = 1.80F;
    query.enableGroundSnap = false;
    query.enableStepUp = false;
    query.maxIterations = 6;
    query.deltaSeconds = 1.0F / 60.0F;

    const auto forward = makeCornerWorld(false).sweepCharacter(query);
    const auto reverse = makeCornerWorld(true).sweepCharacter(query);
    expect(forward.hit, "diagonal capsule sweep hits the corner");
    expect(forward.hitColliderId == "corner_x" && reverse.hitColliderId == "corner_x",
        "exact time-of-impact ties use collider ID for the primary hit");
    expect(forward.sweepContacts.size() >= 2U, "corner sweep emits a multi-contact manifold");
    expect(hasContact(forward.sweepContacts, "corner_x", CharacterContactRole::Sweep),
        "corner manifold contains the X wall");
    expect(hasContact(forward.sweepContacts, "corner_z", CharacterContactRole::Sweep),
        "corner manifold contains the Z wall");
    expect(forward.slidePlaneCount >= 2U, "corner sweep tracks both clipping planes");
    expect(forward.stoppedOnCrease, "two perpendicular walls stop displacement on their crease");
    expect(forward.resolve.position.x < 1.50F && forward.resolve.position.z < 1.50F,
        "capsule remains outside both corner walls");
    std::cout << "KCC_TRACE corner " << forward.contactHash << ' ' << forward.resolve.contactHash
              << ' ' << reverse.contactHash << ' ' << reverse.resolve.contactHash << '\n';
    expect(forward.contactHash != 0U, "sweep manifold has a deterministic hash");
    expect(forward.contactHash == reverse.contactHash,
        "contact hash is independent of collider insertion order");
    expect(near(forward.resolve.position.x, reverse.resolve.position.x) &&
        near(forward.resolve.position.z, reverse.resolve.position.z),
        "corner resolution is independent of collider insertion order");
}

void testNearSimultaneousSweepHits() {
    using namespace novacore::physics;
    CharacterSweepQuery query{};
    query.desiredDisplacement = {4.0F, 0.0F, 4.0F};
    query.enableStepUp = false;
    query.enableGroundSnap = false;
    query.maxIterations = 1; // Isolate the first manifold before the next slide.

    // At 4 m per axis the manifold spans 0.4 mm. The third wall is within
    // tolerance of the middle hit in both cases but not always of the first.
    // Reverse alphabetical IDs also exercise near (but unequal) primary hits.
    for (float spacing : {0.0003F, 0.00003F}) {
        const bool includeThird = spacing < 0.0002F;
        const std::array<StaticCollider, 3> walls{{
            {"z_first", SurfaceKind::WallRun, {2.0F, 1.0F, 0.0F}, {0.1F, 1.0F, 4.0F}},
            {"m_middle", SurfaceKind::Wall, {2.0F + spacing, 1.0F, 0.0F}, {0.1F, 1.0F, 4.0F}},
            {"a_last", SurfaceKind::Wall, {0.0F, 1.0F, 2.0F + 2.0F * spacing}, {4.0F, 1.0F, 0.1F}},
        }};
        std::array<int, 3> order{0, 1, 2};
        CharacterSweepResult reference{};
        do {
            PhysicsWorld world;
            for (const int index : order) {
                world.addStaticCollider(walls[index]);
            }
            const auto result = world.sweepCharacter(query);
            expect(result.hitColliderId == "z_first" && result.hitKind == SurfaceKind::WallRun &&
                   near(result.firstHitFraction, (1.9F - (query.radius + query.skinWidth)) / 4.0F, 0.000001F),
                "first impact uses the earliest time even when a later ID sorts first");
            expect(result.sweepContacts.size() == (includeThird ? 3U : 2U) &&
                   hasContact(result.sweepContacts, "z_first", CharacterContactRole::Sweep) &&
                   hasContact(result.sweepContacts, "m_middle", CharacterContactRole::Sweep) &&
                   hasContact(result.sweepContacts, "a_last", CharacterContactRole::Sweep) == includeThird,
                "the first impact alone anchors the contact window");
            expect(result.slidePlaneCount == (includeThird ? 2U : 1U) &&
                   result.stoppedOnCrease == includeThird,
                "a later perpendicular wall cannot prematurely stop the slide");
            if (std::is_sorted(order.begin(), order.end())) {
                reference = result;
            }
            expect(result.contactHash == reference.contactHash &&
                   result.resolve.contactHash == reference.resolve.contactHash &&
                   result.appliedDisplacement.x == reference.appliedDisplacement.x &&
                   result.appliedDisplacement.z == reference.appliedDisplacement.z,
                "permuting near-simultaneous impacts preserves both contact hashes and motion");
        } while (std::next_permutation(order.begin(), order.end()));
    }
}

void testDistinctSweepPlanesOnOneCollider() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setBounds({2.0F, 8.0F, 2.0F});
    CharacterSweepQuery query{};
    query.desiredDisplacement = {4.0F, 0.0F, 4.0F};
    const auto result = world.sweepCharacter(query);
    expect(result.slidePlaneCount == 2U && result.sweepContacts.size() == 2U,
        "the two sides of a world corner produce distinct sweep planes");
    const auto& contacts = result.resolve.contacts;
    const auto hasPlane = [&](float x, float z) {
        return std::any_of(contacts.begin(), contacts.end(), [&](const CharacterContact& contact) {
            return contact.role == CharacterContactRole::Sweep && contact.colliderId == "world_bounds" &&
                   contact.normal.x == x && contact.normal.z == z;
        });
    };
    expect(result.resolve.blockingContactCount == 2U && hasPlane(-1.0F, 0.0F) && hasPlane(0.0F, -1.0F),
        "resolved contacts retain both normals even when collider ID and role match");
}

void traceSweep(std::string_view name, const novacore::physics::CharacterSweepResult& result) {
    std::cout << "KCC_TRACE " << name << ' ' << result.contactHash << ' ' << result.resolve.contactHash
              << ' ' << std::hexfloat << result.resolve.position.x << ' ' << result.resolve.position.y
              << ' ' << result.resolve.position.z << ' ' << result.firstHitFraction << ' '
              << result.stepHeight << std::defaultfloat << ' ' << result.hitColliderId << ' '
              << result.resolve.groundColliderId << ' ' << result.hit << ' ' << result.stepped << '\n';
}

void testColliderRelativeSweptFootprint() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setImplicitBoundaryCollision(false);
    CharacterSweepQuery query;
    query.startPosition = {0, 0.5F, -1};
    query.desiredDisplacement = {0, 0, 0.01F};
    query.enableStepUp = false;
    query.enableGroundSnap = false;
    query.deltaSeconds = 0.10F;

    StaticCollider wall{"moving-wall", SurfaceKind::Wall, {3, 1, 0}, {0.1F, 1, 2}};
    wall.velocity = {-40, 0, 0};
    world.addStaticCollider(wall);
    auto hit = world.sweepCharacter(query);
    traceSweep("approaching-wall", hit);
    expect(hit.hitColliderId == wall.id && hit.hitNormal.x < -0.99F &&
        near(hit.firstHitFraction, (2.9F - query.radius - query.skinWidth) / 4.0F),
        "wall approaching from outside the player's own footprint contacts at relative time of impact");

    world.clearStaticColliders();
    wall.id = "rotated-wall";
    wall.center = {0, 1, 0};
    wall.halfExtents = {0.1F, 1, 3};
    wall.velocity = {};
    wall.yawDegrees = 90;
    world.addStaticCollider(wall);
    query.startPosition = {2.3F, 0.5F, -2};
    query.desiredDisplacement = {0, 0, 4};
    hit = world.sweepCharacter(query);
    traceSweep("rotated-long-edge", hit);
    expect(hit.hitColliderId == wall.id && hit.hitNormal.z < -0.99F &&
        near(hit.firstHitFraction, (1.9F - query.radius - query.skinWidth) / 4.0F),
        "sweep intersects the rotated wall between two clear endpoints near its long end");

    for (const auto kind : {SurfaceKind::Cover, SurfaceKind::Slide}) {
        world.clearStaticColliders();
        StaticCollider platform{"platform", kind, {2.5F, 0.5F, 0}, {1.5F, 0.5F, 2}};
        if (kind == SurfaceKind::Slide) {
            platform.rampDirection = RampDirection::PositiveX;
        }
        world.addStaticCollider(platform);
        query.startPosition = {-1, 3, 0};
        query.desiredDisplacement = {5, -3, 0};
        hit = world.sweepCharacter(query);
        traceSweep(kind == SurfaceKind::Cover ? "over-edge" : "slide-edge", hit);
        expect(hit.hitColliderId == platform.id && hit.hitNormal.y > 0.9F,
            "crossing above the side edge preserves the later top contact");
    }
}

void testRoundedCornerSweep() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setBounds({20.0F, 8.0F, 20.0F});
    world.addStaticCollider(StaticCollider{
        "small_block", SurfaceKind::Wall, {3.0F, 1.0F, 3.0F}, {0.5F, 1.0F, 0.5F}, true});
    CharacterSweepQuery query{};
    query.startPosition = {0.0F, 0.0F, 0.0F};
    query.desiredDisplacement = {8.0F, 0.0F, 8.0F};
    query.radius = 0.50F;
    query.height = 1.80F;
    query.enableGroundSnap = false;
    query.enableStepUp = false;
    const auto sweep = world.sweepCharacter(query);
    traceSweep("rounded", sweep);
    expect(sweep.hit, "high speed capsule sweep catches a rounded AABB corner");
    expect(sweep.hitColliderId == "small_block", "rounded corner sweep reports collider id");
    expect(sweep.hitNormal.x < -0.60F && sweep.hitNormal.z < -0.60F,
        "rounded corner sweep reports a radial corner normal");
    expect(sweep.firstHitFraction > 0.20F && sweep.firstHitFraction < 0.40F,
        "rounded corner sweep reports a stable impact fraction");
}

novacore::physics::PhysicsWorld makeStepWorld(bool addLowCeiling) {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setBounds({8.0F, 5.0F, 8.0F});
    world.addStaticCollider(StaticCollider{
        "step", SurfaceKind::Cover, {0.0F, 0.16F, 1.0F}, {1.0F, 0.16F, 0.40F},
        true, RampDirection::None, 0.32F});
    if (addLowCeiling) {
        world.addStaticCollider(StaticCollider{
            "step_ceiling", SurfaceKind::Wall, {0.0F, 1.62F, 1.0F}, {1.0F, 0.18F, 0.40F}, true});
    }
    return world;
}

void testStepClearanceAndTelemetry() {
    using namespace novacore::physics;
    CharacterSweepQuery query{};
    query.startPosition = {0.0F, 0.0F, 0.0F};
    query.desiredDisplacement = {0.0F, 0.0F, 1.10F};
    query.radius = 0.42F;
    query.height = 1.80F;
    query.maxStepHeight = 0.42F;
    query.enableStepUp = true;
    query.enableGroundSnap = true;
    const auto clearStep = makeStepWorld(false).sweepCharacter(query);
    expect(clearStep.stepped, "clear low obstacle performs a step-up");
    expect(clearStep.resolve.grounded, "step-up ends on walkable support");
    expect(clearStep.resolve.groundColliderId == "step", "step-up records support collider");
    expect(clearStep.stepHeight > 0.30F && clearStep.stepHeight < 0.34F,
        "step-up reports deterministic rise height");

    const auto blockedStep = makeStepWorld(true).sweepCharacter(query);
    traceSweep("clear-step", clearStep);
    traceSweep("blocked-step", blockedStep);
    expect(!blockedStep.stepped, "low ceiling rejects step-up without capsule clearance");
    expect(blockedStep.hit, "rejected step remains a blocking sweep");
    expect(blockedStep.resolve.position.z < clearStep.resolve.position.z - 0.30F,
        "rejected step cannot tunnel beneath low ceiling");
}

void testStepContactIsRelativeToFeet() {
    using namespace novacore::physics;
    for (const float y : {-8.F, 0.F, 12.F}) {
        PhysicsWorld world;
        world.setImplicitBoundaryCollision(false);
        world.addStaticCollider({"deck", SurfaceKind::Floor, {0, y - .5F, 0}, {3, .5F, 3}});
        world.addStaticCollider({"curb", SurfaceKind::Cover, {0, y + .16F, 1}, {1, .16F, .4F}});
        const auto rise = world.resolveCharacter(CharacterQuery{{0, y, 1}});
        expect(rise.stepped && near(rise.stepHeight, .32F) &&
            hasContact(rise.contacts, "curb", CharacterContactRole::Step),
            "a resolved rise is a step even below the origin");
        CharacterSweepQuery query;
        query.startPosition = {0, y, 0};
        query.desiredDisplacement = {0, 0, 1};
        const auto entry = world.sweepCharacter(query);
        expect(entry.stepped && entry.resolve.stepped && near(entry.resolve.stepHeight, .32F) &&
            hasContact(entry.resolve.contacts, "curb", CharacterContactRole::Step),
            "swept rise retains the step role at every elevation");
        query.startPosition = entry.resolve.position;
        query.desiredDisplacement = {.1F, 0, 0};
        const auto across = world.sweepCharacter(query);
        expect(across.endedGrounded && !across.stepped && !across.resolve.stepped &&
            near(across.resolve.stepHeight, 0.F) && hasContact(across.resolve.contacts, "curb", CharacterContactRole::Ground),
            "crossing the top retains support without repeating the step");
        query.startPosition = {0, y + .62F, 1};
        query.desiredDisplacement = {0, -.5F, 0};
        query.enableStepUp = false;
        const auto landed = world.sweepCharacter(query);
        expect(landed.hit && landed.endedGrounded && !landed.resolve.stepped &&
            hasContact(landed.resolve.contacts, "curb", CharacterContactRole::Ground),
            "descending onto cover is a landing, not a step");
    }
}

void testRampSnapDistance() {
    using namespace novacore::physics;
    for (const auto kind : {SurfaceKind::Ramp, SurfaceKind::Slide}) {
        for (const auto direction : {RampDirection::PositiveZ, RampDirection::NegativeZ}) {
            PhysicsWorld world;
            world.setImplicitBoundaryCollision(false);
            world.addStaticCollider({"slope", kind, {0, 0.45F, 0}, {3, 0.45F, 4}, true, direction});
            CharacterSweepQuery query;
            query.enableStepUp = false;
            query.startPosition = {0, 1.59F, 0};
            query.desiredDisplacement = {0, -0.07F, 0};
            const auto flight = world.sweepCharacter(query);
            expect(!flight.endedGrounded && !flight.hit && std::abs(flight.resolve.position.y - 1.52F) < 1.e-5F,
                   "the height of the whole incline cannot pull an airborne capsule down to the local surface");
            query.startPosition.y = .55F;
            query.desiredDisplacement.y = -.2F;
            const auto landing = world.sweepCharacter(query);
            expect(landing.hit && landing.endedGrounded && landing.resolve.groundColliderId == "slope" &&
                   landing.resolve.groundSnapDistance <= query.snapDownDistance,
                   "a downward sweep still lands on the slope it crosses");

            CharacterQuery contact;
            contact.snapDownDistance = .04F;
            contact.position = {0, .491F, 0};
            expect(!world.resolveCharacter(contact).grounded, "a slope respects the configured snap distance");
            contact.position.y = .489F;
            expect(world.resolveCharacter(contact).grounded, "a nearby slope can still support the capsule");
            const float downhill = direction == RampDirection::PositiveZ ? -1.F : 1.F;
            query.enableStepUp = true;
            query.startPosition = {0, .45F, 0};
            query.desiredDisplacement = {0, 0, downhill * .16F};
            const auto follow = world.sweepCharacter(query);
            expect(follow.startedGrounded && follow.endedGrounded &&
                   std::abs(follow.resolve.position.y - .432F) < 1.e-4F,
                   "grounded downhill travel follows the local height");
            query.startPosition = {0, .45F, -downhill * 3.8F};
            query.startPosition.y += .1125F * 3.8F;
            query.desiredDisplacement = {0, 0, -downhill};
            const auto exit = world.sweepCharacter(query);
            expect(exit.startedGrounded && !exit.endedGrounded, "leaving the upper edge releases ground support");
        }
    }
}

void testUnwalkableSlopeBlocksClimb() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setBounds({10.0F, 8.0F, 10.0F});
    world.addStaticCollider(StaticCollider{
        "steep_ramp", SurfaceKind::Ramp, {0.0F, 1.0F, 0.0F}, {1.5F, 1.0F, 1.0F},
        true, RampDirection::PositiveZ});
    CharacterSweepQuery query{};
    query.startPosition = {0.0F, 0.0F, -2.0F};
    query.desiredDisplacement = {0.0F, 0.0F, 4.0F};
    query.radius = 0.42F;
    query.height = 1.80F;
    query.walkableSlopeCosine = 0.80F;
    query.enableGroundSnap = false;
    query.enableStepUp = false;
    const auto sweep = world.sweepCharacter(query);
    traceSweep("slope", sweep);
    expect(sweep.hit, "unwalkable slope blocks an uphill capsule sweep");
    expect(sweep.hitColliderId == "steep_ramp", "steep slope reports ramp collider");
    expect(!sweep.sweepContacts.empty() && !sweep.sweepContacts.front().walkable,
        "steep slope contact is explicitly non-walkable");
    expect(sweep.resolve.position.z < -1.35F, "controller does not climb through steep ramp");
    expect(!sweep.resolve.grounded || sweep.resolve.groundColliderId != "steep_ramp",
        "steep ramp is never selected as ground support");

    query.startPosition = {-3.0F, 0.4F, 0.0F};
    query.desiredDisplacement = {3.0F, 0.0F, 0.8F};
    const auto sideEntry = world.sweepCharacter(query);
    expect(sideEntry.hitColliderId == "steep_ramp" && sideEntry.hitNormal.z < -0.99F &&
        sideEntry.resolve.position.z < 0.5F, "entering the steep ramp from its side clips uphill travel");

    world.setImplicitBoundaryCollision(false);
    expect(world.setColliderKinematics("steep_ramp", {0.0F, 5.0F, 0.0F}, {}),
        "raised ramp fixture exists");
    query.startPosition = {0.0F, 1.0F, 0.0F};
    query.desiredDisplacement = {0.0F, -0.10F, 0.10F};
    const auto underRamp = world.sweepCharacter(query);
    expect(!underRamp.hit && near(underRamp.resolve.position.y, 0.90F) &&
        near(underRamp.resolve.position.z, 0.10F), "travel beneath a raised slope clears its uphill face");
}

void testRaisedPlatformVerticalSweeps() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setImplicitBoundaryCollision(false);
    world.addStaticCollider({"platform", SurfaceKind::Ledge, {0, 4.0F, 0}, {2, 0.1F, 2}, true});

    CharacterSweepQuery query{};
    query.startPosition = {0, 1.0F, 0};
    query.radius = 0.42F;
    query.height = 1.80F;
    query.deltaSeconds = 1.0F / 60.0F;
    query.enableStepUp = false;
    query.enableGroundSnap = false;
    query.desiredDisplacement = {0, -0.10F, 0};
    for (int tick = 1; tick <= 2; ++tick) {
        const auto fall = world.sweepCharacter(query);
        traceSweep("below-platform", fall);
        expect(!fall.hit && fall.sweepContacts.empty() && !fall.endedGrounded,
            "falling below a platform has no contact or support");
        expect(near(fall.resolve.position.y, 1.0F - 0.10F * tick),
            "a platform overhead does not interrupt downward motion");
        query.startPosition = fall.resolve.position;
    }

    query.startPosition.y = 2.0F;
    query.desiredDisplacement.y = 0.20F;
    const auto ceiling = world.sweepCharacter(query);
    expect(ceiling.ceilingHit && ceiling.hitColliderId == "platform" &&
        near(ceiling.firstHitFraction, 0.50F) && near(ceiling.hitNormal.y, -1.0F),
        "a rising head contacts the platform underside");

    query.startPosition.y = 4.30F;
    query.desiredDisplacement.y = -0.40F;
    query.enableGroundSnap = true;
    const auto landing = world.sweepCharacter(query);
    expect(landing.hit && near(landing.firstHitFraction, 0.50F) &&
        near(landing.hitNormal.y, 1.0F) && landing.resolve.groundColliderId == "platform" &&
        near(landing.resolve.position.y, 4.10F), "falling from above lands on the platform");
    query.startPosition = landing.resolve.position;
    const auto supported = world.sweepCharacter(query);
    expect(supported.endedGrounded && supported.resolve.groundColliderId == "platform" &&
        near(supported.resolve.position.y, 4.10F), "the following tick retains platform support");
}

void testMovingSupportIntegrationAndJumpInheritance() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setBounds({12.0F, 8.0F, 12.0F});
    world.addStaticCollider(StaticCollider{
        "moving_support", SurfaceKind::Cover, {0.0F, 0.16F, 0.0F}, {1.25F, 0.16F, 1.25F},
        true, RampDirection::None, 0.32F, {0.80F, 0.10F, 0.0F}});
    CharacterMotorConfig config{};
    CharacterMotorState state{};
    state.position = {0.0F, 0.32F, 0.0F};
    state.capsuleHeight = config.standingHeight;
    constexpr float dt = 1.0F / 60.0F;
    std::uint32_t carriedTicks = 0;
    std::uint32_t contactTicks = 0;
    for (std::uint32_t tick = 0; tick < 45U; ++tick) {
        const auto step = stepCharacterMotor(world, state, {}, config, dt);
        carriedTicks += step.carriedBySupport ? 1U : 0U;
        contactTicks += step.telemetry.contactCount > 0U ? 1U : 0U;
        state = step.state;
        expect(world.advanceKinematicColliders(dt) == 1U,
            "kinematic world step advances exactly one support");
    }
    const auto* support = world.findStaticCollider("moving_support");
    expect(support != nullptr, "moving support remains addressable by stable id");
    expect(carriedTicks >= 40U, "character remains carried by moving support");
    expect(contactTicks >= 40U, "moving support produces stable contact telemetry");
    expect(support != nullptr && near(state.position.x, support->center.x, 0.035F),
        "character and support preserve their relative horizontal anchor");
    expect(support != nullptr && near(state.position.y, support->center.y + support->halfExtents.y, 0.035F),
        "character follows vertical support motion without ground loss");

    CharacterMotorInput jump{};
    jump.jumpPressed = true;
    const auto jumpStep = stepCharacterMotor(world, state, jump, config, dt);
    std::cout << "KCC_TRACE support " << hashCharacterMotorState(state) << ' '
              << hashCharacterMotorState(jumpStep.state) << ' ' << carriedTicks << ' ' << contactTicks << '\n';
    expect(jumpStep.jumped, "character jumps from moving support");
    expect(jumpStep.state.velocity.x > 0.75F, "jump inherits horizontal support velocity");
    expect(jumpStep.state.velocity.y > config.jumpSpeed - (config.gravity * dt) + 0.05F,
        "jump inherits upward support velocity");
    expect(hasCharacterMotorEvent(jumpStep.telemetry.events, CharacterMotorEvent::Jumped),
        "jump event is present in deterministic telemetry");
}

void testLandingSnapAndReplayDeterminism() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setBounds({10.0F, 8.0F, 10.0F});
    CharacterMotorConfig config{};
    config.hardLandingSpeed = 6.0F;
    config.landingRecoverySeconds = 0.25F;
    CharacterMotorState falling{};
    falling.position = {0.0F, 4.0F, 0.0F};
    falling.capsuleHeight = config.standingHeight;
    falling.timeSinceGrounded = 1.0F;
    falling.airborneSeconds = 1.0F;
    std::uint32_t landingEvents = 0;
    float impactSpeed = 0.0F;
    for (std::uint32_t tick = 0; tick < 180U; ++tick) {
        const auto step = stepCharacterMotor(world, falling, {}, config, 1.0F / 60.0F);
        falling = step.state;
        if (step.landed) {
            ++landingEvents;
            impactSpeed = step.impactSpeed;
            expect(step.hardLanded, "high fall emits hard landing state");
            expect(hasCharacterMotorEvent(step.telemetry.events, CharacterMotorEvent::Landed),
                "landing event is present in telemetry on impact tick");
            expect(hasCharacterMotorEvent(step.telemetry.events, CharacterMotorEvent::HardLanded),
                "hard landing event is present in telemetry on impact tick");
        }
    }
    expect(landingEvents == 1U, "landing transition emits exactly once");
    expect(impactSpeed > 10.0F, "landing telemetry preserves pre-impact vertical speed");
    expect(falling.grounded && near(falling.position.y, 0.0F), "fall settles on world floor");
    expect(falling.lastImpactSpeed == impactSpeed, "motor state preserves last impact speed");

    CharacterMotorState snapState{};
    snapState.position = {0.0F, 0.20F, 0.0F};
    snapState.grounded = true;
    snapState.capsuleHeight = config.standingHeight;
    const auto snap = stepCharacterMotor(world, snapState, {}, config, 1.0F / 60.0F);
    expect(hasCharacterMotorEvent(snap.telemetry.events, CharacterMotorEvent::GroundSnapped),
        "ground snap event captures initial support correction");
    expect(snap.telemetry.groundSnapDistance > 0.15F, "ground snap telemetry reports correction distance");

    auto replayWorld = makeStepWorld(false);
    CharacterMotorState start{};
    start.position = {0.0F, 0.0F, -2.0F};
    start.capsuleHeight = config.standingHeight;
    const auto script = makeSandboxMovementScript(120U);
    CharacterMotorReplayDesc desc{};
    desc.motor = config;
    const auto first = runCharacterMotorReplay(replayWorld, start, script, desc);
    const auto second = runCharacterMotorReplay(replayWorld, start, script, desc);
    std::cout << "KCC_TRACE replay " << first.deterministicHash << ' '
              << hashCharacterMotorState(first.finalState) << ' ' << first.maximumContactCount << ' '
              << second.deterministicHash << ' ' << hashCharacterMotorState(second.finalState) << '\n';
    expect(first.stable && second.stable, "movement replays remain numerically stable");
    expect(first.deterministicHash != 0U, "movement replay produces deterministic hash");
    expect(first.deterministicHash == second.deterministicHash,
        "identical movement replay produces identical telemetry hash");
    expect(hashCharacterMotorState(first.finalState) == hashCharacterMotorState(second.finalState),
        "identical movement replay produces identical final state hash");
    expect(first.maximumContactCount > 0U, "replay aggregates contact manifold telemetry");
}

void testWallAndMantleProbeQueries() {
    using namespace novacore::physics;
    for (bool reverse : {false, true}) {
        PhysicsWorld world;
        const StaticCollider a{"a_wall", SurfaceKind::WallRun, {1,1,0}, {0.1F,1,2}, true};
        const StaticCollider b{"b_wall", SurfaceKind::WallRun, {1,1,0}, {0.1F,1,2}, true};
        world.addStaticCollider(reverse ? b : a);
        world.addStaticCollider(reverse ? a : b);
        const auto wall = world.probeWall({});
        expect(wall.hit && wall.colliderId == "a_wall" && wall.normal.x < -0.99F,
               "wall probe uses stable ID tie-break and outward normal");
        std::cout << "KCC_TRACE wall-" << reverse << ' ' << wall.colliderId << ' ' << std::hexfloat
                  << wall.distance << ' ' << wall.normal.x << ' ' << wall.normal.z
                  << std::defaultfloat << ' ' << wall.hit << '\n';
    }
    PhysicsWorld world;
    world.addStaticCollider({"mantle_ledge", SurfaceKind::Ledge, {0,0.5F,1.3F}, {0.9F,0.5F,0.4F}, true});
    const auto mantle = world.probeMantle({});
    expect(mantle.hit && mantle.colliderId == "mantle_ledge" && near(mantle.targetPosition.y, 1.0F),
           "mantle probe selects authored ledge and top surface");
    world.addStaticCollider({"low_ceiling", SurfaceKind::Wall, {0,1.8F,1.3F}, {0.9F,0.2F,0.5F}, true});
    const auto blocked = world.probeMantle({});
    expect(!blocked.hit, "mantle rejects occupied landing clearance");
    std::cout << "KCC_TRACE mantle " << mantle.colliderId << ' ' << std::hexfloat
              << mantle.distance << ' ' << mantle.targetPosition.x << ' ' << mantle.targetPosition.y
              << ' ' << mantle.targetPosition.z << ' ' << mantle.normal.z << std::defaultfloat
              << ' ' << mantle.hit << ' ' << blocked.hit << '\n';
}

void testCoyoteTimeAndJumpBuffer() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setBounds({8.0F, 8.0F, 8.0F});
    CharacterMotorConfig config{};
    CharacterMotorInput jump{};
    jump.jumpPressed = true;

    CharacterMotorState coyote{};
    coyote.position = {0.0F, 0.80F, 0.0F};
    coyote.capsuleHeight = config.standingHeight;
    coyote.groundedSeconds = 0.25F;
    coyote.timeSinceGrounded = config.coyoteTimeSeconds * 0.50F;
    const auto coyoteJump = stepCharacterMotor(world, coyote, jump, config, 1.0F / 60.0F);
    expect(coyoteJump.jumped, "coyote window accepts a jump shortly after support loss");

    coyote.timeSinceGrounded = config.coyoteTimeSeconds + 0.05F;
    const auto expiredJump = stepCharacterMotor(world, coyote, jump, config, 1.0F / 60.0F);
    expect(!expiredJump.jumped, "expired coyote window rejects an airborne jump");

    CharacterMotorState buffered{};
    buffered.position = {0.0F, 0.50F, 0.0F};
    buffered.velocity = {0.0F, -5.0F, 0.0F};
    buffered.capsuleHeight = config.standingHeight;
    buffered.airborneSeconds = 0.30F;
    buffered.timeSinceGrounded = 0.30F;
    auto bufferedStep = stepCharacterMotor(world, buffered, jump, config, 1.0F / 60.0F);
    expect(!bufferedStep.jumped && bufferedStep.state.jumpBufferRemaining > 0.0F,
        "airborne jump input enters the deterministic jump buffer");
    bool firedBufferedJump = false;
    for (std::uint32_t tick = 0; tick < 8U; ++tick) {
        bufferedStep = stepCharacterMotor(world, bufferedStep.state, {}, config, 1.0F / 60.0F);
        firedBufferedJump = firedBufferedJump || bufferedStep.jumped;
    }
    expect(firedBufferedJump, "buffered jump fires when the character reaches walkable ground");
}

} // namespace

namespace {
void testAuthoredOnlyCollision() {
    using namespace novacore::physics;
    PhysicsWorld world;
    world.setBounds({3, 3, 3});
    expect(world.implicitBoundaryCollision(), "legacy boundary default unchanged");
    CharacterQuery query{};
    query.position = {0, -0.5F, 0};
    expect(world.resolveCharacter(query).grounded, "legacy floor still exists");
    world.setImplicitBoundaryCollision(false);
    auto resolved = world.resolveCharacter(query);
    expect(!resolved.grounded && near(resolved.position.y, -0.5F), "authored mode has no hidden floor");
    query.position = {4, -1, 0};
    resolved = world.resolveCharacter(query);
    expect(!resolved.blocked && near(resolved.position.x, 4), "authored mode has no hidden bounds");
    CharacterSweepQuery sweep{};
    sweep.startPosition = {0, 2, 0};
    sweep.desiredDisplacement = {5, -4, 0};
    auto result = world.sweepCharacter(sweep);
    expect(!result.hit && near(result.resolve.position.x, 5) &&
        near(result.resolve.position.y, -2), "sweep crosses former synthetic floor and boundary");
    world.addStaticCollider({"authored-floor", SurfaceKind::Cover, {0,-0.15F,0}, {2,0.15F,2}, true});
    sweep.startPosition = {0, 2, 0};
    sweep.desiredDisplacement = {0, -3, 0};
    result = world.sweepCharacter(sweep);
    traceSweep("authored-ground", result);
    expect(result.resolve.grounded && result.resolve.groundColliderId == "authored-floor" &&
        near(result.resolve.position.y, 0, 0.01F), "authored floor supports player");
    world.clearStaticColliders();
    result = world.sweepCharacter(sweep);
    expect(!result.resolve.grounded && near(result.resolve.position.y, -1), "deleting authored floor removes support");
    world.setImplicitBoundaryCollision(true);
    expect(world.sweepCharacter(sweep).resolve.grounded, "legacy mode can be restored");
}
} // namespace

namespace {
void testSandboxReplayDuration() {
    using namespace novacore::physics;
    PhysicsWorld world;
    for (const auto requested : {0U, 1U, 12U, 13U, 32U, 48U, 53U, 96U, 720U, 721U}) {
        const auto script = makeSandboxMovementScript(requested);
        const auto expected = std::clamp(requested, 1U, 720U);
        const auto replay = runCharacterMotorReplay(world, {}, script);
        expect(replay.simulatedTicks == expected && replay.frames.size() == expected,
               "sandbox replay and telemetry respect the requested tick budget");
        if (requested == 720U) {
            std::cout << "KCC_TRACE sandbox-720 " << replay.deterministicHash << ' '
                      << hashCharacterMotorState(replay.finalState) << '\n';
        }
    }
}
} // namespace

int main() {
    testRampSnapDistance();
    testSandboxReplayDuration();
    testDeterministicCornerManifold();
    testNearSimultaneousSweepHits();
    testDistinctSweepPlanesOnOneCollider();
    testColliderRelativeSweptFootprint();
    testRoundedCornerSweep();
    testStepClearanceAndTelemetry();
    testStepContactIsRelativeToFeet();
    testUnwalkableSlopeBlocksClimb();
    testRaisedPlatformVerticalSweeps();
    testMovingSupportIntegrationAndJumpInheritance();
    testLandingSnapAndReplayDeterminism();
    testCoyoteTimeAndJumpBuffer();
    testWallAndMantleProbeQueries();
    testAuthoredOnlyCollision();
    if (failures != 0) {
        std::cerr << failures << " physics KCC test(s) failed\n";
        return 1;
    }
    std::cout << "NovaCore physics KCC tests passed\n";
    return 0;
}
