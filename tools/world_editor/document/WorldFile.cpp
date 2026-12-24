#include "document/EditorSession.hpp"
#include "novacore/world/WorldJson.hpp"
#ifdef NOVACORE_EDITOR_PROJECT_MAP
#include "novacore/editor/ProjectMapFormat.hpp"
#endif
#include <array>
#include <chrono>
#include <fstream>
#include <system_error>
#include <utility>

namespace novacore::editor {
using namespace world;
using math::Vec3;

bool EditorSession::load(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) { status = "CANNOT OPEN MAP"; return false; }
    std::string data; std::array<char, 16384> buffer{};
    while (file) {
        file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const auto n = static_cast<std::size_t>(file.gcount());
        if (n > kWorldJsonByteLimit - data.size()) { status = "MAP TOO LARGE"; return false; }
        data.append(buffer.data(), n);
    }
    if (!file.eof() || file.bad()) { status = "MAP READ FAILED"; return false; }
    WorldDocument candidate;
    std::optional<std::string> original;
    std::optional<std::string> error;
    if (path.extension()==".map") {
#ifdef NOVACORE_EDITOR_PROJECT_MAP
        error=decodeProjectMap(data,candidate);
        if (!error) error=validateWorldDocument(candidate);
        original=std::move(data);
#else
        error="Open this map in the game's Studio build";
#endif
    } else error=deserializeWorldJson(data,candidate);
    if (error) { status=*error; return false; }
    finishDrag(true);
    doc=std::move(candidate);
    projectMapSource=std::move(original);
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
    // Create a private sibling staging directory without clobbering any
    // existing temporary file. Rename only a fully written, closed file.
    std::error_code ec;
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
    if (written) std::filesystem::rename(temp, output, ec);
    const bool success = written && !ec;
    std::error_code cleanup;
    std::filesystem::remove(temp, cleanup);
    std::filesystem::remove(staging, cleanup);
    if (!success) { status = "SAVE FAILED - PREVIOUS MAP NOT REMOVED"; return false; }
    source=output; savedRevision=revision; refreshDirty(); status="MAP SAVED"; return true;
}

void EditorSession::reload() {
    if (dirty) { status = "SAVE CHANGES BEFORE RELOAD"; return; }
    if (source.empty()) { status = "NO SAVED MAP TO RELOAD"; return; }
    const auto path = source;
    (void)load(path);
}

} // namespace novacore::editor
