#pragma once
#include "novacore/world/WorldDocument.hpp"
#include <optional>
#include <string>
#include <vector>

namespace novacore::editor {
class AssetBrowser;
struct EditorSession;

// Catalog roles specify rooted, upright meshes. Only the two foundation
// layers have fixed footprints (4 m and 1 m), independent of field size.
struct MeadowPalette {
    std::string base,mat;
    std::vector<std::string> patches,tufts,herbs;
    std::size_t limit=world::kWorldObjectLimit;
    [[nodiscard]] bool ready() const;
};
struct MeadowSettings {
    int width=2,depth=2,density=1,seed=41;
    [[nodiscard]] bool valid() const;
    [[nodiscard]] std::size_t count() const;
};
struct MeadowPlan {
    MeadowSettings settings;
    std::size_t limit{};
    std::vector<world::WorldObject> parts;
    std::vector<std::string> assets;
};
struct MeadowSelection {
    std::string anchor;
    MeadowSettings settings;
};
[[nodiscard]] MeadowPalette meadowPalette(const AssetBrowser& browser);
[[nodiscard]] MeadowPlan makeMeadow(const MeadowPalette& palette,MeadowSettings settings);
[[nodiscard]] std::optional<MeadowSelection> meadowSelection(const world::WorldObject& object);
void positionMeadowPart(world::WorldObject& part,math::Vec3 origin,float yaw);
} // namespace novacore::editor
