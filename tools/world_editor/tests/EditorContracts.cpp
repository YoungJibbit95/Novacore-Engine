#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include "project/PlaytestLaunch.hpp"
#include "tests/ProjectMapContracts.hpp"
#include "tests/PlaytestContracts.hpp"
#include "tests/ArrangeContracts.hpp"
#include "tests/KitLibraryContracts.hpp"
#include "tests/KitPlacementContracts.hpp"
#include "tests/PaletteLibraryContracts.hpp"
#include "tests/AssemblyContracts.hpp"
#include "tests/WorldCostContracts.hpp"
#include "tests/CostSelectionContracts.hpp"
#include "tests/BodyOperationsContracts.hpp"
#include "tests/BodyKitContracts.hpp"
#include "tests/WalkProbeContracts.hpp"
#include "tests/WalkLibraryContracts.hpp"
#include "tests/CollisionContracts.hpp"
#include "ui/EditorPanels.hpp"
#include "viewport/EditorCamera.hpp"
#include "viewport/EditorViewport.hpp"
#include "novacore/render/CameraProjection.hpp"
#include "novacore/render/Renderer.hpp"
#include "novacore/world/WorldJson.hpp"
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace novacore::editor {
using namespace world;
using math::Vec3;
int selectionContracts(const std::filesystem::path& directory);
int partitionContracts(const std::filesystem::path& directory);
int poseTakeContracts(const std::filesystem::path& directory);
int mapAssetContracts(const std::filesystem::path& directory);
int meshReplacementContracts(const std::filesystem::path& directory);

namespace {
bool playerStartCameraContract() {
    WorldDocument map{kWorldSchemaVersion,"start-view",{
        {"team", "Team position", {55,0,55}, WorldMarker{"match-spawn"}},
        {"entry", "Entrance", {12,0,30}, WorldMarker{"spawn"}},
        {"play-area", "Floor", {40,-0.2F,30}, WorldBox{{30,0.2F,25}}}
    }};
    std::string before;
    if (serializeWorldJson(map,before)) return false;
    auto camera=initialCamera();
    camera.verticalFovDegrees=54;
    camera.farPlane=310;
    if (!playerStart(map)||playerStart(map)->id!="entry"||!framePlayerStart(camera,map)) return false;
    const auto spawn=map.objects[1].position;
    auto forward=render::cameraFrame(camera).forward;
    if (camera.position.x>=spawn.x||camera.position.y<4||camera.position.y>10||
        math::length(camera.position-spawn)>12||forward.x<0.7F||
        forward.y>=0||camera.verticalFovDegrees!=54||camera.farPlane!=310) return false;
    std::string after;
    if (serializeWorldJson(map,after)||before!=after) return false;

    // A block exactly at the default elevated eye requires a different view.
    const auto blockedEye=camera.position;
    map.objects.push_back({"at-camera","Overlook obstruction",blockedEye,WorldBox{{1,1,1}}});
    if (!framePlayerStart(camera,map)||math::length(camera.position-blockedEye)<1.5F||
        pickWorldBox(map,camera.position,render::cameraFrame(camera).forward,3)) return false;

    // Keep an indoor start under its ceiling when an overhead view hides it.
    map.objects.back()={"ceiling","Low ceiling",{12,3,30},WorldBox{{8,0.2F,8}}};
    if (!framePlayerStart(camera,map)||camera.position.y!=1.65F||
        render::cameraFrame(camera).forward.x<0.9F) return false;

    const auto previous=camera;
    map.objects.back()={"sealed","Solid obstruction",spawn,WorldBox{{20,20,20}}};
    if (framePlayerStart(camera,map)) return false;
    map.objects.erase(map.objects.begin()+1);
    if (playerStart(map)||framePlayerStart(camera,map)) return false;
    return math::length(camera.position-previous.position)==0&&camera.yawDegrees==previous.yawDegrees&&
        camera.pitchDegrees==previous.pitchDegrees;
}
}

int selfTest() {
    if (!playerStartCameraContract()) {
        std::cerr<<"Player start overview failed its framing and clearance contract\n";
        return 87;
    }
    EditorSession surfaces;
    surfaces.select("floor");
    if (!surfaces.setTexture("stone",4)||surfaces.doc.schemaVersion!=kWorldSurfaceSchemaVersion) return 80;
    if (!surfaces.addMesh("fixture",{})||surfaces.doc.schemaVersion!=kWorldSurfaceSchemaVersion) return 81;
    surfaces.undo();
    if (!surfaces.object()||surfaces.object()->textureTiling!=4) return 82;
    if (!surfaces.setTexture({},1)||!surfaces.object()->textureAssetId.empty()) return 83;
    surfaces.undo();
    if (surfaces.object()->textureAssetId!="stone") return 84;
    surfaces.undo();
    if (surfaces.dirty||surfaces.doc.schemaVersion!=kWorldSchemaVersion) return 85;
    surfaces.select("spawn");
    if (surfaces.setTexture("stone",1)||surfaces.dirty) return 86;
    EditorSession e;
    if (validateWorldDocument(e.doc)) return 1;
    const Layout l(1280,720);
    clickPanels(e,l,l.add().x+2,l.add().y+2);
    if (e.doc.objects.size()!=7 || e.selected!="box-1" || !e.dirty) return 2;
    e.change(0,snap);
    if (!e.object() || e.object()->position.x!=snap) return 3;
    e.change(3,-10);
    if (std::get<WorldBox>(e.object()->data).halfExtents.x!=0.5F) return 4;
    e.toggleCollision();
    if (std::get<WorldBox>(e.object()->data).blocksMovement) return 5;
    std::string json;
    WorldDocument decoded;
    if (serializeWorldJson(e.doc,json) || deserializeWorldJson(json,decoded) ||
        !findWorldObject(decoded,e.selected)) return 6;
    render::RenderCamera3D c;
    c.enabled=true; c.position={};
    WorldDocument d{kWorldSchemaVersion,"ray",{{"center","Center",{0,0,5},WorldBox{}},
        {"right","Right",{-3,0,5},WorldBox{}}}};
    auto hit=pick(d,c,1280,720,640,360);
    if (!hit || hit->objectId!="center") return 7;
    const auto projection=render::cameraProjection(c,1280,720);
    const float rightPixel=640.0F*(1.0F+0.6F/projection.horizontalRayScale);
    hit=pick(d,c,1280,720,rightPixel,360);
    if (!hit || hit->objectId!="right") return 10;
    if (pick(d,c,1280,720,1280-rightPixel,360)) return 11;
    const auto f=frameFor(e,c,l);
    if (f.worldBoxes.size()!=6 || f.worldLines.size()<82 || f.debugRects.empty() || f.debugTexts.empty()) return 8;
    const auto selectedBox=e.selected;
    const auto studioSelected=frameFor(e,c,l,false);
    e.select({});
    const auto studioIdle=frameFor(e,c,l,false);
    e.select(selectedBox);
    if (studioSelected.worldLines.size()!=studioIdle.worldLines.size()+12||
        studioSelected.worldBoxes.size()!=studioIdle.worldBoxes.size()||
        studioIdle.worldBoxes.size()!=f.worldBoxes.size()) return 69;
    // Both scene rows and their world outlines follow the ordered selection.
    const auto wallRow=l.row(1);
    if (!clickPanels(e,l,wallRow.x+2,wallRow.y+2,SelectionMode::Extend) ||
        e.selectionOrder()!=SelectionOrder{selectedBox,"wall-a"} ||
        frameFor(e,c,l,false).worldLines.size()!=studioIdle.worldLines.size()+24) return 91;
    if (!clickPanels(e,l,wallRow.x+2,wallRow.y+2,SelectionMode::Toggle) ||
        e.selected!=selectedBox || e.selectionOrder().size()!=1) return 92;
    for (std::size_t i=0;i<studioIdle.worldBoxes.size();++i) {
        const auto& box=studioIdle.worldBoxes[i];
        if (box.color!=studioSelected.worldBoxes[i].color||box.color[3]!=1||
            math::length(box.center-f.worldBoxes[i].center)>0||
            math::length(box.halfExtents-f.worldBoxes[i].halfExtents)>0) return 70;
    }
    if (l.viewport().contains(l.add().x,l.add().y) || !l.viewport().contains(640,360)) return 9;
    // Delta history retains IDs, ordering and the saved revision marker.
    const auto original=e.doc.objects.size();
    e.savedRevision=e.revision; e.refreshDirty();
    e.duplicateObject();
    if (e.doc.objects.size()!=original+1 || e.selected=="box-1" || !e.dirty) return 12;
    const auto copied=e.selected;
    e.deleteObject();
    if (findWorldObject(e.doc,copied)) return 13;
    e.undo();
    if (e.selected!=copied || !findWorldObject(e.doc,copied)) return 14;
    e.undo();
    if (e.dirty || e.selected!="box-1") return 15;
    e.redo(); e.redo();
    if (e.doc.objects.size()!=original || !e.dirty) return 16;
    e.undo(); e.select("box-1"); e.setValue(0,1.125F);
    if (!e.object() || e.object()->position.x!=1.125F || e.cursor!=e.history.size()) return 17;
    e.beginDrag(0,10,10,100,0,2);
    e.updateDrag(60,10); e.finishDrag(false);
    if (e.object()->position.x!=2.125F) return 18;
    e.undo();
    if (e.object()->position.x!=1.125F) return 19;
    e.beginDrag(0,10,10,100,0,2); e.updateDrag(60,10); e.finishDrag(true);
    if (e.object()->position.x!=1.125F) return 20;
    // Independent transform transaction checks on actual schema-2 mesh data.
    EditorSession transforms;
    if (!transforms.addMesh("fixture",{0,0,0},{0,90,0})) return 34;
    const auto initialRevision=transforms.revision;
    GizmoConstraint localMove; localMove.local=true; localMove.direction=gizmoBasis(*transforms.object(),true)[0];
    localMove.dx=100; localMove.units=2;
    transforms.beginGizmoDrag(localMove,0,0); transforms.updateDrag(50,0); transforms.finishDrag(false);
    if (std::abs(transforms.object()->position.z+1)>1.e-5F||
        std::abs(transforms.object()->position.x)>1.e-5F) return 35;
    transforms.undo();
    if (transforms.revision!=initialRevision||math::length(transforms.object()->position)>0) return 36;
    GizmoConstraint plane; plane.axis=0; plane.secondary=2; plane.direction={1,0,0};
    plane.secondDirection={0,0,1}; plane.dx=100; plane.dy2=100; plane.units=2;
    transforms.beginGizmoDrag(plane,0,0); transforms.updateDrag(50,25); transforms.finishDrag(false);
    if (transforms.object()->position.x!=1||transforms.object()->position.z!=0.5F) return 37;
    transforms.undo();
    GizmoConstraint rotation; rotation.mode=GizmoMode::Rotate; rotation.axis=0; rotation.local=true; rotation.increment=15;
    transforms.beginGizmoDrag(rotation,0,0); transforms.updateRotationDrag(44); transforms.finishDrag(false);
    auto& mesh=std::get<WorldMeshInstance>(transforms.object()->data);
    if (std::abs(mesh.rotationDegrees.x-45)>1.e-4F||std::abs(mesh.rotationDegrees.y-90)>1.e-4F) return 38;
    transforms.undo();
    if (std::get<WorldMeshInstance>(transforms.object()->data).rotationDegrees.y!=90) return 39;
    rotation.local=false;
    transforms.beginGizmoDrag(rotation,0,0); transforms.updateRotationDrag(45);
    const auto expectedAxis=gizmoBasis(*transforms.object(),true)[0];
    if (std::abs(expectedAxis.y-std::sqrt(0.5F))>1.e-4F||std::abs(expectedAxis.z+std::sqrt(0.5F))>1.e-4F) return 40;
    transforms.finishDrag(true);
    if (std::get<WorldMeshInstance>(transforms.object()->data).rotationDegrees.x!=0||transforms.revision!=initialRevision) return 41;
    GizmoConstraint scale; scale.mode=GizmoMode::Scale; scale.axis=3; scale.dx=100; scale.increment=0.1F;
    transforms.beginGizmoDrag(scale,0,0); transforms.updateDrag(-200,0); transforms.finishDrag(false);
    if (transforms.revision!=initialRevision) return 42;
    transforms.beginGizmoDrag(scale,0,0); transforms.updateDrag(50,0); transforms.finishDrag(false);
    const auto scaled=std::get<WorldMeshInstance>(transforms.object()->data).scale;
    if (scaled.x!=1.5F||scaled.y!=1.5F||scaled.z!=1.5F||transforms.cursor!=2) return 43;
    transforms.undo();
    if (std::get<WorldMeshInstance>(transforms.object()->data).scale.x!=1) return 44;
    transforms.redo();
    if (std::get<WorldMeshInstance>(transforms.object()->data).scale.x!=1.5F) return 45;
    // Construction uses canonical schema-1 blocking WorldBox primitives.
    EditorSession building;
    building.wall.active=true; building.wall.height=3; building.wall.thickness=0.25F;
    const auto boxCount=building.doc.objects.size();
    if (!wallClick(building,{0,0,0})||building.cursor!=0||building.dirty) return 46;
    building.wall.hover=math::Vec3{4,0,1};
    render::RenderFrameInfo wallPreview;
    drawWallPreview(building,wallPreview);
    if (wallPreview.worldLines.size()!=16||building.doc.objects.size()!=boxCount) return 47;
    if (wallClick(building,{0,0,0})||building.cursor!=0||!building.wall.start) return 48;
    if (!wallClick(building,{4,0,1})||building.cursor!=1||building.doc.objects.size()!=boxCount+1||
        building.doc.schemaVersion!=1||building.wall.start) return 49;
    const auto wallId=building.selected;
    const auto* built=building.object();
    const auto box=std::get<WorldBox>(built->data);
    if (built->position.x!=2||built->position.y!=1.5F||built->position.z!=0||
        box.halfExtents.x!=2||box.halfExtents.y!=1.5F||box.halfExtents.z!=0.125F||!box.blocksMovement) return 50;
    building.undo();
    if (building.dirty||building.doc.objects.size()!=boxCount) return 51;
    building.redo();
    if (!findWorldObject(building.doc,wallId)||building.doc.objects.size()!=boxCount+1) return 52;
    const auto zWall=wallSegment({2,0,4},{3,0,-2},2,0.5F);
    if (!zWall||zWall->center.x!=2||zWall->center.z!=1||zWall->halfExtents.z!=3||zWall->halfExtents.x!=0.25F) return 53;
    if (wallSegment({10000,0,0},{10000,0,4},3,0.25F)||
        wallSegment({0,0,0},{4,0,0},-1,0.25F)) return 54;
    building.wall.start=math::Vec3{1,0,1}; building.wall.cancel();
    if (building.wall.start||building.cursor!=1) return 55;
    std::string wallJson;
    WorldDocument wallReopened;
    if (serializeWorldJson(building.doc,wallJson)||deserializeWorldJson(wallJson,wallReopened)||
        !findWorldObject(wallReopened,wallId)) return 56;
    // A room is one atomic edit, even though its actual geometry consists
    // of individually editable floor, wall and doorway primitives.
    EditorSession room;
    room.doc={kWorldSchemaVersion,"room",{{"spawn","Spawn",{0,0,1},WorldMarker{"spawn"}}}};
    room.wall.active=true; room.wall.room=true;
    if (!wallClick(room,{-2,0,-1})||room.dirty||room.cursor) return 57;
    room.wall.hover=Vec3{2,0,3};
    render::RenderFrameInfo roomPreview;
    drawWallPreview(room,roomPreview);
    if (roomPreview.worldLines.size()!=4+7*12||room.doc.objects.size()!=1) return 58;
    if (wallClick(room,{-1.5F,0,-0.5F})||room.cursor||room.doc.objects.size()!=1) return 59;
    if (!wallClick(room,{2,0,3})||room.cursor!=1||room.doc.objects.size()!=8||room.doc.schemaVersion!=1) return 60;
    if (pickWorldBox(room.doc,{0,1,-2},{0,0,1},2)||!pickWorldBox(room.doc,{1.5F,1,-2},{0,0,1},2)) return 61;
    for (std::size_t i=1;i<room.doc.objects.size();++i)
        if (!std::get<WorldBox>(room.doc.objects[i].data).blocksMovement) return 62;
    std::string roomBytes,redoBytes;
    if (serializeWorldJson(room.doc,roomBytes)) return 63;
    room.undo();
    if (room.doc.objects.size()!=1||room.dirty||room.cursor!=0) return 64;
    room.redo();
    if (serializeWorldJson(room.doc,redoBytes)||roomBytes!=redoBytes||room.cursor!=1) return 65;
    const auto beforeId=room.nextId;
    const auto beforeCursor=room.cursor;
    if (room.appendObjects({{"","Invalid",{},WorldBox{{-1,1,1},true}}},"invalid")||
        room.nextId!=beforeId||room.cursor!=beforeCursor||room.doc.objects.size()!=8) return 66;
    RoomOptions roof; roof.ceiling=true;
    const auto roofRoom=roomGeometry({2,0,3},{-2,0,-1},3,0.25F,roof);
    if (!roofRoom||roofRoom->count!=8||roofRoom->parts[7].center.y!=3.1F) return 67;
    roof.doorWidth=8;
    if (roomGeometry({-2,0,-1},{2,0,3},3,0.25F,roof)) return 68;
    beginNumeric(e,0);
    platform::InputSnapshot keys;
    keys.setButton({platform::InputControlKind::KeyboardKey,'2'},true,platform::InputDeviceKind::KeyboardMouse);
    numericInput(e,keys); keys.beginFrame();
    keys.setButton({platform::InputControlKind::KeyboardKey,13},true,platform::InputDeviceKind::KeyboardMouse);
    numericInput(e,keys);
    if (e.object()->position.x!=2 || e.numericRow) return 21;
    // Exercise actual editor file writes, replacement and transactional reopen.
    std::error_code ec;
    const auto root=std::filesystem::temp_directory_path(ec);
    if (ec) return 22;
    const auto temp=root/("novacore-editor-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (!std::filesystem::create_directory(temp,ec)) return 23;
    struct Cleanup {
        std::filesystem::path p;
        ~Cleanup(){ std::error_code ignored; std::filesystem::remove_all(p,ignored); }
    } cleanup{temp};
    if (const auto failure=playtestContracts(temp)) return failure;
    if (const auto failure=arrangeContracts()) return failure;
    if (const auto failure=kitLibraryContracts(temp)) return failure;
    if (const auto failure=kitPlacementContracts(temp)) return failure;
    if (const auto failure=paletteLibraryContracts(temp)) return failure;
    if (const auto failure=assemblyContracts(temp)) return failure;
    if (const auto failure=worldCostContracts()) return failure;
    if (const auto failure=costSelectionContracts()) return failure;
    if (const auto failure=bodyOperationsContracts()) return failure;
    if (const auto failure=bodyKitContracts(temp)) return failure;
    if (const auto failure=walkLibraryContracts(temp)) return failure;
    if (const auto failure=walkProbeContracts()) return failure;
    if (const auto failure=collisionContracts()) return failure;
    if (!projectMapContracts(temp)) return 541;
    if (const int failure=selectionContracts(temp)) return failure;
    if (const int failure=partitionContracts(temp)) return failure;
    if (const int failure=poseTakeContracts(temp)) return failure;
    if (const int failure=mapAssetContracts(temp)) return failure;
    if (const int failure=meshReplacementContracts(temp)) return failure;
    e.output=temp/"room.world.json";
    if (!e.save() || e.dirty) return 24;
    e.setValue(0,3.125F);
    if (!e.save() || e.dirty) return 25;
    EditorSession reopened;
    if (!reopened.load(e.output)) return 26;
    reopened.select("box-1");
    if (!reopened.object() || reopened.object()->position.x!=3.125F) return 27;
    const auto invalid=temp/"invalid.world.json";
    { std::ofstream malformed(invalid); malformed<<"{\"version\":invalid}"; }
    if (reopened.load(invalid) || reopened.source!=e.output || !reopened.object() ||
        reopened.object()->position.x!=3.125F) return 28;
    // Playtest path validation is generic and can run without SDL, a game
    // catalog, or an actual executable. Native launch is tested separately.
    const auto fakeGame=temp/"project-game";
    { std::ofstream fixture(fakeGame); fixture<<"test fixture, never executed"; }
    std::string launchError;
    if (preparePlaytest({},e.output,false,launchError) || launchError.empty()) return 29;
    if (preparePlaytest(fakeGame,e.output,true,launchError) || launchError.empty()) return 30;
    if (preparePlaytest(temp/"absent",e.output,false,launchError) || launchError.empty()) return 31;
    if (preparePlaytest(fakeGame,temp/"absent",false,launchError) || launchError.empty()) return 32;
    const auto launch=preparePlaytest(fakeGame,e.output,false,launchError);
    if (!launch || !launchError.empty() || launch->executable!=fakeGame ||
        launch->map!=e.output) return 33;
    std::cout<<"World editor CPU scene/UI/history/file/playtest contract passed (no Vulkan execution)\n";
    return 0;
}

} // namespace novacore::editor
