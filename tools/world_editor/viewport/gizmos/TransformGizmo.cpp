#include "viewport/gizmos/TransformGizmo.hpp"
#include "document/EditorSession.hpp"
#include "document/GroupTransform.hpp"
#include "ui/EditorPanels.hpp"
#include "novacore/render/CameraProjection.hpp"
#include "novacore/render/Renderer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>

namespace novacore::editor {
namespace {
using math::Vec2;
using math::Vec3;
using Color=std::array<float,4>;
constexpr std::array<Color,3> colors{{{0.95F,0.28F,0.28F,1},{0.28F,0.95F,0.42F,1},{0.28F,0.54F,0.95F,1}}};
constexpr Color gold{1,0.82F,0.30F,1};
constexpr unsigned segments=48;
float dot(Vec3 a,Vec3 b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
Vec3 cross(Vec3 a,Vec3 b) { return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x}; }
Vec2 add(Vec2 a,Vec2 b,float t=1) { return {a.x+b.x*t,a.y+b.y*t}; }
Vec2 sub(Vec2 a,Vec2 b) { return {a.x-b.x,a.y-b.y}; }
float distance2(Vec2 a,Vec2 b) { return sub(a,b).lengthSquared(); }
struct View {
    const render::RenderCamera3D& camera;
    const Layout& layout;
    render::CameraFrame frame;
    render::CameraProjection projection;
    explicit View(const render::RenderCamera3D& c,const Layout& l):camera(c),layout(l),
        frame(render::cameraFrame(c)),projection(render::cameraProjection(c,static_cast<unsigned>(l.w),static_cast<unsigned>(l.h))) {}
    std::optional<Vec2> project(Vec3 p) const {
        const auto d=p-camera.position;
        const float z=dot(d,frame.forward);
        if (!layout.w||!layout.h||z<=projection.nearPlane||z>=projection.farPlane) return {};
        const Vec2 v{layout.w*(0.5F+0.5F*dot(d,frame.right)/(z*projection.horizontalRayScale)),
            layout.h*(0.5F-0.5F*dot(d,frame.up)/(z*projection.verticalRayScale))};
        if (!layout.viewport().contains(v.x,v.y)) return {};
        return v;
    }
    std::optional<Vec3> radial(Vec3 center,Vec3 axis,float x,float y) const {
        if (!layout.w||!layout.h) return {};
        const auto ray=frame.forward+frame.right*((2*x/layout.w-1)*projection.horizontalRayScale)-
            frame.up*((2*y/layout.h-1)*projection.verticalRayScale);
        const float denom=dot(ray,axis);
        if (std::abs(denom)<1.e-5F) return {};
        const float t=dot(center-camera.position,axis)/denom;
        if (!std::isfinite(t)||t<projection.nearPlane||t>projection.farPlane) return {};
        const auto p=camera.position+ray*t-center;
        const float len=math::length(p);
        if (!std::isfinite(len)||len<1.e-4F) return {};
        return p*(1/len);
    }
};
enum class Shape { Axis, Plane, Ring, Uniform };
struct Handle {
    GizmoConstraint constraint;
    Shape shape=Shape::Axis;
    std::array<Vec2,segments+1> points{};
    unsigned count{};
    Color color{};
};
struct Geometry {
    std::array<Handle,7> handles{};
    unsigned count{};
    void add(const Handle& h) { if (count<handles.size()) handles[count++]=h; }
};
// Projected wires stay readable through the source mesh. A square on the
// upper face selects exactly that part without moving the parent model.
group::Colliders visibleBodies(const EditorSession& e) {
    if (e.projectMapSource||e.pendingMesh||e.wall.active||e.selected.empty()) return {};
    const auto* active=world::findWorldObject(e.doc,e.selected);
    if (!active) return {};
    const auto* parent=group::colliderModel(e.doc,*active);
    return group::colliders(e.doc,parent?*parent:*active);
}
std::optional<Vec2> bodyHandle(const View& view,const WorldObject& o) {
    return view.project(o.position+Vec3{0,std::get<world::WorldBox>(o.data).halfExtents.y,0});
}
void drawBodies(const EditorSession& e,const View& view,render::RenderFrameInfo& frame) {
    for (const auto* o:visibleBodies(e)) {
        if (!o) continue;
        const auto half=std::get<world::WorldBox>(o->data).halfExtents;
        const auto color=e.selected==o->id?gold:Color{.12F,.94F,.96F,1.F};
        std::array<std::optional<Vec2>,8> corners;
        for (unsigned i=0;i<8;++i)
            corners[i]=view.project(o->position+Vec3{i&1?half.x:-half.x,i&2?half.y:-half.y,i&4?half.z:-half.z});
        for (unsigned i=0;i<8;++i) for (unsigned bit:{1U,2U,4U}) {
            if (i&bit) continue;
            const auto& a=corners[i]; const auto& b=corners[i|bit];
            if (a&&b) frame.debugLines.push_back({a->x,a->y,b->x,b->y,color});
        }
        if (auto h=bodyHandle(view,*o);h&&e.selected!=o->id) {
            const auto r=5.F*view.layout.s;
            frame.debugRects.push_back({h->x-r-1,h->y-r-1,2*r+2,2*r+2,{.02F,.07F,.08F,1}});
            frame.debugRects.push_back({h->x-r,h->y-r,2*r,2*r,color});
        }
    }
}
Geometry geometry(const EditorSession& e,const View& view) {
    Geometry result;
    const auto* object=world::findWorldObject(e.doc,e.selected);
    const auto mode=e.gizmo.mode;
    if (!object||mode==GizmoMode::Select||e.pendingMesh||e.wall.active||!view.layout.h) return result;
    const bool mesh=std::holds_alternative<world::WorldMeshInstance>(object->data);
    const bool box=std::holds_alternative<world::WorldBox>(object->data);
    const bool groupYaw=mode==GizmoMode::Rotate&&e.selectionOrder().size()>1&&!e.projectMapSource;
    if ((mode==GizmoMode::Rotate&&!mesh&&!(box&&groupYaw))||(mode==GizmoMode::Scale&&!mesh&&!box)) return result;
    // Nonuniform world-axis scaling of a rotated mesh would require shear.
    // Scale is always in actual local component axes; boxes remain axis aligned.
    const bool local=mesh&&!groupYaw&&(e.gizmo.local||mode==GizmoMode::Scale);
    const auto basis=gizmoBasis(*object,local);
    const auto center=view.project(object->position);
    if (!center) return result;
    const float size=view.layout.s;
    const float metres=std::clamp(dot(object->position-view.camera.position,view.frame.forward)*
        view.projection.verticalRayScale*150*size/view.layout.h,0.2F,50.0F);
    std::array<std::optional<Vec2>,3> delta;
    for (unsigned i=0;i<3;++i) {
        if (groupYaw&&i!=1) continue;
        GizmoConstraint c; c.mode=mode; c.axis=i; c.local=local; c.direction=basis[i];
        c.increment=mode==GizmoMode::Translate?e.gizmo.translationStep:mode==GizmoMode::Rotate?e.gizmo.angleStep:e.gizmo.scaleStep;
        Handle h; h.constraint=c; h.color=colors[i];
        if (mode==GizmoMode::Rotate) {
            const auto eye=view.camera.position-object->position;
            if (std::abs(dot(eye,basis[i]))<0.12F*math::length(eye)) continue;
            h.shape=Shape::Ring;
            for (unsigned j=0;j<=segments;++j) {
                const float a=2*std::numbers::pi_v<float>*j/segments;
                const auto p=view.project(object->position+
                    (basis[(i+1)%3]*std::cos(a)+basis[(i+2)%3]*std::sin(a))*metres);
                if (!p) break;
                h.points[h.count++]=*p;
            }
            if (h.count==segments+1) result.add(h);
        } else if (const auto end=view.project(object->position+basis[i]*metres)) {
            const auto d=sub(*end,*center);
            if (d.lengthSquared()<=144*size*size) continue;
            delta[i]=d;
            h.constraint.dx=d.x; h.constraint.dy=d.y; h.constraint.units=metres;
            h.points[0]=*center; h.points[1]=*end; h.count=2;
            result.add(h);
        }
    }
    if (mode==GizmoMode::Translate) {
        for (unsigned i=0;i<3;++i) for (unsigned j=i+1;j<3;++j) {
            if (!delta[i]||!delta[j]) continue;
            const auto a=*delta[i],b=*delta[j];
            const float det=a.x*b.y-a.y*b.x;
            if (std::abs(det)<0.22F*std::sqrt(a.lengthSquared()*b.lengthSquared())) continue;
            Handle h; h.shape=Shape::Plane; h.color=colors[3-i-j];
            h.constraint.mode=mode; h.constraint.axis=i; h.constraint.secondary=j;
            h.constraint.direction=basis[i]; h.constraint.secondDirection=basis[j];
            h.constraint.dx=a.x; h.constraint.dy=a.y; h.constraint.dx2=b.x; h.constraint.dy2=b.y;
            h.constraint.units=metres; h.constraint.increment=e.gizmo.translationStep;
            h.points[0]=add(add(*center,a,0.26F),b,0.26F);
            h.points[1]=add(add(*center,a,0.54F),b,0.26F);
            h.points[2]=add(add(*center,a,0.54F),b,0.54F);
            h.points[3]=add(add(*center,a,0.26F),b,0.54F);
            h.points[4]=h.points[0]; h.count=5;
            bool visible=true;
            for (unsigned k=0;k<h.count;++k) visible&=view.layout.viewport().contains(h.points[k].x,h.points[k].y);
            if (visible) result.add(h);
        }
    } else if (mode==GizmoMode::Scale) {
        Handle h; h.shape=Shape::Uniform; h.color={0.92F,0.92F,0.92F,1};
        h.constraint.mode=mode; h.constraint.axis=3; h.constraint.local=true;
        h.constraint.dx=70*size; h.constraint.dy=-70*size; h.constraint.increment=e.gizmo.scaleStep;
        h.points[0]=*center; h.count=1; result.add(h);
    }
    return result;
}
float segmentDistance2(Vec2 p,Vec2 a,Vec2 b) {
    const auto v=sub(b,a),w=sub(p,a);
    const float n=v.lengthSquared();
    const float t=n>0?std::clamp((v.x*w.x+v.y*w.y)/n,0.0F,1.0F):0;
    return distance2(p,add(a,v,t));
}
float hitDistance(const Handle& h,Vec2 p) {
    if (h.shape==Shape::Axis||h.shape==Shape::Uniform) return distance2(p,h.points[h.count-1]);
    if (h.shape==Shape::Plane) {
        // Convex projected parallelogram, either winding.
        bool positive=false,negative=false;
        for (unsigned i=0;i<4;++i) {
            const auto v=sub(h.points[i+1],h.points[i]),w=sub(p,h.points[i]);
            const float side=v.x*w.y-v.y*w.x;
            positive|=side>0; negative|=side<0;
        }
        if (positive&&negative) return std::numeric_limits<float>::infinity();
        const auto mid=add(h.points[0],sub(h.points[2],h.points[0]),0.5F);
        return distance2(p,mid)*0.01F;
    }
    float best=std::numeric_limits<float>::infinity();
    for (unsigned j=1;j<h.count;++j) best=std::min(best,segmentDistance2(p,h.points[j-1],h.points[j]));
    return best;
}
const Handle* hit(const Geometry& g,Vec2 p,float size) {
    const Handle* chosen=nullptr;
    float best=100*size*size;
    for (unsigned i=0;i<g.count;++i) {
        const auto& h=g.handles[i];
        const float d=hitDistance(h,p);
        if (d<best) { best=d; chosen=&h; }
    }
    return chosen;
}
}
bool hitGizmo(EditorSession& e,const render::RenderCamera3D& camera,const Layout& l,float x,float y) {
    const View view(camera,l);
    const auto g=geometry(e,view);
    if (const auto* h=hit(g,{x,y},l.s)) {
        if (group::protectedSelection(e)) return true;
        auto c=h->constraint;
        if (c.mode==GizmoMode::Rotate) {
            const auto* o=e.object();
            if (!o) return false;
            const auto radial=view.radial(o->position,c.direction,x,y);
            if (!radial) return false;
            c.radial=*radial;
        }
        e.beginGizmoDrag(c,x,y);
        return true; // A rejected group edit must not fall through to picking.
    }
    for (const auto* o:visibleBodies(e)) if (o&&e.selected!=o->id) {
        const auto target=bodyHandle(view,*o);
        if (target&&distance2({x,y},*target)<=64*l.s*l.s) {
            e.select(o->id);
            e.gizmo.mode=GizmoMode::Translate;
            return true;
        }
    }
    return false;
}
void updateGizmo(EditorSession& e,const render::RenderCamera3D& camera,const Layout& l,float x,float y) {
    if (!e.drag) return;
    const auto& d=*e.drag;
    if (d.constraint.mode!=GizmoMode::Rotate) { e.updateDrag(x,y); return; }
    const View view(camera,l);
    if (const auto radial=view.radial(d.original.position,d.constraint.direction,x,y)) {
        const float a=std::atan2(dot(d.constraint.direction,cross(d.constraint.radial,*radial)),
            dot(d.constraint.radial,*radial))*180/std::numbers::pi_v<float>;
        e.updateRotationDrag(a);
    }
}
void drawGizmo(const EditorSession& e,const render::RenderCamera3D& camera,const Layout& l,
    render::RenderFrameInfo& f,float mx,float my) {
    const View view(camera,l);
    drawBodies(e,view,f);
    const auto g=geometry(e,view);
    const auto* hovered=hit(g,{mx,my},l.s);
    for (unsigned i=0;i<g.count;++i) {
        const auto& h=g.handles[i];
        const bool active=e.drag&&e.drag->constraint.axis==h.constraint.axis&&
            e.drag->constraint.secondary==h.constraint.secondary;
        const auto color=active||hovered==&h?gold:h.color;
        for (unsigned j=1;j<h.count;++j) f.debugLines.push_back({h.points[j-1].x,h.points[j-1].y,h.points[j].x,h.points[j].y,color});
        if (h.shape==Shape::Axis||h.shape==Shape::Uniform) {
            const auto p=h.points[h.count-1];
            f.debugRects.push_back({p.x-4*l.s,p.y-4*l.s,8*l.s,8*l.s,color});
        }
    }
}
} // namespace novacore::editor
