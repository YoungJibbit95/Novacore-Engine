#include "CharacterSweepHits.hpp"
#include "CharacterGeometry.hpp"
#include "CharacterSweepFootprint.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace novacore::physics::detail::character {
namespace {

[[nodiscard]] bool verticalSweepRangeOverlaps(
    math::Vec3 start,
    math::Vec3 end,
    float height,
    const StaticCollider& collider) {
    const float playerMinY = std::min(start.y, end.y);
    const float playerMaxY = std::max(start.y, end.y) + height;
    return playerMaxY >= minY(collider) && playerMinY <= maxY(collider);
}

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

} // namespace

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

} // namespace novacore::physics::detail::character
