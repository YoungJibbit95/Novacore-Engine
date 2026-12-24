#include "app/EditorApplication.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "ui/EditorPanels.hpp"
#include "novacore/platform/Window.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <optional>

namespace novacore::editor {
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
