#pragma once
#include "document/EditorSession.hpp"

namespace novacore::editor {
// Legacy maps use a textured box as the visible body of a facade. Only exact
// persistent IDs establish a link. Never alter a building during load.
struct BuildingParts {
    const WorldObject* model;
    const WorldObject* core;
    const WorldObject* lintel{};
    const WorldObject* otherJamb{};
};
struct Passage {
    bool alongZ=true;
    float width=1.5F,height=2.4F,offset=0;
};
[[nodiscard]] std::optional<BuildingParts> buildingParts(const WorldDocument&,const WorldObject&,
                                                         const BodyLinks* project=nullptr);
[[nodiscard]] bool buildingEditable(const EditorSession&);
void selectBuilding(EditorSession&,const BuildingParts&);
bool transformBuilding(EditorSession&,int quarterTurn,float factor);
bool openPassage(EditorSession&,Passage);
} // namespace novacore::editor
