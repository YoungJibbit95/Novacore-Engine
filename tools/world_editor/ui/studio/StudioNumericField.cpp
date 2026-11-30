#include "ui/studio/StudioNumericField.hpp"
#include "imgui.h"
#include <array>
#include <charconv>
#include <cmath>
#include <limits>

namespace novacore::editor {

std::optional<float> parseStudioNumber(std::string_view text) {
    if (text.empty()||text.size()>63) return {};
    if (text.front()=='+') {
        text.remove_prefix(1);
        if (text.empty()||text.front()=='-'||text.front()=='+') return {};
    }
    float result=0;
    const auto parsed=std::from_chars(text.data(),text.data()+text.size(),result,std::chars_format::general);
    if (parsed.ec!=std::errc{}||parsed.ptr!=text.data()+text.size()||!std::isfinite(result)) return {};
    return result;
}

std::optional<float> studioNumericField(const char* label,float committed) {
    // InputScalar/InputFloat explicitly reject EnterReturnsTrue in the
    // pinned ImGui API. InputText owns the active edit internally and
    // copies the draft back into the buffer on validation. Reinitializing
    // inactive fields from the committed value also handles undo/reload.
    std::array<char,64> draft{};
    const auto encoded=std::to_chars(draft.data(),draft.data()+draft.size()-1,
        committed,std::chars_format::general,std::numeric_limits<float>::max_digits10);
    if (encoded.ec!=std::errc{}) return {};
    if (!ImGui::InputText(label,draft.data(),draft.size(),
        ImGuiInputTextFlags_EnterReturnsTrue|ImGuiInputTextFlags_CharsScientific|
        ImGuiInputTextFlags_AutoSelectAll)) return {};
    return parseStudioNumber(draft.data());
}

} // namespace novacore::editor
