#include "viewport/EditorCamera.hpp"
#include "input/EditorKeymap.hpp"
#include "document/TransformEdit.hpp"
#include "ui/EditorPanels.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <numbers>
#include <string_view>

namespace novacore::editor {

render::RenderCamera3D initialCamera() {
    render::RenderCamera3D camera;
    camera.enabled=true; camera.position={8,7,-11};
    camera.yawDegrees=-36; camera.pitchDegrees=-25;
    camera.verticalFovDegrees=65; camera.farPlane=250;
    return camera;
}

std::optional<render::RenderCamera3D> parseStudioView(std::span<const char* const> values) {
    auto camera=initialCamera();
    const std::array fields{&camera.position.x,&camera.position.y,&camera.position.z,
                            &camera.yawDegrees,&camera.pitchDegrees,&camera.verticalFovDegrees};
    if (values.size()!=fields.size()) return {};
    for (std::size_t i=0;i<fields.size();++i) {
        const std::string_view text=values[i];
        const auto end=text.data()+text.size();
        const auto parsed=std::from_chars(text.data(),end,*fields[i]);
        if (parsed.ec!=std::errc{}||parsed.ptr!=end||!std::isfinite(*fields[i])) return {};
        if (i<3&&std::abs(*fields[i])>world::kWorldCoordinateLimit) return {};
    }
    // Match fly navigation and the projection's vertical FOV limits.
    if (std::abs(camera.pitchDegrees)>89||camera.verticalFovDegrees<1||camera.verticalFovDegrees>179) return {};
    camera.yawDegrees=std::remainder(camera.yawDegrees,360.F);
    return camera;
}

const world::WorldObject* playerStart(const world::WorldDocument& document) {
    const auto start=std::ranges::find_if(document.objects,[](const auto& object) {
        const auto* marker=std::get_if<world::WorldMarker>(&object.data);
        const auto p=object.position;
        return marker&&marker->type=="spawn"&&std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);
    });
    return start!=document.objects.end()?&*start:nullptr;
}

bool framePlayerStart(render::RenderCamera3D& camera,const world::WorldDocument& document) {
    const auto* start=playerStart(document);
    if (!start) return false;
    using math::Vec3;
    const auto spawn=start->position;
    float left=spawn.x,right=spawn.x,front=spawn.z,back=spawn.z;
    for (const auto& object:document.objects) {
        const auto* box=std::get_if<world::WorldBox>(&object.data);
        if (!box&&!std::holds_alternative<world::WorldMeshInstance>(object.data)) continue;
        const float width=box?box->halfExtents.x:0;
        const float depth=box?box->halfExtents.z:0;
        left=std::min(left,object.position.x-width);
        right=std::max(right,object.position.x+width);
        front=std::min(front,object.position.z-depth);
        back=std::max(back,object.position.z+depth);
    }

    constexpr float radians=std::numbers::pi_v<float>/180;
    const float dx=0.5F*(left+right)-spawn.x;
    const float dz=0.5F*(front+back)-spawn.z;
    const float inward=std::hypot(dx,dz)>0.01F?std::atan2(dx,dz):camera.yawDegrees*radians;
    const float span=std::clamp(std::max(right-left,back-front)*0.20F,8.0F,22.0F);
    const auto startEye=spawn+Vec3{0,1.65F,0};
    float bestScore=-1;
    auto best=camera;
    // Sample inward approaches first. Nearby boxes govern clearance, while
    // an eye-level fallback keeps enclosed starts beneath their ceiling.
    for (const float angle:{0.F,-35.F,35.F,-70.F,70.F,-105.F,105.F,180.F}) {
        const float yaw=inward+angle*radians;
        const Vec3 direction{std::sin(yaw),0,std::cos(yaw)};
        const auto target=spawn+direction*(span*0.68F)+Vec3{0,1.3F,0};
        for (const bool elevated:{true,false}) {
            const auto eye=elevated?spawn-direction*(0.28F*span)+Vec3{0,2.5F+0.22F*span,0}:startEye;
            const auto look=target-eye;
            const float distance=math::length(look);
            const auto obstacle=world::pickWorldBox(document,eye,look,distance);
            const auto clearance=obstacle?static_cast<float>(obstacle->distance):distance;
            if (clearance<1.0F) continue;

            const auto toStart=startEye-eye;
            const bool startVisible=!elevated||!world::pickWorldBox(document,eye,toStart,math::length(toStart));
            const float score=clearance/distance-std::abs(angle)/720.0F+
                (elevated?(startVisible?0.12F:-0.30F):0);
            if (score<=bestScore) continue;
            bestScore=score;
            best.position=eye;
            best.yawDegrees=std::remainder(yaw/radians,360.0F);
            best.pitchDegrees=std::atan2(look.y,std::hypot(look.x,look.z))/radians;
        }
    }
    if (bestScore<0) return false;
    camera=best;
    return true;
}

