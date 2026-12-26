#include "document/EditorSession.hpp"
#include "document/BuildingSelection.hpp"
#include "novacore/world/WorldJson.hpp"
#include <fstream>
#include <iterator>
#include <limits>

namespace novacore::editor {
namespace {
using namespace world;
constexpr auto add=SelectionMode::Extend;
constexpr auto toggle=SelectionMode::Toggle;

bool sameDocument(const EditorSession& e,const std::string& expected) {
    std::string actual;
    return !serializeWorldJson(e.doc,actual) && actual==expected;
}

bool membership() {
    EditorSession e;
    e.select("wall-b");
    e.select("spawn",selectionMode(true,false));
    e.select("wall-a",add);
    e.select("spawn",add);
    e.select("missing",add);
    e.select({},toggle);
    if (e.selectionOrder()!=SelectionOrder{"wall-b","spawn","wall-a"} || e.selected!="wall-a") return false;
    e.select("spawn",selectionMode(true,true));
    if (e.selectionRank("spawn") || e.selectionRank("wall-a")!=2 || e.selected!="wall-a") return false;
    e.select("wall-a",selectionMode(false,true));
    if (e.selected!="wall-b" || e.selectionRank("wall-b")!=1) return false;
    e.select("spawn",toggle);
    e.select("crate",selectionMode(false,false));
    if (e.selectionOrder()!=SelectionOrder{"crate"} || e.selectionRank("wall-b")) return false;
    e.select("crate",toggle);
    return !e.object() && e.selected.empty() && e.selectionOrder().empty() && !e.dirty && e.history.empty();
}

bool buildingSelection() {
    EditorSession e;
    e.doc={kWorldMeshCollisionSchemaVersion,"selection",{
        {"shop","Store",{1,0,2},WorldMeshInstance{"house"}},
        {"shop-core","Wall",{1,4,2},WorldBox{{2,4,2},true},"stone",2},
        {"other","Wall",{1,4,2},WorldBox{}}
    }};
    const auto pair=buildingParts(e.doc,e.doc.objects[1]);
    if (!pair || !buildingParts(e.doc,e.doc.objects[0]) || buildingParts(e.doc,e.doc.objects[2])) return false;
    selectBuilding(e,*pair);
    if (e.selectionOrder()!=SelectionOrder{"shop-core","shop"} || e.dirty) return false;
    e.setValue(0,7);
    if (e.doc.objects[0].position.x!=7 || e.doc.objects[1].position.x!=7 ||
        e.doc.objects[1].position.y!=4 || e.doc.objects[2].position.x!=1) return false;
    e.undo();
    if (e.doc.objects[0].position.x!=1 || e.doc.objects[1].position.x!=1 || e.dirty) return false;
    std::get<WorldBox>(e.doc.objects[1].data).blocksMovement=false;
    return !buildingParts(e.doc,e.doc.objects[0]);
}

bool passageRoundTrip(const std::filesystem::path& directory) {
    EditorSession e;
    e.doc={kWorldSurfaceSchemaVersion,"selection",{
        {"shop","Store",{1,0,2},WorldMeshInstance{"house",{0,345,0},{1,2,1}}},
        {"shop-core","Wall",{3,2,3},WorldBox{{4,2,1},true},"stone",2},
        {"other","Wall",{10,1,10},WorldBox{}}
    }};
    e.output=directory/"through.world.json";
    e.select("shop-core");
    std::string before,after;
    if (serializeWorldJson(e.doc,before)) return false;
    if (openPassage(e,{true,.8F,2,0}) || openPassage(e,{true,2,2,3}) ||
        openPassage(e,{true,2,4,0}) || transformBuilding(e,0,10000) ||
        transformBuilding(e,0,std::numeric_limits<float>::quiet_NaN()) ||
        !sameDocument(e,before) || e.dirty || !e.history.empty()) return false;
    if (!openPassage(e,{true,2,2,1}) || e.selectionOrder().size()!=4 ||
        e.doc.schemaVersion!=kWorldMeshCollisionSchemaVersion || e.doc.objects.size()!=5 ||
        e.cursor!=1 || openPassage(e,{}) ||
        std::get<WorldMeshInstance>(e.object()->data).blocksMovement!=false) return false;
    for (auto index:{1,3,4}) {
        const auto& part=e.doc.objects[index];
        if (!buildingParts(e.doc,part) || part.textureAssetId!="stone" || part.textureTiling!=2) return false;
    }
    if (pickWorldBox(e.doc,{4,1,-1},{0,0,1},8) ||
        !pickWorldBox(e.doc,{4,3,-1},{0,0,1},8)) return false;
    e.undo();
    if (!sameDocument(e,before) || e.selected!="shop-core" || e.dirty) return false;
    e.redo();
    if (transformBuilding(e,0,.5F) || e.cursor!=1 || !transformBuilding(e,1,2) || e.history.back().changes.size()!=4) return false;
    const auto mesh=std::get<WorldMeshInstance>(e.object()->data);
    if (mesh.rotationDegrees.y!=75 || mesh.scale.y!=4 || e.doc.objects[2].position.x!=10) return false;
    e.setValue(0,5);
    if (!e.save() || serializeWorldJson(e.doc,after) || !e.load(e.output) || !sameDocument(e,after)) return false;
    const auto parts=buildingParts(e.doc,e.doc.objects[3]);
    if (!parts || !parts->lintel || parts->lintel->position.x!=7 || parts->lintel->position.z!=-4) return false;
    selectBuilding(e,*parts);
    if (e.selectionOrder().size()!=4 || e.selected!="shop") return false;
    if (pickWorldBox(e.doc,{0,1,-4},{1,0,0},12) || pickWorldBox(e.doc,{12,1,-4},{-1,0,0},12) ||
        !pickWorldBox(e.doc,{0,5,-4},{1,0,0},12) || !pickWorldBox(e.doc,{0,1,-1},{1,0,0},12)) return false;
    e.doc.objects.pop_back();
    return !buildingParts(e.doc,e.doc.objects[0]);
}

bool editedJambClearance() {
    for (bool alongZ:{true,false}) {
        EditorSession e;
        e.doc={kWorldMeshSchemaVersion,"selection",{
            {"shop","Store",{},WorldMeshInstance{"house"}},
            {"shop-core","Wall",{0,2,0},WorldBox{{4,2,4},true}}
        }};
        e.select("shop");
        if (!openPassage(e,{alongZ,1.5F,2.5F,0})) return false;
        e.select("shop-core.jamb");
        e.change(alongZ?0:2,-.5F);
        std::string before;
        if (serializeWorldJson(e.doc,before) || transformBuilding(e,0,.8F) ||
            e.cursor!=2 || !sameDocument(e,before)) return false;
        e.undo();
        e.select("shop-core.jamb");
        e.change(1,.4F);
        if (serializeWorldJson(e.doc,before) || transformBuilding(e,1,.8F) ||
            e.cursor!=2 || !sameDocument(e,before)) return false;
        if (!transformBuilding(e,-1,.95F)) return false;
    }
    return true;
}

bool rejection() {
    EditorSession e;
    // The active marker is legal at both offsets. Only a different object's
    // half extent crosses the world limit, after an already visible preview.
    e.doc.objects[4].position.x=kWorldCoordinateLimit-1;
    e.select("wall-a");
    e.select("crate",add);
    e.select("spawn",add);
    std::string before;
    if (serializeWorldJson(e.doc,before)) return false;
    e.setValue(0,1);
    if (!sameDocument(e,before) || e.dirty || !e.history.empty()) return false;
    e.beginDrag(0,0,0,100,0,1);
    e.updateDrag(25,0);
    if (e.doc.objects[4].position.x!=kWorldCoordinateLimit-0.75F) return false;
    e.updateDrag(100,0);
    e.finishDrag(false);
    if (e.drag || !sameDocument(e,before) || !e.history.empty()) return false;
    e.beginDrag(0,0,0,100,0,1);
    e.updateDrag(25,0);
    e.updateDrag(std::numeric_limits<float>::quiet_NaN(),0);
    e.finishDrag(false);
    if (e.dirty || e.cursor || e.revision || e.nextRevision!=1 || !sameDocument(e,before)) return false;
    e.select("spawn");
    e.select("crate",add);
    e.setValue(0,0.0001F);
    if (e.cursor!=1 || !e.object() || e.object()->position.x!=0.0001F ||
        e.doc.objects[5].position.x!=1-kWorldCoordinateLimit) return false;
    e.undo();
    return !e.dirty && sameDocument(e,before);
}

bool moveAndReopen(const std::filesystem::path& directory) {
    EditorSession e;
    e.doc={kWorldMeshCollisionSchemaVersion,"selection",{
        {"left","Wall",{2,1,1},WorldBox{{0.25F,1,2},true},"stone",2},
        {"other","Wall",{8,1,1},WorldBox{}},
        {"start","Spawn",{0,0,0},WorldMarker{"spawn"}},
        {"mesh","Chair",{1,0,2},WorldMeshInstance{"chair",{0,90,0},{1,2,1},false}}
    }};
    e.output=directory/"selection.world.json";
    const SelectionOrder ids{"mesh","start","left"};
    for (const auto& id:ids) e.select(id,add);
    std::string before,after;
    if (serializeWorldJson(e.doc,before)) return false;
    GizmoConstraint plane;
    plane.secondary=2;
    plane.secondDirection={0,0,1};
    plane.dx=plane.dy2=100;
    plane.units=2;
    e.beginGizmoDrag(plane,0,0);
    e.updateDrag(25,50);
    e.updateDrag(51,-25);
    if (e.doc.objects[0].position.x!=3 || e.doc.objects[1].position.x!=8 ||
        e.doc.objects[2].position.z!=-0.5F || e.doc.objects[3].position.x!=2 ||
        e.dirty || e.save() || std::filesystem::exists(e.output)) return false;
    e.finishDrag(true);
    if (!sameDocument(e,before) || e.cursor || e.dirty || e.selectionOrder()!=ids) return false;
    e.beginGizmoDrag(plane,0,0);
    e.updateDrag(50,25);
    e.updateDrag(0,0);
    e.finishDrag(false);
    if (!e.history.empty() || !sameDocument(e,before)) return false;
    e.beginGizmoDrag(plane,0,0);
    e.updateDrag(51,-25);
    e.finishDrag(false);
    if (!e.dirty || e.cursor!=1 || e.history.size()!=1 || e.history[0].changes.size()!=ids.size()) return false;
    for (std::size_t i=0;i<ids.size();++i) {
        const auto& delta=e.history.front().changes[i];
        if (!delta.before || !delta.after || delta.before->id!=ids[i] || delta.after->id!=ids[i] ||
            e.doc.objects[delta.index].id!=ids[i]) return false;
    }
    if (serializeWorldJson(e.doc,after) || after==before || !e.save() || e.dirty) return false;
    e.select("other");
    e.undo();
    if (!e.dirty || !sameDocument(e,before) || e.selectionOrder()!=ids || e.selected!="left") return false;
    e.beginDrag(1,0,0,0,100,2);
    e.updateDrag(0,50);
    e.select("other"); // selection change cancels preview and preserves the redo branch
    if (e.drag || !sameDocument(e,before)) return false;
    e.redo();
    if (e.dirty || !sameDocument(e,after) || e.selectionOrder()!=ids || e.selected!="left") return false;
    e.change(1,2);
    if (e.cursor!=2 || e.doc.objects[0].position.y!=3 || e.doc.objects[1].position.y!=1 ||
        e.doc.objects[2].position.y!=2 || e.doc.objects[3].position.y!=2) return false;
    e.undo();
    e.deleteObject();
    if (e.selected!="start" || e.selectionRank("left") || findWorldObject(e.doc,"left")) return false;
    e.undo();
    if (e.dirty || e.selectionOrder()!=ids || !sameDocument(e,after)) return false;
    e.beginDrag(0,0,0,100,0,1);
    e.updateDrag(100,0);
    if (!e.load(e.output) || e.drag || !sameDocument(e,after) || e.dirty || !e.history.empty() ||
        !e.selectionOrder().empty() || !e.selected.empty() || e.selectionRank("mesh")) return false;
    // Consume the bytes independently through the public runtime document API.
    std::ifstream file(e.output,std::ios::binary);
    const std::string bytes{std::istreambuf_iterator<char>(file),std::istreambuf_iterator<char>()};
    WorldDocument runtime;
    if (bytes!=after || deserializeWorldJson(bytes,runtime)) return false;
    const auto hit=pickWorldBox(runtime,{3,1,-5},{0,0,1},10);
    const auto* start=findWorldObject(runtime,"start");
    return hit && hit->objectId=="left" && start && start->position.x==1 && start->position.z==-0.5F;
}
}

int selectionContracts(const std::filesystem::path& directory) {
    if (!buildingSelection()) return 151;
    if (!passageRoundTrip(directory)) return 152;
    if (!editedJambClearance()) return 153;
    if (!membership()) return 88;
    if (!rejection()) return 89;
    if (!moveAndReopen(directory)) return 90;
    return 0;
}
} // namespace novacore::editor
