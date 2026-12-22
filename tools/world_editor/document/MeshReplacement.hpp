#pragma once

#include "document/TransformEdit.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace novacore::editor {
struct EditorSession;

// A proposed edit. No preview object enters the document or save stream.
class MeshReplacement {
public:
    [[nodiscard]] bool prepare(EditorSession& editor,const std::string& target);
    [[nodiscard]] bool current(const EditorSession& editor) const;
    [[nodiscard]] bool commit(EditorSession& editor);
    [[nodiscard]] const std::string& target() const { return target_; }
    [[nodiscard]] const std::vector<ObjectDelta>& changes() const { return changes_; }
    [[nodiscard]] std::size_t skipped() const { return skipped_; }
    [[nodiscard]] std::size_t overrides() const { return overrides_; }
private:
    const EditorSession* owner_{};
    std::uint64_t generation_{},revision_{},selection_{};
    std::size_t skipped_{},overrides_{};
    std::string target_;
    std::vector<ObjectDelta> changes_;
};
} // namespace novacore::editor
