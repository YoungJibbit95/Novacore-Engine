#pragma once
#include <string>
#include <vector>

namespace novacore::editor {
enum class SelectionMode { Replace, Extend, Toggle };
[[nodiscard]] constexpr SelectionMode selectionMode(bool shift,bool ctrl) {
    return ctrl?SelectionMode::Toggle:shift?SelectionMode::Extend:SelectionMode::Replace;
}
using SelectionOrder=std::vector<std::string>;
} // namespace novacore::editor
