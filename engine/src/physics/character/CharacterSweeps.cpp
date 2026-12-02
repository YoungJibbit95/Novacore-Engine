#include "novacore/physics/CharacterController.hpp"
#include "CharacterGeometry.hpp"
#include "CharacterContacts.hpp"
#include "CharacterSweepFootprint.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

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

[[nodiscard]] bool verticalSweepRangeOverlaps(
    math::Vec3 start,
    math::Vec3 end,
    float height,
    const StaticCollider& collider) {
    const float playerMinY = std::min(start.y, end.y);
    const float playerMaxY = std::max(start.y, end.y) + height;
    return playerMaxY >= minY(collider) && playerMinY <= maxY(collider);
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

struct SweepHitCandidate final {
    bool hit = false;
    float fraction = 1.0F;
    math::Vec3 normal{};
    const StaticCollider* collider = nullptr;
    std::string colliderId;
    SurfaceKind kind = SurfaceKind::Wall;
    math::Vec3 surfaceVelocity{};
    bool walkable = false;
};

struct SweepHitSet final {
    SweepHitCandidate primary{};
    std::vector<SweepHitCandidate> contacts;
};

[[nodiscard]] bool preferSweepHit(const SweepHitCandidate& candidate, const SweepHitCandidate& current) {
    if (!candidate.hit) {
        return false;
    }
    if (!current.hit || candidate.fraction < current.fraction - 0.00001F) {
        return true;
    }
    if (std::abs(candidate.fraction - current.fraction) <= 0.00001F) {
        return candidate.colliderId < current.colliderId;
    }
    return false;
}

[[nodiscard]] SweepHitSet findEarliestSweepHits(
    const std::vector<StaticCollider>& colliders,
    math::Vec3 boundsHalfExtents,
    const CharacterSweepQuery& query,
    math::Vec3 position,
    math::Vec3 displacement,
    float sweepDeltaSeconds,
    bool implicitBoundaryCollision) {
    constexpr float kManifoldFractionEpsilon = 0.0001F;
    SweepHitSet hits{};
    hits.primary.fraction = 1.0F;
    const auto addHit = [&](SweepHitCandidate candidate) {
        if (!candidate.hit) {
            return;
        }
        if (!hits.primary.hit || candidate.fraction < hits.primary.fraction - kManifoldFractionEpsilon) {
            hits.primary = candidate;
            hits.contacts.clear();
            hits.contacts.push_back(std::move(candidate));
            return;
        }
        if (std::abs(candidate.fraction - hits.primary.fraction) <= kManifoldFractionEpsilon) {
            hits.contacts.push_back(candidate);
            if (preferSweepHit(candidate, hits.primary)) {
                hits.primary = std::move(candidate);
            }
        }
    };

    const auto end = position + displacement;
    const float radius = query.radius + query.skinWidth;
    const auto bounds = SweptFootprintBounds::from(position, end, radius);
    for (const auto& collider : colliders) {
        if (!collider.blocksMovement) {
            continue;
        }

        const auto colliderDisplacement = collider.velocity * sweepDeltaSeconds;
        const auto relativeDisplacement = displacement - colliderDisplacement;
        const auto relativeEnd = position + relativeDisplacement;

        const bool movingFootprint = colliderDisplacement.x != 0.0F || colliderDisplacement.z != 0.0F;
        const auto relativeBounds = movingFootprint
            ? SweptFootprintBounds::from(position, relativeEnd, radius) : bounds;
        if (!relativeBounds.overlaps(collider)) {
            continue;
        }

        const bool checkSide = isBlockingSideSurface(collider.kind) &&
            verticalSweepRangeOverlaps(position, relativeEnd, query.height, collider);
        FootprintHit footprint{};
        if (checkSide) {
            footprint = sweepCircleAgainstBox(position, relativeDisplacement, collider, radius);
            if (footprint.hit) {
                const auto impact = position + (relativeDisplacement * footprint.fraction);
                if (verticalRangesOverlap(impact.y, query.height, collider)) {
                    addHit({true, footprint.fraction, footprint.normal, &collider, collider.id,
                        collider.kind, collider.velocity});
                }
            }
        }

        if (isGroundSurface(collider.kind)) {
            const auto normal = (collider.kind == SurfaceKind::Ramp || collider.kind == SurfaceKind::Slide)
                ? rampNormal(collider)
                : math::Vec3{0.0F, 1.0F, 0.0F};
            float entryFraction = 0.0F;
            bool entersSurfaceFootprint = horizontalCircleOverlapsAabb(
                position,
                collider,
                query.radius + query.skinWidth);
            if (!entersSurfaceFootprint) {
                if (!checkSide) {
                    footprint = sweepCircleAgainstBox(position, relativeDisplacement, collider, radius);
                }
                entersSurfaceFootprint = footprint.hit;
                entryFraction = footprint.fraction;
            }

            if (entersSurfaceFootprint) {
                const auto entryPosition = position + (relativeDisplacement * entryFraction);
                const float entryClearance = entryPosition.y - surfaceHeightAt(collider, entryPosition);
                const float endClearance = relativeEnd.y - surfaceHeightAt(collider, relativeEnd);
                const float clearanceDelta = endClearance - entryClearance;
                constexpr float contactTolerance = 0.0001F;
                // At a ramp's side the feet can enter below its inclined face.
                // Keep its uphill response while the capsule overlaps the solid.
                const bool entersRampUphill = dotHorizontal(relativeDisplacement, normal) < 0.0F &&
                    verticalRangesOverlap(entryPosition.y, query.height, collider);
                if ((entryClearance >= -contactTolerance || entersRampUphill) && endClearance <= 0.0F &&
                    clearanceDelta < -0.00001F) {
                    const float localFraction = entryClearance <= contactTolerance
                        ? 0.0F : -entryClearance / clearanceDelta;
                    const float t = entryFraction + (1.0F - entryFraction) * localFraction;
                    const auto relativeImpact = position + (relativeDisplacement * t);
                    if (horizontalCircleOverlapsAabb(relativeImpact, collider, query.radius + query.skinWidth)) {
                        SweepHitCandidate ground{};
                        ground.hit = true;
                        ground.fraction = t;
                        ground.walkable = normal.y >= query.walkableSlopeCosine;
                        ground.normal = ground.walkable
                            ? normal
                            : normalizeOrZero({normal.x, 0.0F, normal.z});
                        ground.collider = &collider;
                        ground.colliderId = collider.id;
                        ground.kind = collider.kind;
                        ground.surfaceVelocity = collider.velocity;
                        addHit(std::move(ground));
                    }
                }
            }
        }

        if (relativeDisplacement.y > 0.00001F) {
            const float headStart = position.y + query.height;
            const float ceiling = minY(collider);
            const float t = (ceiling - headStart) / relativeDisplacement.y;
            const auto relativeImpact = position + (relativeDisplacement * t);
            if (t >= 0.0F && t <= 1.0F && headStart <= ceiling + 0.0001F &&
                horizontalCircleOverlapsAabb(relativeImpact, collider, query.radius + query.skinWidth)) {
                SweepHitCandidate ceilingHit{};
                ceilingHit.hit = true;
                ceilingHit.fraction = t;
                ceilingHit.normal = {0.0F, -1.0F, 0.0F};
                ceilingHit.collider = &collider;
                ceilingHit.colliderId = collider.id;
                ceilingHit.kind = collider.kind;
                ceilingHit.surfaceVelocity = collider.velocity;
                addHit(std::move(ceilingHit));
            }
        }
    }

    if (implicitBoundaryCollision && displacement.y < -0.00001F && position.y > 0.0001F) {
        const float t = -position.y / displacement.y;
        const auto impact = position + (displacement * t);
        if (t >= 0.0F && t <= 1.0F &&
            std::abs(impact.x) <= boundsHalfExtents.x - query.radius &&
            std::abs(impact.z) <= boundsHalfExtents.z - query.radius) {
            SweepHitCandidate floor{};
            floor.hit = true;
            floor.fraction = t;
            floor.normal = {0.0F, 1.0F, 0.0F};
            floor.colliderId = "floor_main";
            floor.kind = SurfaceKind::Floor;
            floor.walkable = true;
            addHit(std::move(floor));
        }
    }

    if (implicitBoundaryCollision) {
        const float minAllowedX = -boundsHalfExtents.x + query.radius + query.skinWidth;
        const float maxAllowedX = boundsHalfExtents.x - query.radius - query.skinWidth;
        const float minAllowedZ = -boundsHalfExtents.z + query.radius + query.skinWidth;
        const float maxAllowedZ = boundsHalfExtents.z - query.radius - query.skinWidth;
        const auto considerBound = [&](float t, math::Vec3 normal) {
            SweepHitCandidate bounds{};
            if (t < 0.0F || t > 1.0F) {
                return;
            }
            bounds.hit = true;
            bounds.fraction = t;
            bounds.normal = normal;
            bounds.colliderId = "world_bounds";
            bounds.kind = SurfaceKind::Wall;
            addHit(std::move(bounds));
        };
        if (displacement.x > 0.00001F && end.x > maxAllowedX) {
            considerBound((maxAllowedX - position.x) / displacement.x, {-1.0F, 0.0F, 0.0F});
        } else if (displacement.x < -0.00001F && end.x < minAllowedX) {
            considerBound((minAllowedX - position.x) / displacement.x, {1.0F, 0.0F, 0.0F});
        }
        if (displacement.z > 0.00001F && end.z > maxAllowedZ) {
            considerBound((maxAllowedZ - position.z) / displacement.z, {0.0F, 0.0F, -1.0F});
        } else if (displacement.z < -0.00001F && end.z < minAllowedZ) {
            considerBound((minAllowedZ - position.z) / displacement.z, {0.0F, 0.0F, 1.0F});
        }
    }
    std::stable_sort(
        hits.contacts.begin(),
        hits.contacts.end(),
        [](const SweepHitCandidate& lhs, const SweepHitCandidate& rhs) {
            if (lhs.colliderId != rhs.colliderId) {
                return lhs.colliderId < rhs.colliderId;
            }
            if (std::abs(lhs.normal.x - rhs.normal.x) > 0.00001F) {
                return lhs.normal.x < rhs.normal.x;
            }
            if (std::abs(lhs.normal.y - rhs.normal.y) > 0.00001F) {
                return lhs.normal.y < rhs.normal.y;
            }
            return lhs.normal.z < rhs.normal.z;
        });
    return hits;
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
