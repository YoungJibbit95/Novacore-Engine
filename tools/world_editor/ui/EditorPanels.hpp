#pragma once
#include "document/Selection.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>

namespace novacore::platform { class InputSnapshot; }
namespace novacore::render { struct RenderFrameInfo; }
namespace novacore::editor {
struct EditorSession;

struct Rect {
    float x, y, w, h;
    bool contains(float px, float py) const {
        return px >= x && py >= y && px < x + w && py < y + h;
    }
};
struct Layout {
    float w, h, s, left, right, top, bottom;
    std::optional<Rect> viewportOverride;
    explicit Layout(unsigned width, unsigned height)
        : w(static_cast<float>(width)), h(static_cast<float>(height)),
          s(std::clamp(std::min(w / 1280, h / 720), 1.0F, 2.0F)),
          left(std::min(200 * s, w * 0.23F)), right(std::min(244 * s, w * 0.28F)),
          top(70 * s), bottom(36 * s) {}
    Rect viewport() const { return viewportOverride.value_or(Rect{left, top, w - left - right, h - top - bottom}); }
    Rect add() const { return {8*s, 36*s, 112*s, 26*s}; }
    Rect save() const { return {128*s, 36*s, 96*s, 26*s}; }
    Rect reload() const { return {232*s, 36*s, 112*s, 26*s}; }
    Rect duplicate() const { return {352*s,36*s,72*s,26*s}; }
    Rect erase() const { return {432*s,36*s,72*s,26*s}; }
    Rect undo() const { return {512*s,36*s,72*s,26*s}; }
    Rect redo() const { return {592*s,36*s,72*s,26*s}; }
    Rect open() const { return {672*s,36*s,64*s,26*s}; }
    Rect saveAs() const { return {744*s,36*s,96*s,26*s}; }
    Rect play() const { return {848*s,36*s,96*s,26*s}; }
    Rect numeric(unsigned rowIndex) const {
        return {inspectorX(),(174+30*static_cast<float>(rowIndex))*s,
            w-78*s-inspectorX(),24*s};
    }
    Rect row(std::size_t i) const { return {6*s, (108 + 24*static_cast<float>(i))*s, left - 12*s, 22*s}; }
    std::size_t capacity() const {
        return static_cast<std::size_t>(std::max(0.0F, std::floor((h - bottom - 142*s) / (24*s))));
    }
    Rect prev() const { return {6*s, h-bottom-26*s, (left-18*s)/2, 22*s}; }
    Rect next() const { auto r=prev(); r.x += r.w+6*s; return r; }
    float inspectorX() const { return w - right + 10*s; }
    Rect minus(unsigned rowIndex) const { return {w-72*s, (174+30*static_cast<float>(rowIndex))*s, 26*s, 24*s}; }
    Rect plus(unsigned rowIndex) const { auto r=minus(rowIndex); r.x+=32*s; return r; }
    Rect collision() const { return {inspectorX(), 366*s, right-20*s, 26*s}; }
};

void beginNumeric(EditorSession& editor, unsigned row);
void numericInput(EditorSession& editor, const platform::InputSnapshot& input);
bool clickPanels(EditorSession& editor, const Layout& layout, float x, float y,
                 SelectionMode mode=SelectionMode::Replace);
void drawPanels(render::RenderFrameInfo& frame, const EditorSession& editor, const Layout& layout);

} // namespace novacore::editor
