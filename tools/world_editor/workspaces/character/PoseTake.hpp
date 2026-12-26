#pragma once

#include "novacore/animation/AnimationClip.hpp"
#include "workspaces/character/PoseLimits.hpp"
#include <span>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::editor {

// Frame addresses are exact; a take compiles into the engine's existing TRS
// tracks. Neither the imported skeleton nor an imported clip is ever mutated.
struct PoseKey {
    animation::JointIndex joint{};
    int frame{};
    animation::Transform local;
};

class PoseTake final {
public:
    static constexpr int fps=30, maxFrame=1800;
    static constexpr std::size_t maxKeys=8192, maxHistory=32;

    // The preview session owns both this take and its immutable skeleton.
    explicit PoseTake(const animation::Skeleton& skeleton,std::span<const animation::AnimationClip> clips={})
        : rig_(skeleton),clips_(clips),humanoid_(humanoidRig(skeleton)) {}
    [[nodiscard]] PoseLimits limits(animation::JointIndex i) const {
        return poseLimits(rig_.joints[i].name,humanoid_);
    }
    [[nodiscard]] const animation::Transform& reference(animation::JointIndex i) const {
        return reference_.joints.empty()?rig_.joints[i].bindLocal:reference_.joints[i];
    }
    PoseTake(const PoseTake&)=delete;
    PoseTake& operator=(const PoseTake&)=delete;
    bool capture(const animation::LocalPose& start,int clip=-1,float time=0);
    bool key(animation::JointIndex joint,animation::Transform local,bool continuedDrag=false);
    // A positional drag can rotate several bones. Publish all keys or none.
    bool keyChain(std::span<const animation::JointIndex> chain,const animation::LocalPose& pose);
    bool resetJoint(animation::JointIndex joint);
    bool erase(animation::JointIndex joint);
    bool moveKey(animation::JointIndex joint,int destination);
    bool resize(int last);
    bool setStep(bool enabled);
    bool undo();
    bool redo();
    bool seek(int frame);
    void play(bool on);
    void advance(float dt,bool loop);
    void sample(animation::LocalPose& out) const;
    [[nodiscard]] const PoseKey* at(animation::JointIndex joint,int frame) const;
    [[nodiscard]] const animation::AnimationClip& clip() const { return compiled_; }
    [[nodiscard]] const std::vector<std::size_t>& movingTracks() const { return moving_; }
    [[nodiscard]] const std::vector<PoseKey>& keys() const { return data_.keys; }
    [[nodiscard]] int frame() const;
    [[nodiscard]] int last() const { return data_.last; }
    [[nodiscard]] float seconds() const { return time_; }
    [[nodiscard]] bool step() const { return data_.step; }
    [[nodiscard]] bool playing() const { return playing_; }
    [[nodiscard]] bool dirty() const { return data_.revision!=saved_; }
    [[nodiscard]] bool canUndo() const { return !undo_.empty(); }
    [[nodiscard]] bool canRedo() const { return !redo_.empty(); }
    [[nodiscard]] const std::string& message() const { return message_; }

    // Create a new take directory. Existing exports are never overwritten.
    bool saveNew(const std::filesystem::path& project,std::string_view character,std::string_view name);
    bool load(const std::filesystem::path& project,std::string_view character,std::string_view name);

private:
    struct State {
        std::vector<PoseKey> keys;
        int last=60;
        bool step=false;
        std::uint64_t revision=0;
    };
    struct Edit {
        State data;
        int frame=0;
    };
    const animation::Skeleton& rig_;
    std::span<const animation::AnimationClip> clips_;
    bool humanoid_;
    int sourceClip_=-1;
    float sourceTime_=0;
    animation::LocalPose reference_;
    bool initialize(State data,int clip,float time);
    State data_;
    animation::AnimationClip compiled_;
    std::vector<std::size_t> moving_;
    std::vector<Edit> undo_,redo_;
    std::string message_;
    float time_=0;
    bool playing_=false;
    std::uint64_t saved_=0,next_=1;
    bool fail(std::string reason);
    bool compile(const State& data,animation::AnimationClip& result);
    void setCompiled(animation::AnimationClip clip);
    bool publish(State data,bool initial=false,bool continuedDrag=false);
    bool restore(std::vector<Edit>& from,std::vector<Edit>& to);
};
} // namespace novacore::editor
