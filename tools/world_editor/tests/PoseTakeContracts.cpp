#include "workspaces/character/PoseTake.hpp"
#include "workspaces/character/JointAnchor.hpp"
#include "novacore/animation/AnimationRuntime.hpp"
#include <cmath>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>

namespace novacore::editor {
namespace {
namespace fs=std::filesystem;
using namespace animation;

Skeleton rig() {
    Skeleton skeleton;
    skeleton.name="Contract";
    skeleton.joints={{"Hip",-1,{}},{"Hand \"L\"",0,{{0,1,0},{},{1,1,1}}}};
    return skeleton;
}
bool near(float a,float b) { return std::abs(a-b)<0.0001F; }
bool playback() {
    const auto skeleton=rig();
    const auto bind=makeBindPose(skeleton);
    PoseTake take(skeleton);
    if (!take.capture(bind) || !take.dirty() || take.canUndo() || take.keys().size()!=2 ||
        !take.movingTracks().empty()) return false;
    auto hip=bind.joints[0];
    hip.translation.x=2;
    hip.rotation={0,0,1,0};
    if (!take.seek(30) || !take.key(0,hip) || !take.seek(15) ||
        take.movingTracks()!=std::vector<std::size_t>{0}) return false;
    LocalPose pose;
    take.sample(pose);
    if (!near(pose.joints[0].translation.x,1) || !near(std::abs(pose.joints[0].rotation.z),0.707107F))
        return false;
    GlobalPose global;
    AnimationRuntime runtime;
    if (!runtime.setImmutableSkeleton(skeleton).valid() || !runtime.evaluatePose(pose,global)) return false;
    if (!near(matrixTranslation(global.joints[1]).x,0) || !near(matrixTranslation(global.joints[1]).y,0))
        return false;
    if (!take.setStep(true)) return false;
    take.sample(pose);
    if (!near(pose.joints[0].translation.x,0) || !take.undo() || take.step()) return false;
    if (!take.seek(0)) return false;
    take.play(true);
    take.advance(0.5F,false);
    if (take.frame()!=15 || !take.playing()) return false;
    take.advance(std::numeric_limits<float>::quiet_NaN(),false);
    take.advance(-2,false);
    if (take.frame()!=15) return false;
    take.advance(2,false);
    if (take.frame()!=60 || take.playing() || take.seconds()!=2) return false;
    take.play(true);
    if (take.frame()!=0) return false;
    take.advance(2.5F,true);
    if (!take.playing() || take.frame()!=15 || !take.seek(60) || take.playing() || take.frame()!=60)
        return false;
    // The compiled result must match runtime sampling including the exact end key.
    for (int frame=0;frame<=60;++frame) {
        LocalPose reference;
        if (!take.seek(frame) || !sampleClip(take.clip(),skeleton,take.seconds(),WrapMode::Clamp,reference)) return false;
        take.sample(pose);
        if (!near(pose.joints[0].translation.x,reference.joints[0].translation.x) ||
            !near(pose.joints[0].rotation.w,reference.joints[0].rotation.w)) return false;
    }
    return bind.joints[0].translation.x==0 && skeleton.joints[0].bindLocal.rotation.w==1;
}

bool moveAnchors() {
    // Two rotated, mirrored and non-uniform parents induce shear.
    auto model=rig();
    model.joints[0].bindLocal={{.2F,-.4F,.1F},normalize({.3F,.7F,.1F,1.F}),{-2,3,.5F}};
    model.joints[1].bindLocal.rotation=normalize({.6F,.1F,.3F,1.F});
    model.joints.push_back({"tool",1,{{0,.15F,0}}});
    auto start=makeBindPose(model);
    GlobalPose global;
    if (!evaluateGlobalPose(model,start,global)) return false;
    const auto move=anchor::Move::begin(model,2,start,global,start,nullptr);
    LocalPose result;
    const math::Vec3 delta{.12F,-.08F,.16F};
    if (!move || !move->solve(delta,result) || !evaluateGlobalPose(model,result,global) ||
        math::length(matrixTranslation(global.joints[2])-move->origin-delta)>1.e-5F ||
        move->solve({std::numeric_limits<float>::infinity(),0,0},result)) return false;
    global.joints[1].values.fill(0);
    if (anchor::Move::begin(model,2,start,global,start,nullptr)) return false;

    Skeleton arm;
    arm.joints={{"root",-1,{}},{"DEF-upper_arm.R",0,{{0,.1F,0}}},
        {"DEF-forearm.R",1,{{0,.3F,0},normalize({.3F,0,0,1.F})}},
        {"DEF-forearm.R.001",2,{{0,.15F,0}}},{"DEF-hand.R",3,{{0,.15F,0}}}};
    start=makeBindPose(arm);
    PoseTake take(arm);
    if (!evaluateGlobalPose(arm,start,global) || !take.capture(start) || !take.seek(12)) return false;
    const auto wrist=anchor::Move::begin(arm,4,start,global,start,&take);
    if (!wrist || wrist->affected().size()!=2 || !wrist->solve({.04F,0,0},result) ||
        !evaluateGlobalPose(arm,result,global) || matrixTranslation(global.joints[4]).x<.03F ||
        !take.keyChain(wrist->affected(),result) || !take.at(1,12) || !take.at(2,12) || take.at(3,12)) return false;
    if (!take.undo() || take.canUndo() || take.at(1,12) || take.at(2,12)) return false;
    result.joints[1].translation.x+=.1F;
    if (take.keyChain(wrist->affected(),result) || !take.canRedo() || take.at(2,12) ||
        !take.redo() || !take.at(1,12) || !take.at(2,12)) return false;
    if (!wrist->solve({10,-10,5},result)) return false;
    for (const auto i:wrist->affected())
        if (!take.limits(i).permits(start.joints[i],result.joints[i])) return false;
    return true;
}

bool edit() {
    const auto skeleton=rig();
    const auto pose=makeBindPose(skeleton);
    PoseTake take(skeleton);
    if (!take.capture(pose) || take.seek(-1) || take.seek(61) || take.erase(0) ||
        take.moveKey(1,1) || take.resetJoint(9) || take.resize(0) || take.resize(1801)) return false;
    auto local=pose.joints[1];
    local.rotation={0,0,0,0};
    if (take.key(1,local) || take.canUndo()) return false;
    local.rotation={}; local.translation.x=std::numeric_limits<float>::infinity();
    if (take.key(1,local)) return false;
    local.translation.x=0.25F;
    if (!take.seek(12) || !take.key(1,local)) return false;
    local.translation.x=0.75F;
    if (!take.key(1,local) || take.keys().size()!=3 || !take.at(1,12) ||
        !near(take.at(1,12)->local.translation.x,0.75F)) return false;
    if (!take.undo() || !near(take.at(1,12)->local.translation.x,0.25F) || !take.redo()) return false;
    if (take.resize(11) || take.last()!=60 || !take.resize(24) || take.moveKey(1,0) ||
        take.moveKey(1,25) || !take.moveKey(1,13) || take.at(1,12) || !take.at(1,13)) return false;
    if (!take.undo() || take.frame()!=12 || !take.redo() || take.frame()!=13) return false;
    if (!take.seek(14) || !take.resetJoint(1) || take.moveKey(1,13) || !take.erase(1) ||
        take.at(1,14) || !take.undo() || !take.at(1,14)) return false;
    if (!take.setStep(true) || take.canRedo()) return false;
    for (int i=0;i<48;++i) if (!take.setStep(!take.step())) return false;
    std::size_t count=0;
    while (take.undo()) ++count;
    return count==PoseTake::maxHistory;
}

std::string bytes(const fs::path& path) {
    std::ifstream in(path,std::ios::binary);
    return {std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>()};
}
bool anatomy(const fs::path& directory) {
    Skeleton rig;
    rig.name="Biped";
    rig.joints={{"root",-1,{}},{"DEF-forearm.L",0,{{0,.3F,0}}},
                {"DEF-forearm.R",0,{{0,.3F,0}}},{"DEF-hand.L",1,{{0,.22F,0}}},
                {"socket_grip",3,{}},{"DEF-f_index.02.L",3,{{0,.04F,0}}}};
    std::vector<AnimationClip> clips(1);
    auto& clip=clips.front();
    clip.name="Armed idle";
    clip.duration=1;
    auto& wrist=clip.tracks.emplace_back(3);
    wrist.rotation.keys={{0,{1,0,0,0}},{1,{1,0,0,0}}};
    LocalPose start;
    if (!sampleClip(clip,rig,.5F,WrapMode::Clamp,start)) return false;
    PoseTake take(rig,clips);
    if (take.capture(start) || !take.capture(start,0,.5F)) return false;
    auto moved=start;
    moved.joints[3].translation.z+=.02F;
    if (take.capture(moved,0,.5F) || take.capture(start,1,.5F) ||
        take.capture(start,0,1.1F) || !take.at(3,0) || take.reference(3).rotation.x!=1.F) return false;
    if (!take.limits(4).fixed() || take.limits(5).fixed() ||
        take.limits(1).high.x!=take.limits(2).high.x || take.limits(1).low.z!=take.limits(2).low.z ||
        take.limits(5).high.y>=take.limits(3).high.y) return false;
    auto invalid=start.joints[1];
    invalid.translation.y+=.001F;
    if (take.key(1,invalid)) return false;
    invalid=start.joints[1];
    invalid.scale.x=1.1F;
    if (take.key(1,invalid)) return false;
    invalid=start.joints[1];
    invalid.rotation={0,0,1,0};
    if (take.key(1,invalid) || take.canUndo()) return false;
    const auto limits=take.limits(1);
    auto elbow=start.joints[1];
    elbow.rotation=limits.rotate(elbow.rotation,{-200,-200,-200});
    if (!take.key(1,elbow) || !take.seek(30)) return false;
    elbow.rotation=limits.rotate(start.joints[1].rotation,{7,9,2});
    if (!take.key(1,elbow)) return false;
    const auto q=limits.rotate(start.joints[1].rotation,{200,200,200});
    elbow.rotation={-q.x,-q.y,-q.z,-q.w};
    if (!take.key(1,elbow,true) || !take.undo() || take.at(1,30) || !take.redo()) return false;
    for (int i=0;i<=30;++i) {
        LocalPose pose;
        if (!take.seek(i)) return false;
        take.sample(pose);
        if (!limits.permits(start.joints[1],pose.joints[1])) return false;
    }
    if (!take.resetJoint(3) || !take.saveNew(directory,"actor","grip")) return false;
    PoseTake opened(rig,clips);
    if (!opened.load(directory,"actor","grip") || !opened.seek(30) ||
        !opened.at(3,30) || std::abs(opened.at(3,30)->local.rotation.x)<.99F) return false;
    auto data=bytes(directory/"StudioClips"/"take-grip"/"motion.nct");
    const auto joint=data.find("\n1 0 ");
    if (joint==std::string::npos) return false;
    data.replace(joint+5,1,"10");
    const auto bad=directory/"StudioClips"/"take-stretched";
    if (!fs::create_directory(bad)) return false;
    { std::ofstream out(bad/"motion.nct",std::ios::binary); out<<data; }
    return !opened.load(directory,"actor","stretched") && opened.frame()==30 &&
           opened.at(3,30) && !opened.dirty();
}
bool storage(const fs::path& directory) {
    const auto skeleton=rig();
    const auto start=makeBindPose(skeleton);
    PoseTake take(skeleton);
    auto local=start.joints[1];
    local.translation.x=0.12345678F;
    if (!take.capture(start) || !take.seek(30) || !take.key(1,local) ||
        !take.setStep(true) || !take.resize(38)) return false;
    for (const char* name:{"","../outside","a/b","a\\b","x:y","*","..","dot.name"}) {
        if (take.saveNew(directory,"hero",name)) return false;
    }
    if (!take.dirty() || !take.saveNew(directory,"hero","jump_01") || take.dirty()) {
        std::cerr<<take.message()<<'\n';
        return false;
    }
    const auto path=directory/"StudioClips"/"take-jump_01"/"motion.nct";
    const auto original=bytes(path);
    if (original.empty() || !take.undo() || !take.dirty() || take.load(directory,"hero","jump_01") ||
        take.saveNew(directory,"hero","jump_01") || bytes(path)!=original || !take.redo() || take.dirty())
        return false;
    PoseTake opened(skeleton);
    if (opened.load(directory,"other","jump_01") || !opened.load(directory,"hero","jump_01") ||
        opened.dirty() || opened.canUndo() || !opened.step() || opened.last()!=38 || !opened.seek(30) ||
        !opened.at(1,30) || opened.at(1,30)->local.translation.x!=local.translation.x) return false;
    auto different=rig();
    different.joints[1].bindLocal.translation.y=1.1F;
    PoseTake wrong(different);
    if (wrong.load(directory,"hero","jump_01")) return false;
    const auto bad=directory/"StudioClips"/"take-bad";
    if (!fs::create_directory(bad)) return false;
    auto rejects=[&](const std::string& data) {
        { std::ofstream out(bad/"motion.nct",std::ios::binary); out<<data; }
        return !opened.load(directory,"hero","bad") && opened.frame()==30 && !opened.dirty() &&
               opened.at(1,30) && opened.at(1,30)->local.translation.x==local.translation.x;
    };
    if (!rejects(original.substr(0,original.size()/2)) || !rejects(original+"extra") ||
        !rejects(std::string(4*1024*1024+1,' '))) return false;
    const auto key=original.find("\n1 30 ");
    if (key==std::string::npos) return false;
    for (const char* badKey:{"\n1 0 ","\n9 30 ","\n1 39 ","\n1 30 nan "}) {
        auto malformed=original;
        malformed.replace(key,6,badKey);
        if (!rejects(malformed)) return false;
    }
    if (!opened.resetJoint(1) || !opened.saveNew(directory,"hero","jump_02") ||
        !opened.load(directory,"hero","jump_02")) return false;
    return opened.at(1,30) && opened.at(1,30)->local.translation.x==0 && bytes(path)==original;
}
}

int poseTakeContracts(const std::filesystem::path& directory) {
    if (!moveAnchors()) { std::cerr<<"Anchor conversion or atomic history failed\n"; return 135; }
    if (!playback()) { std::cerr<<"Pose take playback or interpolation failed\n"; return 131; }
    if (!edit()) { std::cerr<<"Pose take editing or history failed\n"; return 132; }
    if (!anatomy(directory)) { std::cerr<<"Humanoid pose limits or source recovery failed\n"; return 134; }
    if (!storage(directory)) { std::cerr<<"Pose take round-trip or rejection failed\n"; return 133; }
    return 0;
}
} // namespace novacore::editor
