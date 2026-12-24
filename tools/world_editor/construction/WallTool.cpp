#include "construction/WallTool.hpp"
#include "document/EditorSession.hpp"
#include "novacore/render/Renderer.hpp"
#include <array>
#include <cmath>
#include <utility>

namespace novacore::editor {
using math::Vec3;
namespace {
bool finite(Vec3 p) { return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z); }
bool bounded(Vec3 p,Vec3 h) {
    return finite(p)&&finite(h)&&h.x>=0.001&&h.y>=0.001&&h.z>=0.001&&
        std::abs(static_cast<double>(p.x))+h.x<=world::kWorldCoordinateLimit&&
        std::abs(static_cast<double>(p.y))+h.y<=world::kWorldCoordinateLimit&&
        std::abs(static_cast<double>(p.z))+h.z<=world::kWorldCoordinateLimit;
}
}
std::optional<WallSegment> wallSegment(Vec3 start,Vec3 target,float height,float thickness) {
    if (!finite(start)||!finite(target)||start.y!=0||target.y!=0||
        !std::isfinite(height)||!std::isfinite(thickness)||height<0.05F||thickness<0.05F) return {};
    const float dx=target.x-start.x,dz=target.z-start.z;
    const bool alongX=std::abs(dx)>=std::abs(dz);
    const float length=std::abs(alongX?dx:dz);
    if (!std::isfinite(length)||length<0.05F) return {};
    const Vec3 end=alongX?Vec3{target.x,0,start.z}:Vec3{start.x,0,target.z};
    const Vec3 center{start.x+(end.x-start.x)*0.5F,height*0.5F,start.z+(end.z-start.z)*0.5F};
    const Vec3 half=alongX?Vec3{length*0.5F,height*0.5F,thickness*0.5F}:
        Vec3{thickness*0.5F,height*0.5F,length*0.5F};
    if (!bounded(center,half)) return {};
    return WallSegment{center,half,end,length};
}
bool wallClick(EditorSession& e,Vec3 point) {
    auto& w=e.wall;
    if (w.run) return addRunPoint(e,point);
    if (!w.active||!finite(point)||point.y!=0||std::abs(point.x)>world::kWorldCoordinateLimit||
        std::abs(point.z)>world::kWorldCoordinateLimit) return false;
    if (e.doc.objects.size()>=world::kWorldObjectLimit) { e.status="OBJECT LIMIT"; return false; }
    if (!w.start) { w.start=point; e.status=w.room?"ROOM CORNER SET / CLICK OPPOSITE CORNER":"WALL START SET / CLICK END / ESC CANCEL"; return true; }
    if (w.room) {
        const auto geometry=roomGeometry(*w.start,point,w.height,w.thickness,w.roomOptions);
        if (!geometry) { e.status="INVALID ROOM OR DOOR DIMENSIONS"; return false; }
        std::vector<world::WorldObject> parts;
        parts.reserve(geometry->count);
        for (std::size_t i=0;i<geometry->count;++i) {
            const auto& part=geometry->parts[i];
            parts.push_back({{},std::string(part.name),part.center,world::WorldBox{part.halfExtents,true}});
        }
        if (!e.appendObjects(std::move(parts),"BLOCKING ROOM CREATED")) return false;
        w.cancel(); return true;
    }
    const auto segment=wallSegment(*w.start,point,w.height,w.thickness);
    if (!segment) { e.status="INVALID WALL DIMENSIONS OR ENDPOINT"; return false; }
    const auto id=e.newId();
    world::WorldObject object{id,"Wall",segment->center,world::WorldBox{segment->halfExtents,true}};
    if (!e.valid(object)) return false;
    e.commit(e.doc.objects.size(),{},std::move(object),id,"BLOCKING WALL CREATED");
    w.cancel(); // stay in the tool for another independent wall
    return true;
}
void drawWallPreview(const EditorSession& e,render::RenderFrameInfo& f) {
    const auto& w=e.wall;
    if (!w.active) return;
    if (w.run) { drawRunPreview(e,f); return; }
    constexpr std::array<float,4> good{0.32F,0.95F,0.58F,1};
    constexpr std::array<float,4> bad{1,0.30F,0.27F,1};
    constexpr std::array<float,4> anchor{0.95F,0.80F,0.35F,1};
    auto cross=[&](Vec3 p,const std::array<float,4>& color) {
        p.y=0.025F;
        f.worldLines.push_back({p+Vec3{-0.20F,0,0},p+Vec3{0.20F,0,0},color});
        f.worldLines.push_back({p+Vec3{0,0,-0.20F},p+Vec3{0,0,0.20F},color});
    };
    if (w.start) cross(*w.start,anchor);
    if (!w.hover) return;
    if (e.doc.objects.size()>=world::kWorldObjectLimit) { cross(*w.hover,bad); return; }
    if (!w.start) { cross(*w.hover,good); return; }
    auto wire=[&](Vec3 c,Vec3 h) {
        std::array<Vec3,8> corners;
        for (unsigned i=0;i<8;++i) corners[i]=c+Vec3{i&1?h.x:-h.x,i&2?h.y:-h.y,i&4?h.z:-h.z};
        for (unsigned i=0;i<8;++i) for (unsigned axis=0;axis<3;++axis) {
            const unsigned bit=1U<<axis;
            if (!(i&bit)) f.worldLines.push_back({corners[i],corners[i|bit],good});
        }
    };
    if (w.room) {
        const auto geometry=roomGeometry(*w.start,*w.hover,w.height,w.thickness,w.roomOptions);
        if (!geometry||geometry->count>world::kWorldObjectLimit-e.doc.objects.size()) { cross(*w.hover,bad); return; }
        cross(*w.hover,good);
        for (std::size_t i=0;i<geometry->count;++i) wire(geometry->parts[i].center,geometry->parts[i].halfExtents);
        return;
    }
    const auto segment=wallSegment(*w.start,*w.hover,w.height,w.thickness);
    if (!segment) { cross(*w.hover,bad); return; }
    cross(segment->end,good);
    wire(segment->center,segment->halfExtents);
}
} // namespace novacore::editor
