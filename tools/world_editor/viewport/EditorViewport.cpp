#include "viewport/EditorViewport.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "ui/EditorPanels.hpp"
#include "novacore/render/CameraProjection.hpp"
#include "novacore/render/Renderer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace novacore::editor {
using namespace world;
using math::Vec3;

namespace {
using Color = std::array<float, 4>;
constexpr Color gridColor{0.24F, 0.28F, 0.33F, 1};
struct AxisHandle {
    unsigned axis{};
    float x{},y{},dx{},dy{},metres{};
    Color color{};
};
std::vector<AxisHandle> axisHandles(const EditorSession& e,const render::RenderCamera3D& camera,const Layout& l) {
    std::vector<AxisHandle> result;
    const auto* object=findWorldObject(e.doc,e.selected);
    if (!object || !l.w || !l.h) return result;
    const auto frame=render::cameraFrame(camera);
    const auto proj=render::cameraProjection(camera,static_cast<unsigned>(l.w),static_cast<unsigned>(l.h));
    auto dot=[](Vec3 a,Vec3 b){return a.x*b.x+a.y*b.y+a.z*b.z;};
    auto project=[&](Vec3 p)->std::optional<math::Vec2>{
        const auto d=p-camera.position;
        const auto z=dot(d,frame.forward);
        if (z<=proj.nearPlane || z>=proj.farPlane) return {};
        return math::Vec2{l.w*(0.5F+0.5F*dot(d,frame.right)/(z*proj.horizontalRayScale)),
                          l.h*(0.5F-0.5F*dot(d,frame.up)/(z*proj.verticalRayScale))};
    };
    const auto start=project(object->position);
    if (!start || !l.viewport().contains(start->x,start->y)) return result;
    const float metres=std::clamp(dot(object->position-camera.position,frame.forward)*proj.verticalRayScale*150*l.s/l.h,0.2F,50.0F);
    constexpr std::array<Vec3,3> axes{{{1,0,0},{0,1,0},{0,0,1}}};
    constexpr std::array<Color,3> colors{{{0.95F,0.28F,0.28F,1},{0.28F,0.95F,0.42F,1},{0.28F,0.54F,0.95F,1}}};
    for (unsigned i=0;i<3;++i) if (const auto end=project(object->position+axes[i]*metres)) {
        const float dx=end->x-start->x,dy=end->y-start->y;
        if (l.viewport().contains(end->x,end->y) && dx*dx+dy*dy>144*l.s*l.s)
            result.push_back({i,start->x,start->y,dx,dy,metres,colors[i]});
    }
    return result;
}
} // namespace

bool hitAxis(EditorSession& e,const render::RenderCamera3D& c,const Layout& l,float x,float y) {
    for (const auto& a:axisHandles(e,c,l)) {
        const float dx=x-a.x-a.dx,dy=y-a.y-a.dy;
        if (dx*dx+dy*dy<=100*l.s*l.s) {
            e.beginDrag(a.axis,x,y,a.dx,a.dy,a.metres); return true;
        }
    }
    return false;
}

render::RenderFrameInfo frameFor(const EditorSession& e, const render::RenderCamera3D& camera, const Layout& l,bool legacyPanels) {
    render::RenderFrameInfo f;
    f.clearColor={0.12F,0.15F,0.20F,1}; f.camera3D=camera;
    f.lighting.ambientIntensity=0.52F;
    for (int i=-20;i<=20;++i) {
        const float p=static_cast<float>(i);
        f.worldLines.push_back({{-20,0.012F,p},{20,0.012F,p},i==0?Color{0.52F,0.24F,0.24F,1}:gridColor});
        f.worldLines.push_back({{p,0.012F,-20},{p,0.012F,20},i==0?Color{0.24F,0.40F,0.70F,1}:gridColor});
    }
    for (const auto& o:e.doc.objects) {
        const bool selected=o.id==e.selected;
        if (const auto* b=std::get_if<WorldBox>(&o.data)) {
            f.worldBoxes.push_back({o.position,b->halfExtents,
                selected?Color{0.66F,0.45F,0.94F,1}:Color{0.56F,0.62F,0.68F,1}});
        } else if (std::holds_alternative<WorldMarker>(o.data)) {
            const Color c=selected?Color{0.66F,0.45F,0.94F,1}:Color{0.29F,0.85F,0.54F,1};
            f.worldLines.push_back({o.position+Vec3{-0.3F,0.03F,0},o.position+Vec3{0.3F,0.03F,0},c});
            f.worldLines.push_back({o.position+Vec3{0,0.03F,-0.3F},o.position+Vec3{0,0.03F,0.3F},c});
            f.worldLines.push_back({o.position,o.position+Vec3{0,0.8F,0},c});
        }
        // Assets remain unresolved references: never present a proxy as a loaded mesh.
    }
    // Screen-space handles use the same camera projection as world picking.
    for (const auto& a:axisHandles(e,camera,l)) {
        f.debugLines.push_back({a.x,a.y,a.x+a.dx,a.y+a.dy,a.color});
        f.debugRects.push_back({a.x+a.dx-4*l.s,a.y+a.dy-4*l.s,8*l.s,8*l.s,a.color});
    }
    if (legacyPanels) drawPanels(f,e,l);
    return f;
}

// Use exactly the renderer's Vulkan framebuffer ray basis, including its
// right-handed camera convention and downward framebuffer Y.
std::optional<WorldBoxHit> pick(const WorldDocument& doc,const render::RenderCamera3D& c,
                              unsigned w,unsigned h,float x,float y,const WorldMeshResources* meshes) {
    if (!w || !h) return std::nullopt;
    const auto basis=render::skyRayBasis(c,w,h);
    const auto ray=basis.forward+basis.right*(2*x/static_cast<float>(w)-1)+
        basis.down*(2*y/static_cast<float>(h)-1);
    const auto projection=render::cameraProjection(c,w,h);
    const double len=math::length(ray);
    const auto origin=c.position+ray*projection.nearPlane;
    const auto maxDistance=len*(projection.farPlane-projection.nearPlane);
    auto best=pickWorldBox(doc,origin,ray,maxDistance);
    if (meshes) {
        auto hit=meshes->pickMesh(doc,origin,ray,best?best->distance:maxDistance);
        if (hit&&(!best||hit->distance<best->distance||
            (hit->distance==best->distance&&hit->objectId<best->objectId))) return hit;
    }
    return best;
}

} // namespace novacore::editor
