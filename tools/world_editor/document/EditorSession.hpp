#pragma once

#include "novacore/world/WorldDocument.hpp"
#include "document/TransformEdit.hpp"
#include "document/BodyLinks.hpp"
#include "document/Authoring.hpp"
#include <span>
#include "document/Selection.hpp"
#include "construction/WallTool.hpp"
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace novacore::editor {
using world::WorldDocument;
using world::WorldObject;

// Only editor-session state lives here; persisted data remains the public
// engine WorldDocument. No SDL, renderer, game or widget dependencies.
inline constexpr float snap = 0.25F;
[[nodiscard]] WorldDocument example();

struct Edit {
    std::vector<ObjectDelta> changes;
    SelectionOrder beforeSelection, afterSelection;
    std::uint64_t beforeRevision{}, afterRevision{};
    unsigned beforeSchema{},afterSchema{};
};

// Session-only placement controls. No authored schema or project settings change.
struct PlacementSettings {
    bool surface=false;
    float gridStep=snap;
    float yawDegrees=0;
    float angleStep=15;
    [[nodiscard]] math::Vec3 rotation() const { return {0,yawDegrees,0}; }
};
struct Passage;
struct MeadowPlan;
struct PendingMesh {
    std::string assetId;
    float originHeight{};
    std::shared_ptr<const MeadowPlan> meadow{};
};
enum class FileRequest { None, Open, SaveAs, Play };

struct EditorSession {
    WorldDocument doc = example();
    std::string selected; // Active ID, always the last member or empty.
    std::string status = "READY - GREYBOX CANDIDATE";
    std::filesystem::path source, output, game;
    std::optional<std::string> projectMapSource;
    BodyLinks bodyLinks;
    [[nodiscard]] const BodyLinks* projectLinks() const {
        return !projectMapSource&&bodyLinks.world==doc.id?&bodyLinks:nullptr;
    }
    FileRequest request=FileRequest::None;
    // Transient launch diagnostics never participate in map edits or history.
    struct Playtest {
        std::string error;
        bool checking=false,retry=false;
    } playtest;
    std::size_t firstRow = 0;
    unsigned nextId = 1;
    bool dirty = false;
    static constexpr std::size_t historyLimit=128;
    std::vector<Edit> history;
    std::size_t cursor=0;
    std::uint64_t revision=0,savedRevision=0,nextRevision=1;
    std::optional<unsigned> numericRow;
    std::string numericText;
    bool replaceNumeric=false;
    std::optional<AxisDrag> drag;
    std::optional<PendingMesh> pendingMesh;
    PlacementSettings placement;
    GizmoSettings gizmo;
    WallSettings wall;
    std::uint64_t documentGeneration=0;

    WorldObject* object();
    void select(std::string id,SelectionMode mode=SelectionMode::Replace);
    // Exact geometry IDs, independent of catalog availability and surface variants.
    bool selectMeshInstances(std::string_view assetId);
    bool selectGeometry(std::span<const std::size_t> rows,bool extend,bool includeLinked=false);
    [[nodiscard]] std::size_t objectLimit() const {
        return projectMapSource?world::kWorldObjectLimit:authoredObjectLimit;
    }
    [[nodiscard]] std::size_t room() const {
        return objectLimit()-std::min(doc.objects.size(),objectLimit());
    }
    [[nodiscard]] bool outline(const std::string& id) const {
        const auto rank=selectionRank(id);
        return rank&&(rank<=outlineLimit||id==selected);
    }
    static constexpr std::size_t outlineLimit=128;
    [[nodiscard]] const SelectionOrder& selectionOrder() const { return order_; }
    [[nodiscard]] std::uint64_t selectionVersion() const { return selectionVersion_; }
    // One-based insertion order, zero for objects outside the selection.
    [[nodiscard]] std::size_t selectionRank(const std::string& id) const;
    void refreshDirty();
    void apply(const Edit& edit,bool forward);
    void commit(std::size_t index,std::optional<WorldObject> before,
                std::optional<WorldObject> after,std::string selection,std::string message);
    // Validated append batch: one history edit, stable IDs allocated only
    // for the committed objects. Existing single-object edit path retained.
    enum class BatchSelection { First, All };
    bool appendObjects(std::vector<WorldObject> objects,std::string message,
                       BatchSelection selection=BatchSelection::First);
    void commitChanges(std::vector<ObjectDelta> changes,std::string selection,std::string message,unsigned version);
    void undo();
    void redo();
    static float* component(WorldObject& object,unsigned row);
    bool valid(const WorldObject& changed);
    void setValue(unsigned row,float amount);
    bool setTexture(std::string assetId,float tiling);
    void change(unsigned row,float amount);
    void toggleCollision();
    void setMeshCollision(std::optional<bool> blocks);
    std::string newId();
    void addBox();
    bool applyMeadow(const MeadowPlan& plan,math::Vec3 origin,float yaw,const MeadowPlan* previous=nullptr);
    bool addMesh(std::string assetId,math::Vec3 position,math::Vec3 rotationDegrees={});
    void duplicateObject();
    void deleteObject();
    void beginDrag(unsigned axis,float mx,float my,float dx,float dy,float metres);
    void beginGizmoDrag(const GizmoConstraint& constraint,float mx,float my);
    void updateDrag(float mx,float my);
    void updateRotationDrag(float degrees);
    void finishDrag(bool cancel);
    bool load(const std::filesystem::path& path);
    bool openProjectMap(const struct ProjectMapEntry& entry,bool discardChanges=false);
    bool save();
    void reload();
    [[nodiscard]] std::string_view savedMapBytes() const;

private:
    friend bool openPassage(EditorSession&,Passage);
    std::uint64_t selectionVersion_{};
    SelectionOrder order_;
    std::unordered_map<std::string,std::size_t> ranks_;
    // Separate from the original project projection, which owns native object IDs.
    std::shared_ptr<const struct MapBinding> savedMap_;
    std::size_t activeIndex_{};
    friend struct Arrangement;
    void restoreSelection(const SelectionOrder& order);
    void commitOrdered(std::vector<ObjectDelta> changes,SelectionOrder after,std::string message,unsigned version);
    [[nodiscard]] std::vector<ObjectDelta> translationTargets();
    bool prepareTranslation(std::vector<ObjectDelta>& group,math::Vec3 to,math::Vec3 from={});
    void commitTranslation(std::vector<ObjectDelta> group);
};

} // namespace novacore::editor
