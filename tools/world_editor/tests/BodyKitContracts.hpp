#pragma once
#include "document/Assembly.hpp"

namespace novacore::editor {
inline int bodyKitContracts(const std::filesystem::path& temp) {
    using namespace world;
    using math::Vec3;
    const auto bytes=[](const WorldDocument& doc) {
        std::string json;
        if (serializeWorldJson(doc,json)) json.clear();
        return json;
    };
    const assets::StaticMeshBounds meshBounds{{0,0,0},{1,1,1}};
    const auto bounds=[&](const WorldObject&) { return &meshBounds; };
    const auto floor=[](Vec3)->std::optional<float> { return 0.F; };
    EditorSession e;
    e.doc={kWorldMeshCollisionSchemaVersion,"promenade",{}};
    for (int i=0;i<6;++i)
        e.doc.objects.push_back({"column-"+std::to_string(i),"Column",{float(i)-2.5F,1,0},
                                 WorldBox{{.125F,1,.25F}}});
    e.doc.objects.push_back({"trough","Trough",{0,0,3},WorldMeshInstance{"basin"}});
    e.doc.objects.push_back({"wall","Wall",{0,.5F,3},WorldBox{{2,.5F,.25F}},"stone",2});
    e.doc.objects.push_back({"arcade","Arcade",{},WorldMeshInstance{"arches"}});
    e.doc.objects.push_back({"arcade-post","Column",{3.5F,1,0},WorldBox{}});
    if (!body::setOwner(e.doc.objects[7],"trough")) return 1101;
    const auto original=bytes(e.doc);
    e.select("arcade");
    e.bodyLinks.world=e.doc.id;
    for (int i=0;i<6;++i) e.bodyLinks.owners.emplace(e.doc.objects[i].id,"arcade");
    auto kitDoc=std::make_shared<WorldDocument>();
    if (original.empty()||kit::capture("Portico",e,*kitDoc).empty()) return 1102;
    e.select({});
    constexpr std::array<std::size_t,9> rows{0,1,2,3,4,5,6,7,8};
    if (!e.selectGeometry(rows,false)||!kit::save(temp,"Portico",e).empty()||
        bytes(e.doc)!=original||e.dirty||!e.history.empty()||
        !kit::load(temp,"Portico",*kitDoc).empty()||kitDoc->objects.size()!=9) return 1103;

    // Both ordering directions occur in the same kit. No project defaults
    // exist on the destination map, even after reopening it.
    const auto linked=[](const auto& objects,std::size_t start) {
        for (std::size_t i=0;i<6;++i)
            if (body::owner(objects[start+i])!=objects[start+8].id) return false;
        return body::owner(objects[start+7])==objects[start+6].id;
    };
    EditorSession destination;
    destination.doc={kWorldMeshCollisionSchemaVersion,"other",{e.doc.objects.back()}};
    const auto before=bytes(destination.doc);
    ArrangeSettings placement;
    placement.offset={20,0,0};
    placement.yaw=90;
    for (unsigned i=0;i<2;++i) {
        auto copy=planArrangement(destination,placement,bounds,kitDoc);
        if (!copy.ready()||!copy.apply(destination)||!linked(destination.doc.objects,1+i*9)) return 1104;
        placement.offset.x+=10;
    }
    if (bytes(destination.doc).empty()||destination.doc.objects[1].position.z!=2.5F||
        std::get<WorldBox>(destination.doc.objects[1].data).halfExtents.x!=.25F) return 1105;
    destination.undo();
    if (destination.doc.objects.size()!=10||!linked(destination.doc.objects,1)) return 1106;
    destination.undo();
    if (bytes(destination.doc)!=before) return 1107;

    auto source=std::make_shared<WorldDocument>();
    if (!assembly::capture(e,*source).empty()||!linked(source->objects,0)||bytes(e.doc)!=original) return 1108;
    source->id="Assembly-Portico--Open";
    if (!kit::store(temp,*source).empty()||!kit::load(temp,source->id,*source).empty()||
        !assembly::validate(*source).empty()) return 1109;
    assembly::Settings settings;
    settings.start={20,0,0};
    settings.end={30,0,0};
    settings.spacing=10;
    settings.yaw=90;
    auto pair=assembly::plan(destination,source,settings,bounds,floor);
    if (!pair.ready()||!pair.apply(destination)) return 1110;
    const auto placed=bytes(destination.doc);
    EditorSession reopened;
    if (placed.empty()||deserializeWorldJson(placed,reopened.doc)||
        !linked(reopened.doc.objects,1)||!linked(reopened.doc.objects,10)) return 1111;
    reopened.select(reopened.doc.objects[1].id);
    std::vector<std::size_t> members;
    if (!assembly::selected(reopened,"Portico",settings,members).empty()||members.size()!=9) return 1112;
    auto variant=std::make_shared<WorldDocument>(*source);
    variant->id="Assembly-Portico--Stone";
    std::get<WorldMeshInstance>(variant->objects[8].data).assetId="stone-arches";
    assembly::anchor(*variant,6);
    auto update=assembly::plan(reopened,variant,settings,bounds,floor);
    if (!update.ready()||!update.apply(reopened)) return 1113;
    auto expected=destination.doc;
    for (auto index:members) expected.objects[index]=reopened.doc.objects[index];
    const auto revised=bytes(reopened.doc);
    if (revised.empty()||revised!=bytes(expected)||!linked(reopened.doc.objects,1)||
        std::get<WorldMeshInstance>(reopened.doc.objects[9].data).assetId!="stone-arches") return 1114;
    reopened.undo();
    if (bytes(reopened.doc)!=placed) return 1115;
    reopened.redo();
    WorldDocument saved;
    if (bytes(reopened.doc)!=revised||deserializeWorldJson(revised,saved)||
        !linked(saved.objects,1)||!linked(saved.objects,10)) return 1116;
    for (auto index:members) if (saved.objects[index].id!=destination.doc.objects[index].id) return 1117;

    // A reference to a non-model and a valid reference outside the updated
    // instance both block a swap, without modifying the map or history.
    if (!body::setOwner(variant->objects.front(),variant->objects[1].id)||
        kit::detail::validate(*variant).empty()||assembly::plan(reopened,variant,settings,bounds,floor).ready())
        return 1118;
    std::ofstream(temp/"configs/studio/kits"/(variant->id+".kit.json"),std::ios::binary)<<bytes(*variant);
    if (kit::load(temp,variant->id,saved).empty()||bytes(saved)!=revised) return 1123;
    if (!body::setOwner(reopened.doc.objects.front(),saved.objects[9].id)||
        assembly::plan(reopened,source,settings,bounds,floor).ready()||reopened.cursor!=1) return 1119;

    // A detached box can be used as an independent anchor. Both pieces of
    // editor metadata must survive placement and subsequent capture.
    EditorSession detached;
    detached.doc={kWorldMeshCollisionSchemaVersion,"released",{{"post","Post",{},WorldBox{}}}};
    if (!body::setOwner(detached.doc.objects.front(),{})) return 1120;
    detached.select("post");
    auto single=std::make_shared<WorldDocument>();
    if (!assembly::capture(detached,*single).empty()) return 1121;
    single->id="Assembly-Post--Single";
    assembly::Settings place;
    place.start=place.end={5,0,0};
    auto solo=assembly::plan(detached,single,place,bounds,floor);
    if (!solo.ready()||!solo.apply(detached)||!body::detached(detached.doc.objects.back())||
        !assembly::selected(detached,"Post",place,members).empty()||
        !assembly::capture(detached,saved).empty()||saved.objects.front().name!=detached.doc.objects.front().name)
        return 1122;
    return 0;
}
} // namespace novacore::editor
