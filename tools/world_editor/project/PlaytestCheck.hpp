#pragma once
#include "document/EditorSession.hpp"
#include "project/PlaytestLaunch.hpp"
#ifdef NOVACORE_EDITOR_PLAYTEST_PROFILE
#include NOVACORE_EDITOR_PLAYTEST_PROFILE
#include <array>
#include <chrono>
#include <fstream>
#endif

namespace novacore::editor {
inline std::string playtestPath(const std::filesystem::path& path) {
    const auto value=path.u8string();
    return {value.begin(),value.end()};
}

// A game without a project profile retains the original --map invocation.
// The project protocol uses one process. It waits after loading until the
// editor accepts that exact map and catalog, then starts with the loaded world.
struct PlaytestCheck {
#ifdef NOVACORE_EDITOR_PLAYTEST_PROFILE
    PlaytestPaths paths;
    std::filesystem::path studioCatalog;
    std::string catalogBytes,receipt;
    std::uint64_t generation{},revision{};
    std::chrono::steady_clock::time_point started=std::chrono::steady_clock::now();
    bool approved=false;

    [[nodiscard]] static std::string marker() {
        return std::string("NOVACORE_PLAY_MAP_READY_1 ")+project_playtest::project+" ";
    }

    // Refuse an accidental launcher, editor or old game before executing it.
    // This identifies a compatible build. It does not authenticate programs.
    [[nodiscard]] static bool compatible(const std::filesystem::path& executable) {
        const auto token=marker();
        std::ifstream input(executable,std::ios::binary);
        std::array<char,65536> block;
        std::string overlap;
        while (input) {
            input.read(block.data(),static_cast<std::streamsize>(block.size()));
            overlap.append(block.data(),static_cast<std::size_t>(input.gcount()));
            if (overlap.find(token)!=std::string::npos) return true;
            if (overlap.size()>=token.size()) overlap.erase(0,overlap.size()-token.size()+1);
        }
        return false;
    }

    [[nodiscard]] std::string verify(const EditorSession& e) const {
        namespace fs=std::filesystem;
        std::error_code ec;
        if (e.dirty||e.drag||e.numericRow||generation!=e.documentGeneration||revision!=e.revision||
            !fs::equivalent(e.source,paths.map,ec)||ec)
            return "The open document changed. Save it before playing.";
        if (!fs::equivalent(e.game,paths.executable,ec)||ec) return "The selected game changed. Retry Play Map.";
        std::string disk;
        if (!project_playtest::read(paths.map,project_playtest::mapLimit,disk)||disk!=e.savedMapBytes())
            return "Saved map changed or unavailable. Reload the map or Save As a new file.";
        if (!project_playtest::read(project_playtest::catalog,project_playtest::catalogLimit,disk)||
            disk!=catalogBytes) return "Game catalog changed or unavailable. Check the project root and retry.";
        if (!studioCatalog.empty()&&(!project_playtest::read(studioCatalog,project_playtest::catalogLimit,disk)||
            disk!=catalogBytes)) return "Studio and game catalogs differ. Use the project catalog and retry.";
        return {};
    }

    [[nodiscard]] std::string prepare(const PlaytestPaths& launch,const EditorSession& e,
                                      const std::filesystem::path& catalog,std::string_view loaded) {
        paths=launch;
        studioCatalog=catalog;
        generation=e.documentGeneration;
        revision=e.revision;
        if (!compatible(paths.executable)) return "Wrong game or outdated build. Select the project's Play Map executable.";
        if (!project_playtest::read(project_playtest::catalog,project_playtest::catalogLimit,catalogBytes))
            return "Cannot read game catalog. Check the project root.";
        if (auto error=verify(e);!error.empty()) return error;
        if (!catalog.empty()&&loaded!=catalogBytes) return "Studio catalog changed since it was opened. Reload and retry.";
        receipt=marker()+project_playtest::revision(e.savedMapBytes())+" "+project_playtest::revision(catalogBytes);
        return {};
    }
#endif
};
} // namespace novacore::editor
