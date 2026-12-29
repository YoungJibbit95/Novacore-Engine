#pragma once
#include "document/PaletteLibrary.hpp"
#include <iterator>

namespace novacore::editor {
inline int paletteLibraryContracts(const std::filesystem::path& temp) {
    namespace fs=std::filesystem;
    using palette::Library;
    const auto root=temp/"palette-project",other=temp/"other-project";
    fs::create_directory(root);
    fs::create_directory(other);
    const auto path=root/"configs/studio/palettes.json";
    const auto bytes=[](const fs::path& file) {
        std::ifstream input(file,std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(input),{});
    };
    Library lib;
    if (!palette::load(root,lib).empty()||!lib.palettes.empty()||fs::exists(root/"configs")) return 650;
    auto empty=lib;
    lib.palettes={{"Caf\xc3\xa9 and garden",{{true,"Cafe"},{true,"Market"},{false,"tree.oak"},{false,"missing"}}},
                  {"Props",{{false,"Cafe"},{true,"Cafe"}}},{"New palette",{}}};
    if (!palette::save(root,lib).empty()) return 651;
    Library reopened;
    if (!palette::load(root,reopened).empty()||lib.palettes!=reopened.palettes) return 652;
    auto stale=reopened;
    reopened.palettes[0].name="Market square";
    if (!palette::save(root,reopened).empty()||!palette::load(root,lib).empty()||
        lib.palettes!=reopened.palettes||lib.palettes[0].entries.back().id!="missing") return 653;
    lib.palettes[0].entries.back()={false,"planter_01"};
    if (!palette::save(root,lib).empty()||!palette::load(root,reopened).empty()||
        reopened.palettes!=lib.palettes) return 654;

    const auto saved=bytes(path);
    if (saved.empty()||palette::save(root,stale).empty()||palette::save(root,empty).empty()||
        palette::save(other,lib).empty()||fs::exists(other/"configs")||bytes(path)!=saved) return 655;
    const auto rejected=[&](Library candidate) {
        const auto origin=candidate.source;
        return !palette::save(root,candidate).empty()&&candidate.source==origin&&bytes(path)==saved;
    };
    for (auto name:{"","   "," leading","market SQUARE","a\nb","C:\\temp","a##b","\xff"}) {
        auto bad=lib;
        bad.palettes[1].name=name;
        if (!rejected(bad)) return 656;
    }
    for (auto id:{"","../outside","file://host","D:\\temp","..","not an ID","tree.oak"}) {
        auto bad=lib;
        bad.palettes[0].entries.push_back({false,id});
        if (!rejected(bad)) return 657;
    }
    auto bad=lib;
    bad.palettes[0].entries.push_back({true,"CON"});
    if (!rejected(bad)) return 658;
    bad=lib;
    bad.palettes[0].name.assign(palette::maxNameBytes+1,'A');
    if (!rejected(bad)) return 659;
    bad=lib;
    for (std::size_t i=0;i<=palette::maxEntries;++i)
        bad.palettes.back().entries.push_back({false,"asset"+std::to_string(i)});
    if (!rejected(bad)) return 660;
    bad=lib;
    while (bad.palettes.size()<=palette::maxPalettes)
        bad.palettes.push_back({"Palette "+std::to_string(bad.palettes.size()),{}});
    if (!rejected(bad)) return 661;

    const auto staging=path.parent_path()/".palettes.tmp";
    std::ofstream(staging)<<"foreign";
    if (!rejected(lib)||bytes(staging)!="foreign") return 662;
    fs::remove(staging);
    const auto stamp=fs::last_write_time(path);
    auto changed=saved;
    const auto offset=changed.find("Market square");
    if (offset==changed.npos) return 663;
    changed[offset]='T';
    std::ofstream(path,std::ios::binary)<<changed;
    fs::last_write_time(path,stamp);
    if (palette::save(root,lib).empty()||bytes(path)!=changed) return 663;
    // Same path, different file identity even with identical content.
    fs::rename(path,path.parent_path()/"held.json");
    std::ofstream(path,std::ios::binary)<<saved;
    if (!rejected(lib)) return 664;
    for (auto invalid:{"", "{}", "{\"studioPalettes\":9,\"palettes\":[]}",
         "{\"studioPalettes\":1,\"palettes\":[],\"foreign\":true}",
         "{\"studioPalettes\":1,\"palettes\":[{\"name\":\"X\",\"entries\":[{\"kit\":null}]}]}"}) {
        std::ofstream(path,std::ios::binary)<<invalid;
        const auto origin=reopened.source;
        Library fresh;
        if (palette::load(root,reopened).empty()||reopened.source!=origin||reopened.palettes!=lib.palettes||
            palette::save(root,fresh).empty()||bytes(path)!=invalid) return 665;
    }
    const auto otherFile=other/"configs/studio/palettes.json";
    fs::create_directories(otherFile.parent_path());
    std::error_code ec;
    fs::create_hard_link(path.parent_path()/"held.json",otherFile,ec);
    if (!ec) {
        Library fresh;
        if (palette::load(other,fresh).empty()||palette::save(other,fresh).empty()||
            bytes(otherFile)!=changed) return 666;
    }
    return 0;
}
} // namespace novacore::editor