void moveCamera(render::RenderCamera3D& camera,const EditorKeymap& bindings,
                const platform::InputSnapshot& keys,float dt) {
    using A=EditorAction;
    using K=platform::InputControlKind;
    if (!std::isfinite(dt)) return;
    const bool precise=bindings.held(A::Precision,keys);
    const float sensitivity=precise?0.035F:0.13F;
    camera.yawDegrees=std::remainder(camera.yawDegrees-
        keys.axisValue({K::MouseAxis,0})*sensitivity,360.0F);
    camera.pitchDegrees=std::clamp(camera.pitchDegrees-
        keys.axisValue({K::MouseAxis,1})*sensitivity,-89.0F,89.0F);
    auto axis=[&](A positive,A negative) {
        return static_cast<float>(bindings.held(positive,keys))-
               static_cast<float>(bindings.held(negative,keys));
    };
    auto travel=camera;
    if (bindings.held(A::LevelFlight,keys)) travel.pitchDegrees=travel.rollDegrees=0;
    const auto basis=render::cameraFrame(travel);
    auto move=basis.forward*axis(A::Forward,A::Backward)+
        basis.right*axis(A::Right,A::Left)+math::Vec3{0,axis(A::Up,A::Down),0};
    const float speed=precise?0.9F:bindings.held(A::Boost,keys)?18.0F:6.0F;
    camera.position=camera.position+move*(speed*std::clamp(dt,0.0F,0.05F)/std::max(1.0F,math::length(move)));
}
void CameraMemory::sync(std::uint64_t current) {
    if (current==generation) return;
    generation=current;
    previous.reset();
    bookmark.reset();
}
bool CameraMemory::back(render::RenderCamera3D& camera) {
    if (!previous) return false;
    std::swap(*previous,camera);
    return true;
}
bool CameraMemory::recall(render::RenderCamera3D& camera) {
    if (!bookmark) return false;
    previous=camera;
    camera=*bookmark;
    return true;
}

void ViewExtent::include(const world::WorldObject& object,const assets::StaticMeshBounds* bounds) {
    using math::Vec3;
    auto center=object.position;
    Vec3 half{0.3F,0.3F,0.3F};
    if (const auto* box=std::get_if<world::WorldBox>(&object.data)) half=box->halfExtents;
    else if (const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);mesh && bounds) {
        const auto axes=gizmoBasis(object,true);
        auto extent=[](Vec3 v) { return Vec3{std::abs(v.x),std::abs(v.y),std::abs(v.z)}; };
        const auto s=mesh->scale,c=bounds->center,h=bounds->halfExtents;
        center=center+axes[0]*(s.x*c.x)+axes[1]*(s.y*c.y)+axes[2]*(s.z*c.z);
        half=extent(axes[0]*(s.x*h.x))+extent(axes[1]*(s.y*h.y))+extent(axes[2]*(s.z*h.z));
    } else if (std::holds_alternative<world::WorldMarker>(object.data)) {
        center.y+=0.4F;
        half.y=0.4F;
    }
    const auto a=center-half,b=center+half;
    if (!populated) { low=a; high=b; populated=true; return; }
    low={std::min(low.x,a.x),std::min(low.y,a.y),std::min(low.z,a.z)};
    high={std::max(high.x,b.x),std::max(high.y,b.y),std::max(high.z,b.z)};
}

