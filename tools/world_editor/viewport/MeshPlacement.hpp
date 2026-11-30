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

// First placement tool: intersect the actual framebuffer ray with the
// construction plane Y=0 and snap X/Z. Surface snapping is a later tool.
[[nodiscard]] std::optional<math::Vec3> meshPlacementOnGrid(
    const render::RenderCamera3D& camera,unsigned width,unsigned height,
    float x,float y,float originHeight);
} // namespace novacore::editor
