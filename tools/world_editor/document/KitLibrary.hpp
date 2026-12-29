#pragma once
#include "document/BodyLinks.hpp"
#include "document/BuildingSelection.hpp"
#include "document/GroupTransform.hpp"
#include "novacore/world/WorldJson.hpp"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
// The SDK umbrella header establishes the architecture before winnt.h.
#include <windows.h>
#endif

namespace novacore::editor::kit {
namespace fs=std::filesystem;
namespace detail {
inline constexpr std::string_view suffix=".kit.json";
inline constexpr auto badName="Use 1-128 letters, digits, hyphens or underscores. Avoid device names.";

inline bool validName(std::string_view name) {
    if (name.empty()||name.size()>128) return false;
    std::string upper;
    for (char c:name) {
        if (c>='a'&&c<='z') c=static_cast<char>(c-'a'+'A');
        if (!(c>='A'&&c<='Z')&&!(c>='0'&&c<='9')&&c!='_'&&c!='-') return false;
        upper+=c;
    }
    return upper!="CON"&&upper!="AUX"&&upper!="PRN"&&upper!="NUL"&&
        !(upper.size()==4&&(upper.starts_with("COM")||upper.starts_with("LPT"))&&
          upper.back()>='0'&&upper.back()<='9');
}

inline fs::file_type type(const fs::path& path) {
    std::error_code ec;
    const auto kind=fs::symlink_status(path,ec).type();
    if (kind==fs::file_type::not_found) return kind;
    if (ec) return fs::file_type::none;
#ifdef _WIN32
    // Some MinGW versions report junctions as ordinary directories.
    const auto flags=GetFileAttributesW(path.c_str());
    if (flags==INVALID_FILE_ATTRIBUTES||(flags&FILE_ATTRIBUTE_REPARSE_POINT)) return fs::file_type::none;
#endif
    return kind;
}

// Inspect each component before descending. Browsing an empty project must
// not create anything. An empty path denotes a library that doesn't exist yet.
inline std::string directory(const fs::path& root,bool create,fs::path& path) {
    std::error_code ec;
    if (root.empty()||!fs::is_directory(root,ec)) return "Open a project to use kits.";
    path=fs::canonical(root,ec);
    if (ec) return "Cannot resolve the project folder.";
    for (auto component:{"configs","studio","kits"}) {
        path/=component;
        auto kind=type(path);
        if (kind==fs::file_type::not_found) {
            if (!create) { path.clear(); return {}; }
            fs::create_directory(path,ec);
            if (ec) return "Cannot create the project kit folder.";
            kind=type(path);
        }
        if (kind!=fs::file_type::directory) return "Kit storage requires local project folders.";
    }
    return {};
}

inline std::string writeNew(const fs::path& path,const std::string& bytes) {
    if (type(path)!=fs::file_type::not_found) return "Kit name in use. Choose a new name.";
    // Exclusive create also covers a second Studio process racing this save.
    // MinGW's wide-path ofstream does not implement ios::noreplace.
#ifdef _WIN32
    const auto file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if (file==INVALID_HANDLE_VALUE) return "Cannot create a new kit.";
    DWORD written=0;
    const auto ok=WriteFile(file,bytes.data(),static_cast<DWORD>(bytes.size()),&written,nullptr);
    if (CloseHandle(file)&&ok&&written==bytes.size()) return {};
#else
    auto* file=std::fopen(path.c_str(),"wbx");
    if (!file) return "Cannot create a new kit.";
    const auto written=std::fwrite(bytes.data(),1,bytes.size(),file);
    if (std::fclose(file)==0&&written==bytes.size()) return {};
#endif
    std::error_code ec;
    fs::remove(path,ec);
    return "Kit write failed.";
}

// A kit is an ordinary World document with a local origin. Object IDs are
// local to that document, so the existing model/box links remain intact.
inline std::string validate(const WorldDocument& doc) {
    if (doc.objects.empty()) return "Kit has no geometry.";
    const auto pivot=doc.objects.back().position;
    if (pivot.x||pivot.y||pivot.z) return "Kit pivot must be at the origin.";
    constexpr unsigned core=1,lintel=2,jamb=4;
    std::vector<bool> linked(doc.objects.size());
    std::vector<unsigned> building(doc.objects.size());
    group::buildings(doc,[&](auto model,auto part,auto ending) {
        linked[part]=true;
        if (ending=="-core") building[model]|=core;
        if (ending=="-core.lintel") building[model]|=lintel;
        if (ending=="-core.jamb") building[model]|=jamb;
    });
    for (std::size_t i=0;i<doc.objects.size();++i) {
        const auto& o=doc.objects[i];
        if (!groupGeometry(o)) return "Kits can only contain boxes and meshes.";
        if (o.name.starts_with('/')||o.name.starts_with('\\')||
            o.name.find(":/")!=std::string::npos||o.name.find(":\\")!=std::string::npos)
            return "Remove file paths from object names before saving a kit.";
        // Explicit links must resolve inside this kit, independent of the
        // destination project. An explicit detach overrides legacy suffixes.
        if (std::holds_alternative<world::WorldBox>(o.data)&&o.name.contains(body::marker)&&!body::marked(o))
            return "Invalid collision link on "+o.id+".";
        if (body::marked(o)&&!body::detached(o)&&!linked[i])
            return "Kit collision body "+o.id+" has no valid local model.";
        // Standalone scenery on existing maps can also end in "-core".
        if (!linked[i]&&!body::detached(o)&&std::holds_alternative<world::WorldBox>(o.data)&&
            (!group::colliderStem(o).empty()||o.id.ends_with("-core.lintel")||o.id.ends_with("-core.jamb")))
            return "Kit contains a collision part without its model.";
        if ((building[i]&(lintel|jamb))&&building[i]!=(core|lintel|jamb))
            return "Kit doorway requires a core, lintel and jamb.";
    }
    return {};
}
} // namespace detail

[[nodiscard]] inline std::string capture(std::string_view name,const EditorSession& e,WorldDocument& result) {
    if (!detail::validName(name)) return detail::badName;
    if (!buildingEditable(e)) return "Finish the current operation or open a World JSON document.";
    const auto& order=e.selectionOrder();
    if (order.empty()) return "Select boxes or meshes first.";
    if (e.selected!=order.back()) return "Selection is stale.";
    bool partial=false;
    group::buildings(e,[&](auto model,auto part,auto) {
        if (bool(e.selectionRank(e.doc.objects[model].id))!=bool(e.selectionRank(e.doc.objects[part].id)))
            partial=true;
    });
    if (partial) return "Select the entire model and its collision parts. Enable Include linked parts.";
    WorldDocument doc{e.doc.schemaVersion,std::string(name),{}};
    doc.objects.resize(order.size());
    for (const auto& o:e.doc.objects) if (const auto rank=e.selectionRank(o.id)) {
        auto& slot=doc.objects[rank-1];
        if (!slot.id.empty()) return "Selection has duplicate IDs.";
        slot=o;
        // Project defaults travel with the exported copy, never the source map.
        const auto owner=body::owner(o,e.projectLinks());
        if (!owner.empty()&&!body::marked(o)&&!body::setOwner(slot,owner))
            return "Cannot save collision link for "+o.id+". Shorten the body name.";
    }
    const auto pivot=doc.objects.back().position;
    for (auto& o:doc.objects) {
        if (o.id.empty()) return "Selection is stale.";
        o.position=o.position-pivot;
    }
    if (auto error=detail::validate(doc);!error.empty()) return error;
    result=std::move(doc);
    return {};
}

[[nodiscard]] inline std::string store(const fs::path& root,const WorldDocument& doc) {
    if (!detail::validName(doc.id)) return detail::badName;
    if (auto error=detail::validate(doc);!error.empty()) return error;
    std::string bytes;
    if (auto error=world::serializeWorldJson(doc,bytes)) return *error;
    fs::path folder;
    if (auto error=detail::directory(root,true,folder);!error.empty()) return error;
    return detail::writeNew(folder/(doc.id+std::string(detail::suffix)),bytes);
}

[[nodiscard]] inline std::string save(const fs::path& root,std::string_view name,const EditorSession& e) {
    WorldDocument doc;
    if (auto error=capture(name,e,doc);!error.empty()) return error;
    return store(root,doc);
}

[[nodiscard]] inline std::string list(const fs::path& root,std::vector<std::string>& names) {
    fs::path folder;
    if (auto error=detail::directory(root,false,folder);!error.empty()) return error;
    std::vector<std::string> result;
    if (!folder.empty()) {
        std::error_code ec;
        for (fs::directory_iterator it(folder,ec);!ec&&it!=fs::directory_iterator{};it.increment(ec)) {
            const auto utf8=it->path().filename().u8string();
            std::string name(utf8.begin(),utf8.end());
            if (!name.ends_with(detail::suffix)) continue;
            name.resize(name.size()-detail::suffix.size());
            if (detail::validName(name)&&detail::type(it->path())==fs::file_type::regular)
                result.push_back(std::move(name));
        }
        if (ec) return "Cannot read the project kit folder.";
    }
    std::ranges::sort(result);
    names=std::move(result);
    return {};
}

[[nodiscard]] inline std::string load(const fs::path& root,std::string_view name,WorldDocument& out) {
    if (!detail::validName(name)) return detail::badName;
    fs::path folder;
    if (auto error=detail::directory(root,false,folder);!error.empty()) return error;
    const auto path=folder/(std::string(name)+std::string(detail::suffix));
    if (folder.empty()||detail::type(path)!=fs::file_type::regular) return "Kit file unavailable.";
    std::error_code ec;
    const auto length=fs::file_size(path,ec);
    if (ec||length>world::kWorldJsonByteLimit) return "Cannot read kit or World JSON limit exceeded.";
    std::string bytes(static_cast<std::size_t>(length),'\0');
    std::ifstream input(path,std::ios::binary);
    if (!input.read(bytes.data(),static_cast<std::streamsize>(bytes.size()))||
        input.peek()!=std::char_traits<char>::eof()||input.bad()) return "Kit read failed.";
    WorldDocument doc;
    if (auto error=world::deserializeWorldJson(bytes,doc)) return "Invalid kit. "+*error;
    if (doc.id!=name) return "Kit ID must match its filename.";
    if (auto error=detail::validate(doc);!error.empty()) return error;
    out=std::move(doc);
    return {};
}
} // namespace novacore::editor::kit