bool ViewExtent::frame(render::RenderCamera3D& camera,unsigned width,unsigned height,
                       const Rect& region,bool overhead) const {
    if (!populated || !width || !height || !(region.w>0 && region.h>0)) return false;
    auto next=camera;
    if (overhead) {
        next.yawDegrees=0;
        next.pitchDegrees=-89;
        next.rollDegrees=0;
    }
    const auto basis=render::cameraFrame(next);
    const auto projection=render::cameraProjection(next,width,height);
    const float w=static_cast<float>(width),h=static_cast<float>(height);
    const float x=projection.horizontalRayScale*((2*region.x+region.w)/w-1);
    const float y=projection.verticalRayScale*(1-(2*region.y+region.h)/h);
    const float rx=projection.horizontalRayScale*region.w/w*0.88F;
    const float ry=projection.verticalRayScale*region.h/h*0.88F;
    const auto center=(low+high)*0.5F;
    float distance=1.5F,farOffset=0;
    // At depth d+z an off-centre dock shifts its centre by (x*z,y*z).
    // Solve the side-plane inequalities for all eight corners, leaving a gutter.
    for (unsigned i=0;i<8;++i) {
        const auto v=math::Vec3{i&1?high.x:low.x,i&2?high.y:low.y,i&4?high.z:low.z}-center;
        auto along=[&](math::Vec3 a){return v.x*a.x+v.y*a.y+v.z*a.z;};
        const float z=along(basis.forward);
        distance=std::max({distance,projection.nearPlane+0.1F-z,
            std::abs(along(basis.right)-x*z)/rx-z,std::abs(along(basis.up)-y*z)/ry-z});
        farOffset=std::max(farOffset,z);
    }
    next.position=center-(basis.forward+basis.right*x+basis.up*y)*distance;
    next.farPlane=std::max(next.farPlane,distance+farOffset+10);
    if (!std::isfinite(next.position.lengthSquared()) || !std::isfinite(next.farPlane)) return false;
    camera=next;
    return true;
}

void focusCamera(render::RenderCamera3D& camera,const world::WorldObject& object,
                 unsigned width,unsigned height,const assets::StaticMeshBounds* bounds,const Rect* region) {
    if (!width || !height || (region && (region->w<=0 || region->h<=0))) return;
    auto center=object.position;
    float radius=0.75F;
    if (const auto* box=std::get_if<world::WorldBox>(&object.data))
        radius=std::max(radius,math::length(box->halfExtents));
    if (const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);mesh && bounds) {
        const auto axes=gizmoBasis(object,true);
        const auto scale=mesh->scale;
        center=center+axes[0]*(bounds->center.x*scale.x)+axes[1]*(bounds->center.y*scale.y)
                     +axes[2]*(bounds->center.z*scale.z);
        radius=std::max(radius,math::length(math::Vec3{bounds->halfExtents.x*scale.x,
            bounds->halfExtents.y*scale.y,bounds->halfExtents.z*scale.z}));
    }
    const auto p=render::cameraProjection(camera,width,height);
    const auto basis=render::cameraFrame(camera);
    const float w=static_cast<float>(width),h=static_cast<float>(height);
    const auto visible=region?*region:Rect{0,0,w,h};
    const float x=p.horizontalRayScale*((2*visible.x+visible.w)/w-1);
    const float y=p.verticalRayScale*(1-(2*visible.y+visible.h)/h);
    // Fit a sphere behind all four side planes of the uncovered framebuffer region.
    const auto clearance=[](float midpoint,float halfSpan) {
        const float steepest=std::abs(midpoint)+halfSpan;
        return halfSpan/std::sqrt(1+steepest*steepest);
    };
    const float fit=std::min(clearance(x,p.horizontalRayScale*visible.w/w),
                             clearance(y,p.verticalRayScale*visible.h/h));
    const float distance=radius/fit*1.25F+camera.nearPlane;
    camera.position=center-(basis.forward+basis.right*x+basis.up*y)*distance;
    camera.farPlane=std::max(camera.farPlane,distance+radius+10.0F);
}

} // namespace novacore::editor
