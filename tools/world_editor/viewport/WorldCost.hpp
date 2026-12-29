#pragma once
#include "viewport/EditorCamera.hpp"
#include "ui/EditorPanels.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace novacore::editor::cost {
struct View {
    render::RenderCamera3D camera;
    unsigned width{},height{};
    Rect region{}; // dock in framebuffer pixels
};
struct Item {
    std::size_t row{}; // index in the current World document
    std::string id,asset;
    std::uint64_t triangles{};
    Rect pixels{}; // projected bounds clipped to the dock
};
struct Report {
    std::vector<Item> items; // visible static meshes, largest first
    std::uint64_t triangles{};
    std::size_t missing{}; // unavailable geometry, excluded from total
};
struct Option {
    std::string asset;
    std::uint64_t triangles{}; // per instance
    bool recommended=false;
};
enum class Action { None, Pick, Inspect, Focus, Group, Visible, All, Preview, Before, After, Apply, Cancel };
struct Command {
    Action action{};
    std::string id; // world ID for Pick/Inspect/Focus/Group, asset for Visible/All/Preview
};
struct Panel {
    const View& view;
    const Report& before;
    const Report* after{}; // present only for a cost replacement
    bool showingAfter{};
    bool applyReady{};
    bool enabled{},canInspect{};
    std::string activeAsset; // source of selected mesh
    std::string target;
    std::size_t selected{}; // count of swaps with this source in current selection
    const std::vector<Option>& options;
    std::string notice;
    std::size_t selectedInView{};
};
} // namespace novacore::editor::cost
