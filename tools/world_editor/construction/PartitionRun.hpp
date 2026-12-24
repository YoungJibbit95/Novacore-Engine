#pragma once
#include "novacore/math/Types.hpp"
#include <array>
#include <cstddef>
#include <optional>
#include <string_view>

namespace novacore::render { struct RenderCamera3D; struct RenderFrameInfo; }
namespace novacore::editor {
struct EditorSession;
enum class RunAxis { Dominant, X, Z };
enum class OpeningKind { Solid, Door, Window };
struct Opening {
    OpeningKind kind=OpeningKind::Solid;
    float width=1.2F,height=2.2F,offset=0,sill=0.9F;
};
// Distances are relative. Resizing an earlier span carries all subsequent corners.
struct RunSpan {
    bool alongX=true;
    float distance=0;
    Opening opening;
};
struct PartitionRun {
    static constexpr std::size_t maxSpans=32;
    bool stairs=false,blocking=true;
    float grid=0.25F,baseY=0,height=3,thickness=0.2F,maxPanel=2;
    float stairWidth=1.5F,rise=0.175F;
    int steps=8;
    RunAxis axis=RunAxis::Dominant;
    std::optional<math::Vec3> origin;
    std::array<RunSpan,maxSpans> spans{};
    std::size_t count=0;
    Opening next;
    int editing=-1;
    float extension=4;
    float startX=0,startZ=0;
    bool revealInspector=true;
    void clearPath() { origin.reset(); count=0; editing=-1; next={}; }
    [[nodiscard]] bool extendible() const { return count<(stairs?1U:maxSpans); }
    [[nodiscard]] bool drawing() const { return editing<0 && extendible(); }
};
struct RunBox {
    std::string_view name;
    math::Vec3 center,half;
    std::size_t span{};
};
struct RunGeometry {
    static constexpr std::size_t maxBoxes=128;
    std::array<RunBox,maxBoxes> boxes{};
    std::size_t count=0;
    math::Vec3 end{};
    float length=0;
    const char* error=nullptr;
    [[nodiscard]] bool ready() const { return !error && count>0; }
};
// The same bounded solver drives preview, diagnostics and the history transaction.
[[nodiscard]] RunGeometry runGeometry(const PartitionRun& run,std::size_t existing=0);
[[nodiscard]] RunGeometry hoverGeometry(const PartitionRun& run,math::Vec3 point,std::size_t existing);
[[nodiscard]] std::optional<math::Vec3> runGridPoint(const PartitionRun& run,
    const render::RenderCamera3D& camera,unsigned width,unsigned height,float x,float y);
bool beginRun(EditorSession& editor,bool stairs);
bool addRunPoint(EditorSession& editor,math::Vec3 point);
bool extendRun(EditorSession& editor,bool alongX,float distance);
void backRun(EditorSession& editor);
bool placeRun(EditorSession& editor);
void drawRunPreview(const EditorSession& editor,render::RenderFrameInfo& frame);
} // namespace novacore::editor
