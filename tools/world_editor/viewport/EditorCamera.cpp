#include "viewport/EditorCamera.hpp"
#include "input/EditorKeymap.hpp"
#include <algorithm>
#include <cmath>

namespace novacore::editor {

render::RenderCamera3D initialCamera() {
    render::RenderCamera3D camera;
    camera.enabled=true; camera.position={8,7,-11};
    camera.yawDegrees=-36; camera.pitchDegrees=-25;
    camera.verticalFovDegrees=65; camera.farPlane=250;
    return camera;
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
