#pragma once
#include "assets/AssetPreview.hpp"
#include "workspaces/character/CharacterGrip.hpp"
#include "workspaces/character/PoseTake.hpp"
#include "novacore/assets/GltfAnimationBridge.hpp"
#include <memory>
#include <string>
#include <vector>

namespace novacore::editor {
struct CharacterJointHandle {
    int joint;
    math::Vec2 pixel;
    float depth;
};

// The working pose belongs to the preview. The imported rig and clips stay immutable.
class CharacterPreview final {
public:
    enum class AnchorMode { Rotate, Model, Parent };
    void setAnchorMode(AnchorMode mode);
    [[nodiscard]] AnchorMode anchorMode() const;
    explicit CharacterPreview(render::Renderer& renderer);
    ~CharacterPreview();
    CharacterPreview(const CharacterPreview&)=delete;
    CharacterPreview& operator=(const CharacterPreview&)=delete;
    bool open(const AssetBrowser& browser,std::string_view id);
    void close();
    void suspend();
    bool resume();
    bool bindPose();
    bool chooseClip(int index,float time=0);
    bool setPlaying(bool enabled);
    bool setLoop(bool enabled);
    [[nodiscard]] PoseTake* take();
    [[nodiscard]] const PoseTake* take() const;
    bool startTake();
    bool openTake(const std::filesystem::path& project,std::string_view name);
    bool closeTake(bool discard=false);
    bool refreshTake();
    void advance(float dt);
    [[nodiscard]] bool active() const;
    [[nodiscard]] bool drawable() const;
    [[nodiscard]] const assets::GltfAnimationAsset* animationAsset() const;
    [[nodiscard]] const assets::GltfMeshData* source() const;
    [[nodiscard]] const animation::AnimationRuntime* runtime() const;
    [[nodiscard]] const animation::LocalPose& localPose() const;
    [[nodiscard]] const animation::GlobalPose& globalPose() const;
    [[nodiscard]] std::vector<CharacterJointHandle> jointHandles(unsigned width,unsigned height,const Rect& region) const;
    bool beginJointDrag(math::Vec2 cursor,float hitRadius,unsigned width,unsigned height,const Rect& region);
    bool dragJointTo(math::Vec2 cursor);
    void endJointDrag(bool cancel);
    [[nodiscard]] bool draggingJoint() const;
    [[nodiscard]] bool hasWorkingPose() const;
    [[nodiscard]] const PreviewBounds& bounds() const { return bounds_; }
    [[nodiscard]] std::string_view id() const { return id_; }
    [[nodiscard]] const std::string& error() const { return error_; }
    [[nodiscard]] std::uint64_t deformationHash() const;
    [[nodiscard]] render::RenderFrameInfo frame(unsigned width,unsigned height,const Rect& region) const;
    [[nodiscard]] int clip() const { return clip_; }
    [[nodiscard]] float time() const { return time_; }
    [[nodiscard]] bool playing() const { return playing_; }
    [[nodiscard]] bool loop() const { return loop_; }
    int selectedJoint=-1;
    bool skeletonOverlay=false,showStage=true,autoOrbit=false;
    bool showAnchors=false;
    bool eyeView=false;
    float eyeFov=74.F,eyeYaw=0.F;
    bool hasEye=false,followJoint=false;
    math::Vec3 cameraOffset{};
    void resetCamera();
    void focusJoint();
    void orbit(float dx,float dy);
    void pan(float dx,float dy,unsigned width,unsigned height,const Rect&);
    void dolly(float steps);
    [[nodiscard]] render::RenderCamera3D previewCamera(unsigned,unsigned,const Rect&) const;
    float yaw=154,pitch=-10,zoom=0.76F;
    CharacterGrip grip;
private:
    struct Session;
    bool updateMesh();
    bool applyJointTransform(std::size_t joint,animation::Transform transform);
    render::Renderer& renderer_;
    std::unique_ptr<Session> session_;
    PreviewBounds bounds_{};
    std::string id_,error_;
    int clip_=-1;
    float time_=0;
    bool playing_=false,loop_=true,poseReady_=false;
};
}
