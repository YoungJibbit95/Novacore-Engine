#pragma once
#include "document/Assembly.hpp"

namespace novacore::editor {
inline int assemblyContracts(const std::filesystem::path& temp) {
    using namespace world;
    using math::Vec3;
    const assets::StaticMeshBounds meshBounds{{0,0,0},{1,.5F,1}};
    const auto bounds=[&](const WorldObject&) { return &meshBounds; };
    const auto floor=[](Vec3 p)->std::optional<float> { return p.x/20.F; };
    const auto bytes=[](const EditorSession& e) {
        std::string json;
        if (serializeWorldJson(e.doc,json)) return std::string{};
        return json;
    };
    EditorSession e;
    e.doc={kWorldMeshCollisionSchemaVersion,"market",{
        {"roof","Canopy",{0,2,0},WorldMeshInstance{"canopy",{0,10,0},{1,1,1},false},"linen",2},
        {"roof.collider.1","Post",{.5F,1,0},WorldBox{{.1F,1,.2F},true}},
        {"floor","Deck",{0,.1F,0},WorldBox{{1,.1F,.6F},true},"oak",4},
        {"spawn","Spawn",{},WorldMarker{"spawn"}}
    }};
    const auto initial=bytes(e);
    auto source=std::make_shared<WorldDocument>();
    e.select("spawn");
    if (initial.empty()||assembly::capture(e,*source).empty()) return 701;
    e.select("roof.collider.1");
    if (assembly::capture(e,*source).empty()) return 702;
    e.select("floor");
    e.select("roof",SelectionMode::Extend);
    if (!assembly::capture(e,*source).empty()||source->objects.size()!=3||
        source->objects[1].id!="p2.collider.1"||source->objects[2].id!="p2") return 703;
    source->id="Assembly-Stalls--Red";
    if (!kit::store(temp,*source).empty()||!kit::load(temp,source->id,*source).empty()) return 704;
    assembly::Settings s;
    s.start={10,0,0}; s.end={22,0,0};
    s.scale=1.5F; s.yaw=90;
    const auto plan=[&]{return assembly::plan(e,source,s,bounds,floor);};
    auto row=plan();
    if (!row.ready()||row.objects.size()!=9||!row.apply(e)||e.cursor!=1||row.current(e)) return 705;
    const auto red=bytes(e);
    for (unsigned i=0;i<3;++i) {
        const auto id="asm.Stalls."+std::to_string(i+1)+".";
        const auto* roof=findWorldObject(e.doc,id+"p2");
        const auto* body=findWorldObject(e.doc,id+"p2.collider.1");
        if (!roof||!body||group::colliderModel(e.doc,*body)!=roof||roof->textureAssetId!="linen"||
            roof->textureTiling!=2||std::get<WorldMeshInstance>(roof->data).rotationDegrees.y!=100||
            body->position.z!=-.75F||std::abs(body->position.y-1.5F-floor(body->position).value())>.0001F||
            std::get<WorldBox>(body->data).halfExtents.x!=.3F) return 706;
    }
    e.undo();
    if (initial!=bytes(e)||e.cursor||e.dirty) return 707;
    s.yaw=45;
    if (plan().ready()) return 708;
    s.yaw=90; s.spacing=.5F;
    if (plan().ready()) return 709;
    s.spacing=6;
    if (assembly::plan(e,source,s,bounds,[](Vec3 p)->std::optional<float>{
        if (p.x>15) return {};
        return 0.F;
    }).ready()||e.cursor||e.history.size()!=1||bytes(e)!=initial) return 710;
    e.redo();
    if (red!=bytes(e)) return 711;

    EditorSession reopened;
    if (deserializeWorldJson(red,reopened.doc)) return 712;
    reopened.select("asm.Stalls.2.p2.collider.1");
    std::vector<std::size_t> rows;
    if (assembly::selected(reopened,"Other",s,rows).empty()||
        !assembly::selected(reopened,"Stalls",s,rows).empty()||rows.size()!=3||s.yaw!=90||s.scale!=1.5F) return 713;
    auto revised=std::make_shared<WorldDocument>(*source);
    revised->id="Assembly-Stalls--Blue";
    revised->objects.back().textureAssetId="denim";
    assembly::anchor(*revised,0);
    if (revised->objects.back().id!="p0") return 714;
    auto update=assembly::plan(reopened,revised,s,bounds,floor);
    if (!update.ready()||!update.apply(reopened)||reopened.doc.objects.size()!=13||
        reopened.doc.objects[9].id!="asm.Stalls.2.p2"||reopened.doc.objects[9].textureAssetId!="denim"||
        reopened.doc.objects[6].textureAssetId!="linen"||reopened.doc.objects[12].textureAssetId!="linen") return 715;
    const auto blue=bytes(reopened);
    reopened.undo();
    if (bytes(reopened)!=red) return 716;
    reopened.redo();
    if (bytes(reopened)!=blue) return 717;
    // The count can change without altering any unrelated rows or IDs.
    revised=std::make_shared<WorldDocument>(*revised);
    revised->objects.erase(revised->objects.begin());
    revised->objects.insert(revised->objects.begin(),{"p7","Flag",{0,3,0},WorldBox{}});
    revised->objects.insert(revised->objects.begin(),{"p8","Light",{0,5,0},WorldBox{}});
    auto swap=assembly::plan(reopened,revised,s,bounds,floor);
    if (!swap.ready()||!swap.apply(reopened)||reopened.doc.objects.size()!=14||
        findWorldObject(reopened.doc,"asm.Stalls.2.p2.collider.1")||!findWorldObject(reopened.doc,"asm.Stalls.2.p8")) return 718;
    reopened.undo();
    if (bytes(reopened)!=blue) return 719;
    reopened.doc.objects[8].data=WorldMarker{"spawn"};
    if (assembly::plan(reopened,revised,s,bounds,floor).ready()) return 720;
    // A restart resets the counter. Occupied prefixes must still be skipped.
    assembly::Settings next;
    next.start=next.end={30,8,7}; next.ground=false; next.base=false;
    auto more=assembly::plan(reopened,source,next,bounds,floor);
    if (!more.ready()||more.objects.back().id!="asm.Stalls.4.p2"||!more.apply(reopened)||
        !assembly::selected(reopened,"Stalls",next,rows).empty()||next.base||next.start.y!=8) return 721;
    return 0;
}
} // namespace novacore::editor
