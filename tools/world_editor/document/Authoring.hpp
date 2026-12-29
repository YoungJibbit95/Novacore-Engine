#pragma once
#include "novacore/world/WorldDocument.hpp"
#include <algorithm>
#include <cstddef>
#include <string>

namespace novacore::editor {
// This is the project's complete authored-world admission ceiling, including
// markers. Native project maps have their own adapter and validation rules.
inline constexpr std::size_t authoredObjectLimit=
#ifdef NOVACORE_EDITOR_PLAYTEST_OBJECT_LIMIT
    std::min<std::size_t>(NOVACORE_EDITOR_PLAYTEST_OBJECT_LIMIT,world::kWorldObjectLimit);
#else
    world::kWorldObjectLimit;
#endif
static_assert(authoredObjectLimit>0);

inline bool groupGeometry(const world::WorldObject& object) {
    return std::holds_alternative<world::WorldBox>(object.data)||
        std::holds_alternative<world::WorldMeshInstance>(object.data);
}

inline std::string objectBudgetError(std::size_t requested,std::size_t available) {
    return "Not enough room. Need "+std::to_string(requested)+" objects, "+std::to_string(available)+" available.";
}
} // namespace novacore::editor
