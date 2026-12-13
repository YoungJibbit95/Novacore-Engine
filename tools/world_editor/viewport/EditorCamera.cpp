#include "viewport/EditorCamera.hpp"
#include "input/EditorKeymap.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace novacore::editor {

render::RenderCamera3D initialCamera() {
    render::RenderCamera3D camera;
    camera.enabled=true; camera.position={8,7,-11};
    camera.yawDegrees=-36; camera.pitchDegrees=-25;
    camera.verticalFovDegrees=65; camera.farPlane=250;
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
    camera.yawDegrees=std::remainder(camera.yawDegrees-
        keys.axisValue({K::MouseAxis,0})*0.13F,360.0F);
    camera.pitchDegrees=std::clamp(camera.pitchDegrees-
        keys.axisValue({K::MouseAxis,1})*0.13F,-89.0F,89.0F);
    auto axis=[&](A positive,A negative) {
        return static_cast<float>(bindings.held(positive,keys))-
               static_cast<float>(bindings.held(negative,keys));
    };
    const auto basis=render::cameraFrame(camera);
    auto move=basis.forward*axis(A::Forward,A::Backward)+
        basis.right*axis(A::Right,A::Left)+math::Vec3{0,axis(A::Up,A::Down),0};
    const float speed=bindings.held(A::Boost,keys)?18.0F:6.0F;
    camera.position=camera.position+move*(speed*std::clamp(dt,0.0F,0.05F)/std::max(1.0F,math::length(move)));
}
void focusCamera(render::RenderCamera3D& camera,const world::WorldObject& object,
                 unsigned width,unsigned height) {
    float radius=0.75F;
    if (const auto* box=std::get_if<world::WorldBox>(&object.data))
        radius=std::max(radius,math::length(box->halfExtents));
    const auto p=render::cameraProjection(camera,width,height);
    const float narrow=std::min(p.horizontalRayScale,p.verticalRayScale);
    const float sinHalf=narrow/std::sqrt(1.0F+narrow*narrow);
    const float distance=radius/std::max(0.01F,sinHalf)*1.25F+camera.nearPlane;
    camera.position=object.position-render::cameraFrame(camera).forward*distance;
    camera.farPlane=std::max(camera.farPlane,distance+radius+10.0F);
}

} // namespace novacore::editor
