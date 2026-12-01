#include "construction/RoomTool.hpp"
#include "novacore/world/WorldDocument.hpp"
#include <algorithm>
#include <cmath>

namespace novacore::editor {
namespace {
bool finite(math::Vec3 p) { return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z); }
bool fits(math::Vec3 p,math::Vec3 h) {
    return finite(p)&&finite(h)&&h.x>=0.001F&&h.y>=0.001F&&h.z>=0.001F&&
        std::abs(static_cast<double>(p.x))+h.x<=world::kWorldCoordinateLimit&&
        std::abs(static_cast<double>(p.y))+h.y<=world::kWorldCoordinateLimit&&
        std::abs(static_cast<double>(p.z))+h.z<=world::kWorldCoordinateLimit;
}
}
std::optional<RoomGeometry> roomGeometry(math::Vec3 start,math::Vec3 target,
    float height,float thickness,const RoomOptions& options) {
    if (!finite(start)||!finite(target)||start.y!=0||target.y!=0||
        !std::isfinite(height)||height<0.5F||!std::isfinite(thickness)||thickness<0.05F||
        !std::isfinite(options.floorThickness)||options.floorThickness<0.05F) return {};
    const float x0=std::min(start.x,target.x),x1=std::max(start.x,target.x);
    const float z0=std::min(start.z,target.z),z1=std::max(start.z,target.z);
    const float width=x1-x0,depth=z1-z0;
    if (!std::isfinite(width)||!std::isfinite(depth)||width<2*thickness+0.1F||depth<2*thickness+0.1F) return {};
    if (options.doorway&&(!std::isfinite(options.doorWidth)||!std::isfinite(options.doorHeight)||
        options.doorWidth<0.1F||options.doorHeight<0.1F||width-options.doorWidth<2*thickness+0.1F||
        height-options.doorHeight<0.05F)) return {};
    const float cx=x0+width*0.5F,cz=z0+depth*0.5F,ht=thickness*0.5F,hh=height*0.5F;
    RoomGeometry result; result.width=width; result.depth=depth;
    bool valid=true;
    auto add=[&](std::string_view name,math::Vec3 p,math::Vec3 h) {
        if (result.count>=result.parts.size()||!fits(p,h)) { valid=false; return; }
        result.parts[result.count++]={name,p,h};
    };
    add("Room floor",{cx,-options.floorThickness*0.5F,cz},{width*0.5F,options.floorThickness*0.5F,depth*0.5F});
    add("Room left wall",{x0+ht,hh,cz},{ht,hh,(depth-2*thickness)*0.5F});
    add("Room right wall",{x1-ht,hh,cz},{ht,hh,(depth-2*thickness)*0.5F});
    add("Room rear wall",{cx,hh,z1-ht},{width*0.5F,hh,ht});
    if (options.doorway) {
        const float side=(width-options.doorWidth)*0.5F;
        add("Door left wall",{x0+side*0.5F,hh,z0+ht},{side*0.5F,hh,ht});
        add("Door right wall",{x1-side*0.5F,hh,z0+ht},{side*0.5F,hh,ht});
        const float lintel=height-options.doorHeight;
        add("Door lintel",{cx,options.doorHeight+lintel*0.5F,z0+ht},{options.doorWidth*0.5F,lintel*0.5F,ht});
    } else add("Room front wall",{cx,hh,z0+ht},{width*0.5F,hh,ht});
    if (options.ceiling)
        add("Room ceiling",{cx,height+options.floorThickness*0.5F,cz},
            {width*0.5F,options.floorThickness*0.5F,depth*0.5F});
    if (!valid) return {};
    return result;
}
}
