#pragma once
#include "novacore/world/WorldDocument.hpp"
#include <string>
#include <string_view>
#include <unordered_map>

namespace novacore::editor {
// Project defaults are scoped to one world ID. A local edit always wins,
// including an explicit release of an existing project or legacy core.
struct BodyLinks {
    std::string world;
    std::unordered_map<std::string,std::string> owners;
};

namespace body {
// Reserved editor suffix on the box display name. IDs, collision flags,
// materials and the World JSON schema are independent of this relationship.
inline constexpr std::string_view marker=" | nc.body=";
inline bool validId(std::string_view id) {
    return !id.empty()&&id.size()<=128&&id!="."&&id!=".."&&
        id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-")==id.npos;
}
inline std::string_view tag(const world::WorldObject& object) {
    if (!std::holds_alternative<world::WorldBox>(object.data)) return {};
    const std::string_view name=object.name;
    const auto at=name.rfind(marker);
    if (!at||at==name.npos) return {};
    const auto id=name.substr(at+marker.size());
    return id=="!"||validId(id)?id:std::string_view{};
}
inline bool marked(const world::WorldObject& object) {return !tag(object).empty();}
inline bool detached(const world::WorldObject& object) {return tag(object)=="!";}
inline std::string_view owner(const world::WorldObject& object,const BodyLinks* project=nullptr) {
    const auto id=tag(object);
    if (!id.empty()) return id=="!"?std::string_view{}:id;
    if (project&&std::holds_alternative<world::WorldBox>(object.data)) {
        const auto it=project->owners.find(object.id);
        if (it!=project->owners.end()) return it->second;
    }
    return {};
}
inline bool setOwner(world::WorldObject& object,std::string_view id) {
    if (!std::holds_alternative<world::WorldBox>(object.data)||object.name.empty()||
        (!id.empty()&&!validId(id))) return false;
    auto name=object.name;
    if (marked(object)) name.resize(name.rfind(marker));
    name+=marker;
    if (id.empty()) name+='!';
    else name+=id;
    if (name.size()>256) return false;
    object.name=std::move(name);
    return true;
}
} // namespace body
} // namespace novacore::editor
