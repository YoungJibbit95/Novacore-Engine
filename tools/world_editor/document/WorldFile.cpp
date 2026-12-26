#include "document/EditorSession.hpp"
#include "project/ProjectMaps.hpp"
#include "novacore/world/WorldJson.hpp"
#ifdef NOVACORE_EDITOR_PROJECT_MAP
#include "novacore/editor/ProjectMapFormat.hpp"
#endif
#include <algorithm>
#include <array>
#include <chrono>
#include <fstream>
#include <system_error>
#include <utility>

namespace novacore::editor {
using namespace world;
namespace fs=std::filesystem;
namespace {
std::optional<std::string> readBytes(const fs::path& path,std::string& data) {
    std::ifstream file(path,std::ios::binary);
    if (!file) return "CANNOT OPEN MAP";
    std::array<char,16384> buffer{};
    while (file) {
        file.read(buffer.data(),static_cast<std::streamsize>(buffer.size()));
        const auto n=static_cast<std::size_t>(file.gcount());
        if (n>kWorldJsonByteLimit-data.size()) return "MAP TOO LARGE";
        data.append(buffer.data(),n);
    }
    if (!file.eof()||file.bad()) return "MAP READ FAILED";
    return {};
}

std::optional<std::string> decode(const fs::path& path,const std::string& data,WorldDocument& candidate) {
    if (path.extension()==".match") return "Match settings are not world geometry";
    if (path.extension()!=".map") return deserializeWorldJson(data,candidate);
#ifdef NOVACORE_EDITOR_PROJECT_MAP
    if (auto error=decodeProjectMap(data,candidate)) return error;
    return validateWorldDocument(candidate);
#else
    return "Open this map in the game's Studio build";
#endif
}

bool writableFile(const fs::path& path) {
    std::error_code ec;
    const auto info=fs::symlink_status(path,ec);
    using P=fs::perms;
    return !ec&&fs::is_regular_file(info)&&
        (info.permissions()&(P::owner_write|P::group_write|P::others_write))!=P::none&&
        fs::hard_link_count(path,ec)==1&&!ec;
}

std::optional<std::string> inspect(ProjectMapEntry& entry) {
    if (entry.path.extension()==".match") return "Match settings are not world geometry";
    if (!writableFile(entry.path)) return "Read-only, linked or unavailable file";
    std::string bytes;
    if (auto error=readBytes(entry.path,bytes)) return error;
    WorldDocument map;
    if (auto error=decode(entry.path,bytes,map)) {
        const auto format=entry.path.extension()==".map"?"Unsupported project layout":"Not a supported World JSON document";
        return std::string(format)+" - "+*error;
    }
    entry.worldId=map.id;
    entry.objects=map.objects.size();
    return {};
}

bool unchanged(const fs::path& path,const std::string& expected) {
    std::string onDisk;
    return writableFile(path)&&!readBytes(path,onDisk)&&onDisk==expected;
}
} // namespace

ProjectMapList listProjectMaps(const fs::path& projectRoot) {
    ProjectMapList result;
    std::error_code ec;
    const auto root=fs::canonical(projectRoot,ec);
    if (ec) { result.warning="Project directory unavailable"; return result; }
    for (const auto* folder:{"configs","assets"}) {
        const auto maps=root/folder/"maps";
        if (!fs::exists(maps,ec)&&!ec) continue;
        if (ec||fs::canonical(maps,ec)!=maps||ec) {
            result.warning="Some map folders are linked or unavailable";
            continue;
        }
        fs::recursive_directory_iterator it(maps,ec),end;
        for (;!ec&&it!=end;it.increment(ec)) {
            const auto& path=it->path();
            if (it->is_symlink(ec)) { it.disable_recursion_pending(); continue; }
            if (it->is_directory(ec)) {
                if (path.filename().u8string().starts_with(u8".novacore-save-")||fs::canonical(path,ec)!=path)
                    it.disable_recursion_pending();
                continue;
            }
            const auto ext=path.extension();
            if ((ext!=".map"&&ext!=".json"&&ext!=".match")||!it->is_regular_file(ec)) continue;
            const auto name=path.lexically_relative(root).generic_u8string();
            ProjectMapEntry entry;
            entry.path=path;
            entry.relativeName.assign(name.begin(),name.end());
            if (auto reason=inspect(entry)) entry.readOnlyReason=std::move(*reason);
            result.entries.push_back(std::move(entry));
        }
        if (ec) result.warning="Some project maps could not be enumerated";
    }
    std::ranges::sort(result.entries,{},&ProjectMapEntry::relativeName);
    return result;
}

bool EditorSession::openProjectMap(const ProjectMapEntry& entry,bool discardChanges) {
    if (drag||numericRow||request!=FileRequest::None) {
        status="FINISH THE CURRENT EDIT BEFORE OPENING A MAP"; return false;
    }
    if (dirty&&!discardChanges) { status="UNSAVED CHANGES - SAVE OR CONFIRM DISCARD"; return false; }
    std::error_code ec;
    if (!entry.readOnlyReason.empty()||!writableFile(entry.path)||fs::canonical(entry.path,ec)!=entry.path||ec) {
        status="MAP READ ONLY OR UNAVAILABLE - REFRESH PROJECT MAPS"; return false;
    }
    if (!load(entry.path)) return false;
    output=source;
    return true;
}

bool EditorSession::load(const fs::path& path) {
    std::string data;
    if (auto error=readBytes(path,data)) { status=*error; return false; }
    WorldDocument candidate;
    if (auto error=decode(path,data,candidate)) { status=*error; return false; }
    finishDrag(true);
    doc=std::move(candidate);
    savedBytes_=std::move(data);
    if (path.extension()==".map") projectMapSource=savedBytes_;
    else projectMapSource.reset();
    source=path; select({}); firstRow=0; history.clear(); cursor=0;
    pendingMesh.reset();
    if (wall.run) wall.leave();
    else wall.cancel();
    ++documentGeneration;
    revision=savedRevision=0; nextRevision=1; refreshDirty(); status="MAP LOADED"; return true;
}

bool EditorSession::save() {
    if (drag) { status="FINISH OR CANCEL THE TRANSFORM BEFORE SAVING"; return false; }
    if (output.empty()) { status="CHOOSE SAVE AS"; return false; }
    std::string data;
    if (projectMapSource.has_value()!=(output.extension()==".map")) {
        status="Choose a destination with the same map format"; return false;
    }
#ifdef NOVACORE_EDITOR_PROJECT_MAP
    const auto error=projectMapSource?encodeProjectMap(*projectMapSource,doc,data):serializeWorldJson(doc,data);
#else
    const auto error=serializeWorldJson(doc,data);
#endif
    if (error) { status=*error; return false; }
    std::error_code ec;
    const bool replacingSource=!source.empty()&&(output==source||fs::equivalent(output,source,ec));
    const std::string* expected=nullptr;
    std::string destination;
    if (replacingSource) {
        expected=&savedBytes_;
        if (!unchanged(output,*expected)) {
            status="MAP CHANGED OR UNAVAILABLE ON DISK - SAVE AS A NEW FILE OR RELOAD"; return false;
        }
    } else if (fs::symlink_status(output,ec).type()!=fs::file_type::not_found) {
        // Save As must not turn a read-only project entry (e.g. match settings)
        // into a world, even if its extension happens to match.
        WorldDocument previousMap;
        if (!writableFile(output)||readBytes(output,destination)||decode(output,destination,previousMap)) {
            status="DESTINATION IS NOT AN EDITABLE MAP - CHOOSE A NEW FILE"; return false;
        }
        expected=&destination;
    }
    // Create a private sibling staging directory without clobbering any
    // existing temporary file. Rename only a fully written, closed file.
    const auto parent = output.has_parent_path() ? output.parent_path() : std::filesystem::path(".");
    std::filesystem::path staging;
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    for (unsigned i = 0; i < 32; ++i) {
        auto candidate = parent / (".novacore-save-" + std::to_string(stamp) + "-" + std::to_string(i));
        if (std::filesystem::create_directory(candidate, ec)) { staging = std::move(candidate); break; }
        if (ec && ec != std::errc::file_exists) break;
    }
    if (staging.empty()) { status = "CANNOT CREATE SAVE STAGING DIRECTORY"; return false; }
    const auto temp = staging / "world.json";
    bool written = false;
    {
        std::ofstream file(temp, std::ios::binary | std::ios::out);
        file.write(data.data(), static_cast<std::streamsize>(data.size()));
        file.close(); written = static_cast<bool>(file);
    }
    // Recheck immediately before replacement. Size/mtime alone miss same-size edits.
    const bool conflict=written&&(expected?!unchanged(output,*expected):
        fs::symlink_status(output,ec).type()!=fs::file_type::not_found);
    if (written&&!conflict) std::filesystem::rename(temp, output, ec);
    const bool success = written && !conflict && !ec;
    std::error_code cleanup;
    std::filesystem::remove(temp, cleanup);
    std::filesystem::remove(staging, cleanup);
    if (conflict) { status="MAP CHANGED DURING SAVE - USE SAVE AS"; return false; }
    if (!success) { status = "SAVE FAILED - PREVIOUS MAP NOT REMOVED"; return false; }
    savedBytes_=std::move(data);
    source=output; savedRevision=revision; refreshDirty(); status="MAP SAVED"; return true;
}

void EditorSession::reload() {
    if (dirty) { status = "SAVE CHANGES BEFORE RELOAD"; return; }
    if (source.empty()) { status = "NO SAVED MAP TO RELOAD"; return; }
    const auto path = source;
    (void)load(path);
}

} // namespace novacore::editor
