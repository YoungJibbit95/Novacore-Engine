#pragma once
#include "document/KitLibrary.hpp"

namespace novacore::editor {
inline int kitLibraryContracts(const std::filesystem::path& temp) {
    using namespace world;
    namespace fs=std::filesystem;
    const auto source=temp/"kit-source",target=temp/"kit-target";
    const fs::path library="configs/studio/kits";
    fs::create_directory(source);
    std::vector<std::string> names{"stale"};
    if (!kit::list(source,names).empty()||!names.empty()||fs::exists(source/"configs")) return 721;
    EditorSession e;
    e.doc={kWorldMeshCollisionSchemaVersion,"source-world",{
        {"gate","Gate",{9,4,-3},WorldMeshInstance{"arcade",{4,45,2},{2,1.5F,2}},"brick",3},
        {"gate-core","Wall",{8,4,-3},WorldBox{{1,2,.25F}}},
        {"gate-core.jamb","Jamb",{11,4,-3},WorldBox{{.5F,2,.25F}}},
        {"gate-core.lintel","Lintel",{9.75F,5,-3},WorldBox{{.75F,1,.25F}}},
        {"steps","Steps",{9,2,-5},WorldMeshInstance{"stairs",{0,90,0},{1,1,1},false}},
        {"steps.collider.2","Upper",{9,2.25F,-4},WorldBox{{1,.25F,.5F}}},
        {"steps.collider.1","Lower",{9,2.125F,-5},WorldBox{{1,.125F,.5F}}},
        {"spawn","Spawn",{},WorldMarker{"spawn"}},
        {"ref","Reference",{},WorldAssetReference{"catalog"}}
    }};
    e.select("gate-core");
    if (!e.setTexture("stone",2)) return 722;
    for (auto id:{"gate","gate-core","gate-core.jamb","steps.collider.1","spawn","ref"}) {
        e.select(id);
        if (kit::save(source,"Partial",e).empty()) return 723;
    }
    if (fs::exists(source/"configs")) return 724;
    const auto gate=buildingParts(e.doc,e.doc.objects.front());
    if (!gate) return 725;
    selectBuilding(e,*gate);
    e.select("steps",SelectionMode::Extend);
    const auto order=e.selectionOrder();
    if (order.size()!=7||order.back()!="steps") return 726;
    const auto bytes=[](const WorldDocument& doc) {
        std::string json;
        if (serializeWorldJson(doc,json)) json.clear();
        return json;
    };
    const auto original=bytes(e.doc);
    const auto revision=e.revision;
    for (auto name:{"","..","../escape","A/B","A\\B","C:temp","NUL","lPt1"," * "})
        if (kit::save(source,name,e).empty()) return 727;
    if (!kit::save(source,"Gate_2",e).empty()||original.empty()||bytes(e.doc)!=original||
        e.selectionOrder()!=order||e.history.size()!=1||e.cursor!=1||e.revision!=revision||!e.dirty) return 728;
    e.undo();
    e.select("steps");
    if (e.dirty||kit::save(source,"Gate_2",e).empty()||e.cursor||e.history.size()!=1) return 729;
    e.redo();
    if (bytes(e.doc)!=original) return 730;

    // Export only the kit file to another project, without its source scene.
    fs::create_directories(target/library);
    fs::copy_file(source/library/"Gate_2.kit.json",target/library/"Gate_2.kit.json");
    std::ofstream(target/library/"ignored.world.json")<<"{}";
    fs::create_directory(target/library/"folder.kit.json");
    if (!kit::list(target,names).empty()||names!=std::vector<std::string>{"Gate_2"}) return 731;
    WorldDocument expected{kWorldMeshCollisionSchemaVersion,"Gate_2",{}};
    for (const auto& id:order) {
        auto part=*findWorldObject(e.doc,id);
        part.position=part.position-math::Vec3{9,2,-5};
        expected.objects.push_back(std::move(part));
    }
    WorldDocument loaded;
    if (!kit::load(target,names.front(),loaded).empty()||bytes(loaded)!=bytes(expected)) return 732;
    if (!buildingParts(loaded,loaded.objects.front())||
        group::colliderModel(loaded,*findWorldObject(loaded,"steps.collider.2"))!=&loaded.objects.back()) return 733;

    // A malformed file or an invalid request must leave the active preview intact.
    const auto broken=target/library/"Broken.kit.json";
    const auto rejected=[&](const std::string& data) {
        if (data.empty()) return false;
        std::ofstream(broken,std::ios::binary)<<data;
        return !kit::load(target,"Broken",loaded).empty()&&bytes(loaded)==bytes(expected);
    };
    if (!rejected("{")||!rejected(bytes(expected))||kit::load(target,"../Gate_2",loaded).empty()) return 734;
    WorldDocument invalid=expected;
    invalid.id="Broken";
    invalid.objects.back().position.x=2;
    if (!rejected(bytes(invalid))) return 735;
    invalid.objects.pop_back(); // Orphan both treads, with an otherwise valid pivot.
    invalid.objects.back().position={};
    if (!rejected(bytes(invalid))) return 736;
    invalid.objects={{"hidden","Protected",{},WorldMarker{"spawn"}}};
    if (!rejected(bytes(invalid))) return 737;
    invalid.objects={{"box","C:\\private\\path",{},WorldBox{}}};
    if (!rejected(bytes(invalid))) return 738;
    invalid=expected;
    invalid.id="Broken";
    std::erase_if(invalid.objects,[](const WorldObject& o){return o.id=="gate-core.jamb";});
    if (!rejected(bytes(invalid))) return 739;

    e.select("steps");
    const auto blocked=temp/"blocked-project";
    fs::create_directory(blocked);
    std::ofstream(blocked/"configs")<<"not a directory";
    if (kit::save(blocked,"Blocked",e).empty()||kit::list(blocked,names).empty()) return 740;
    std::error_code ec;
    const auto linked=temp/"linked-project";
    fs::create_directory(linked);
    fs::create_directory_symlink(fs::absolute(target/"configs"),linked/"configs",ec);
    if (!ec&&(kit::save(linked,"Escaped",e).empty()||fs::exists(target/library/"Escaped.kit.json")||
        kit::load(linked,"Gate_2",loaded).empty()||kit::list(linked,names).empty())) return 741;
    e.projectMapSource="native";
    if (kit::save(source,"Native",e).empty()) return 742;
    return 0;
}
} // namespace novacore::editor
