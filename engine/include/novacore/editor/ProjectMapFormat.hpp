#pragma once

#include "novacore/world/WorldDocument.hpp"
#include <optional>
#include <string>
#include <string_view>

namespace novacore::editor {
// A game embedding World Studio can supply these two functions and define
// NOVACORE_EDITOR_PROJECT_MAP on its editor target. The original source is
// retained through edits so game-specific metadata survives Save and Undo.
std::optional<std::string> decodeProjectMap(std::string_view original,world::WorldDocument& out);
std::optional<std::string> encodeProjectMap(std::string_view original,const world::WorldDocument& edited,std::string& out);
bool isProjectCollisionProxy(const world::WorldObject& object);
}
