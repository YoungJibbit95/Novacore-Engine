#pragma once
#include "document/WalkRoute.hpp"
#include "document/PaletteLibrary.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace novacore::editor::route {
namespace fs=std::filesystem;
namespace storage {
inline constexpr std::string_view suffix=".route.json";
inline constexpr auto badName="Use a route name of up to 128 bytes without paths, dots, ## or outer spaces.";

inline bool validName(std::string_view name) {
    if (!palette::detail::validName(name)||name.find_first_of(".<>:|?*")!=name.npos) return false;
    // Keep literal UTF-8 labels, but reject Windows device names on every OS.
    if (name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")==name.npos)
        return kit::detail::validName(name);
    if (name.size()==5&&(name.ends_with("\xc2\xb9")||name.ends_with("\xc2\xb2")||name.ends_with("\xc2\xb3")))
        return kit::detail::validName(std::string(name.substr(0,3))+"1");
    return true;
}

inline fs::path file(const fs::path& dir,const std::string& name) {
    auto result=dir/fs::path(std::u8string(name.begin(),name.end()));
    result+=suffix;
    return result;
}

inline std::string validate(const Route& route) {
    if (!validName(route.name)) return badName;
    if (route.points.size()<2||route.points.size()>maxPoints) return "A route needs 2 to 256 points.";
    for (const auto& p:route.points)
        for (const float v:{p.x,p.y,p.z})
            if (!std::isfinite(v)||std::abs(v)>world::kWorldCoordinateLimit)
                return "Route point outside the world coordinate range.";
    return {};
}

inline std::string encode(const Route& route,const std::string& worldId) {
    std::string data="{\n  \"studioRoute\": 1,\n  \"world\": \""+worldId+
        "\",\n  \"name\": \""+route.name+"\",\n  \"points\": [";
    for (const auto& p:route.points) {
        if (&p!=&route.points.front()) data+=',';
        data+=std::format("\n    [{}, {}, {}]",p.x,p.y,p.z);
    }
    return data+"\n  ]\n}\n";
}

// Two flat JSON schemas with literal labels and numeric triples. Keep field
// types and reject duplicate keys without recursing on arbitrary file input.
struct Reader {
    std::string_view data;

    bool take(std::string_view token) {
        data.remove_prefix(std::min(data.size(),data.find_first_not_of(" \n\r\t")));
        if (!data.starts_with(token)) return false;
        data.remove_prefix(token.size());
        return true;
    }
    bool number(float& value) {
        take("");
        const auto first=data.starts_with('-')?1u:0u;
        const auto digit=[&](std::size_t n){return n<data.size()&&data[n]>='0'&&data[n]<='9';};
        if (!digit(first)||(data[first]=='0'&&digit(first+1))) return false;
        const auto parsed=std::from_chars(data.data(),data.data()+data.size(),value);
        if (parsed.ec!=std::errc{}||!std::isfinite(value)) return false;
        const auto count=static_cast<std::size_t>(parsed.ptr-data.data());
        const auto dot=data.substr(0,count).find('.');
        if (dot!=data.npos&&!digit(dot+1)) return false;
        data.remove_prefix(count);
        return true;
    }
    template<std::size_t N>
    bool object(const std::array<std::string_view,N>& keys,auto field) {
        std::array<bool,N> seen{};
        if (!take("{")) return false;
        for (std::size_t i=0;i<N;++i) {
            if ((i&&!take(","))||!take("\"")) return false;
            const auto end=data.find('"');
            if (end==data.npos) return false;
            const auto key=std::ranges::find(keys,data.substr(0,end));
            const auto index=static_cast<std::size_t>(key-keys.begin());
            data.remove_prefix(end+1);
            if (index==N||seen[index]||!take(":")||!field(index)) return false;
            seen[index]=true;
        }
        return take("}")&&data.find_first_not_of(" \n\r\t")==data.npos;
    }
    bool points(std::vector<Vec3>& result) {
        if (!take("[")) return false;
        while (!take("]")) {
            Vec3 p;
            if (result.size()>=maxPoints||(!result.empty()&&!take(","))||
                !take("[")||!number(p.x)||!take(",")||!number(p.y)||!take(",")||!number(p.z)||!take("]"))
                return false;
            result.push_back(p);
        }
        return true;
    }
};

inline std::string decode(Reader input,const std::string& worldId,const std::string& name,Route& out) {
    Route route{name,{}};
    constexpr std::array<std::string_view,4> keys{"studioRoute","world","name","points"};
    if (!input.object(keys,[&](std::size_t i){
        if (i==0) return input.take("1");
        if (i==1) return input.take("\""+worldId+"\"");
        if (i==2) return input.take("\""+name+"\"");
        return input.points(route.points);
    })) return "Invalid route file. Check version, world ID, filename and points.";
    if (auto error=validate(route);!error.empty()) return error;
    out=std::move(route);
    return {};
}

inline std::string read(const fs::path& path,std::string& data) {
    if (kit::detail::type(path)!=fs::file_type::regular) return "File unavailable or linked.";
    const auto id=palette::detail::identity(path);
    std::error_code ec;
    const auto size=fs::file_size(path,ec);
    if (!id||ec||size>64*1024) return "File linked, unreadable or larger than 64 KiB.";
    data.resize(static_cast<std::size_t>(size));
    std::ifstream input(path,std::ios::binary);
    if (!input.read(data.data(),static_cast<std::streamsize>(size))||
        input.peek()!=std::char_traits<char>::eof()||input.bad()||palette::detail::identity(path)!=id)
        return "File changed or unreadable.";
    return {};
}
} // namespace storage

// Editor-only project data. The world ID scopes routes across map revisions.
class Library {
    fs::path root;
    std::string worldId;

