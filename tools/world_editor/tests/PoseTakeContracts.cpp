#include "workspaces/character/PoseTake.hpp"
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
    if (!playback()) { std::cerr<<"Pose take playback or interpolation failed\n"; return 131; }
    if (!edit()) { std::cerr<<"Pose take editing or history failed\n"; return 132; }
    if (!storage(directory)) { std::cerr<<"Pose take round-trip or rejection failed\n"; return 133; }
    return 0;
}
} // namespace novacore::editor
