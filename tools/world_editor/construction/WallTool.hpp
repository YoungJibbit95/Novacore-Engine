#pragma once
#include "novacore/world/WorldDocument.hpp"
#include "construction/RoomTool.hpp"
#include "construction/PartitionRun.hpp"
#include <optional>

namespace novacore::render { struct RenderFrameInfo; }
namespace novacore::editor {
struct EditorSession;
struct WallSettings {
    bool active=false,room=false;
    RoomOptions roomOptions;
    float height=3.0F,thickness=0.25F;
    std::optional<math::Vec3> start,hover;
    std::optional<PartitionRun> run;
    std::string runTexture;
    float runTiling=1;
    void cancel() { start.reset(); hover.reset(); if (run) run->clearPath(); }
    void leave() { cancel(); run.reset(); runTexture.clear(); runTiling=1; active=false; }
};
struct WallSegment {
    math::Vec3 center,halfExtents,end;
    float length{};
};
// Ground-level axis-aligned centreline. The dominant snapped X/Z delta
// selects the actual supported axis, including the visible endpoint.
[[nodiscard]] std::optional<WallSegment> wallSegment(math::Vec3 start,math::Vec3 target,
    float height,float thickness);
bool wallClick(EditorSession& editor,math::Vec3 point);
void drawWallPreview(const EditorSession& editor,render::RenderFrameInfo& frame);
} // namespace novacore::editor
