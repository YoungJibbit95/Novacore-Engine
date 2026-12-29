#include "viewport/MeshPlacement.hpp"
#include "document/EditorSession.hpp"
#include "assets/WorldMeshResources.hpp"
#include <array>
#include <cmath>
#include <limits>

namespace novacore::editor {
namespace {
bool validInput(unsigned width,unsigned height,float x,float y,float originHeight) {
    return width&&height&&std::isfinite(x)&&std::isfinite(y)&&std::isfinite(originHeight)&&
        x>=0&&y>=0&&x<static_cast<float>(width)&&y<static_cast<float>(height);
}
std::optional<math::Vec3> checked(math::Vec3 point) {
    if (!std::isfinite(point.x)||!std::isfinite(point.y)||!std::isfinite(point.z)||
        std::abs(point.x)>world::kWorldCoordinateLimit||std::abs(point.y)>world::kWorldCoordinateLimit||
        std::abs(point.z)>world::kWorldCoordinateLimit) return {};
    return point;
}
math::Vec3 framebufferRay(const render::RenderCamera3D& camera,unsigned width,unsigned height,float x,float y) {
    const auto basis=render::skyRayBasis(camera,width,height);
    return basis.forward+basis.right*(2*x/static_cast<float>(width)-1)+
        basis.down*(2*y/static_cast<float>(height)-1);
}
// The public world query already selects the nearest valid box. Reconstruct
// its entry face from the same slab equations, without a second scene scan.
math::Vec3 boxEntryNormal(const world::WorldObject& object,math::Vec3 origin,math::Vec3 unitRay) {
    const auto* box=std::get_if<world::WorldBox>(&object.data);
    if (!box) return {};
    const std::array<double,3> p{object.position.x,object.position.y,object.position.z};
    const std::array<double,3> h{box->halfExtents.x,box->halfExtents.y,box->halfExtents.z};
    const std::array<double,3> o{origin.x,origin.y,origin.z},d{unitRay.x,unitRay.y,unitRay.z};
    double enter=-std::numeric_limits<double>::infinity();
    std::array<float,3> n{};
    for (std::size_t i=0;i<3;++i) {
        if (d[i]==0) continue;
        const double t=(p[i]+(d[i]>0?-h[i]:h[i])-o[i])/d[i];
        if (t>enter) {
            enter=t; n={}; n[i]=d[i]>0?-1.0F:1.0F;
        }
    }
    if (enter<0) return {}; // near clip is already inside a box
    return {n[0],n[1],n[2]};
}
}
std::optional<math::Vec3> placementOnPlane(
    const render::RenderCamera3D& camera,unsigned width,unsigned height,
    float x,float y,float planeHeight) {
    if (!validInput(width,height,x,y,planeHeight)) return {};
    const auto ray=framebufferRay(camera,width,height,x,y);
    if (std::abs(ray.y)<0.00001F) return {};
    const float t=(planeHeight-camera.position.y)/ray.y;
    const auto projection=render::cameraProjection(camera,width,height);
    if (!std::isfinite(t)||t<projection.nearPlane||t>projection.farPlane) return {};
    auto point=camera.position+ray*t;
    point.y=planeHeight;
    return checked(point);
}
std::optional<math::Vec3> meshPlacementOnGrid(
    const render::RenderCamera3D& camera,unsigned width,unsigned height,
    float x,float y,float originHeight,float gridStep) {
    if (!std::isfinite(gridStep)||gridStep<0.01F||gridStep>10.0F) return {};
    const auto hit=placementOnPlane(camera,width,height,x,y,0);
    if (!hit) return {};
    auto point=*hit;
    point.x=std::round(point.x/gridStep)*gridStep;
    point.z=std::round(point.z/gridStep)*gridStep;
    point.y=originHeight;
    return checked(point);
}
std::optional<math::Vec3> meshPlacementPosition(
    const EditorSession& e,const WorldMeshResources* meshes,const render::RenderCamera3D& camera,
    unsigned width,unsigned height,float x,float y) {
    if (!e.pendingMesh||!e.room()) return {};
    const float offset=e.pendingMesh->originHeight;
    if (!e.placement.surface) return meshPlacementOnGrid(camera,width,height,x,y,offset,e.placement.gridStep);
    return placementOnSupport(e,meshes,camera,width,height,x,y,offset);
}
std::optional<math::Vec3> placementOnSupport(
    const EditorSession& e,const WorldMeshResources* meshes,const render::RenderCamera3D& camera,
    unsigned width,unsigned height,float x,float y,float offset,float minimumUp) {
    if (!validInput(width,height,x,y,offset)||!(minimumUp>0&&minimumUp<=1)) return {};
    const auto ray=framebufferRay(camera,width,height,x,y);
    const double length=std::hypot(static_cast<double>(ray.x),static_cast<double>(ray.y),static_cast<double>(ray.z));
    if (!std::isfinite(length)||length==0) return {};
    const auto projection=render::cameraProjection(camera,width,height);
    const auto origin=camera.position+ray*projection.nearPlane;
    const auto direction=ray*static_cast<float>(1.0/length);
    const double limit=length*(projection.farPlane-projection.nearPlane);
    const auto box=world::pickWorldBox(e.doc,origin,ray,limit);
    const auto mesh=meshes?meshes->pickMeshSurface(e.doc,origin,ray,box?box->distance:limit):std::nullopt;
    double distance{};
    math::Vec3 normal{};
    if (mesh&&(!box||mesh->distance<box->distance||
        (mesh->distance==box->distance&&mesh->objectId<box->objectId))) {
        distance=mesh->distance; normal=mesh->normal;
    } else if (box) {
        const auto* object=world::findWorldObject(e.doc,box->objectId);
        if (!object) return {};
        distance=box->distance; normal=boxEntryNormal(*object,origin,direction);
    } else return {};
    if (distance<=0||normal.y<minimumUp||direction.y>=0) return {};
    auto point=origin+direction*static_cast<float>(distance);
    point.y+=offset;
    return checked(point);
}
} // namespace novacore::editor
