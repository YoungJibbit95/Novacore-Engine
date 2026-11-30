#pragma once

#include <optional>
#include <string_view>

namespace novacore::editor {

// Exact, locale-independent inspector input. The UI holds a transient text
// draft; only Enter commits to the document and creates an undo entry.
[[nodiscard]] std::optional<float> parseStudioNumber(std::string_view text);
[[nodiscard]] std::optional<float> studioNumericField(const char* label,float committed);

} // namespace novacore::editor
