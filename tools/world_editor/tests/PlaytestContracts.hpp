#pragma once
#include "project/PlaytestCheck.hpp"
#include <fstream>

namespace novacore::editor {
inline int playtestContracts(const std::filesystem::path& directory) {
    namespace fs=std::filesystem;
    EditorSession e;
    e.output=directory/"playtest.world.json";
    if (!e.savedMapBytes().empty()||!e.save()||e.savedMapBytes().empty()) return 620;
    const std::string saved(e.savedMapBytes());
    e.select("floor");
    e.setValue(0,1.25F);
    if (!e.dirty||e.savedMapBytes()!=saved) return 621;
    e.undo();
    if (e.dirty||e.cursor||e.history.size()!=1) return 622;
#ifdef NOVACORE_EDITOR_PLAYTEST_PROFILE
    // Keep every synthetic file in this test's temporary project.
    const auto root=directory/"playtest";
    fs::create_directory(root);
    const fs::path catalog=project_playtest::catalog;
    if (catalog.has_root_path()) return 623;
    for (const auto& part:catalog) if (part=="..") return 623;
    struct Restore {
        fs::path previous=fs::current_path();
        ~Restore() { std::error_code ec; fs::current_path(previous,ec); }
    } restore;
    fs::current_path(root);
    if (catalog.has_parent_path()) fs::create_directories(catalog.parent_path());
    const auto write=[](const fs::path& to,std::string_view bytes) {
        std::ofstream(to,std::ios::binary)<<bytes;
    };
    write(catalog,"catalog");
    e.game=root/"game.exe";
    write(e.game,"wrong program");
    PlaytestCheck check;
    const PlaytestPaths paths{e.game,e.source};
    if (check.prepare(paths,e,catalog,"catalog").empty()) return 624;
    write(e.game,std::string(65533,' ')+PlaytestCheck::marker());
    if (check.prepare(paths,e,catalog,"foreign").empty()) return 625;
    write("other.json","foreign");
    if (check.prepare(paths,e,"other.json","foreign").empty()) return 626;
    if (!check.prepare(paths,e,catalog,"catalog").empty()||check.receipt.empty()) return 627;
    const auto time=fs::last_write_time(e.source);
    auto other=saved;
    other.front()=' ';
    write(e.source,other);
    fs::last_write_time(e.source,time);
    if (check.verify(e).empty()) return 628;
    write(e.source,saved);
    write(catalog,"changed");
    if (check.verify(e).empty()) return 629;
    write(catalog,"catalog");
    if (!check.verify(e).empty()||e.cursor||e.history.size()!=1||e.dirty) return 630;
    e.redo();
    if (check.verify(e).empty()||!e.dirty||e.cursor!=1||e.savedMapBytes()!=saved) return 631;
    if (!e.load(e.source)||check.verify(e).empty()) return 632;
#endif
    return 0;
}
} // namespace novacore::editor
