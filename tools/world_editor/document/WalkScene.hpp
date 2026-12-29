#pragma once
#include "document/WalkRoute.hpp"
#include "novacore/assets/StaticWorldMesh.hpp"
#include "novacore/physics/AuthoredCollision.hpp"
#include "novacore/world/WorldDocument.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace novacore::editor::route {
// Same authored proxy convention as Play Map. Fold pitch, roll and
// nonuniform scale into a local box. Keep yaw in the physics representation.
inline std::string meshObstacle(const world::WorldObject& object,const assets::AssetRecord& record,
                                const assets::StaticMeshBounds& bounds,Obstacle& obstacle) {
    const auto& mesh=std::get<world::WorldMeshInstance>(object.data);
    const auto radians=[](float d)->double {return d*std::numbers::pi_v<float>/180.F;};
    const auto pitch=radians(mesh.rotationDegrees.x),roll=radians(mesh.rotationDegrees.z);
    const double cr=std::cos(roll),sr=std::sin(roll),cp=std::cos(pitch),sp=std::sin(pitch);
    const auto transform=[&](Vec3 p) {
        const double x=double(p.x)*mesh.scale.x,y=double(p.y)*mesh.scale.y,z=double(p.z)*mesh.scale.z;
        const double vertical=sr*x+cr*y;
        return Vec3{float(cr*x-sr*y),float(cp*vertical-sp*z),float(sp*vertical+cp*z)};
    };
    const auto x=transform({bounds.halfExtents.x,0,0});
    const auto y=transform({0,bounds.halfExtents.y,0});
    const auto z=transform({0,0,bounds.halfExtents.z});
    const auto span=[](float a,float b,float c) {return std::max(.001F,std::abs(a)+std::abs(b)+std::abs(c));};
    const auto kind=std::ranges::find(record.tags,"wallrun")==record.tags.end()?
        physics::SurfaceKind::Wall:physics::SurfaceKind::WallRun;
    const physics::AuthoredMeshBoxProxy proxy{"box",transform(bounds.center),
        {span(x.x,y.x,z.x),span(x.y,y.y,z.y),span(x.z,y.z,z.z)},kind};
    const world::WorldObject upright{"instance","Instance",object.position,
        world::WorldMeshInstance{mesh.assetId,{0,mesh.rotationDegrees.y,0}}};
    std::vector<physics::StaticCollider> out;
    if (auto error=physics::buildAuthoredMeshBoxColliders(upright,{&proxy,1},out)) return object.id+": "+*error;
    const auto& box=out.front();
    obstacle={object.id,box.center,box.halfExtents,box.yawDegrees,box.kind};
    return {};
}

// Process all authored boxes before catalog proxies, matching collision
// ordering at simultaneous contacts. Never silently omit a missing collider.
template<class Record,class Bounds>
std::string obstacles(const world::WorldDocument& doc,Record record,Bounds bounds,std::vector<Obstacle>& out) {
    std::vector<Obstacle> scene;
    for (const auto& o:doc.objects)
        if (const auto* box=std::get_if<world::WorldBox>(&o.data);box&&box->blocksMovement)
            scene.push_back({o.id,o.position,box->halfExtents});
    for (const auto& o:doc.objects) {
        const auto* mesh=std::get_if<world::WorldMeshInstance>(&o.data);
        if (!mesh||mesh->blocksMovement==false) continue;
        const auto* asset=record(mesh->assetId);
        if (!asset) return "Missing catalog model "+mesh->assetId+" on "+o.id;
        if (!mesh->blocksMovement.value_or(assets::hasWorldCollisionBox(*asset))) continue;
        const auto* local=bounds(mesh->assetId);
        if (!local) return "Missing collision bounds for "+o.id+" ("+mesh->assetId+")";
        if (auto error=meshObstacle(o,*asset,*local,scene.emplace_back());!error.empty()) return error;
    }
    out=std::move(scene);
    return {};
}
} // namespace novacore::editor::route
