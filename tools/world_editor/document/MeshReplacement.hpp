#pragma once

#include "document/TransformEdit.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::assets { class AssetManifest; }
namespace novacore::editor {
struct EditorSession;

// Only inherited movement flags can change meaning during a mesh swap.
struct MovementImpact {
    std::size_t changed{},unknown{};
    bool targetBlocks{};
    [[nodiscard]] bool needsChoice() const { return changed || unknown; }
    void include(const world::WorldMeshInstance& source,const assets::AssetManifest& catalog);
};
enum class MovementChoice { Unreviewed, KeepBlockingState, InheritTarget };

// A proposed edit. No preview object enters the document or save stream.
class MeshReplacement {
public:
    // The catalog tool can replace a mixed selection. Cost comparisons are
    // scoped to one original mesh while retaining the whole selection.
    [[nodiscard]] bool prepare(EditorSession& editor,const std::string& target,std::string_view onlySource={});
    [[nodiscard]] bool current(const EditorSession& editor) const;
    [[nodiscard]] bool commit(EditorSession& editor);
    [[nodiscard]] MovementImpact movementImpact(const assets::AssetManifest& catalog) const;
    [[nodiscard]] bool commit(EditorSession& editor,const assets::AssetManifest& catalog,MovementChoice choice);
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
