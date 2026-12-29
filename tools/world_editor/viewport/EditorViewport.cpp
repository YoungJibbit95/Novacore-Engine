#include "viewport/EditorViewport.hpp"
#include "viewport/gizmos/TransformGizmo.hpp"
#include "assets/WorldMeshResources.hpp"
#ifdef NOVACORE_EDITOR_PROJECT_MAP
#include "novacore/editor/ProjectMapFormat.hpp"
#endif
#include "document/EditorSession.hpp"
#include "document/ArrangeSelection.hpp"
#include "document/CollisionIndex.hpp"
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
constexpr Color legacyGrid{0.24F,0.28F,0.33F,1};
constexpr Color slate{0.095F,0.108F,0.139F,1};
constexpr Color gridMinor{0.075F,0.130F,0.163F,1};
constexpr Color gridMajor{0.135F,0.235F,0.281F,1};
constexpr Color selection{0.64F,0.27F,1.0F,1};
} // namespace

void drawSelectionBounds(render::RenderFrameInfo& frame,const world::WorldObject& object,
                         Vec3 localCenter,Vec3 localHalfExtents) {
    const auto* mesh=std::get_if<WorldMeshInstance>(&object.data);
    const Vec3 scale=mesh?mesh->scale:Vec3{1,1,1};
    const auto axes=gizmoBasis(object,true);
    std::array<Vec3,8> corners;
    for (unsigned i=0;i<corners.size();++i) {
        const float x=localCenter.x+((i&1U)?localHalfExtents.x:-localHalfExtents.x);
        const float y=localCenter.y+((i&2U)?localHalfExtents.y:-localHalfExtents.y);
        const float z=localCenter.z+((i&4U)?localHalfExtents.z:-localHalfExtents.z);
        corners[i]=object.position+axes[0]*(x*scale.x)+axes[1]*(y*scale.y)+axes[2]*(z*scale.z);
    }
    for (unsigned i=0;i<corners.size();++i) {
        for (const unsigned bit:{1U,2U,4U}) {
            if (!(i&bit)) frame.worldLines.push_back({corners[i],corners[i|bit],selection});
        }
    }
}

bool hitAxis(EditorSession& e,const render::RenderCamera3D& c,const Layout& l,float x,float y) {
    return hitGizmo(e,c,l,x,y);
}

render::RenderFrameInfo frameFor(const EditorSession& e, const render::RenderCamera3D& camera, const Layout& l,
                                 bool legacyPanels,float mouseX,float mouseY,const WorldMeshResources* meshes,
                                 const Arrangement* draft) {
    render::RenderFrameInfo f;
    f.clearColor=legacyPanels?Color{0.12F,0.15F,0.20F,1}:Color{0.023F,0.026F,0.036F,1};
    f.camera3D=camera;
    f.lighting.ambientIntensity=0.52F;
    if (!legacyPanels) {
        f.lighting.sunDirection={-0.44F,0.78F,-0.46F};
        f.lighting.ambientIntensity=0.45F;
        f.lighting.fillDirection={0.72F,0.36F,0.59F};
        f.lighting.fillIntensity=0.34F;
        f.lighting.rimIntensity=0.22F;
    }
    for (int i=-20;i<=20;++i) {
        const float p=static_cast<float>(i);
        const auto grid=legacyPanels?legacyGrid:(i%5==0?gridMajor:gridMinor);
        f.worldLines.push_back({{-20,0.012F,p},{20,0.012F,p},i==0?Color{0.52F,0.24F,0.24F,1}:grid});
        f.worldLines.push_back({{p,0.012F,-20},{p,0.012F,20},i==0?Color{0.24F,0.40F,0.70F,1}:grid});
    }
    if (draft&&draft->assembly&&draft->instance.empty()&&draft->sourceBounds.populated) {
        const auto lift=Vec3{0,.08F,0};
        const auto color=draft->ready()?Color{.3F,1.F,.76F,1}:Color{1,.48F,.18F,1};
        f.worldLines.push_back({draft->start+lift,draft->end+lift,color});
        for (const auto point:{draft->start,draft->end})
            f.worldLines.push_back({point,point+Vec3{0,1.2F,0},color});
    }
    group::CollisionIndex colliders(e.doc);
    for (const auto& o:e.doc.objects) {
        if (draft&&draft->hides(e,o)) continue;
        const bool selected=e.outline(o.id);
        if (const auto* b=std::get_if<WorldBox>(&o.data)) {
            // The linked mesh supplies the visible surface. The gizmo pass
            // draws the editable wireframe through it for the active family.
            if (!e.projectMapSource&&colliders.contains(o)) continue;
#ifdef NOVACORE_EDITOR_PROJECT_MAP
            if (e.projectMapSource&&isProjectCollisionProxy(o)) {
                if (selected) drawSelectionBounds(f,o,{},b->halfExtents);
                continue;
            }
#endif
            const auto color=legacyPanels?(selected?Color{0.66F,0.45F,0.94F,1}:Color{0.56F,0.62F,0.68F,1}):slate;
            if (!meshes||!meshes->appendTexturedBox(o,f)) f.worldBoxes.push_back({o.position,b->halfExtents,color});
            if (selected&&(!legacyPanels||!o.textureAssetId.empty())) drawSelectionBounds(f,o,{},b->halfExtents);
        } else if (std::holds_alternative<WorldMarker>(o.data)) {
            const Color c=legacyPanels&&selected?Color{0.66F,0.45F,0.94F,1}:Color{0.29F,0.85F,0.54F,1};
            f.worldLines.push_back({o.position+Vec3{-0.3F,0.03F,0},o.position+Vec3{0.3F,0.03F,0},c});
            f.worldLines.push_back({o.position+Vec3{0,0.03F,-0.3F},o.position+Vec3{0,0.03F,0.3F},c});
            f.worldLines.push_back({o.position,o.position+Vec3{0,0.8F,0},c});
            if (selected&&!legacyPanels) drawSelectionBounds(f,o,{0,0.4F,0},{0.3F,0.4F,0.3F});
        } else if (selected && o.id!=e.selected && meshes && std::holds_alternative<WorldMeshInstance>(o.data)) {
            // The mesh resource pass already outlines the active instance.
            if (const auto* bounds=meshes->localBounds(o))
                drawSelectionBounds(f,o,bounds->center,bounds->halfExtents);
        }
        // Assets remain unresolved references: never present a proxy as a loaded mesh.
    }
    // Screen-space handles use the same camera projection as world picking.
    if (!draft) drawGizmo(e,camera,l,f,mouseX,mouseY);
    drawWallPreview(e,f);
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
    if (best) if (const auto* box=findWorldObject(doc,best->objectId))
        if (const auto* model=group::colliderModel(doc,*box)) best->objectId=model->id;
    return best;
}

} // namespace novacore::editor
