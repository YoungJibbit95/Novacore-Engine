#include "document/EditorSession.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

namespace novacore::editor {
namespace {
using math::Vec3;
using Basis=std::array<Vec3,3>;
constexpr Basis unitAxes{{{1,0,0},{0,1,0},{0,0,1}}};
constexpr float rad=std::numbers::pi_v<float>/180.0F;
Vec3 axisRotate(Vec3 p,unsigned axis,float angle) {
    const float s=std::sin(angle*rad),c=std::cos(angle*rad);
    if (axis==0) return {p.x,c*p.y-s*p.z,s*p.y+c*p.z};
    if (axis==1) return {c*p.x+s*p.z,p.y,-s*p.x+c*p.z};
    return {c*p.x-s*p.y,s*p.x+c*p.y,p.z};
}
Basis orientation(Vec3 r) {
    auto b=unitAxes;
    for (auto& p:b) p=axisRotate(axisRotate(axisRotate(p,2,r.z),0,r.x),1,r.y);
    return b;
}
Vec3 multiply(const Basis& b,Vec3 p) { return b[0]*p.x+b[1]*p.y+b[2]*p.z; }
float quantize(float n,float increment) {
    return increment>0?std::round(n/increment)*increment:n;
}
bool finite(Vec3 p) { return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z); }
bool changedTransform(world::WorldObject& a,world::WorldObject& b) {
    for (unsigned i=0;i<9;++i) {
        const auto* x=EditorSession::component(a,i);
        const auto* y=EditorSession::component(b,i);
        if (x&&y&&*x!=*y) return true;
    }
    return false;
}
}
std::array<math::Vec3,3> gizmoBasis(const world::WorldObject& object,bool local) {
    if (local) if (const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data))
        return orientation(mesh->rotationDegrees);
    return unitAxes;
}
math::Vec3 rotatedEuler(math::Vec3 original,unsigned axis,float degrees,bool local) {
    if (axis>=3||!std::isfinite(degrees)||!finite(original)||degrees==0) return original;
    const auto start=orientation(original);
    Basis b;
    for (unsigned i=0;i<3;++i)
        b[i]=local?multiply(start,axisRotate(unitAxes[i],axis,degrees)):axisRotate(start[i],axis,degrees);
    // Extract Y-X-Z Euler angles, including both pitch singularities.
    const float pitch=std::asin(std::clamp(-b[2].y,-1.0F,1.0F));
    if (std::hypot(b[2].x,b[2].z)>1.e-5F)
        return {pitch/rad,std::atan2(b[2].x,b[2].z)/rad,std::atan2(b[0].y,b[1].y)/rad};
    return {pitch/rad,std::atan2(-b[0].z,b[0].x)/rad,0};
}
void EditorSession::beginDrag(unsigned axis,float mx,float my,float dx,float dy,float metres) {
    if (axis>=3) return;
    GizmoConstraint c;
    c.axis=axis; c.direction=unitAxes[axis]; c.dx=dx; c.dy=dy; c.units=metres;
    beginGizmoDrag(c,mx,my);
}
void EditorSession::beginGizmoDrag(const GizmoConstraint& c,float mx,float my) {
    auto* current=object();
    if (!current||drag||c.mode==GizmoMode::Select||c.axis>3||
        !std::isfinite(mx)||!std::isfinite(my)||!std::isfinite(c.increment)||c.increment<0||
        !std::isfinite(c.units)||c.units<=0||!finite(c.direction)||!finite(c.secondDirection)||
        !finite(c.radial)) return;
    if (c.mode==GizmoMode::Rotate&&(c.axis>=3||!std::holds_alternative<world::WorldMeshInstance>(current->data))) return;
    if (c.mode==GizmoMode::Scale&&!std::holds_alternative<world::WorldMeshInstance>(current->data)&&
        !std::holds_alternative<world::WorldBox>(current->data)) return;
    if (c.mode==GizmoMode::Translate&&c.axis>=3) return;
    numericRow.reset();
    AxisDrag gesture{*current,c,mx,my,{}};
    if (c.mode==GizmoMode::Translate && order_.size()>1) {
        gesture.group=translationTargets();
        if (gesture.group.empty()) return;
    }
    drag=std::move(gesture);
}
void EditorSession::updateDrag(float mx,float my) {
    if (!drag) return;
    if (!std::isfinite(mx)||!std::isfinite(my)) { finishDrag(true); return; }
    auto* current=object();
    if (!current||current->id!=drag->original.id) return;
    const auto& d=*drag;
    const auto& c=d.constraint;
    if (c.mode==GizmoMode::Rotate) return; // viewport supplies a signed plane angle
    const float x=mx-d.mouseX,y=my-d.mouseY;
    const float length2=c.dx*c.dx+c.dy*c.dy;
    if (!std::isfinite(length2)||length2<1) return;
    float a=(x*c.dx+y*c.dy)/length2,b=0;
    if (c.mode==GizmoMode::Translate&&c.secondary<3) {
        const float det=c.dx*c.dy2-c.dy*c.dx2;
        if (std::abs(det)<1) return;
        a=(x*c.dy2-y*c.dx2)/det; b=(c.dx*y-c.dy*x)/det;
    }
    if (!drag->group.empty()) {
        const auto offset=c.direction*quantize(a*c.units,c.increment)+
            c.secondDirection*quantize(b*c.units,c.increment);
        if (!prepareTranslation(drag->group,offset)) {
            auto error=std::move(status);
            finishDrag(true);
            status=std::move(error);
            return;
        }
        // Publish only after the last member has passed world validation.
        for (const auto& delta:drag->group) doc.objects[delta.index].position=delta.after->position;
        status="MOVE SELECTION / RELEASE TO APPLY / ESC TO CANCEL";
        return;
    }
    auto candidate=d.original;
    if (c.mode==GizmoMode::Translate) {
        candidate.position=candidate.position+c.direction*quantize(a*c.units,c.increment)+
            c.secondDirection*quantize(b*c.units,c.increment);
    } else if (c.mode==GizmoMode::Scale) {
        const float factor=1+quantize(a,c.increment);
        if (!std::isfinite(factor)||factor<=0) { status="INVALID POSITIVE SCALE"; return; }
        const unsigned start=std::holds_alternative<world::WorldMeshInstance>(candidate.data)?6:3;
        for (unsigned i=0;i<3;++i) if (c.axis==3||c.axis==i)
            if (auto* value=component(candidate,start+i)) *value*=factor;
    }
    if (valid(candidate)) { *current=std::move(candidate); status="TRANSFORM / RELEASE TO APPLY"; }
}
void EditorSession::updateRotationDrag(float degrees) {
    if (!drag||drag->constraint.mode!=GizmoMode::Rotate||!std::isfinite(degrees)) return;
    auto* current=object();
    if (!current||current->id!=drag->original.id) return;
    auto candidate=drag->original;
    auto& mesh=std::get<world::WorldMeshInstance>(candidate.data);
    mesh.rotationDegrees=rotatedEuler(mesh.rotationDegrees,drag->constraint.axis,
        quantize(degrees,drag->constraint.increment),drag->constraint.local);
    if (valid(candidate)) { *current=std::move(candidate); status="ROTATE / RELEASE TO APPLY"; }
}
void EditorSession::finishDrag(bool cancel) {
    if (!drag) return;
    if (!drag->group.empty()) {
        auto group=std::move(drag->group);
        drag.reset();
        for (const auto& delta:group) doc.objects[delta.index].position=delta.before->position;
        if (cancel) { status="MOVE CANCELLED"; return; }
        commitTranslation(std::move(group));
        return;
    }
    auto original=std::move(drag->original);
    drag.reset();
    auto* current=object();
    if (!current||current->id!=original.id) return;
    auto changed=*current;
    *current=original;
    if (cancel) { status="TRANSFORM CANCELLED"; return; }
    if (changedTransform(original,changed))
        commit(static_cast<std::size_t>(current-doc.objects.data()),std::move(original),std::move(changed),selected,"TRANSFORMED");
}
} // namespace novacore::editor
