#include "workspaces/character/CharacterPreview.hpp"
#include "ui/EditorPanels.hpp"
#include "novacore/render/CameraProjection.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <numbers>
#include <utility>

namespace novacore::editor {
struct CharacterPreview::Session {
    assets::GltfMeshData source,skinned;
    assets::GltfAnimationAsset asset;
    animation::AnimationRuntime runtime;
    render::MeshResourceHandle handle{};
};
namespace {
std::optional<PreviewBounds> meshBounds(const assets::GltfMeshData& mesh) {
    math::Vec3 low{10000,10000,10000},high{-10000,-10000,-10000};
    bool any=false;
    for (const auto& primitive:mesh.primitives) for (const auto p:primitive.positions) {
        if (!animation::isFinite(p)||std::abs(p.x)>10000||std::abs(p.y)>10000||std::abs(p.z)>10000) return {};
        low={std::min(low.x,p.x),std::min(low.y,p.y),std::min(low.z,p.z)};
        high={std::max(high.x,p.x),std::max(high.y,p.y),std::max(high.z,p.z)};
        any=true;
    }
    if (!any||math::length(high-low)<0.0001F) return {};
    return PreviewBounds{(low+high)*0.5F,(high-low)*0.5F};
}
}
CharacterPreview::CharacterPreview(render::Renderer& renderer):renderer_(renderer) {}
CharacterPreview::~CharacterPreview() { close(); }
bool CharacterPreview::active() const { return session_&&session_->handle.isValid(); }
bool CharacterPreview::drawable() const { return active()&&poseReady_; }
const assets::GltfAnimationAsset* CharacterPreview::animationAsset() const { return session_?&session_->asset:nullptr; }
const assets::GltfMeshData* CharacterPreview::source() const { return session_?&session_->source:nullptr; }
const animation::AnimationRuntime* CharacterPreview::runtime() const { return session_?&session_->runtime:nullptr; }
void CharacterPreview::close() {
    if (session_) renderer_.releaseMeshResource(session_->handle);
    session_.reset(); id_.clear(); error_.clear(); clip_=-1; time_=0; playing_=false; poseReady_=false; selectedJoint=-1;
}
void CharacterPreview::suspend() {
    playing_=false;
    if (session_&&session_->handle.isValid()) {
        renderer_.releaseMeshResource(session_->handle);
        session_->handle={};
    }
}
bool CharacterPreview::resume() {
    if (!session_||active()) return true;
    if (!poseReady_) { error_="Reload character to recover the preview"; return false; }
    session_->handle=renderer_.registerMeshResource("studio-character:"+id_,session_->skinned,
        render::MeshResourceUsage::DynamicVertices);
    if (!session_->handle.isValid()) { error_="Renderer rejected restored character resource"; return false; }
    return true;
}
bool CharacterPreview::open(const AssetBrowser& browser,std::string_view id) {
    if (active()&&id==id_) return true;
    if (session_&&id==id_&&poseReady_) return resume();
    auto next=std::make_unique<Session>();
    if (auto error=browser.loadCharacterPreview(id,next->source)) { error_=*error; return false; }
    const auto& data=*next->source.animationData;
    const auto bridge=assets::buildGltfAnimationAsset(data,data.skins.front().skinIndex,next->asset);
    if (!bridge.ok()) { error_=bridge.errors.front(); return false; }
    for (const auto& primitive:next->source.primitives)
        if (primitive.skinIndex>=0&&static_cast<std::size_t>(primitive.skinIndex)!=next->asset.skinIndex) {
            error_="Multiple skin palettes are unsupported"; return false;
        }
    if (!next->runtime.setImmutableSkeleton(next->asset.skeleton).valid()) {
        error_=next->runtime.lastError(); return false;
    }
    const auto result=assets::skinGltfMesh(next->source,next->asset,next->runtime.globalPose(),next->skinned);
    if (!result.ok()) { error_=result.errors.front(); return false; }
    const auto bounds=meshBounds(next->skinned);
    if (!bounds) { error_="Character bind pose has invalid bounds"; return false; }
    next->handle=renderer_.registerMeshResource("studio-character:"+std::string(id),next->skinned,
        render::MeshResourceUsage::DynamicVertices);
    if (!next->handle.isValid()) { error_="Renderer rejected character resource"; return false; }
    close(); session_=std::move(next); bounds_=*bounds; id_=id; poseReady_=true; yaw=154; pitch=-10; zoom=0.76F;
    return true;
}
bool CharacterPreview::updateMesh() {
    if (!active()) return false;
    const auto result=assets::skinGltfMesh(session_->source,session_->asset,session_->runtime.globalPose(),session_->skinned);
    if (!result.ok()||!renderer_.updateMeshResourceVertices(session_->handle,session_->skinned)) {
        error_=result.ok()?"Character dynamic vertex update rejected":result.errors.front();
        playing_=false; poseReady_=false; return false;
    }
    error_.clear(); poseReady_=true; return true;
}
bool CharacterPreview::bindPose() {
    if (!active()) return false;
    playing_=false; clip_=-1; time_=0;
    if (!session_->runtime.setImmutableSkeleton(session_->asset.skeleton).valid()) {
        error_=session_->runtime.lastError(); poseReady_=false; return false;
    }
    return updateMesh();
}
bool CharacterPreview::chooseClip(int index,float time) {
    if (!active()||index<0||static_cast<std::size_t>(index)>=session_->asset.clips.size()||!std::isfinite(time)) return false;
    const auto& clip=session_->asset.clips[static_cast<std::size_t>(index)];
    time=std::clamp(time,0.0F,clip.duration);
    const auto wrap=loop_?animation::WrapMode::Loop:animation::WrapMode::Clamp;
    if (!session_->runtime.play(clip,wrap,time).valid()) {
        error_=session_->runtime.lastError(); playing_=false; poseReady_=false; return false;
    }
    clip_=index; time_=animation::normalizeSampleTime(time,clip.duration,wrap);
    return updateMesh();
}
bool CharacterPreview::setPlaying(bool enabled) {
    if (!enabled) { playing_=false; return true; }
    if (!active()||session_->asset.clips.empty()) return false;
    if (clip_<0&&!chooseClip(0)) return false;
    if (!poseReady_) return false;
    const auto& clip=session_->asset.clips[static_cast<std::size_t>(clip_)];
    if (!loop_&&time_>=clip.duration&&!chooseClip(clip_,0)) return false;
    playing_=true; return true;
}
bool CharacterPreview::setLoop(bool enabled) {
    if (loop_==enabled) return true;
    loop_=enabled;
    return clip_<0||chooseClip(clip_,time_);
}
void CharacterPreview::advance(float dt) {
    if (!active()||!std::isfinite(dt)||dt<=0) return;
    dt=std::min(dt,0.05F);
    if (autoOrbit) yaw=std::remainder(yaw+dt*12.0F,360.0F);
    if (!playing_||clip_<0) return;
    const auto& clip=session_->asset.clips[static_cast<std::size_t>(clip_)];
    if (!session_->runtime.update(dt)) { playing_=false; poseReady_=false; error_=session_->runtime.lastError(); return; }
    time_=animation::normalizeSampleTime(time_+dt,clip.duration,loop_?animation::WrapMode::Loop:animation::WrapMode::Clamp);
    if (!loop_&&time_>=clip.duration) playing_=false;
    (void)updateMesh();
}
std::uint64_t CharacterPreview::deformationHash() const {
    if (!drawable()) return 0;
    std::uint64_t hash=14695981039346656037ULL;
    for (const auto& primitive:session_->skinned.primitives) if (primitive.skinIndex>=0)
        for (const auto p:primitive.positions) for (float v:{p.x,p.y,p.z}) {
            hash^=std::bit_cast<std::uint32_t>(v); hash*=1099511628211ULL;
        }
    return hash;
}
render::RenderFrameInfo CharacterPreview::frame(unsigned width,unsigned height,const Rect& region) const {
    auto frame=makePreviewFrame(bounds_,yaw,pitch,zoom,width,height,region);
    frame.clearColor={0.024F,0.022F,0.041F,1};
    frame.worldLines.clear();
    if (!drawable()) return frame;
    frame.lighting.sunDirection={0.42F,0.68F,0.78F};
    frame.lighting.ambientIntensity=0.54F;
    frame.lighting.fillDirection={-0.8F,0.32F,-0.5F};
    frame.lighting.fillIntensity=0.44F;
    frame.lighting.fillRadiance={0.79F,0.70F,1.0F};
    frame.lighting.rimIntensity=0.42F;
    if (showStage) {
        const auto center=bounds_.center-math::Vec3{0,bounds_.halfExtents.y,0};
        const float radius=std::max({bounds_.halfExtents.x*1.6F,bounds_.halfExtents.z*1.6F,
                                     bounds_.halfExtents.y*0.9F,0.06F});
        const float thickness=radius*0.035F;
        frame.worldBoxes.push_back({center-math::Vec3{0,thickness*1.1F,0},
            {radius*6,thickness,radius*6},{0.075F,0.074F,0.10F,1},false,true});
        // A ground plane and two calibrated rings give the orbit a fixed stage.
        constexpr unsigned segments=72;
        for (const float ring:{0.91F,1.0F}) {
            math::Vec3 last=center+math::Vec3{radius*ring,0,0};
            for (unsigned i=1;i<=segments;++i) {
                const float a=2*std::numbers::pi_v<float>*static_cast<float>(i)/segments;
                const auto next=center+math::Vec3{radius*ring*std::cos(a),0,radius*ring*std::sin(a)};
                frame.worldLines.push_back({last,next,{0.57F,0.35F,0.85F,1}});
                last=next;
            }
        }
        frame.contactShadows.push_back({center,center.y,{radius*0.64F,radius*0.44F}});
    }
    render::RenderMesh3D draw;
    draw.mesh=session_->handle; draw.assetId="studio-character:"+id_; draw.color={1,1,1,1};
    frame.worldMeshes.push_back(draw);
    if (skeletonOverlay) {
        const auto& joints=session_->asset.skeleton.joints;
        const auto& global=session_->runtime.globalPose().joints;
        const auto basis=render::cameraFrame(frame.camera3D);
        const auto projection=render::cameraProjection(frame.camera3D,width,height);
        const auto project=[&](math::Vec3 point)->std::optional<math::Vec2> {
            const auto d=point-frame.camera3D.position;
            const auto dot=[&](math::Vec3 v){return d.x*v.x+d.y*v.y+d.z*v.z;};
            const float depth=dot(basis.forward);
            if (depth<=projection.nearPlane||depth>=projection.farPlane) return {};
            const math::Vec2 p{width*(0.5F+0.5F*dot(basis.right)/(depth*projection.horizontalRayScale)),
                height*(0.5F-0.5F*dot(basis.up)/(depth*projection.verticalRayScale))};
            if (!region.contains(p.x,p.y)) return {};
            return p;
        };
        for (std::size_t i=0;i<joints.size();++i) {
            const auto point=project(animation::matrixTranslation(global[i]));
            if (!point) continue;
            const bool selected=static_cast<int>(i)==selectedJoint;
            const auto color=selected?std::array<float,4>{1,0.81F,0.23F,1}:
                std::array<float,4>{0.78F,0.68F,1,1};
            if (joints[i].parent>=0) {
                const auto parent=project(animation::matrixTranslation(global[static_cast<std::size_t>(joints[i].parent)]));
                if (parent) frame.debugLines.push_back({parent->x,parent->y,point->x,point->y,color});
            }
            const float half=selected?4.0F:2.0F;
            frame.debugRects.push_back({point->x-half,point->y-half,2*half,2*half,color});
        }
    }
    return frame;
}
}
