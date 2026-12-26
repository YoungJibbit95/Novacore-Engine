#include "workspaces/character/CharacterPreview.hpp"
#include "workspaces/character/AnchorAxes.hpp"
#include "novacore/render/CameraProjection.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <numbers>
#include <utility>

namespace novacore::editor {
struct CharacterPreview::Session {
    struct WorkingPose {
        animation::LocalPose local;
        animation::GlobalPose global;
    };
    struct Drag {
        std::size_t joint;
        math::Vec2 start;
        animation::Transform original;
        PoseLimits limits;
        math::Quat reference;
        math::Vec3 perPixelX,perPixelY;
        bool hadWorkingPose;
        std::optional<anchor::Move> move{};
        std::optional<anchor::Axis> axis{};
        render::RenderCamera3D camera{};
        std::optional<math::Vec2> lastCursor{};
        WorkingPose staging{};
        bool failed=false;
    };
    assets::GltfMeshData source,skinned;
    assets::GltfAnimationAsset asset;
    std::unique_ptr<PoseTake> take;
    animation::AnimationRuntime runtime;
    std::vector<bool> directlyWeighted;
    std::optional<WorkingPose> pose;
    std::optional<Drag> drag;
    AnchorMode mode=AnchorMode::Rotate;
    render::MeshResourceHandle handle{};
};
namespace {
using anchor::dot;
using anchor::parentDirection;
std::array<anchor::Axis,3> axesFor(const CharacterPreview& preview,const CharacterJointHandle& point,
    const render::RenderCamera3D& camera,unsigned width,unsigned height,const Rect& region) {
    animation::Mat4 space;
    if (preview.anchorMode()==CharacterPreview::AnchorMode::Parent) {
        const auto parent=preview.animationAsset()->skeleton.joints[point.joint].parent;
        if (parent>=0) space=preview.globalPose().joints[parent];
    }
    return anchor::projectAxes(camera,width,height,point.pixel,point.depth,region,space);
}

std::vector<CharacterJointHandle> projectJoints(const animation::GlobalPose& pose,
    const render::RenderCamera3D& camera,unsigned width,unsigned height,const Rect& region) {
    const auto basis=render::cameraFrame(camera);
    const auto projection=render::cameraProjection(camera,width,height);
    std::vector<CharacterJointHandle> visible;
    visible.reserve(pose.joints.size());
    for (std::size_t joint=0;joint<pose.joints.size();++joint) {
        const auto relative=animation::matrixTranslation(pose.joints[joint])-camera.position;
        const float depth=dot(relative,basis.forward);
        if (depth<=projection.nearPlane||depth>=projection.farPlane) continue;
        const math::Vec2 pixel{width*(0.5F+0.5F*dot(relative,basis.right)/(depth*projection.horizontalRayScale)),
                               height*(0.5F-0.5F*dot(relative,basis.up)/(depth*projection.verticalRayScale))};
        if (region.contains(pixel.x,pixel.y)) visible.push_back({static_cast<int>(joint),pixel,depth});
    }
    return visible;
}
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
CharacterPreview::CharacterPreview(render::Renderer& renderer):grip(renderer),renderer_(renderer) {}
CharacterPreview::~CharacterPreview() { close(); }
bool CharacterPreview::active() const { return session_&&session_->handle.isValid(); }
bool CharacterPreview::drawable() const { return active()&&poseReady_; }
const assets::GltfAnimationAsset* CharacterPreview::animationAsset() const { return session_?&session_->asset:nullptr; }
const assets::GltfMeshData* CharacterPreview::source() const { return session_?&session_->source:nullptr; }
const animation::AnimationRuntime* CharacterPreview::runtime() const { return session_?&session_->runtime:nullptr; }
const animation::LocalPose& CharacterPreview::localPose() const {
    static const animation::LocalPose empty;
    if (!session_) return empty;
    return session_->pose?session_->pose->local:session_->runtime.localPose();
}
const animation::GlobalPose& CharacterPreview::globalPose() const {
    static const animation::GlobalPose empty;
    if (!session_) return empty;
    return session_->pose?session_->pose->global:session_->runtime.globalPose();
}
void CharacterPreview::setAnchorMode(AnchorMode mode) {
    if (!session_ || session_->mode==mode) return;
    endJointDrag(true);
    session_->mode=mode;
    if (mode!=AnchorMode::Rotate) skeletonOverlay=true;
}
CharacterPreview::AnchorMode CharacterPreview::anchorMode() const {
    return session_?session_->mode:AnchorMode::Rotate;
}
bool CharacterPreview::draggingJoint() const { return session_&&session_->drag.has_value(); }
bool CharacterPreview::hasWorkingPose() const { return session_&&session_->pose.has_value(); }
std::vector<CharacterJointHandle> CharacterPreview::jointHandles(unsigned width,unsigned height,const Rect& region) const {
    if (!drawable()||!skeletonOverlay||!width||!height) return {};
    const auto camera=previewCamera(width,height,region);
    return projectJoints(globalPose(),camera,width,height,region);
}
bool CharacterPreview::beginJointDrag(math::Vec2 cursor,float hitRadius,unsigned width,unsigned height,const Rect& region) {
    if (draggingJoint() || !region.contains(cursor.x,cursor.y) ||
        !std::isfinite(hitRadius) || hitRadius<=0) return false;
    const bool moving=anchorMode()!=AnchorMode::Rotate;
    const auto camera=previewCamera(width,height,region);
    std::optional<anchor::Axis> axis;
    const auto handles=jointHandles(width,height,region);
    const CharacterJointHandle* nearest=nullptr;
    float best=hitRadius*hitRadius;
    for (const auto& handle:handles) {
        const math::Vec2 delta{cursor.x-handle.pixel.x,cursor.y-handle.pixel.y};
        const float squared=delta.lengthSquared();
        if (squared>best||(squared==best&&nearest&&handle.depth>=nearest->depth)) continue;
        best=squared;
        nearest=&handle;
    }
    if (moving) {
        const auto selected=std::ranges::find(handles,selectedJoint,&CharacterJointHandle::joint);
        if (selected!=handles.end() &&
            anchor::Move::plan(session_->asset.skeleton,static_cast<animation::JointIndex>(selectedJoint))) {
            const math::Vec2 delta{cursor.x-selected->pixel.x,cursor.y-selected->pixel.y};
            if (delta.lengthSquared()<=hitRadius*hitRadius) nearest=&*selected;
            else {
                float distance=hitRadius*hitRadius;
                for (const auto& candidate:axesFor(*this,*selected,camera,width,height,region)) {
                    if (candidate.extent==0) continue;
                    const float d=candidate.distanceSquared(selected->pixel,cursor);
                    if (d>=distance) continue;
                    axis=candidate;
                    distance=d;
                    nearest=&*selected;
                }
            }
        }
    }
    if (!nearest) return false;
    // Exported rigs can place several control and deform bones at the same point.
    // Preserve a deliberate hierarchy selection; otherwise grab the skinned bone.
    const auto& rig=session_->asset.skeleton;
    const bool humanoid=humanoidRig(rig);
    const auto priority=[&](int joint) {
        const auto limit=poseLimits(rig.joints[joint].name,humanoid);
        return (limit.fixed()?0:2)+(session_->directlyWeighted[joint]?1:0);
    };
    const auto anchor=*nearest;
    for (const auto& handle:handles) {
        const math::Vec2 delta{handle.pixel.x-anchor.pixel.x,handle.pixel.y-anchor.pixel.y};
        if (delta.lengthSquared()>0.25F||std::abs(handle.depth-anchor.depth)>anchor.depth*0.0001F) continue;
        if (handle.joint==selectedJoint) { nearest=&handle; break; }
        if (priority(handle.joint)>priority(nearest->joint)) nearest=&handle;
    }
    selectedJoint=nearest->joint;
    if (take() && playing_ && !setPlaying(false)) return false;
    playing_=false;
    const auto i=static_cast<std::size_t>(selectedJoint);
    const int parent=session_->asset.skeleton.joints[i].parent;
    const auto transform=parent<0?animation::Mat4{}:globalPose().joints[static_cast<std::size_t>(parent)];
    const auto rays=render::skyRayBasis(camera,width,height);
    if (moving) {
        auto move=anchor::Move::begin(rig,static_cast<animation::JointIndex>(i),localPose(),globalPose(),
                                      session_->runtime.localPose(),take());
        if (!move) {
            error_="This anchor has no movable parent. Select a wrist, elbow or fingertip.";
            return false;
        }
        session_->drag=Session::Drag{i,cursor,localPose().joints[i],{},{},
            rays.right*(2*nearest->depth/width),rays.down*(2*nearest->depth/height),
            session_->pose.has_value(),std::move(move),axis,camera};
        error_.clear();
        return true;
    }
    const auto x=parentDirection(transform,rays.right*(2*nearest->depth/width));
    const auto y=parentDirection(transform,rays.down*(2*nearest->depth/height));
    if (!x||!y) { error_="Joint parent has a singular transform"; return false; }
    const auto limits=poseLimits(rig.joints[i].name,humanoid);
    if (limits.fixed()) {
        error_="This helper follows the skeleton. Select a deform bone to rotate.";
        return false;
    }
    const auto& source=take()?take()->reference(static_cast<animation::JointIndex>(i)):session_->runtime.localPose().joints[i];
    session_->drag=Session::Drag{i,cursor,localPose().joints[i],limits,source.rotation,*x,*y,session_->pose.has_value()};
    return true;
}
bool CharacterPreview::applyJointTransform(std::size_t joint,animation::Transform transform) {
    if (!animation::isFinite(transform)) return false;
    if (!session_->pose) session_->pose=Session::WorkingPose{session_->runtime.localPose(),session_->runtime.globalPose()};
    auto& pose=*session_->pose;
    auto& value=pose.local.joints[joint];
    const auto previous=value;
    value=transform;
    if (!session_->runtime.evaluatePose(pose.local,pose.global)) {
        value=previous;
        error_="Cannot evaluate the joint pose";
        return false;
    }
    return updateMesh();
}
bool CharacterPreview::dragJointTo(math::Vec2 cursor) {
    if (!draggingJoint()) return false;
    auto& drag=*session_->drag;
    const float dx=cursor.x-drag.start.x,dy=cursor.y-drag.start.y;
    if (drag.move) {
        if (!drag.failed && drag.lastCursor &&
            drag.lastCursor->x==cursor.x && drag.lastCursor->y==cursor.y) return true;
        drag.failed=true;
        const auto delta=drag.axis?drag.axis->displacement(dx,dy):
            std::optional{drag.perPixelX*dx+drag.perPixelY*dy};
        auto& next=drag.staging;
        if (!delta || !drag.move->solve(*delta,next.local) ||
            !session_->runtime.evaluatePose(next.local,next.global)) return false;
        if (!session_->pose) session_->pose.emplace();
        std::swap(*session_->pose,next);
        drag.lastCursor=cursor;
        drag.failed=!updateMesh();
        return !drag.failed;
    }
    if (!std::isfinite(dx) || !std::isfinite(dy)) return false;
    auto next=drag.original;
    if (drag.limits.locked) {
        // Relative to the gesture start; repeated drags share the same clip
        // reference, so they cannot walk the wrist past a stop.
        auto angles=PoseLimits::angles(drag.reference,next.rotation);
        angles.x-=dy*.3F;
        angles.z-=dx*.3F;
        if (dx!=0 || dy!=0) next.rotation=drag.limits.rotate(drag.reference,angles);
    } else next.translation=next.translation+drag.perPixelX*dx+drag.perPixelY*dy;
    const auto& current=localPose().joints[drag.joint];
    if ((next.translation-current.translation).lengthSquared()==0 &&
        (PoseLimits::angles(current.rotation,next.rotation)).lengthSquared()<1.e-8F) return true;
    return applyJointTransform(drag.joint,next);
}
void CharacterPreview::endJointDrag(bool cancel) {
    if (!draggingJoint()) return;
    auto drag=std::move(*session_->drag);
    session_->drag.reset();
    if (drag.move) {
        const auto& move=*drag.move;
        const auto moved=[&](animation::JointIndex joint) {
            const auto& a=move.start.joints[joint];
            const auto& b=localPose().joints[joint];
            return (a.translation-b.translation).lengthSquared()>1.e-14F ||
                PoseLimits::angles(a.rotation,b.rotation).lengthSquared()>1.e-8F;
        };
        const bool changed=!cancel && !drag.failed && session_->pose &&
            std::ranges::any_of(move.affected(),moved);
        std::string failure;
        if (changed && poseReady_) {
            // Create the take only on the first successful release. Clicking,
            // cancelling or a blocked solve never dirties an imported clip.
            std::unique_ptr<PoseTake> fresh;
            auto* target=take();
            if (!target) {
                fresh=std::make_unique<PoseTake>(session_->asset.skeleton,session_->asset.clips);
                if (fresh->capture(move.start,clip_,time_)) target=fresh.get();
            }
            if (target && target->keyChain(move.affected(),localPose())) {
                if (fresh) session_->take=std::move(fresh);
                if (followJoint && !eyeView)
                    cameraOffset=cameraOffset+move.origin-animation::matrixTranslation(globalPose().joints[drag.joint]);
                (void)refreshTake();
                return;
            }
            failure=target?target->message():fresh->message();
        }
        if (drag.hadWorkingPose && session_->pose) {
            auto& pose=*session_->pose;
            pose.local=std::move(drag.move->start);
            if (!session_->runtime.evaluatePose(pose.local,pose.global)) {
                poseReady_=false;
                error_="Cannot restore anchor pose.";
                return;
            }
        } else session_->pose.reset();
        if (updateMesh() && !failure.empty()) error_=std::move(failure);
        return;
    }
    if (!cancel && take() && session_->pose) {
        const auto local=session_->pose->local.joints[drag.joint];
        if ((local.translation-drag.original.translation).lengthSquared()>0 ||
            PoseLimits::angles(drag.original.rotation,local.rotation).lengthSquared()>1.e-8F) {
            // Mouse motion changes only the working pose. One mouse release
            // publishes one undoable key, or restores the previous sample.
            if (!poseReady_ || !take()->key(static_cast<animation::JointIndex>(drag.joint),local))
                (void)refreshTake();
        }
        return;
    }
    if (!cancel||!session_->pose) return;
    if (drag.hadWorkingPose) (void)applyJointTransform(drag.joint,drag.original);
    else {
        session_->pose.reset();
        (void)updateMesh();
    }
}
void CharacterPreview::close() {
    grip.suspend();
    if (session_) renderer_.releaseMeshResource(session_->handle);
    session_.reset(); id_.clear(); error_.clear(); clip_=-1; time_=0; playing_=false; poseReady_=false; selectedJoint=-1;
}
void CharacterPreview::suspend() {
    grip.suspend();
    endJointDrag(true);
    if (take() && playing_) (void)setPlaying(false);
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
    if (take() && take()->dirty()) {
        error_="Save or discard the current take before changing character.";
        return false;
    }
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
    next->directlyWeighted.resize(next->asset.skeleton.joints.size());
    for (const auto& primitive:next->source.primitives) {
        if (primitive.skinIndex<0) continue;
        for (std::size_t vertex=0;vertex<primitive.weights.size();++vertex) {
            for (std::size_t slot=0;slot<4;++slot) {
                if (primitive.weights[vertex][slot]>0)
                    next->directlyWeighted[primitive.joints[vertex][slot]]=true;
            }
        }
    }
    const auto bounds=meshBounds(next->skinned);
    if (!bounds) { error_="Character bind pose has invalid bounds"; return false; }
    next->handle=renderer_.registerMeshResource("studio-character:"+std::string(id),next->skinned,
        render::MeshResourceUsage::DynamicVertices);
    if (!next->handle.isValid()) { error_="Renderer rejected character resource"; return false; }
    close(); session_=std::move(next); bounds_=*bounds; id_=id; poseReady_=true; yaw=154; pitch=-10; zoom=0.76F;
    hasEye=false; resetCamera();
    const auto* record=browser.find(id);
    if (record && std::ranges::find(record->tags,"studio_fpv")!=record->tags.end()) {
        hasEye=eyeView=true;
        // Look down towards the hands until the user chooses the level sight line.
        pitch=-21.F;
        autoOrbit=false;
        skeletonOverlay=false;
        for (std::size_t i=0;i<session_->asset.clips.size();++i)
            if (session_->asset.clips[i].name.find("Armed Idle")!=std::string::npos) {
                (void)chooseClip(static_cast<int>(i));
                break;
            }
    }
    return true;
}
bool CharacterPreview::updateMesh() {
    if (!active()) return false;
    const auto result=assets::skinGltfMesh(session_->source,session_->asset,globalPose(),session_->skinned);
    if (!result.ok()||!renderer_.updateMeshResourceVertices(session_->handle,session_->skinned)) {
        error_=result.ok()?"Character dynamic vertex update rejected":result.errors.front();
        playing_=false; poseReady_=false; return false;
    }
    error_.clear(); poseReady_=true; return true;
}
bool CharacterPreview::bindPose() {
    if (!active() || take()) return false;
    playing_=false; clip_=-1; time_=0;
    session_->drag.reset();
    session_->pose.reset();
    if (!session_->runtime.setImmutableSkeleton(session_->asset.skeleton).valid()) {
        error_=session_->runtime.lastError(); poseReady_=false; return false;
    }
    return updateMesh();
}
bool CharacterPreview::chooseClip(int index,float time) {
    if (take()) return false;
    if (!active()||index<0||static_cast<std::size_t>(index)>=session_->asset.clips.size()||!std::isfinite(time)) return false;
    const auto& clip=session_->asset.clips[static_cast<std::size_t>(index)];
    time=std::clamp(time,0.0F,clip.duration);
    const auto wrap=loop_?animation::WrapMode::Loop:animation::WrapMode::Clamp;
    if (!session_->runtime.play(clip,wrap,time).valid()) {
        error_=session_->runtime.lastError(); playing_=false; poseReady_=false; return false;
    }
    clip_=index; time_=animation::normalizeSampleTime(time,clip.duration,wrap);
    session_->drag.reset();
    session_->pose.reset();
    return updateMesh();
}
bool CharacterPreview::setPlaying(bool enabled) {
    if (take()) {
        if (draggingJoint() || !active()) return false;
        take()->play(enabled);
        return refreshTake();
    }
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
    if (take()) return true;
    return clip_<0||chooseClip(clip_,time_);
}
void CharacterPreview::advance(float dt) {
    if (!active()||draggingJoint()||!std::isfinite(dt)||dt<=0) return;
    dt=std::min(dt,0.05F);
    if (autoOrbit) yaw=std::remainder(yaw+dt*12.0F,360.0F);
    if (!playing_) return;
    if (take()) {
        take()->advance(dt,loop_);
        (void)refreshTake();
        return;
    }
    if (clip_<0) return;
    const auto& clip=session_->asset.clips[static_cast<std::size_t>(clip_)];
    if (!session_->runtime.update(dt)) { playing_=false; poseReady_=false; error_=session_->runtime.lastError(); return; }
    session_->pose.reset();
    time_=animation::normalizeSampleTime(time_+dt,clip.duration,loop_?animation::WrapMode::Loop:animation::WrapMode::Clamp);
    if (!loop_&&time_>=clip.duration) playing_=false;
    (void)updateMesh();
}
PoseTake* CharacterPreview::take() { return session_?session_->take.get():nullptr; }
const PoseTake* CharacterPreview::take() const { return session_?session_->take.get():nullptr; }
bool CharacterPreview::startTake() {
    if (!drawable() || draggingJoint() || take()) return false;
    auto next=std::make_unique<PoseTake>(session_->asset.skeleton,session_->asset.clips);
    if (!next->capture(localPose(),clip_,time_)) { error_=next->message(); return false; }
    session_->take=std::move(next);
    return refreshTake();
}
bool CharacterPreview::openTake(const std::filesystem::path& project,std::string_view name) {
    if (!active() || draggingJoint() || (take() && take()->dirty())) return false;
    auto next=std::make_unique<PoseTake>(session_->asset.skeleton,session_->asset.clips);
    if (!next->load(project,id_,name)) { error_=next->message(); return false; }
    session_->take=std::move(next);
    return refreshTake();
}
bool CharacterPreview::closeTake(bool discard) {
    if (!take() || draggingJoint() || (!discard && take()->dirty())) return false;
    session_->take.reset();
    return bindPose();
}
bool CharacterPreview::refreshTake() {
    if (!take() || draggingJoint() || !active()) return false;
    if (!session_->pose) session_->pose.emplace();
    auto& pose=*session_->pose;
    take()->sample(pose.local);
    clip_=-1;
    time_=take()->seconds();
    playing_=take()->playing();
    if (!session_->runtime.evaluatePose(pose.local,pose.global)) {
        error_="Cannot evaluate this take. Undo or close it.";
        poseReady_=false;
        playing_=false;
        take()->play(false);
        return false;
    }
    if (updateMesh()) return true;
    take()->play(false);
    return false;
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
void CharacterPreview::resetCamera() {
    eyeView=hasEye; followJoint=autoOrbit=false; cameraOffset={};
    eyeYaw=0; eyeFov=74; yaw=154; pitch=hasEye?-21.F:-10.F; zoom=.76F;
}
void CharacterPreview::focusJoint() {
    if (selectedJoint<0||static_cast<std::size_t>(selectedJoint)>=globalPose().joints.size()) return;
    eyeView=autoOrbit=false; followJoint=true; cameraOffset={}; zoom=.74F;
}
void CharacterPreview::orbit(float dx,float dy) {
    autoOrbit=false;
    if (eyeView) eyeYaw=std::clamp(eyeYaw+.16F*dx,-75.F,75.F);
    else yaw=std::remainder(yaw+.24F*dx,360.F);
    pitch=std::clamp(pitch-.2F*dy,-80.F,eyeView?60.F:80.F);
}
void CharacterPreview::dolly(float steps) {
    const float scale=std::exp(-.13F*steps);
    if (eyeView) eyeFov=std::clamp(eyeFov*scale,42.F,104.F);
    else zoom=std::clamp(zoom*scale,.07F,3.F);
}
void CharacterPreview::pan(float dx,float dy,unsigned width,unsigned height,const Rect& region) {
    if (!width||!height||eyeView) return;
    autoOrbit=false;
    const auto camera=previewCamera(width,height,region);
    const auto rays=render::skyRayBasis(camera,width,height);
    const auto center=followJoint&&selectedJoint>=0&&static_cast<std::size_t>(selectedJoint)<globalPose().joints.size()
        ?animation::matrixTranslation(globalPose().joints[selectedJoint]):bounds_.center;
    const float depth=math::length(center+cameraOffset-camera.position);
    cameraOffset=cameraOffset-rays.right*(2.F*depth*dx/width)-rays.down*(2.F*depth*dy/height);
}
render::RenderCamera3D CharacterPreview::previewCamera(unsigned width,unsigned height,const Rect& region) const {
    if (draggingJoint() && session_->drag->move) return session_->drag->camera;
    auto target=bounds_;
    if (followJoint&&selectedJoint>=0&&static_cast<std::size_t>(selectedJoint)<globalPose().joints.size()) {
        target.center=animation::matrixTranslation(globalPose().joints[selectedJoint]);
        target.halfExtents={.085F,.085F,.085F};
    }
    target.center=target.center+cameraOffset;
    auto camera=makePreviewFrame(target,yaw,pitch,zoom,width,height,region).camera3D;
    if (zoom<.6F) camera.position=target.center+(camera.position-target.center)*(zoom/.6F);
    if (followJoint||zoom<.6F) camera.nearPlane=.008F;
    if (!eyeView || !drawable()) return camera;
    animation::Mat4 eye;
    if (!animation::evaluateSocket(animationAsset()->skeleton,globalPose(),"socket_fps_eye",eye)) {
        const auto joint=animation::findJoint(animationAsset()->skeleton,"socket_fps_eye");
        if (!joint || *joint>=globalPose().joints.size()) return camera;
        eye=globalPose().joints[*joint];
    }
    camera.position=animation::matrixTranslation(eye);
    camera.nearPlane=.012F;
    camera.yawDegrees=eyeYaw; camera.rollDegrees=0.F;
    // The animation timeline occludes the lower framebuffer. Point the user's
    // inspection ray through the centre of the unobstructed editor canvas.
    const float h=static_cast<float>(std::max(1U,height));
    const float offset=std::clamp(1.F-(2.F*region.y+region.h)/h,-1.F,1.F);
    const float vertical=std::tan(std::clamp(eyeFov,42.F,104.F)*std::numbers::pi_v<float>/360.F);
    camera.pitchDegrees=std::clamp(pitch-std::atan(offset*vertical)*180.F/std::numbers::pi_v<float>,-80.F,60.F);
    camera.verticalFovDegrees=std::clamp(eyeFov,42.F,104.F);
    return camera;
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
    frame.camera3D=previewCamera(width,height,region);
    if (showStage && !eyeView) {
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
    if (auto weapon=grip.draw(*this)) frame.worldMeshes.push_back(std::move(*weapon));
    if (skeletonOverlay) {
        const auto& joints=session_->asset.skeleton.joints;
        const auto handles=projectJoints(globalPose(),frame.camera3D,width,height,region);
        std::vector<const CharacterJointHandle*> byJoint(joints.size());
        for (const auto& handle:handles) byJoint[static_cast<std::size_t>(handle.joint)]=&handle;
        for (const auto& handle:handles) {
            const bool selected=handle.joint==selectedJoint;
            const auto color=selected?std::array<float,4>{1,0.81F,0.23F,1}:
                std::array<float,4>{0.78F,0.68F,1,1};
            const auto point=handle.pixel;
            const int parent=joints[static_cast<std::size_t>(handle.joint)].parent;
            if (parent>=0) {
                if (const auto* from=byJoint[static_cast<std::size_t>(parent)])
                    frame.debugLines.push_back({from->pixel.x,from->pixel.y,point.x,point.y,color});
            }
            const float half=selected?4.5F:3.0F;
            frame.debugRects.push_back({point.x-half,point.y-half,2*half,2*half,color});
        }
        if (anchorMode()!=AnchorMode::Rotate && selectedJoint>=0 &&
            static_cast<std::size_t>(selectedJoint)<byJoint.size() && byJoint[selectedJoint] &&
            anchor::Move::plan(session_->asset.skeleton,static_cast<animation::JointIndex>(selectedJoint))) {
            const auto& point=*byJoint[selectedJoint];
            const auto axes=axesFor(*this,point,frame.camera3D,width,height,region);
            constexpr std::array<std::array<float,4>,3> colors{{
                {1,.32F,.26F,1},{.36F,.96F,.51F,1},{.30F,.68F,1,1}}};
            for (const auto& axis:axes) {
                if (axis.extent==0) continue;
                auto color=colors[axis.index];
                if (draggingJoint() && session_->drag->axis && session_->drag->axis->index==axis.index)
                    color={1,.84F,.24F,1};
                const auto [x,y]=point.pixel;
                const auto [u,v]=axis.screen;
                const float endX=x+u*axis.extent,endY=y+v*axis.extent;
                frame.debugLines.push_back({x+6*u,y+6*v,endX,endY,color});
                for (float side:{-4.F,4.F})
                    frame.debugLines.push_back({endX,endY,endX-8*u+side*v,endY-8*v-side*u,color});
                frame.debugTexts.push_back({endX+10*u-3,endY+10*v-4,1.3F,color,std::string(1,"XYZ"[axis.index])});
            }
        }
    }
    return frame;
}
}
