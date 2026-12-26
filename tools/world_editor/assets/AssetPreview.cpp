#include "assets/AssetPreview.hpp"
#include "assets/SurfacePreview.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include "novacore/assets/WorldSurface.hpp"
#include "novacore/render/CameraProjection.hpp"
#include "ui/EditorPanels.hpp"
#include <algorithm>
#include <cmath>
#include <memory>

namespace novacore::editor {
AssetPreview::~AssetPreview() { close(); }
void AssetPreview::close() {
    if (handle_.isValid()) renderer_.releaseMeshResource(handle_);
    handle_={}; id_.clear(); error_.clear(); surface_=false;
}
bool AssetPreview::open(const AssetBrowser& browser,std::string_view id) {
    if (active()&&id==id_) { error_.clear(); return true; }
    const auto* record=browser.find(id);
    const bool surface=record && record->kind==assets::AssetKind::Texture;
    auto mesh=std::make_shared<assets::GltfMeshData>();
    PreviewBounds bounds;
    if (surface) {
        // Same texture validation, PBR companions and UVs as a real World box.
        assets::WorldSurfaceMaterial material;
        if (auto error=browser.loadSurfaceMaterial(id,material)) { error_=*error; return false; }
        if (auto error=assets::makeTexturedWorldBox(material,1,*mesh)) { error_=*error; return false; }
        bounds.center={};
        bounds.halfExtents={0.5F,0.5F,0.5F};
    } else if (auto error=browser.loadStaticPreview(id,*mesh,bounds)) { error_=*error; return false; }
    // Prepare before replacing the previous resource; failed load preserves it.
    auto next=renderer_.registerSharedStaticMesh("studio-preview:"+std::string(id),mesh);
    if (!next.isValid()) { error_="Renderer rejected preview mesh"; return false; }
    close(); handle_=next; bounds_=bounds; id_=id; surface_=surface; yaw=-36; pitch=-20; zoom=1;
    return true;
}
render::RenderFrameInfo makePreviewFrame(const PreviewBounds& bounds,float yaw,float pitch,float zoom,unsigned width,unsigned height,const Rect& region) {
    render::RenderFrameInfo frame;
    frame.clearColor={0.12F,0.15F,0.20F,1};
    frame.camera3D.enabled=true;
    frame.camera3D.yawDegrees=yaw; frame.camera3D.pitchDegrees=pitch;
    frame.camera3D.verticalFovDegrees=55;
    const float radius=std::max(0.05F,math::length(bounds.halfExtents));
    const auto p=render::cameraProjection(frame.camera3D,width,height);
    const float w=static_cast<float>(std::max(1U,width)),h=static_cast<float>(std::max(1U,height));
    const float visible=std::max(0.05F,std::min(p.horizontalRayScale*region.w/w,p.verticalRayScale*region.h/h));
    const float distance=radius*(1.0F+1.3F/visible)*std::clamp(zoom,0.6F,3.0F);
    const auto rays=render::skyRayBasis(frame.camera3D,width,height);
    const auto direction=rays.forward+rays.right*(2*(region.x+region.w/2)/w-1)+
        rays.down*(2*(region.y+region.h/2)/h-1);
    frame.camera3D.position=bounds.center-direction*distance;
    frame.camera3D.nearPlane=std::max(0.001F,std::min(0.03F,distance*0.01F));
    frame.camera3D.farPlane=std::max(250.0F,distance+radius*4);
    frame.lighting.ambientIntensity=0.52F;
    frame.materialTexturesEnabled=true;
    // Actual imported coordinates; guide axes are not authored geometry.
    const auto origin=bounds.center-math::Vec3{0,bounds.halfExtents.y,0};
    frame.worldLines.push_back({origin,origin+math::Vec3{radius,0,0},{0.8F,0.25F,0.25F,1}});
    frame.worldLines.push_back({origin,origin+math::Vec3{0,radius,0},{0.25F,0.8F,0.25F,1}});
    frame.worldLines.push_back({origin,origin+math::Vec3{0,0,radius},{0.25F,0.45F,0.8F,1}});
    return frame;
}
render::RenderFrameInfo AssetPreview::frame(unsigned width,unsigned height,const Rect& region) const {
    auto frame=makePreviewFrame(bounds_,yaw,pitch,zoom,width,height,region);
    if (active()) {
        render::RenderMesh3D draw;
        draw.mesh=handle_; draw.assetId="studio-preview:"+id_;
        draw.surfaceProfile=surface_?projectSurfaceProfile({},id_):projectSurfaceProfile(id_,{});
        draw.color={1,1,1,1}; frame.worldMeshes.push_back(draw);
    }
    return frame;
}
} // namespace novacore::editor
