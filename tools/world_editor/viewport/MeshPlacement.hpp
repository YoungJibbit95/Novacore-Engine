#pragma once
#include "novacore/render/CameraProjection.hpp"
#include <optional>

namespace novacore::editor {

// An asset-row drag owns the pointer until release, even after Escape or
// failed resource validation. Leaving the viewport is not itself a cancel:
// the user can move back to a valid grid point before releasing.
class MeshPlacementGesture final {
public:
    enum class Result { Idle, Hold, Place, Cancel };
    void begin(bool armed) { active_=true; cancelled_=!armed; }
    [[nodiscard]] bool active() const { return active_; }
    [[nodiscard]] bool previewAllowed() const { return active_&&!cancelled_; }
    Result advance(bool leftDown,bool validDrop,bool abort) {
        if (!active_) return Result::Idle;
        cancelled_|=abort;
        if (leftDown) return Result::Hold;
        const auto result=cancelled_||!validDrop?Result::Cancel:Result::Place;
        active_=false; cancelled_=false;
        return result;
    }
private:
    bool active_=false,cancelled_=false;
};

struct EditorSession;
class WorldMeshResources;

// Hit the horizontal plane through a group pivot, in framebuffer pixels.
[[nodiscard]] std::optional<math::Vec3> placementOnPlane(
    const render::RenderCamera3D& camera,unsigned width,unsigned height,
    float x,float y,float planeHeight);

// Intersect the actual framebuffer ray with Y=0 and snap X/Z.
[[nodiscard]] std::optional<math::Vec3> meshPlacementOnGrid(
    const render::RenderCamera3D& camera,unsigned width,unsigned height,
    float x,float y,float originHeight,float gridStep=0.25F);

// First surface slice: nearest visible box or imported mesh geometry.
// Placement requires horizontal support by default. Footway points can
// also snap to visible walkable slopes. Never pick through an occluder.
[[nodiscard]] std::optional<math::Vec3> placementOnSupport(
    const EditorSession& editor,const WorldMeshResources* meshes,
    const render::RenderCamera3D& camera,unsigned width,unsigned height,float x,float y,float originHeight=0,
    float minimumUp=.99999F);

// Surface mode uses exact unsnapped X/Z and the same local bottom offset.
// Both click placement and drag preview/release call this shared function.
[[nodiscard]] std::optional<math::Vec3> meshPlacementPosition(
    const EditorSession& editor,const WorldMeshResources* meshes,
    const render::RenderCamera3D& camera,unsigned width,unsigned height,float x,float y);
} // namespace novacore::editor
