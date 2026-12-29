#pragma once
#include "document/KitLibrary.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <winbase.h>
#else
#include <sys/stat.h>
#endif

namespace novacore::editor::palette {
namespace fs=std::filesystem;
struct Entry {
    bool kit{};
    std::string id;
    bool operator==(const Entry&) const=default;
};
struct Palette {
    std::string name;
    std::vector<Entry> entries;
    bool operator==(const Palette&) const=default;
};
namespace detail {
using Identity=std::array<std::uint64_t,2>;
struct Snapshot {
    fs::path path;
    std::optional<Identity> file;
    std::string bytes;
};
}
struct Library {
    std::vector<Palette> palettes;
    // Copies made for an edit share the exact revision originally loaded.
    std::shared_ptr<const detail::Snapshot> source{};
};

inline constexpr std::size_t maxPalettes=64,maxEntries=256,maxNameBytes=128;
namespace detail {
inline constexpr std::size_t maxBytes=4*1024*1024;
inline constexpr auto conflict="Palettes changed on disk. Reload before editing.";
inline constexpr auto invalid="Invalid or unsupported Studio palettes file.";

inline bool validName(std::string_view name) {
    if (name.empty()||name.size()>maxNameBytes||name.front()==' '||name.back()==' '||
        name.find_first_of("\"\\/")!=name.npos||name.find("##")!=name.npos) return false;
    // Preserve UTF-8 labels, including accented names. Reject truncated,
    // overlong and surrogate sequences before handing strings to the UI.
    for (std::size_t i=0;i<name.size();) {
        const auto first=static_cast<unsigned char>(name[i++]);
        if (first<32||first==127) return false;
        if (first<128) continue;
        if (first<0xc2||first>0xf4) return false;
        const std::size_t count=first<0xe0?1:first<0xf0?2:3;
        if (name.size()-i<count) return false;
        const auto next=static_cast<unsigned char>(name[i]);
        if ((first==0xe0&&next<0xa0)||(first==0xed&&next>=0xa0)||
            (first==0xf0&&next<0x90)||(first==0xf4&&next>=0x90)) return false;
        for (std::size_t j=0;j<count;++j) if ((name[i++]&0xc0)!=0x80) return false;
    }
    return true;
}

inline bool validAsset(std::string_view id) {
    return !id.empty()&&id.size()<=128&&id!="."&&id!=".."&&
        id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.")==id.npos;
}

// Validate references structurally only. A catalog import or a missing kit
// must never prune an entry while the designer is repairing another one.
inline std::string validate(const Library& lib) {
    if (lib.palettes.size()>maxPalettes) return "A project can have up to 64 palettes.";
    std::set<std::string> names;
    for (const auto& p:lib.palettes) {
        if (!validName(p.name)) return "Use a name up to 128 bytes, without paths, quotes, ## or outer spaces.";
        auto key=p.name;
        for (char& c:key) if (c>='A'&&c<='Z') c=static_cast<char>(c-'A'+'a');
        if (!names.insert(std::move(key)).second) return "Palette name already in use.";
        if (p.entries.size()>maxEntries) return "A palette can hold up to 256 entries.";
        std::set<std::pair<bool,std::string_view>> ids;
        for (const auto& e:p.entries) {
            if (!(e.kit?kit::detail::validName(e.id):validAsset(e.id))) return "Invalid kit or asset ID.";
            if (!ids.emplace(e.kit,e.id).second) return "Entry already in this palette.";
        }
    }
    return {};
}

// Version 1 uses ordered JSON fields and literal UTF-8 strings. The allowed
// names and IDs above contain no characters requiring JSON escapes.
inline std::string encode(const Library& lib) {
    std::string bytes="{\"studioPalettes\":1,\"palettes\":[";
    for (const auto& p:lib.palettes) {
        if (&p!=&lib.palettes.front()) bytes+=',';
        bytes+="\n{\"name\":\""+p.name+"\",\"entries\":[";
        for (const auto& e:p.entries) {
            if (&e!=&p.entries.front()) bytes+=',';
            bytes+=e.kit?"{\"kit\":\"":"{\"asset\":\"";
            bytes+=e.id+"\"}";
        }
        bytes+="]}";
    }
    return bytes+"\n]}\n";
}

// Read the fixed schema without flattening unknown fields, duplicate keys,
// nulls or numbers into strings. The scanner never recurses on file input.
inline std::string decode(std::string_view data,Library& lib) {
    const auto take=[&](std::string_view token) {
        data.remove_prefix(std::min(data.size(),data.find_first_not_of(" \t\r\n")));
        if (!data.starts_with(token)) return false;
        data.remove_prefix(token.size());
        return true;
    };
    const auto text=[&](std::string& value) {
        if (!take("\"")) return false;
        const auto end=data.find('"');
        if (end==data.npos||end>128) return false;
        value=data.substr(0,end);
        data.remove_prefix(end+1);
        return true;
    };
    if (!take("{")||!take("\"studioPalettes\"")||!take(":")||!take("1")||
        !take(",")||!take("\"palettes\"")||!take(":")||!take("[")) return invalid;
    while (!take("]")) {
        if (lib.palettes.size()>=maxPalettes||(!lib.palettes.empty()&&!take(","))) return invalid;
        auto& p=lib.palettes.emplace_back();
        if (!take("{")||!take("\"name\"")||!take(":")||!text(p.name)||
            !take(",")||!take("\"entries\"")||!take(":")||!take("[")) return invalid;
        while (!take("]")) {
            if (p.entries.size()>=maxEntries||(!p.entries.empty()&&!take(","))||!take("{")) return invalid;
            auto& e=p.entries.emplace_back();
            e.kit=take("\"kit\"");
            if ((!e.kit&&!take("\"asset\""))||!take(":")||!text(e.id)||!take("}")) return invalid;
        }
        if (!take("}")) return invalid;
    }
    if (!take("}")||data.find_first_not_of(" \t\r\n")!=data.npos) return invalid;
    return validate(lib);
}

inline std::string locate(const fs::path& root,bool create,fs::path& path) {
    std::error_code ec;
    if (root.empty()||!fs::is_directory(root,ec)) return "Open a project to use palettes.";
    path=fs::canonical(root,ec);
    if (ec) return "Cannot resolve the project folder.";
    for (auto component:{"configs","studio"}) {
        path/=component;
        auto kind=kit::detail::type(path);
        if (kind==fs::file_type::not_found) {
            if (!create) continue;
            fs::create_directory(path,ec);
            if (ec) return "Cannot create the project palette folder.";
            kind=kit::detail::type(path);
        }
        if (kind!=fs::file_type::directory) return "Palettes require local project folders.";
    }
    path/="palettes.json";
    return {};
}

inline std::optional<Identity> identity(const fs::path& path) {
#ifdef _WIN32
    const auto handle=CreateFileW(path.c_str(),0,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
        nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
    if (handle==INVALID_HANDLE_VALUE) return {};
    BY_HANDLE_FILE_INFORMATION info{};
    const auto ok=GetFileInformationByHandle(handle,&info);
    CloseHandle(handle);
    if (!ok||info.nNumberOfLinks!=1||(info.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT)) return {};
    return Identity{info.dwVolumeSerialNumber,(std::uint64_t{info.nFileIndexHigh}<<32)|info.nFileIndexLow};
#else
    struct stat info{};
    if (::lstat(path.c_str(),&info)!=0||!S_ISREG(info.st_mode)||info.st_nlink!=1) return {};
    return Identity{static_cast<std::uint64_t>(info.st_dev),static_cast<std::uint64_t>(info.st_ino)};
#endif
}

inline std::string read(Snapshot& snapshot) {
    const auto& path=snapshot.path;
    const auto kind=kit::detail::type(path);
    if (kind==fs::file_type::not_found) return {};
    if (kind!=fs::file_type::regular||!(snapshot.file=identity(path)))
        return "Palette file unavailable or linked.";
    std::error_code ec;
    const auto size=fs::file_size(path,ec);
    if (ec||size>maxBytes) return "Cannot read palettes or file exceeds 4 MiB.";
    auto& bytes=snapshot.bytes;
    bytes.resize(static_cast<std::size_t>(size));
    std::ifstream input(path,std::ios::binary);
    if (!input.read(bytes.data(),static_cast<std::streamsize>(size))||
        input.peek()!=std::char_traits<char>::eof()||input.bad()||identity(path)!=snapshot.file)
        return "Palette file changed or unreadable.";
    return {};
}
} // namespace detail

[[nodiscard]] inline std::string load(const fs::path& root,Library& out) {
    auto snapshot=std::make_shared<detail::Snapshot>();
    if (auto error=detail::locate(root,false,snapshot->path);!error.empty()) return error;
    if (auto error=detail::read(*snapshot);!error.empty()) return error;
    Library result;
    if (snapshot->file) {
        if (auto error=detail::decode(snapshot->bytes,result);!error.empty()) return error;
    }
    result.source=std::move(snapshot);
    out=std::move(result);
    return {};
}

[[nodiscard]] inline std::string save(const fs::path& root,Library& candidate) {
    if (auto error=detail::validate(candidate);!error.empty()) return error;
    auto next=std::make_shared<detail::Snapshot>();
    fs::path target;
    if (auto error=detail::locate(root,false,target);!error.empty()) return error;
    if (candidate.source&&candidate.source->path!=target) return "Project changed. Reload palettes.";
    if (auto error=detail::locate(root,true,next->path);!error.empty()) return error;
    if (target!=next->path) return detail::conflict;
    next->bytes=detail::encode(candidate);
    // A single, exclusively created sibling serializes Studio writers. Never
    // truncate a pre-existing staging file, even one left after a crash.
    const auto staged=next->path.parent_path()/".palettes.tmp";
    if (!kit::detail::writeNew(staged,next->bytes).empty())
        return "Cannot save palettes. Check configs/studio/.palettes.tmp and folder access.";
    next->file=detail::identity(staged);
    std::error_code ec;
    detail::Snapshot disk;
    disk.path=next->path;
    const auto& source=candidate.source;
    using P=fs::perms;
    const bool unchanged=detail::read(disk).empty()&&
        (source?(source->file==disk.file&&source->bytes==disk.bytes):!disk.file)&&
        (!disk.file||((fs::status(disk.path,ec).permissions()&(P::owner_write|P::group_write|P::others_write))!=P::none&&!ec));
    if (unchanged&&next->file&&next->file==detail::identity(staged)) {
        bool published=false;
        if (disk.file) {
            fs::rename(staged,next->path,ec);
            published=!ec;
        } else {
            // A foreign file appearing after the check must win initial creation.
#ifdef _WIN32
            published=MoveFileW(staged.c_str(),next->path.c_str())!=0;
#else
            fs::create_hard_link(staged,next->path,ec);
            published=!ec;
            if (published) fs::remove(staged,ec);
#endif
        }
        if (published) {
            candidate.source=std::move(next);
            return {};
        }
    }
    if (next->file&&next->file==detail::identity(staged)) fs::remove(staged,ec);
    return unchanged?"Palette save failed. Previous file retained.":detail::conflict;
}
} // namespace novacore::editor::palette
