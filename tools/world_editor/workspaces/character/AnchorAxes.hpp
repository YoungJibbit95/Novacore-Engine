#pragma once

#include "workspaces/character/JointAnchor.hpp"
#include "novacore/render/CameraProjection.hpp"
#include "ui/EditorPanels.hpp"

namespace novacore::editor::anchor {
struct Axis {
    Vec3 direction;
    math::Vec2 screen;
    float pixelsPerUnit=0,depthRate=0,extent=0;
    int index=0;

    // Invert the perspective projection of a line through the original anchor.
    // Stop before crossing the projection's vanishing point.
    std::optional<Vec3> displacement(float dx,float dy) const {
        const float distance=dx*screen.x+dy*screen.y;
        const float divisor=pixelsPerUnit-distance*depthRate;
        if (!(divisor>pixelsPerUnit*.05F)) return {};
        return direction*(distance/divisor);
    }
    float distanceSquared(math::Vec2 origin,math::Vec2 cursor) const {
        const float dx=cursor.x-origin.x,dy=cursor.y-origin.y;
        const float t=std::clamp(dx*screen.x+dy*screen.y,14.F,extent);
        return math::Vec2{dx-t*screen.x,dy-t*screen.y}.lengthSquared();
    }
};

inline std::array<Axis,3> projectAxes(const render::RenderCamera3D& camera,unsigned width,unsigned height,
    math::Vec2 pixel,float depth,const Rect& region,const animation::Mat4& space) {
    constexpr std::array<Vec3,3> unit{{{1,0,0},{0,1,0},{0,0,1}}};
    const auto frame=render::cameraFrame(camera);
    const auto projection=render::cameraProjection(camera,width,height);
    std::array<Axis,3> axes{};
    const float focal=.5F*height/projection.verticalRayScale;
    for (int i=0;i<3;++i) {
        auto dir=animation::transformDirection(space,unit[i]);
        const float size=math::length(dir);
        if (!(size>1.e-7F)) continue;
        dir=dir*(1.F/size);
        const float z=dot(dir,frame.forward);
        const float x=focal*dot(dir,frame.right)-(pixel.x-.5F*width)*z;
        const float y=-focal*dot(dir,frame.up)-(pixel.y-.5F*height)*z;
        const float norm=std::hypot(x,y);
        if (!(norm>focal*.12F)) continue; // An end-on axis has no stable screen direction.
        const math::Vec2 screen{x/norm,y/norm};
        float length=std::clamp(.095F*std::min(region.w,region.h),36.F,84.F);
        while (length>=24 && !region.contains(pixel.x+(length+15)*screen.x,pixel.y+(length+15)*screen.y))
            length-=4;
        if (length>=24) axes[i]={dir,screen,norm/depth,z/depth,length,i};
    }
    return axes;
}
} // namespace novacore::editor::anchor
