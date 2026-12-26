#include "novacore/physics/CharacterController.hpp"
#include "CharacterGeometry.hpp"
#include "CharacterContacts.hpp"
#include "CharacterSweepHits.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace novacore::physics {
namespace {
using namespace detail::character;

[[nodiscard]] CharacterQuery characterQueryFromSweep(CharacterSweepQuery query, math::Vec3 position) {
    CharacterQuery characterQuery{};
    characterQuery.position = position;
    characterQuery.radius = query.radius;
    characterQuery.height = query.height;
    characterQuery.maxStepHeight = query.maxStepHeight;
    characterQuery.snapDownDistance = query.snapDownDistance;
    characterQuery.walkableSlopeCosine = query.walkableSlopeCosine;
    characterQuery.wallProbeDistance = query.wallProbeDistance;
    characterQuery.enableGroundSnap = query.enableGroundSnap;
    characterQuery.enableStepUp = query.enableStepUp;
    characterQuery.skinWidth = query.skinWidth;
    characterQuery.maxDepenetrationIterations = query.maxDepenetrationIterations;
    return characterQuery;
}

[[nodiscard]] bool canStepOntoColliderDuringSweep(
    const StaticCollider& collider,
    const CharacterSweepQuery& query,
    math::Vec3 position) {
    if (!query.enableStepUp || !isStandableTopSurface(collider.kind)) {
        return false;
    }

    const float stepHeight = maxY(collider) - position.y;
    const float allowedHeight = std::max(query.maxStepHeight, collider.stepOverrideHeight);
    return stepHeight > query.skinWidth &&
        stepHeight <= allowedHeight + query.skinWidth &&
        horizontalCircleOverlapsAabb(position, collider, query.radius + query.skinWidth);
}

[[nodiscard]] bool capsuleHasStepClearance(
    const std::vector<StaticCollider>& colliders,
    const StaticCollider& stepCollider,
    math::Vec3 position,
    const CharacterSweepQuery& query) {
    for (const auto& collider : colliders) {
        if (&collider == &stepCollider || !collider.blocksMovement || collider.kind == SurfaceKind::Trigger) {
            continue;
        }
        if (!verticalRangesOverlap(position.y, query.height, collider)) {
            continue;
        }
        if (horizontalCircleOverlapsAabb(position, collider, query.radius + query.skinWidth)) {
            return false;
        }
    }
    return true;
}

} // namespace

