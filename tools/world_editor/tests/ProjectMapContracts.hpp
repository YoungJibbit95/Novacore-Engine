#pragma once
#include "document/EditorSession.hpp"
#include "project/ProjectMaps.hpp"
#include <fstream>
#include <iterator>

namespace novacore::editor {
inline bool projectMapContracts(const std::filesystem::path& directory) {
    namespace fs=std::filesystem;
    const auto root=fs::canonical(directory)/"project";
    const auto a=root/"configs/maps/alpha.world.json";
    const auto b=root/"assets/maps/sub/beta.json";
    fs::create_directories(a.parent_path());
    fs::create_directories(b.parent_path());
    const auto read=[](const fs::path& p) {
        std::ifstream input(p,std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(input),{});
    };
    EditorSession seed;
    seed.output=a;
    if (!seed.save()) return false;
    fs::copy_file(a,b);
    { std::ofstream(root/"match.json")<<"{}"; } // outside both roots
    { std::ofstream(a.parent_path()/"settings.match")<<"spawn 0 0 0"; }
    { std::ofstream(b.parent_path()/"invalid.json")<<"{}"; }
    const auto maps=listProjectMaps(root);
    if (!maps.warning.empty()||maps.entries.size()!=4) return false;
    const auto& first=maps.entries[0];
    const auto& second=maps.entries[2];
    if (first.path!=b||second.path!=a||!first.readOnlyReason.empty()||!second.readOnlyReason.empty()||
        maps.entries[1].readOnlyReason.empty()||maps.entries[3].readOnlyReason.empty()) return false;
    EditorSession editor;
    if (!editor.openProjectMap(first)||editor.source!=b||editor.output!=b) return false;
    const auto original=read(b);
    editor.addBox();
    const auto selected=editor.selected;
    const auto generation=editor.documentGeneration;
    if (!editor.dirty||editor.openProjectMap(second)||editor.openProjectMap(maps.entries[1],true)) return false;
    editor.reload();
    if (editor.documentGeneration!=generation||editor.selected!=selected||editor.output!=b) return false;
    const auto stamp=fs::last_write_time(b);
    auto external=original;
    const auto id=external.find(seed.doc.id);
    if (id==std::string::npos) return false;
    external[id]=external[id]=='a'?'b':'a'; // Valid external world, same byte count and file time.
    { std::ofstream(b,std::ios::binary)<<external; }
    fs::last_write_time(b,stamp);
    if (editor.save()||!editor.dirty||read(b)!=external||editor.selected!=selected) return false;
    EditorSession recovery=editor;
    recovery.output=maps.entries[1].path;
    if (recovery.save()||read(recovery.output)!="{}") return false;
    recovery.output=root/"configs/maps/recovered.world.json";
    if (!recovery.save()||recovery.dirty||read(b)!=external||recovery.source!=recovery.output) return false;
    const auto held=root/"held.json";
    fs::rename(b,held);
    if (editor.save()||fs::exists(b)) return false;
    { std::ofstream(b,std::ios::binary)<<original; }
    if (editor.save()||!editor.dirty||read(b)!=original) return false;
    fs::remove(b);
    fs::rename(held,b);
    { std::ofstream(b,std::ios::binary)<<original; }
    // Same file ID and bytes, but a different containing directory.
    const auto oldFolder=root/"previous";
    fs::rename(b.parent_path(),oldFolder);
    fs::create_directory(b.parent_path());
    fs::rename(oldFolder/b.filename(),b);
    if (editor.save()||!editor.dirty||read(b)!=original||editor.selected!=selected) return false;
    fs::rename(b,oldFolder/b.filename());
    fs::remove(b.parent_path());
    fs::rename(oldFolder,b.parent_path());
    if (!editor.save()||editor.dirty||read(b)==original) return false;
    editor.addBox();
    if (!editor.save()) return false;
    editor.reload();
    if (editor.dirty||editor.cursor||editor.doc.objects.size()!=first.objects+2) return false;
    editor.addBox();
    editor.undo();
    if (editor.dirty) return false;
    editor.redo();
    if (!editor.dirty) return false;
    { std::ofstream(a)<<"invalid"; }
    if (editor.openProjectMap(second,true)||!editor.dirty||editor.source!=b||editor.output!=b) return false;
    { std::ofstream(a,std::ios::binary)<<original; }
    return editor.openProjectMap(second,true)&&editor.output==a&&!editor.dirty&&
        editor.doc.objects.size()==first.objects&&editor.history.empty()&&editor.selected.empty();
}
} // namespace novacore::editor
