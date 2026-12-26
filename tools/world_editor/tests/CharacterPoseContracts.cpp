#include "app/EditorApplication.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "workspaces/character/AnchorAxes.hpp"
#include "ui/EditorPanels.hpp"
#include "novacore/platform/Window.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <limits>
#include <optional>

namespace novacore::editor {
namespace {
bool testAxisProjection() {
    // The projected line is not linear in depth. Check both directions on a
    // mirrored parent away from the screen centre, including an oblique view.
    constexpr Rect rect{95,44,890,550};
    constexpr unsigned width=1120,height=700;
    render::RenderCamera3D camera;
    camera.position={};
    camera.yawDegrees=17;
    camera.pitchDegrees=-16;
    camera.rollDegrees=12;
    const auto frame=render::cameraFrame(camera);
    const auto projection=render::cameraProjection(camera,width,height);
    const auto pixel=[&](math::Vec3 p) {
        const auto z=anchor::dot(p,frame.forward);
        return math::Vec2{.5F*width*(1+anchor::dot(p,frame.right)/(projection.horizontalRayScale*z)),
                          .5F*height*(1-anchor::dot(p,frame.up)/(projection.verticalRayScale*z))};
    };
    const auto point=frame.forward*.8F+frame.right*.17F+frame.up*.08F;
    const auto start=pixel(point);
    const auto space=animation::matrixFromTransform({{},animation::normalize({.2F,.4F,.1F,1.F}),{-2,3,.6F}});
    const auto axes=anchor::projectAxes(camera,width,height,start,.8F,rect,space);
    for (const auto& axis:axes) {
        if (axis.extent<=0) return false;
        for (const float distance:{-.08F,.08F}) {
            const auto translated=axis.direction*distance;
            const auto finish=pixel(point+translated);
            const auto delta=axis.displacement(finish.x-start.x,finish.y-start.y);
            if (!delta || math::length(*delta-translated)>1.e-5F) return false;
        }
    }
    return true;
}
}

// Also runnable with an uninitialized renderer. Mesh registration, CPU skinning
// and the attachment draw command are the same as in the live workspace.
int fpAnchorContract(CharacterPreview& preview,const AssetBrowser& browser,const std::filesystem::path& scratch) {
    if (!testAxisProjection()) return 39;
    using Mode=CharacterPreview::AnchorMode;
    constexpr Rect region{124,72,920,495};
    constexpr unsigned width=1280,height=720;
    const auto& rig=preview.animationAsset()->skeleton;
    const auto wrist=animation::findJoint(rig,"DEF-hand.L");
    if (!wrist || !preview.eyeView || preview.clip()<0) return 21;
    preview.grip.discover(browser);
    preview.grip.prepare(browser,preview.id());
    preview.selectedJoint=static_cast<int>(*wrist);
    preview.setAnchorMode(Mode::Model);
    const auto frame=[&]{ return preview.frame(width,height,region); };
    const auto screen=[&]() -> std::optional<math::Vec2> {
        const auto points=preview.jointHandles(width,height,region);
        const auto found=std::ranges::find(points,preview.selectedJoint,&CharacterJointHandle::joint);
        if (found==points.end()) return {};
        return found->pixel;
    };
    const auto position=[&]{ return animation::matrixTranslation(preview.globalPose().joints[*wrist]); };
    const auto press=[&](math::Vec2 p){ return preview.beginJointDrag(p,6,width,height,region); };
    const auto start=screen();
    const auto original=frame();
    if (!start || original.worldMeshes.size()!=2 || original.debugTexts.size()<2 ||
        original.worldMeshes[1].assetId!="wpn_project_rifle_m4a1") return 22;
    const auto hash=preview.deformationHash();
    const auto point=position();
    const math::Vec2 target{start->x-16.F,start->y+11.F};
    if (!press(*start) || !preview.dragJointTo(target) || preview.deformationHash()==hash) return 23;
    preview.endJointDrag(true);
    if (preview.deformationHash()!=hash || preview.take() || preview.hasWorkingPose()) return 24;
    if (!press(*start) || !preview.dragJointTo(target) ||
        preview.dragJointTo({std::numeric_limits<float>::quiet_NaN(),0})) return 25;
    preview.endJointDrag(false);
    if (preview.deformationHash()!=hash || preview.take() || !press(*start)) return 26;
    if (!preview.dragJointTo(target)) return 27;
    preview.endJointDrag(false);
    auto* take=preview.take();
    if (!take || !take->canUndo() || !take->undo() || take->canUndo() || !preview.refreshTake() ||
        math::length(position()-point)>1.e-5F || !take->redo() || !preview.refreshTake()) return 28;
    const auto moved=screen();
    if (!moved || moved->x>=start->x-4 || math::length(position()-point)<.003F) return 29;
    const auto after=frame();
    if (after.worldMeshes.size()!=2 || math::length(after.worldMeshes[1].position-original.worldMeshes[1].position)>1.e-5F ||
        math::length(after.camera3D.position-original.camera3D.position)>1.e-5F) return 30;
    if (!take->seek(18) || !preview.refreshTake()) return 31;
    const auto onFrame=preview.deformationHash();
    preview.setAnchorMode(Mode::Parent);
    const auto axes=frame();
    if (axes.debugTexts.empty() || axes.debugLines.size()<3*axes.debugTexts.size()) return 32;
    const auto& line=axes.debugLines[axes.debugLines.size()-3*axes.debugTexts.size()];
    const math::Vec2 grab{line.x1,line.y1};
    const math::Vec2 pull{grab.x+.32F*(line.x1-line.x0),grab.y+.32F*(line.y1-line.y0)};
    if (!press(grab) || !preview.dragJointTo(pull) || preview.deformationHash()==onFrame) return 33;
    preview.endJointDrag(true);
    if (take->frame()!=18 || preview.deformationHash()!=onFrame || !take->movingTracks().empty()) return 34;
    if (!press(grab) || !preview.dragJointTo(pull)) return 35;
    preview.suspend();
    if (preview.draggingJoint() || !preview.resume() || preview.deformationHash()!=onFrame ||
        !take->movingTracks().empty()) return 40;
    preview.grip.prepare(browser,preview.id());
    if (!press(grab) || !preview.dragJointTo(pull)) return 41;
    preview.endJointDrag(false);
    const auto keyed=position();
    const auto changed=preview.deformationHash();
    if (take->movingTracks().empty() || changed==onFrame || !take->undo() || !preview.refreshTake() ||
        preview.deformationHash()!=onFrame || !take->redo() || !preview.refreshTake() ||
        preview.deformationHash()!=changed) return 36;
    if (!take->saveNew(scratch,preview.id(),"anchor") || take->saveNew(scratch,preview.id(),"anchor") ||
        !preview.closeTake() || !preview.openTake(scratch,"anchor") ||
        !preview.take()->seek(18) || !preview.refreshTake() || preview.deformationHash()!=changed ||
        math::length(position()-keyed)>1.e-6F) return 37;
    std::cout<<"FP anchor "<<after.worldMeshes[1].assetId<<" wrist_px="<<moved->x-start->x<<","<<moved->y-start->y
             <<" axis_tracks="<<preview.take()->movingTracks().size()<<" saved_mesh="<<changed
             <<" reloaded_mesh="<<preview.deformationHash()<<'\n';
    preview.setAnchorMode(Mode::Rotate);
    return preview.closeTake()?0:38;
}

int characterPoseTest(const std::filesystem::path& project,const std::filesystem::path& manifest,
                      std::string_view assetId,std::string_view jointName) {
    AssetBrowser browser;
    if (auto error=browser.load(project/manifest,project)) { std::cerr<<*error<<'\n'; return 1; }
    platform::Window window;
    render::Renderer renderer;
    if (!window.create({"Studio pose test",960,640,true})||window.isHeadless()||
        !renderer.create(window,{.preferVulkan=true,.requireVulkan=true})) return 2;
    CharacterPreview preview(renderer);
    if (!preview.open(browser,assetId)) { std::cerr<<preview.error()<<'\n'; return 3; }
    if (preview.hasEye && assetId=="chr_project_male1") {
        namespace fs=std::filesystem;
        const auto temp=fs::temp_directory_path()/("studio-anchor-"+std::to_string(
            std::chrono::steady_clock::now().time_since_epoch().count()));
        if (!fs::create_directory(temp)) return 19;
        const int result=fpAnchorContract(preview,browser,temp);
        fs::remove(temp/"StudioClips/take-anchor/motion.nct");
        fs::remove(temp/"StudioClips/take-anchor");
        fs::remove(temp/"StudioClips");
        fs::remove(temp);
        if (result) return result;
        // Reopen before borrowing the skeleton and joint iterator below.
        preview.close();
        if (!preview.open(browser,assetId)) return 20;
    }
    preview.skeletonOverlay=true;
    const Rect viewport{130,70,600,460};
    constexpr unsigned width=960,height=640;
    const auto& skeleton=preview.animationAsset()->skeleton;
    const auto joint=std::ranges::find(skeleton.joints,jointName,&animation::Joint::name);
    if (joint==skeleton.joints.end()) { std::cerr<<"Joint missing: "<<jointName<<'\n'; return 4; }
    const int index=static_cast<int>(joint-skeleton.joints.begin());
    if (preview.hasEye) {
        // Exercise the ready clip before the bind-pose and undo checks below.
        if (preview.clip()<0 || !preview.startTake() || !preview.closeTake(true)) return 17;
        if (!preview.bindPose()) return 18;
        preview.selectedJoint=index;
        preview.focusJoint();
    }
    const auto screen=[&]() -> std::optional<math::Vec2> {
        const auto points=preview.jointHandles(width,height,viewport);
        const auto handle=std::ranges::find(points,index,&CharacterJointHandle::joint);
        if (handle==points.end()) return {};
        return handle->pixel;
    };
    const auto submit=[&] {
        renderer.beginFrame(preview.frame(width,height,viewport));
        renderer.endFrame();
    };
    for (int i=0;i<5;++i) submit();
    const auto limits=poseLimits(jointName,humanoidRig(skeleton));
    const auto start=screen();
    const auto bindHash=preview.deformationHash();
    if (!start||!bindHash||!preview.beginJointDrag(*start,5,width,height,viewport)||preview.selectedJoint!=index)
        { std::cerr<<"Viewport picking failed\n"; return 5; }
    const math::Vec2 target{start->x+41,start->y-23};
    if (!preview.dragJointTo(target)) { std::cerr<<preview.error()<<'\n'; return 6; }
    preview.endJointDrag(false);
    submit();
    const auto moved=screen();
    const auto editedHash=preview.deformationHash();
    const auto expected=limits.locked?*start:target;
    if (!moved||std::abs(moved->x-expected.x)>0.1F||std::abs(moved->y-expected.y)>0.1F||bindHash==editedHash||
        !limits.permits(joint->bindLocal,preview.localPose().joints[index]))
        { std::cerr<<"Dragged geometry violated joint pivot or range\n"; return 7; }
    const auto cancelTarget=limits.locked?math::Vec2{start->x-41,start->y+23}:*start;
    if (!preview.beginJointDrag(*moved,5,width,height,viewport)||!preview.dragJointTo(cancelTarget) ||
        preview.deformationHash()==editedHash) return 8;
    preview.endJointDrag(true);
    if (preview.deformationHash()!=editedHash||!preview.bindPose()||preview.deformationHash()!=bindHash)
        { std::cerr<<"Cancel or bind pose restoration failed\n"; return 9; }
    // The authoring path must reach the same live dynamic mesh. Use the
    // sampled take as baseline because quaternion normalization is allowed.
    if (!preview.startTake() || !preview.take()->seek(30) || !preview.refreshTake()) return 11;
    const auto anchor=screen();
    const auto baseline=preview.deformationHash();
    if (!anchor || !baseline || !preview.beginJointDrag(*anchor,5,width,height,viewport) ||
        !preview.dragJointTo(target)) return 12;
    preview.endJointDrag(false);
    auto* take=preview.take();
    const auto bone=static_cast<animation::JointIndex>(index);
    if (!take->at(bone,30) || preview.deformationHash()==baseline || preview.closeTake()) return 13;
    if (!take->undo() || !preview.refreshTake() || preview.deformationHash()!=baseline ||
        take->canUndo() || !take->redo() || !preview.refreshTake()) return 14;
    submit();
    if (!take->seek(0) || !preview.refreshTake() || !preview.setPlaying(true)) return 15;
    preview.advance(1.0F/30.0F);
    if (!preview.playing() || take->frame()!=1 || !preview.closeTake(true) ||
        preview.deformationHash()!=bindHash) return 16;
    submit();
    const auto uploads=renderer.meshResourceStats().dynamicVertexUpdateSuccessCount;
    if (!uploads||!renderer.backendFrameStats().worldMeshVisibility.indexedDraws) return 10;
    std::cout<<"Studio joint pose passed: asset="<<assetId<<" joint="<<jointName<<" bind="<<bindHash
             <<" edited="<<editedHash<<" restored="<<preview.deformationHash()<<" vertex_updates="<<uploads<<'\n';
    return 0;
}
}
