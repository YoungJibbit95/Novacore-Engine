#include "novacore/physics/AuthoredCollision.hpp"
#include "novacore/world/WorldDocument.hpp"
#include "../character/BoxYawFrame.hpp"

#include <cmath>
#include <unordered_set>
#include <utility>

namespace novacore::physics {
namespace {

bool validId(std::string_view id) {
    if (id.empty() || id.size() > 128 || id == "." || id == "..") return false;
    for (char c : id) {
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.')) return false;
    }
    return true;
}

bool finite(math::Vec3 v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

bool supportedBoxKind(SurfaceKind kind, bool blocks) {
    switch (kind) {
    case SurfaceKind::Floor:
    case SurfaceKind::Wall:
    case SurfaceKind::Cover:
    case SurfaceKind::WallRun:
    case SurfaceKind::Ledge:
        return true;
    case SurfaceKind::Trigger:
        return !blocks;
    case SurfaceKind::Ramp:
    case SurfaceKind::Slide:
        return false; // sloped shapes require an explicit future contract
    }
    return false;
}

bool quarterTurns(float angle, int& turns) {
    if (!std::isfinite(angle) || std::abs(angle) > 360.0F || std::fmod(angle, 90.0F) != 0.0F)
        return false;
    turns = (static_cast<int>(angle / 90.0F) % 4 + 4) % 4;
    return true;
}

void rotatePair(float& a, float& b, int turns) {
    const float oldA = a, oldB = b;
    switch (turns) {
    case 1: a = -oldB; b = oldA; break;
    case 2: a = -oldA; b = -oldB; break;
    case 3: a = oldB; b = -oldA; break;
    default: break;
    }
}

math::Vec3 rotate(math::Vec3 v, int pitch, int yaw, int roll) {
    // Right-handed Z then X then Y, exactly matching renderer matrix order.
    rotatePair(v.x, v.y, roll);
    rotatePair(v.y, v.z, pitch);
    rotatePair(v.z, v.x, yaw);
    return v;
}

math::Vec3 componentProduct(math::Vec3 a, math::Vec3 b) {
    return {a.x*b.x, a.y*b.y, a.z*b.z};
}

bool fitsAxis(float center, float half) {
    return std::isfinite(center) && std::isfinite(half) && half >= 0.001F &&
        std::abs(static_cast<double>(center)) + half <= world::kWorldCoordinateLimit;
}

} // namespace

std::optional<std::string> buildAuthoredMeshBoxColliders(
    const world::WorldObject& object, std::span<const AuthoredMeshBoxProxy> proxies,
    std::vector<StaticCollider>& out) {
    const auto* mesh = std::get_if<world::WorldMeshInstance>(&object.data);
    if (!mesh || !validId(object.id) || !validId(mesh->assetId) || !finite(object.position) ||
        !finite(mesh->scale) || mesh->scale.x < 0.001F || mesh->scale.y < 0.001F ||
        mesh->scale.z < 0.001F || mesh->scale.x > 100.0F || mesh->scale.y > 100.0F ||
        mesh->scale.z > 100.0F) return "Invalid authored mesh instance or positive scale";
    if (std::abs(object.position.x) > world::kWorldCoordinateLimit ||
        std::abs(object.position.y) > world::kWorldCoordinateLimit ||
        std::abs(object.position.z) > world::kWorldCoordinateLimit) return "Invalid mesh position";
    int pitch = 0, yaw = 0, roll = 0;
    const bool orthogonal = quarterTurns(mesh->rotationDegrees.x, pitch) &&
        quarterTurns(mesh->rotationDegrees.y, yaw) && quarterTurns(mesh->rotationDegrees.z, roll);
    if (!orthogonal && (mesh->rotationDegrees.x != 0.0F || mesh->rotationDegrees.z != 0.0F ||
        !std::isfinite(mesh->rotationDegrees.y) || std::abs(mesh->rotationDegrees.y) > 360.0F))
        return "Non-orthogonal pitch/roll authored collision is unsupported";
    const float boxYaw = orthogonal ? 0.0F : mesh->rotationDegrees.y;
    const detail::character::BoxYawFrame yawFrame(boxYaw);
    if (proxies.empty() || proxies.size() > 256) return "Explicit box proxy count must be 1..256";

    std::vector<StaticCollider> candidate;
    candidate.reserve(proxies.size());
    std::unordered_set<std::string_view> ids;
    ids.reserve(proxies.size());
    for (const auto& proxy : proxies) {
        if (!validId(proxy.id) || !ids.insert(proxy.id).second ||
            object.id.size() + 1 + proxy.id.size() > 128) return "Invalid or duplicate authored proxy ID";
        if (!supportedBoxKind(proxy.kind, proxy.blocksMovement) ||
            !finite(proxy.localCenter) || !finite(proxy.localHalfExtents) ||
            proxy.localHalfExtents.x <= 0.0F || proxy.localHalfExtents.y <= 0.0F ||
            proxy.localHalfExtents.z <= 0.0F) return "Unsupported authored box shape or dimensions";
        const auto offset = componentProduct(proxy.localCenter, mesh->scale);
        const auto scaledHalf = componentProduct(proxy.localHalfExtents, mesh->scale);
        const auto center = object.position + (orthogonal ? rotate(offset, pitch, yaw, roll) : yawFrame.worldVector(offset));
        const auto orientedHalf = orthogonal ? rotate(scaledHalf, pitch, yaw, roll) : scaledHalf;
        const math::Vec3 half{std::abs(orientedHalf.x), std::abs(orientedHalf.y), std::abs(orientedHalf.z)};
        const auto broad = yawFrame.broadHalfExtents(half);
        if (half.x < 0.001F || half.y < 0.001F || half.z < 0.001F ||
            !fitsAxis(center.x, broad.x) || !fitsAxis(center.y, broad.y) || !fitsAxis(center.z, broad.z))
            return "Authored box proxy exceeds world bounds or minimum extent";
        StaticCollider collider{object.id + "/" + proxy.id, proxy.kind, center, half, proxy.blocksMovement};
        collider.yawDegrees = boxYaw;
        candidate.push_back(std::move(collider));
    }
    out = std::move(candidate);
    return std::nullopt;
}

} // namespace novacore::physics
