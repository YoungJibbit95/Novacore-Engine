#pragma once

#include "novacore/platform/InputAction.hpp"

#include <array>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace novacore::editor {

// Editor-local chords extend the engine's input snapshot; no game bindings
// or platform-specific key types leak into editor command policy.
enum class EditorAction {
    Camera, CameraAlternate, Forward, Backward, Left, Right, Up, Down, Boost, Precision, LevelFlight,
    AddBox, Duplicate, Delete, Undo, Redo, RedoAlternate, Save, SaveAs, Open,
    Reload, Focus, Help, SelectTool, TranslateTool, RotateTool, ScaleTool,
    Overview, PlayerView, SaveView, RecallView, PreviousView, Count
};

inline constexpr unsigned keyShift=160, keyCtrl=162, keyAlt=164, keySuper=166;
inline constexpr unsigned keyEscape=27, keyDelete=127, keyF1=112;
inline constexpr unsigned modShift=1, modCtrl=2, modAlt=4, modSuper=8;

struct EditorChord {
    platform::InputControl control{};
    unsigned modifiers{};
};

class EditorKeymap final {
public:
    EditorKeymap();
    [[nodiscard]] bool held(EditorAction action,const platform::InputSnapshot& keys) const;
    [[nodiscard]] std::optional<EditorAction> command(const platform::InputSnapshot& keys) const;
    [[nodiscard]] bool cameraTriggerDown(const platform::InputSnapshot& keys) const;
    [[nodiscard]] bool cameraHeld(const platform::InputSnapshot& keys) const;
    [[nodiscard]] std::string label(EditorAction action) const;
    [[nodiscard]] static std::string_view name(EditorAction action);
    // Transactional overrides, one action=chord per line. Defaults fill
    // unspecified entries. Unknown/duplicate/conflicting bindings fail.
    [[nodiscard]] std::optional<std::string> parse(std::string_view text);
    [[nodiscard]] std::optional<std::string> load(const std::filesystem::path& path);
private:
    std::array<EditorChord,static_cast<std::size_t>(EditorAction::Count)> chords_{};
};

} // namespace novacore::editor
