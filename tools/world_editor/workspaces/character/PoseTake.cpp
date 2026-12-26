#include "workspaces/character/PoseTake.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

namespace novacore::editor {
namespace {
using namespace animation;
auto address(const PoseKey& key) { return std::pair{key.joint,key.frame}; }
auto findKey(auto& keys,JointIndex joint,int frame) {
    return std::ranges::lower_bound(keys,std::pair{joint,frame},{},address);
}
bool validTransform(const Transform& t) {
    if (!isFinite(t.translation) || !isFinite(t.rotation) || !isFinite(t.scale)) return false;
    const auto allowed=[](float v) { return std::abs(v)>=0.00001F && std::abs(v)<=10000; };
    return std::max({std::abs(t.translation.x),std::abs(t.translation.y),std::abs(t.translation.z)})<=10000 &&
        allowed(t.scale.x) && allowed(t.scale.y) && allowed(t.scale.z) &&
        std::abs(quaternionLengthSquared(t.rotation)-1)<0.002F;
}
float secondsOf(int frame) { return static_cast<float>(frame)/PoseTake::fps; }
} // namespace

bool PoseTake::fail(std::string reason) {
    message_=std::move(reason);
    return false;
}
bool PoseTake::compile(const State& data,AnimationClip& result) {
    if (data.last<1 || data.last>maxFrame) return fail("Length must be 1 to 1800 frames.");
    if (data.keys.size()>maxKeys) return fail("The take exceeds 8192 keys.");
    result.name="Studio take";
    result.duration=secondsOf(data.last);
    const auto mode=data.step?InterpolationMode::Step:InterpolationMode::Linear;
    const PoseKey* previous=nullptr;
    for (const auto& k:data.keys) {
        if (k.joint>=rig_.joints.size() || k.frame<0 || k.frame>data.last)
            return fail("A key falls outside the rig or timeline.");
        if (previous && address(k)<=address(*previous)) return fail("Duplicate or unordered keys.");
        if (!validTransform(k.local)) return fail("Invalid or unbounded joint transform.");
        if (!limits(k.joint).permits(reference(k.joint),k.local))
            return fail("Outside local rotation limits or changed bone length/scale: "+rig_.joints[k.joint].name);
        if (!previous || k.joint!=previous->joint) {
            if (k.frame!=0) return fail("A track must start at frame zero.");
            auto& track=result.tracks.emplace_back(k.joint);
            track.translation.interpolation=track.rotation.interpolation=track.scale.interpolation=mode;
        } else {
            // Do not interpolate a scale through zero, even on imported mirrored rigs.
            const auto a=previous->local.scale,b=k.local.scale;
            if (a.x*b.x<=0 || a.y*b.y<=0 || a.z*b.z<=0) return fail("Scale changes handedness.");
        }
        auto& track=result.tracks.back();
        const float t=secondsOf(k.frame);
        track.translation.keys.push_back({t,k.local.translation});
        track.rotation.keys.push_back({t,k.local.rotation});
        track.scale.keys.push_back({t,k.local.scale});
        previous=&k;
    }
    if (result.tracks.size()!=rig_.joints.size()) return fail("The initial pose is incomplete.");
    if (!validateClip(result,rig_).valid()) return fail("The engine rejected this clip or skeleton.");
    return true;
}
void PoseTake::setCompiled(AnimationClip clip) {
    compiled_=std::move(clip);
    moving_.clear();
    // Every joint has a frame-zero anchor. Compute the sparse timeline rows
    // once per edit rather than scanning hundreds of static joints per frame.
    for (std::size_t i=0;i<compiled_.tracks.size();++i)
        if (compiled_.tracks[i].translation.keys.size()>1) moving_.push_back(i);
}
bool PoseTake::publish(State data,bool initial,bool continuedDrag) {
    AnimationClip next;
    if (!compile(data,next)) return false;
    const int cursor=initial?0:frame();
    if (initial) {
        undo_.clear();
        saved_=0;
    } else if (!continuedDrag || undo_.empty() || !redo_.empty() || !dirty()) {
        if (undo_.size()>=maxHistory) undo_.erase(undo_.begin());
        undo_.push_back({std::move(data_),cursor});
    }
    redo_.clear();
    data.revision=next_++;
    data_=std::move(data);
    setCompiled(std::move(next));
    return seek(std::min(cursor,last()));
}
// Resolve the reference from the immutable asset. Never trust a frame-zero
// key from disk as the reference or every key could redefine the limits.
bool PoseTake::initialize(State data,int clip,float time) {
    LocalPose source;
    if (clip!=-1) {
        if (clip<0 || static_cast<std::size_t>(clip)>=clips_.size() || !std::isfinite(time) ||
            time<0 || time>clips_[clip].duration ||
            !sampleClip(clips_[clip],rig_,time,WrapMode::Clamp,source))
            return fail("The source clip or sample is unavailable.");
    } else if (time!=0) return fail("Invalid rest pose time.");
    std::swap(source,reference_);
    if (!publish(std::move(data),true)) {
        std::swap(source,reference_);
        return false;
    }
    sourceClip_=clip;
    sourceTime_=time;
    return true;
}
bool PoseTake::capture(const LocalPose& start,int clip,float time) {
    if (start.joints.empty() || start.joints.size()!=rig_.joints.size() || start.joints.size()>maxKeys)
        return fail("Pose and skeleton differ.");
    State data;
    data.keys.reserve(start.joints.size());
    for (std::size_t i=0;i<start.joints.size();++i)
        data.keys.push_back({static_cast<JointIndex>(i),0,start.joints[i]});
    return humanoid_?initialize(std::move(data),clip,time):initialize(std::move(data),-1,0);
}
const PoseKey* PoseTake::at(JointIndex joint,int f) const {
    const auto it=findKey(data_.keys,joint,f);
    if (it==data_.keys.end() || it->joint!=joint || it->frame!=f) return nullptr;
    return &*it;
}
bool PoseTake::key(JointIndex joint,Transform local,bool continuedDrag) {
    if (joint>=rig_.joints.size() || !validTransform(local)) return fail("Invalid joint or transform.");
    const int f=frame();
    State data=data_;
    if (!data_.revision) return fail("Capture a starting pose first.");
    auto it=findKey(data.keys,joint,f);
    if (it!=data.keys.end() && it->joint==joint && it->frame==f) it->local=local;
    else data.keys.insert(it,{joint,f,local});
    return publish(std::move(data),false,continuedDrag);
}
bool PoseTake::keyChain(std::span<const JointIndex> chain,const LocalPose& pose) {
    if (!data_.revision || chain.empty() || pose.joints.size()!=rig_.joints.size())
        return fail("An anchor requires a matching pose and a take.");
    const int f=frame();
    State data=data_;
    for (const auto joint:chain) {
        if (joint>=pose.joints.size()) return fail("Unknown anchor joint.");
        const auto it=findKey(data.keys,joint,f);
        if (it!=data.keys.end() && it->joint==joint && it->frame==f) it->local=pose.joints[joint];
        else data.keys.insert(it,{joint,f,pose.joints[joint]});
    }
    return publish(std::move(data));
}
bool PoseTake::resetJoint(JointIndex joint) {
    if (joint>=rig_.joints.size()) return fail("Select a joint first.");
    return key(joint,limits(joint).locked?reference(joint):rig_.joints[joint].bindLocal);
}
bool PoseTake::erase(JointIndex joint) {
    const int f=frame();
    if (!at(joint,f)) return fail("No key at the playhead.");
    if (!f) return fail("Frame zero anchors the track. Use Reset joint.");
    State data=data_;
    data.keys.erase(findKey(data.keys,joint,f));
    return publish(std::move(data));
}
bool PoseTake::moveKey(JointIndex joint,int destination) {
    const int f=frame();
    if (!f || !at(joint,f) || destination<=0 || destination>last()) return fail("Choose a keyed frame after zero.");
    if (at(joint,destination)) return fail("The destination already has a key.");
    State data=data_;
    auto it=findKey(data.keys,joint,f);
    const auto value=it->local;
    data.keys.erase(it);
    data.keys.insert(findKey(data.keys,joint,destination),{joint,destination,value});
    return publish(std::move(data)) && seek(destination);
}
bool PoseTake::resize(int end) {
    if (end<1 || end>maxFrame) return fail("Length must be 1 to 1800 frames.");
    if (end==last()) return true;
    if (std::ranges::any_of(data_.keys,[&](const auto& k){return k.frame>end;}))
        return fail("Move or delete later keys before shortening.");
    State data=data_;
    data.last=end;
    return publish(std::move(data));
}
bool PoseTake::setStep(bool enabled) {
    if (step()==enabled) return true;
    State data=data_;
    data.step=enabled;
    return publish(std::move(data));
}
bool PoseTake::restore(std::vector<Edit>& from,std::vector<Edit>& to) {
    if (from.empty()) return false;
    AnimationClip next;
    if (!compile(from.back().data,next)) return false;
    const int cursor=frame();
    to.push_back({std::move(data_),cursor});
    data_=std::move(from.back().data);
    setCompiled(std::move(next));
    const int target=from.back().frame;
    from.pop_back();
    return seek(target);
}
bool PoseTake::undo() { return restore(undo_,redo_); }
bool PoseTake::redo() { return restore(redo_,undo_); }
int PoseTake::frame() const { return static_cast<int>(std::round(time_*fps)); }
bool PoseTake::seek(int f) {
    if (f<0 || f>last()) return fail("Frame outside the timeline.");
    playing_=false;
    time_=secondsOf(f);
    message_.clear();
    return true;
}
void PoseTake::play(bool on) {
    if (on && frame()==last() && time_>=compiled_.duration) time_=0;
    if (!on) time_=secondsOf(frame());
    playing_=on;
}
void PoseTake::advance(float dt,bool loop) {
    if (!playing_ || !std::isfinite(dt) || dt<=0) return;
    time_=normalizeSampleTime(time_+dt,compiled_.duration,loop?WrapMode::Loop:WrapMode::Clamp);
    if (!loop && time_>=compiled_.duration) playing_=false;
}
void PoseTake::sample(LocalPose& out) const {
    if (compiled_.tracks.empty()) { out=makeBindPose(rig_); return; }
    out.joints.resize(rig_.joints.size());
    for (const auto& track:compiled_.tracks) {
        auto& joint=out.joints[track.joint];
        const auto& bind=rig_.joints[track.joint].bindLocal;
        joint.translation=sampleVec3Track(track.translation,time_,bind.translation);
        joint.rotation=sampleQuatTrack(track.rotation,time_,bind.rotation);
        joint.scale=sampleVec3Track(track.scale,time_,bind.scale);
        if (humanoid_) {
            joint.translation=reference(track.joint).translation;
            joint.scale=reference(track.joint).scale;
        }
    }
}
} // namespace novacore::editor