CharacterSweepResult PhysicsWorld::sweepCharacter(CharacterSweepQuery query) const {
    query.radius = std::max(0.01F, query.radius);
    query.height = std::max(0.01F, query.height);
    query.maxStepHeight = std::max(0.0F, query.maxStepHeight);
    query.snapDownDistance = std::max(0.0F, query.snapDownDistance);
    query.walkableSlopeCosine = std::clamp(query.walkableSlopeCosine, 0.0F, 1.0F);
    query.wallProbeDistance = std::max(0.0F, query.wallProbeDistance);
    query.maxIterations = std::clamp(query.maxIterations, 1, 8);
    query.skinWidth = std::clamp(query.skinWidth, 0.0001F, std::max(0.0001F, query.radius * 0.25F));
    query.deltaSeconds = std::clamp(query.deltaSeconds, 0.0F, 0.10F);
    query.maxDepenetrationIterations = std::clamp(query.maxDepenetrationIterations, 1, 16);

    CharacterSweepResult result{};
    result.startPosition = query.startPosition;
    result.desiredDisplacement = query.desiredDisplacement;

    auto startResolveQuery = characterQueryFromSweep(query, query.startPosition);
    startResolveQuery.enableGroundSnap = false;
    auto start = resolveCharacter(startResolveQuery);
    math::Vec3 position = start.position;
    math::Vec3 remaining = query.desiredDisplacement;
    math::Vec3 rejectedDisplacement{};
    const bool startedGrounded = start.grounded;
    const StaticCollider* lastStep = nullptr;
    result.startedGrounded = startedGrounded;
    result.startPosition = position;
    std::vector<SweepHitCandidate> clipPlanes;
    clipPlanes.reserve(4U);
    float remainingTimeSeconds = query.deltaSeconds;

    for (int iteration = 0; iteration < query.maxIterations; ++iteration) {
        if (remaining.lengthSquared() <= 0.00000001F) {
            position = position + remaining;
            remaining = {};
            break;
        }

        auto hits = findEarliestSweepHits(
            staticColliders_, boundsHalfExtents_, query, position, remaining, remainingTimeSeconds,
            implicitBoundaryCollision_);
        const auto& hit = hits.primary;
        if (!hit.hit || hit.fraction >= 0.9999F) {
            position = position + remaining;
            remaining = {};
            result.iterationCount = static_cast<std::size_t>(iteration + 1);
            break;
        }

        const auto contactPosition = position + (remaining * hit.fraction);
        if (startedGrounded && hit.collider != nullptr && std::abs(hit.normal.y) <= 0.0001F &&
            canStepOntoColliderDuringSweep(*hit.collider, query, contactPosition)) {
            const float stepHeight = maxY(*hit.collider) - position.y;
            auto raisedPosition = contactPosition;
            raisedPosition.y = maxY(*hit.collider) + query.skinWidth;
            if (capsuleHasStepClearance(staticColliders_, *hit.collider, raisedPosition, query)) {
                position = raisedPosition;
                remaining = remaining * (1.0F - hit.fraction);
                remainingTimeSeconds *= 1.0F - hit.fraction;
                remaining.y = std::max(0.0F, remaining.y);
                result.stepped = true;
                lastStep = hit.collider;
                result.stepHeight = std::max(result.stepHeight, stepHeight);
                result.iterationCount = static_cast<std::size_t>(iteration + 1);
                continue;
            }
        }

        const float travelLength = std::max(0.001F, std::sqrt(remaining.lengthSquared()));
        const float safetyFraction = std::min(0.05F, 0.003F / travelLength);
        const float safeFraction = std::max(0.0F, hit.fraction - safetyFraction);
        position = position + (remaining * safeFraction);
        result.swept = true;
        result.hit = true;
        if (result.hitColliderId.empty()) {
            result.firstHitFraction = hit.fraction;
            result.hitNormal = hit.normal;
            result.hitColliderId = hit.colliderId;
            result.hitKind = hit.kind;
        }
        for (const auto& manifoldHit : hits.contacts) {
            result.ceilingHit = result.ceilingHit || manifoldHit.normal.y < -0.50F;
            result.sweepContacts.push_back(CharacterContact{
                manifoldHit.colliderId,
                manifoldHit.kind,
                manifoldHit.normal.y < -0.50F ? CharacterContactRole::Ceiling : CharacterContactRole::Sweep,
                position,
                manifoldHit.normal,
                0.0F,
                manifoldHit.fraction,
                0.0F,
                true,
                manifoldHit.walkable,
                manifoldHit.surfaceVelocity,
                static_cast<std::uint32_t>(iteration),
            });
            if (std::none_of(
                    clipPlanes.begin(),
                    clipPlanes.end(),
                    [&](const SweepHitCandidate& existing) {
                        return equivalentPlane(existing.normal, manifoldHit.normal);
                    })) {
                clipPlanes.push_back(manifoldHit);
            }
        }
        result.slidePlaneCount = std::max(result.slidePlaneCount, clipPlanes.size());

        remaining = remaining * (1.0F - safeFraction);
        remainingTimeSeconds *= 1.0F - safeFraction;
        const auto unclippedRemaining = remaining;
        for (const auto& plane : clipPlanes) {
            const auto relativeRemaining = remaining - (plane.surfaceVelocity * remainingTimeSeconds);
            const float intoSurface = dot(relativeRemaining, plane.normal);
            if (intoSurface < 0.0F) {
                const auto rejected = plane.normal * intoSurface;
                rejectedDisplacement = rejectedDisplacement + rejected;
                remaining = remaining - rejected;
            }
        }

        if (clipPlanes.size() >= 2U) {
            const auto crease = normalizeOrZero(cross(clipPlanes[0].normal, clipPlanes[1].normal));
            if (crease.lengthSquared() <= 0.000001F) {
                remaining = {};
                result.stoppedOnCrease = true;
            } else {
                const auto referenceDisplacement = clipPlanes[0].surfaceVelocity * remainingTimeSeconds;
                const auto relativeUnclipped = unclippedRemaining - referenceDisplacement;
                remaining = referenceDisplacement + (crease * dot(relativeUnclipped, crease));
                if ((remaining - referenceDisplacement).lengthSquared() <= 0.00000001F &&
                    referenceDisplacement.lengthSquared() <= 0.00000001F) {
                    result.stoppedOnCrease = true;
                }
                for (const auto& plane : clipPlanes) {
                    const auto relativeRemaining = remaining - (plane.surfaceVelocity * remainingTimeSeconds);
                    if (dot(relativeRemaining, plane.normal) < -0.00001F) {
                        remaining = {};
                        result.stoppedOnCrease = true;
                        break;
                    }
                }
            }
        }
        if (clipPlanes.size() >= 3U) {
            remaining = {};
            result.stoppedOnCrease = true;
        }
        result.iterationCount = static_cast<std::size_t>(iteration + 1);
    }

    result.remainingDisplacement = remaining + rejectedDisplacement;
    auto resolveQuery = characterQueryFromSweep(query, position);
    result.resolve = resolveCharacter(resolveQuery);
    result.endedGrounded = result.resolve.grounded;
    result.resolve.stepped = result.resolve.stepped || result.stepped;
    result.resolve.stepHeight = std::max(result.resolve.stepHeight, result.stepHeight);
    // The sweep already raised the feet. Preserve that event only on the
    // support actually stepped onto, before sorting and hashing contacts.
    if (lastStep && result.resolve.groundColliderId == lastStep->id) {
        for (auto& contact : result.resolve.contacts) {
            if (contact.role == CharacterContactRole::Ground && contact.colliderId == lastStep->id) {
                contact.role = CharacterContactRole::Step;
            }
        }
    }
    result.appliedDisplacement = result.resolve.position - result.startPosition;
    for (const auto& contact : result.sweepContacts) {
        appendContact(result.resolve, contact);
    }
    finalizeContacts(result.resolve);

    if (result.hit) {
        const auto requestedEnd = result.startPosition + query.desiredDisplacement;
        const auto correction = result.resolve.position - requestedEnd;
        if (correction.lengthSquared() > 0.000001F) {
            result.resolve.correction = result.resolve.correction + correction;
            result.resolve.blocked = true;
            ++result.resolve.hitCount;
            if (result.resolve.lastColliderId.empty()) {
                result.resolve.lastColliderId = result.hitColliderId;
            }
        }
        if (result.resolve.wallColliderId.empty() &&
            !result.hitColliderId.empty() &&
            std::abs(result.hitNormal.y) <= 0.25F) {
            result.resolve.wallColliderId = result.hitColliderId;
            result.resolve.wallNormal = result.hitNormal;
            result.resolve.wallTangent = tangentForWallNormal(result.hitNormal);
            result.resolve.wallKind = result.hitKind;
            result.resolve.nearWallRunSurface = result.hitKind == SurfaceKind::WallRun;
        }
    }

    std::stable_sort(
        result.sweepContacts.begin(),
        result.sweepContacts.end(),
        [](const CharacterContact& lhs, const CharacterContact& rhs) {
            if (lhs.iteration != rhs.iteration) {
                return lhs.iteration < rhs.iteration;
            }
            if (lhs.colliderId != rhs.colliderId) {
                return lhs.colliderId < rhs.colliderId;
            }
            return lhs.role < rhs.role;
        });
    result.contactHash = hashCharacterContacts(result.sweepContacts);

    return result;
}

} // namespace novacore::physics
