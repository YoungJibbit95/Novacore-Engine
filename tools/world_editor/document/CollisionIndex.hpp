#pragma once
#include "document/GroupTransform.hpp"
#include <unordered_set>

namespace novacore::editor::group {
// Frame-local, so edits or a document reload cannot leave dangling names.
// Most maps never need the table. On a dense map, do one scan rather than
// searching the document again for each linked body.
class CollisionIndex {
public:
    explicit CollisionIndex(const WorldDocument& doc):doc_(doc) {}
    bool contains(const WorldObject& o) {
        const auto stem=colliderStem(o);
        if (stem.empty()) return false;
        if (!loaded_) {
            for (const auto& model:doc_.objects) if (customMesh(model)) owners_.insert(model.id);
            loaded_=true;
        }
        return owners_.contains(stem);
    }
private:
    const WorldDocument& doc_;
    bool loaded_=false;
    std::unordered_set<std::string_view> owners_;
};
} // namespace novacore::editor::group