    std::string folder(fs::path& path,bool create=false,bool forProfile=false) const {
        std::error_code ec;
        if (root.empty()||!fs::is_directory(root,ec)) return "Open a project to use walk routes.";
        path=fs::canonical(root,ec);
        if (ec) return "Cannot resolve the project folder.";
        if (!forProfile&&(!body::validId(worldId)||worldId.ends_with('.')||
            (!worldId.starts_with('.')&&!kit::detail::validName(worldId.substr(0,worldId.find('.'))))))
            return "Invalid world ID for walk routes.";
        for (auto part:{"configs","studio","routes",worldId.c_str()}) {
            if (forProfile&&std::string_view(part)=="routes") break;
            path/=part;
            auto kind=kit::detail::type(path);
            if (kind==fs::file_type::not_found) {
                if (!create) { path.clear(); return {}; }
                fs::create_directory(path,ec);
                if (ec) return "Cannot create the project route folder.";
                kind=kit::detail::type(path);
            }
            if (kind!=fs::file_type::directory) return "Walk routes require local project folders.";
        }
        return {};
    }

    std::string existing(const std::string& name,fs::path& path,Route& out) const {
        if (!storage::validName(name)) return storage::badName;
        fs::path dir;
        if (auto error=folder(dir);!error.empty()) return error;
        if (dir.empty()) return "Route not found.";
        path=storage::file(dir,name);
        std::string data;
        if (auto error=storage::read(path,data);!error.empty()) return name+".route.json: "+error;
        return storage::decode({data},worldId,name,out);
    }

public:
    Library(fs::path projectRoot,std::string_view world):root(std::move(projectRoot)),worldId(world) {}

    [[nodiscard]] std::string list(std::vector<std::string>& names) const {
        fs::path dir;
        if (auto error=folder(dir);!error.empty()) return error;
        std::vector<std::string> found;
        if (!dir.empty()) {
            std::error_code ec;
            for (fs::directory_iterator it(dir,ec);!ec&&it!=fs::directory_iterator{};it.increment(ec)) {
                const auto bytes=it->path().filename().u8string();
                std::string name(bytes.begin(),bytes.end());
                if (!name.ends_with(storage::suffix)) continue;
                name.resize(name.size()-storage::suffix.size());
                if (storage::validName(name)&&kit::detail::type(it->path())==fs::file_type::regular&&
                    palette::detail::identity(it->path())) found.push_back(std::move(name));
            }
            if (ec) return "Cannot list the project routes.";
        }
        std::ranges::sort(found);
        names=std::move(found);
        return {};
    }

    [[nodiscard]] std::string load(const std::string& name,Route& out) const {
        fs::path path;
        return existing(name,path,out);
    }

    [[nodiscard]] std::string save(const Route& route,bool overwrite) const {
        if (auto error=storage::validate(route);!error.empty()) return error;
        fs::path dir;
        if (auto error=folder(dir,true);!error.empty()) return error;
        const auto path=storage::file(dir,route.name);
        auto staged=path;
        staged+=".tmp";
        // Exclusive staging serializes Studio saves and never truncates the previous route.
        if (!kit::detail::writeNew(staged,storage::encode(route,worldId)).empty())
            return "Cannot stage route. Check the project folder and leftover .route.json.tmp files.";
        std::error_code ec;
        std::string error;
        if (kit::detail::type(path)==fs::file_type::not_found) {
#ifdef _WIN32
            if (MoveFileW(staged.c_str(),path.c_str())) return {};
#else
            fs::create_hard_link(staged,path,ec);
            if (!ec) { fs::remove(staged,ec); return {}; }
#endif
        } else if (overwrite) {
            fs::path checked;
            Route previous;
            error=existing(route.name,checked,previous);
            if (error.empty()&&checked==path) {
                fs::rename(staged,path,ec);
                if (!ec) return {};
            }
        } else error="Route name already in use.";
        fs::remove(staged,ec);
        return error.empty()?"Cannot save route. Previous file retained.":error;
    }

    [[nodiscard]] std::string remove(const std::string& name) const {
        fs::path path;
        Route previous;
        if (auto error=existing(name,path,previous);!error.empty()) return error;
        std::error_code ec;
        if (!fs::remove(path,ec)) return "Cannot remove route.";
        return {};
    }

    [[nodiscard]] std::string profile(Profile& out) const {
        if (root.empty()) return {}; // Standalone without an associated project.
        fs::path dir;
        if (auto error=folder(dir,false,true);!error.empty()) return error;
        const auto path=dir/"walk-profile.json";
        if (dir.empty()||kit::detail::type(path)==fs::file_type::not_found) return {};
        std::string data;
        if (auto error=storage::read(path,data);!error.empty()) return "walk-profile.json: "+error;
        Profile p;
        storage::Reader input{data};
        constexpr std::array<std::string_view,5> keys{"radius","standing","crouching","step","snapDown"};
        const std::array fields{&p.radius,&p.standing,&p.crouching,&p.step,&p.snapDown};
        if (!input.object(keys,[&](std::size_t i){return input.number(*fields[i]);}))
            return "walk-profile.json requires numeric radius, standing, crouching, step and snapDown.";
        if (p.radius<.01F||p.standing>world::kWorldCoordinateLimit||p.crouching<2*p.radius||
            p.crouching>p.standing||p.step<0||p.step>p.standing||p.snapDown<0||p.snapDown>p.standing)
            return "walk-profile.json: invalid capsule dimensions, step or snapDown (metres).";
        out=p;
        return {};
    }
};
} // namespace novacore::editor::route
