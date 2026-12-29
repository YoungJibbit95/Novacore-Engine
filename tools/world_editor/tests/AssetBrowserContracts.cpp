#include "app/EditorApplication.hpp"
#include "assets/AssetBrowser.hpp"
#include "assets/AssetBrowserReplacement.hpp"
#include "assets/Meadow.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "viewport/MeshPlacement.hpp"
#include "viewport/MeshPicking.hpp"
#include "viewport/EditorViewport.hpp"
#include <cmath>
#include "novacore/world/WorldJson.hpp"
#include "novacore/render/WorldMeshDraw.hpp"
#include "ui/EditorPanels.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include <array>
#include <bit>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace novacore::editor {
namespace {
void append32(std::vector<std::uint8_t>& b,std::uint32_t v) {
    for (unsigned i=0;i<4;++i) b.push_back(static_cast<std::uint8_t>(v>>(8*i)));
}
void writeGlb(const std::filesystem::path& path,std::string json,const std::vector<std::uint8_t>& binary) {
    while (json.size()%4) json+=' ';
    std::vector<std::uint8_t> b;
    append32(b,0x46546C67); append32(b,2); append32(b,static_cast<std::uint32_t>(12+8+json.size()+8+binary.size()));
    append32(b,static_cast<std::uint32_t>(json.size())); append32(b,0x4E4F534A);
    b.insert(b.end(),json.begin(),json.end()); append32(b,static_cast<std::uint32_t>(binary.size())); append32(b,0x004E4942);
    b.insert(b.end(),binary.begin(),binary.end());
    std::ofstream f(path,std::ios::binary); f.write(reinterpret_cast<const char*>(b.data()),static_cast<std::streamsize>(b.size()));
}
void fixture(const std::filesystem::path& path,bool wide=false) {
    std::string json=R"({"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0]}],"nodes":[{"mesh":0}],"meshes":[{"primitives":[{"attributes":{"POSITION":0},"indices":1}]}],"buffers":[{"byteLength":44}],"bufferViews":[{"buffer":0,"byteOffset":0,"byteLength":36,"target":34962},{"buffer":0,"byteOffset":36,"byteLength":6,"target":34963}],"accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3","min":[-1,0,0],"max":[1,2,0]},{"bufferView":1,"componentType":5123,"count":3,"type":"SCALAR"}]})";
    const float extent=wide?2.F:1.F;
    if (wide) {
        json.replace(json.find("[-1,0,0]"),8,"[-2,0,0]");
        json.replace(json.find("[1,2,0]"),7,"[2,2,0]");
    }
    std::vector<std::uint8_t> binary;
    for (float v:std::array<float,9>{-extent,0,0,extent,0,0,0,2,0}) append32(binary,std::bit_cast<std::uint32_t>(v));
    binary.insert(binary.end(),{0,0,1,0,2,0,0,0});
    writeGlb(path,json,binary);
}

bool characterVisibilityContract(const std::filesystem::path& root) {
    const auto json=R"({
        "asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0]}],
        "nodes":[{"name":"root","children":[1,2,3]},{"name":"body","mesh":0,"skin":0},
                 {"name":"helmet","mesh":1},{"name":"guide","mesh":1}],
        "meshes":[{"primitives":[{"attributes":{"POSITION":0,"JOINTS_0":1,"WEIGHTS_0":2}}]},
                  {"primitives":[{"attributes":{"POSITION":0}}]}],
        "skins":[{"joints":[0]}],"buffers":[{"byteLength":96}],
        "bufferViews":[{"buffer":0,"byteLength":36},{"buffer":0,"byteOffset":36,"byteLength":12},
                       {"buffer":0,"byteOffset":48,"byteLength":48}],
        "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3"},
                     {"bufferView":1,"componentType":5121,"count":3,"type":"VEC4"},
                     {"bufferView":2,"componentType":5126,"count":3,"type":"VEC4"}]})";
    std::vector<std::uint8_t> binary;
    for (float v:std::array<float,9>{-1,0,0,1,0,0,0,2,0}) append32(binary,std::bit_cast<std::uint32_t>(v));
    binary.resize(48,0);
    for (int i=0;i<3;++i) for (float w:{1.F,0.F,0.F,0.F}) append32(binary,std::bit_cast<std::uint32_t>(w));
    writeGlb(root/"character.glb",json,binary);
    std::ofstream(root/"characters.json")<<R"({"assets":[{"id":"actor","kind":"mesh","cooked":"character.glb"}]})";
    AssetBrowser browser;
    assets::GltfMeshData mesh;
    if (browser.load("characters.json",root)||browser.loadCharacterPreview("actor",mesh)||mesh.primitives.size()!=3)
        return false;
    const auto setGuides=[&](std::string_view guides) {
        std::ofstream(root/"character.metadata.json")
            <<R"({"id":"actor","export":"character.glb","scale_meters":true,"runtime_up_axis":"Y",)"
            <<R"("gameplay_forward_axis":"+Z","license":"original_project_asset","preview_hidden_nodes":)"<<guides<<"}";
    };
    setGuides(R"(["guide"])");
    if (browser.loadCharacterPreview("actor",mesh)||mesh.primitives.size()!=2||
        mesh.primitives[0].skinIndex!=0||mesh.primitives[1].nodeIndex!=2||mesh.primitives[1].skinIndex!=-1)
        return false;
    for (const auto invalid:{R"(["missing"])",R"(["guide","guide"])",R"("guide")",R"(["body","helmet","guide"])"}) {
        setGuides(invalid);
        if (!browser.loadCharacterPreview("actor",mesh)||mesh.primitives.size()!=2) return false;
    }
    // Older sidecars without this optional field still show every mesh.
    std::ofstream(root/"character.metadata.json")<<R"({"collision":"physical capsule"})";
    return !browser.loadCharacterPreview("actor",mesh)&&mesh.primitives.size()==3;
}

bool catalogNavigationContract(const std::filesystem::path& root) {
    std::ofstream(root/"tree.json")
        <<R"({"assets":[{"id":"crate","kind":"mesh","cooked":"props/urban/crate.glb"},)"
        <<R"({"id":"wall","kind":"texture","cooked":"props/urban/wall.png"},)"
        <<R"({"id":"outside","kind":"mesh","cooked":"props/urbanized/outside.glb"}]})";
    auto file=std::ofstream(root/"tree.thumbnails",std::ios::binary);
    file<<"NCTH1\ncrate\n";
    const std::string pixels(40*40*3,'x');
    file.write(pixels.data(),pixels.size());
    file.close();
    AssetBrowser browser;
    if (browser.load("tree.json",root)) return false;
    using Kind=assets::AssetKind;
    if (browser.childFolders("props",Kind::Texture)!=std::vector<std::string>{"props/urban"}||
        browser.childFolders("props",Kind::Mesh)!=std::vector<std::string>{"props/urban","props/urbanized"}||
        browser.filter("WALL.PNG",Kind::Texture,"","props").size()!=1||
        browser.filter("",Kind::Mesh,"","props/urban").size()!=1) return false;
    const auto& thumbs=browser.thumbnails();
    if (!thumbs.atlas||!thumbs.atlas->valid()||thumbs.atlas->rgba[0]!='x'||thumbs.atlas->rgba[3]!=255||
        !thumbs.uv.contains("crate")||thumbs.uv.contains("wall")) return false;
    std::ofstream(root/"tree.thumbnails",std::ios::binary)<<"NCTH1\ncrate\nshort";
    return !browser.load("tree.json",root)&&!browser.thumbnails().atlas&&browser.records().size()==3;
}

bool largeAtlasContract(const std::filesystem::path& root) {
    std::ofstream manifest(root/"large.json");
    manifest<<R"({"assets":[)";
    for (unsigned i=0;i<420;++i) {
        if (i) manifest<<',';
        manifest<<R"({"id":"tile_)"<<i<<R"(","kind":")"<<(i%2?"texture":"mesh")
                <<R"(","cooked":"tile_)"<<i<<(i%2?".jpg":".glb")<<R"("})";
    }
    manifest<<"]}";
    manifest.close();
    const auto writeSheet=[&](unsigned count) {
        std::ofstream out(root/"large.thumbnails",std::ios::binary);
        out<<"NCTH1\n";
        for (unsigned i=0;i<count;++i)
            out<<"tile_"<<i<<'\n'<<std::string(40*40*3,static_cast<char>('A'+i%26));
    };
    AssetBrowser browser;
    writeSheet(318);
    if (browser.load("large.json",root)||browser.records().size()!=420||
        browser.thumbnails().uv.contains("tile_318")) return false;
    const auto old=browser.thumbnails().atlas;
    writeSheet(420);
    if (browser.load("large.json",root)) return false;
    const auto& sheet=browser.thumbnails();
    if (!old||!old->valid()||!sheet.atlas||!sheet.atlas->valid()||sheet.atlas==old||
        sheet.atlas->width!=1280||sheet.atlas->height!=560||sheet.uv.size()!=420) return false;
    for (unsigned i:{0U,317U,318U,319U,320U,419U}) {
        const auto tile=sheet.uv.find("tile_"+std::to_string(i));
        if (tile==sheet.uv.end()) return false;
        const auto& uv=tile->second;
        const auto x=static_cast<unsigned>(uv[0]*1280.F);
        const auto y=static_cast<unsigned>(uv[1]*560.F);
        if (x!=i%32*40||y!=i/32*40||sheet.atlas->rgba[(1280*y+x)*4]!='A'+i%26) return false;
    }
    writeSheet(1025);
    return !browser.load("large.json",root)&&browser.records().size()==420&&
           !browser.thumbnails().atlas&&browser.thumbnails().uv.empty();
}

bool categoryContract(const std::filesystem::path& root) {
    std::ofstream(root/"categories.json")<<R"({"assets":[
        {"id":"oak","kind":"mesh","cooked":"plants/oak.glb","tags":["green","category:Nature/Trees"]},
        {"id":"oak_bark","kind":"texture","cooked":"plants/bark.png","tags":["category:Nature/Trees"]},
        {"id":"fern","kind":"mesh","cooked":"plants/fern.glb","tags":["green","category:Nature/Ferns","category:Other"]},
        {"id":"tray","kind":"mesh","tags":["category:Nature Kit"]},
        {"id":"loose","kind":"mesh"},
        {"id":"empty","kind":"mesh","tags":["category:","category:/Bad","category:A/B/C"]}
    ]})";
    AssetBrowser browser;
    if (browser.load("categories.json",root)||browser.tags()!=std::vector<std::string>{"green"}) return false;
    AssetCategoryCounts counts;
    using Rows=std::vector<std::size_t>;
    if (browser.filter("",{},"","","Nature",&counts)!=Rows{0,1,2}||
        counts!=AssetCategoryCounts{{"",6},{"Nature",3},{"Nature/Ferns",1},{"Nature/Trees",2},
                                    {"Nature Kit",1},{"Uncategorized",2}}) return false;
    if (browser.filter("TREES",assets::AssetKind::Mesh,"green","plants","Nature/Trees",&counts)!=Rows{0}||
        counts.at("")!=1||counts.at("Nature")!=1||counts.at("Nature/Ferns")!=0) return false;
    if (browser.filter("  GREEN   OAK  ",{},"","","Nature/Trees",&counts)!=Rows{0}||
        counts.at("")!=1||counts.at("Nature/Ferns")!=0||
        browser.filter("trees OAK green",{},"","","Nature/Trees")!=Rows{0}||
        browser.filter("   ",{},"","","Nature/Trees")!=Rows{0,1}||
        !browser.filter("oak blue",{},"","","Nature/Trees").empty()) return false;
    return browser.filter("",{},"","","Uncategorized")==Rows{4,5}&&
           browser.filter("",{},"","","Nature/Tree").empty()&&
           browser.filter("",{},"","plants","Nature Kit").empty();
}

bool movementSwapContract(const std::filesystem::path& root) {
    std::ofstream(root/"movement.json")<<R"({"assets":[
        {"id":"bench","kind":"mesh","cooked":"triangle.glb"},
        {"id":"wall","kind":"mesh","cooked":"triangle.glb","tags":["collision-box"]},
        {"id":"rail","kind":"mesh","cooked":"triangle.glb","tags":["collision-box"]},
        {"id":"paint","kind":"texture","cooked":"surface.png"}
    ]})";
    AssetBrowser browser;
    if (browser.load("movement.json",root)) return false;
    EditorSession editor;
    editor.doc={world::kWorldSurfaceSchemaVersion,"movement",{
        {"a","First",{2,3,4},world::WorldMeshInstance{"bench",{0,90,0},{2,3,4}},"paint",2},
        {"b","Second",{5,6,7},world::WorldMeshInstance{"rail"}},
        {"c","Untouched",{8,0,0},world::WorldMeshInstance{"bench"}}
    }};
    editor.select("b");
    editor.select("a",SelectionMode::Extend);
    const auto selection=editor.selectionOrder();
    const auto bytes=[](const EditorSession& e) {
        std::string text;
        if (world::serializeWorldJson(e.doc,text)) return std::string{};
        return text;
    };
    const auto before=bytes(editor);
    if (before.empty()) return false;
    render::Renderer renderer;
    WorldMeshResources meshes(renderer);
    if (!meshes.previewReplacement(browser,editor,"wall")) return false;
    const auto impact=meshes.replacement()->movementImpact(browser.manifest());
    if (impact.changed!=1 || !impact.targetBlocks || impact.unknown ||
        meshes.applyReplacement(browser,editor) || !meshes.showingReplacement() ||
        editor.cursor || editor.dirty || bytes(editor)!=before) return false;
    if (!applyReviewedReplacement(meshes,browser,editor,MovementChoice::KeepBlockingState) ||
        editor.cursor!=1 || editor.history.size()!=1 || editor.history.front().changes.size()!=2 ||
        editor.selectionOrder()!=selection || editor.doc.schemaVersion!=world::kWorldMeshCollisionSchemaVersion) return false;
    const auto& active=*editor.object();
    const auto& changed=std::get<world::WorldMeshInstance>(active.data);
    if (changed.assetId!="wall" || changed.blocksMovement!=false ||
        active.name!="First" || active.position.y!=3 || changed.rotationDegrees.y!=90 || changed.scale.z!=4 ||
        active.textureAssetId!="paint" || active.textureTiling!=2 ||
        std::get<world::WorldMeshInstance>(editor.doc.objects[1].data).blocksMovement ||
        std::get<world::WorldMeshInstance>(editor.doc.objects[2].data).assetId!="bench") return false;
    const auto after=bytes(editor);
    editor.undo();
    if (editor.dirty || bytes(editor)!=before || editor.selectionOrder()!=selection) return false;
    editor.redo();
    editor.output=root/"kept.world.json";
    EditorSession reopened;
    if (after.empty() || bytes(editor)!=after || !editor.save() || !reopened.load(editor.output) ||
        bytes(reopened)!=after || editor.dirty) return false;
    // Replacing a blocking mesh in the opposite direction keeps the explicit
    // false override and only asks about the remaining inherited true flag.
    if (!meshes.previewReplacement(browser,editor,"bench")) return false;
    const auto reverse=meshes.replacement()->movementImpact(browser.manifest());
    if (reverse.changed!=1 || reverse.unknown || reverse.targetBlocks) return false;
    if (!applyReviewedReplacement(meshes,browser,editor,MovementChoice::KeepBlockingState) ||
        std::get<world::WorldMeshInstance>(editor.doc.objects[0].data).blocksMovement!=false ||
        std::get<world::WorldMeshInstance>(editor.doc.objects[1].data).blocksMovement!=true) return false;
    editor.undo();
    editor.undo();
    if (bytes(editor)!=before || !meshes.previewReplacement(browser,editor,"wall") ||
        !applyReviewedReplacement(meshes,browser,editor,MovementChoice::InheritTarget) ||
        editor.doc.schemaVersion!=world::kWorldSurfaceSchemaVersion ||
        std::get<world::WorldMeshInstance>(editor.object()->data).blocksMovement.has_value()) return false;
    editor.undo();
    // A reloaded catalog invalidates an already reviewed choice, even with
    // the same IDs and a matching target. Pending file operations also block.
    if (!meshes.previewReplacement(browser,editor,"wall") || browser.load("movement.json",root) ||
        applyReviewedReplacement(meshes,browser,editor,MovementChoice::KeepBlockingState) ||
        meshes.replacement() || bytes(editor)!=before) return false;
    editor.request=FileRequest::SaveAs;
    if (meshes.previewReplacement(browser,editor,"wall")) return false;
    editor.request=FileRequest::None;
    std::get<world::WorldMeshInstance>(editor.object()->data).assetId="missing";
    ++editor.documentGeneration;
    if (!meshes.previewReplacement(browser,editor,"wall") ||
        meshes.replacement()->movementImpact(browser.manifest()).unknown!=1 ||
        applyReviewedReplacement(meshes,browser,editor,MovementChoice::KeepBlockingState) || editor.cursor ||
        !applyReviewedReplacement(meshes,browser,editor,MovementChoice::InheritTarget)) return false;
    EditorSession placement;
    return meshes.arm(browser,placement,"wall") && placement.addMesh("wall",{1,2,3}) &&
        placement.status=="STATIC MESH PLACED" && !std::get<world::WorldMeshInstance>(placement.object()->data).blocksMovement;
}

bool swapResourcesContract(const std::filesystem::path& root) {
    std::ofstream(root/"variants.json")<<R"({"assets":[
        {"id":"old","kind":"mesh","cooked":"triangle.glb"},
        {"id":"replacement","kind":"mesh","cooked":"triangle.glb"},
        {"id":"broken","kind":"mesh","cooked":"missing.glb"},
        {"id":"paint","kind":"texture","cooked":"surface.png"}
    ]})";
    AssetBrowser browser;
    if (browser.load("variants.json",root)) return false;
    EditorSession e;
    e.doc={world::kWorldMeshCollisionSchemaVersion,"variants",{
        {"a","First",{},world::WorldMeshInstance{"old"}},
        {"b","Second",{4,0,0},world::WorldMeshInstance{"old"},"paint",3},
        {"c","Third",{8,0,0},world::WorldMeshInstance{"old"}}
    }};
    render::Renderer renderer; // CPU resource registry only
    WorldMeshResources meshes(renderer);
    if (!e.selectMeshInstances("old")) return false;
    meshes.refresh(browser,e);
    if (meshes.count()!=2 || meshes.previewReplacement(browser,e,"paint") ||
        meshes.previewReplacement(browser,e,"broken") || meshes.count()!=2 || meshes.replacement()) return false;
    const auto frame=[&]() {
        render::RenderFrameInfo out;
        meshes.refresh(browser,e);
        meshes.append(e,out);
        return out;
    };
    const auto before=frame();
    if (before.worldMeshes.size()!=3 || !meshes.previewReplacement(browser,e,"replacement")) return false;
    const auto trial=frame();
    if (e.dirty || e.cursor || meshes.count()!=4 || trial.worldMeshes.size()!=3 ||
        trial.worldMeshes[0].mesh!=trial.worldMeshes[2].mesh || trial.worldMeshes[0].mesh==trial.worldMeshes[1].mesh ||
        trial.worldMeshes[0].mesh==before.worldMeshes[0].mesh || trial.worldMeshes[1].assetId!="replacement" ||
        !meshes.localBounds(e.doc.objects.front()) || !meshes.pickMesh(e.doc,{0,1,-5},{0,0,1},10)) return false;
    const auto texture=renderer.staticMeshData(trial.worldMeshes[1].mesh);
    if (!texture || texture->images.empty()) return false;
    meshes.showReplacement(false);
    const auto original=frame();
    if (original.worldMeshes.size()!=3 || original.worldMeshes[1].mesh!=before.worldMeshes[1].mesh ||
        meshes.applyReplacement(browser,e)) return false;
    meshes.cancelReplacement();
    meshes.refresh(browser,e);
    if (e.dirty || meshes.count()!=2 || renderer.staticMeshData(trial.worldMeshes[1].mesh)) return false;
    if (!meshes.previewReplacement(browser,e,"replacement")) return false;
    e.select("b");
    meshes.refresh(browser,e);
    if (meshes.replacement() || meshes.count()!=2 || !meshes.previewReplacement(browser,e,"replacement") ||
        browser.load("variants.json",root) || meshes.applyReplacement(browser,e) || e.dirty) return false;
    if (!e.selectMeshInstances("old") || !meshes.previewReplacement(browser,e,"replacement") ||
        !meshes.applyReplacement(browser,e) || meshes.count()!=2 || e.cursor!=1) return false;
    const auto committed=frame();
    if (committed.worldMeshes.size()!=3 || committed.worldMeshes[0].assetId!="replacement") return false;
    e.undo();
    const auto undone=frame();
    if (undone.worldMeshes.size()!=3 || undone.worldMeshes[0].assetId!="old" || e.dirty) return false;
    e.redo();
    const auto redone=frame();
    if (redone.worldMeshes.size()!=3 || redone.worldMeshes[1].assetId!="replacement" || meshes.count()!=2) return false;
    // A missing second variant must roll back a successfully staged first one.
    e.doc.objects[1].textureAssetId="absent";
    ++e.documentGeneration;
    meshes.refresh(browser,e);
    const auto count=meshes.count();
    return !meshes.previewReplacement(browser,e,"old") && !meshes.replacement() &&
        meshes.count()==count && renderer.meshResourceStats().registeredResources==count &&
        e.cursor==1 && e.status.find("absent")!=std::string::npos;
}

void writeSurface(const std::filesystem::path& root) {
    // Opaque 1x1 PNG. The editor loads the same catalog record as the game.
    constexpr unsigned char png[]{
        137,80,78,71,13,10,26,10,0,0,0,13,73,72,68,82,0,0,0,1,0,0,0,1,8,4,0,0,0,181,28,12,2,
        0,0,0,11,73,68,65,84,120,218,99,252,255,31,0,3,3,2,0,239,162,167,91,0,0,0,0,73,69,78,68,174,66,96,130};
    std::ofstream(root/"surface.png",std::ios::binary).write(reinterpret_cast<const char*>(png),sizeof(png));
}

bool surfaceOverrideContract(const std::filesystem::path& root) {
    writeSurface(root);
    if (!movementSwapContract(root)) { std::cerr<<"Replacement movement decision or persistence failed\n"; return false; }
    if (!swapResourcesContract(root)) { std::cerr<<"Replacement draw/cache/rollback failed\n"; return false; }
    std::ofstream(root/"surfaces.json")
        <<R"({"assets":[{"id":"model","kind":"mesh","cooked":"triangle.glb"},{"id":"paint","kind":"texture","cooked":"surface.png"},{"id":"stone","kind":"texture","cooked":"surface.png","tags":["surface-pbr"]}]})";
    AssetBrowser browser;
    if (browser.load("surfaces.json",root)) return false;
    EditorSession editor;
    editor.doc={world::kWorldMeshSchemaVersion,"surface",{
        {"box","Box",{2,3,4},world::WorldBox{{2,1,0.5F},true}},
        {"box2","Box 2",{},world::WorldBox{}},
        {"model","Model",{},world::WorldMeshInstance{"model"}}}};
    render::Renderer renderer;
    WorldMeshResources resources(renderer);
    editor.select("box");
    const auto originalRevision=editor.revision;
    std::filesystem::copy_file(root/"surface.png",root/"surface.normal.png");
    AssetPreview sample(renderer);
    if (!sample.open(browser,"model") || sample.surfaceSample() || sample.open(browser,"stone") ||
        sample.assetId()!="model" || sample.error().find(".orm.png")==std::string::npos) return false;
    if (resources.applyTexture(browser,editor,"stone",3)||editor.revision!=originalRevision||
        resources.error().find(".orm.png")==std::string::npos) return false;
    std::filesystem::copy_file(root/"surface.png",root/"surface.orm.png");
    if (!sample.open(browser,"stone") || !sample.surfaceSample() || !sample.error().empty() ||
        sample.bounds().halfExtents.x!=0.5F || renderer.meshResourceStats().registeredResources!=1) return false;
    const auto sampleFrame=sample.frame(720,480,{0,0,720,480});
    const auto source=sample.sourceMesh();
    if (!source || source->images.size()!=3 || source->materials.at(0).normalTextureIndex!=1 ||
        sampleFrame.worldMeshes.size()!=1 || !sampleFrame.materialTexturesEnabled ||
        source!=renderer.staticMeshData(sampleFrame.worldMeshes.front().mesh)) return false;
    sample.close();
    if (sample.surfaceSample() || sample.active() || renderer.meshResourceStats().registeredResources) return false;
    if (resources.previewTexture(browser,editor,"missing",3)||resources.textureTrial()||
        resources.previewTexture(browser,editor,"stone",-1)||resources.textureTrial()||
        !resources.previewTexture(browser,editor,"stone",3)||editor.cursor||editor.dirty) return false;
    auto submitted=frameFor(editor,{},Layout{800,600},false,-1,-1,&resources);
    if (submitted.worldMeshes.size()!=1||submitted.worldBoxes.size()!=1||
        !resources.surfaceInfo(*editor.object())||submitted.worldMeshes.front().assetId!="stone") return false;
    const auto stagedBox=submitted.worldMeshes.front().mesh;
    resources.showTexture(false);
    if (resources.commitTexture(browser,editor)||editor.cursor||resources.surfaceInfo(*editor.object())||
        !frameFor(editor,{},Layout{800,600},false,-1,-1,&resources).worldMeshes.empty()) return false;
    resources.showTexture(true);
    if (!resources.commitTexture(browser,editor)||resources.textureTrial()||editor.cursor!=1) return false;
    resources.refresh(browser,editor);
    auto preview=frameFor(editor,{},Layout{800,600},false,-1,-1,&resources);
    if (preview.worldMeshes.size()!=1||preview.worldMeshes.front().mesh!=stagedBox) return false;
    if (!resources.previewTexture(browser,editor,{},1)||
        !frameFor(editor,{},Layout{800,600},false,-1,-1,&resources).worldMeshes.empty()) return false;
    editor.select("box2");
    if (resources.commitTexture(browser,editor)||resources.textureTrial()||editor.cursor!=1) return false;
    editor.select("box");
    resources.refresh(browser,editor);
    const auto surface=resources.surfaceInfo(*editor.object());
    if (!surface || surface->materials!=1 || surface->normalMaps!=1 ||
        surface->roughnessMaps!=1 || surface->occlusionMaps!=1) return false;
    resources.surfacePreview()={render::RenderSurfaceProfile::Terrain,.65F,.1F,true};
    const auto wet=frameFor(editor,{},Layout{800,600},false,-1,-1,&resources);
    if (wet.worldMeshes.size()!=1 || wet.worldMeshes.front().surfaceWetness!=.65F ||
        wet.worldMeshes.front().surfaceSnow!=.1F ||
        wet.worldMeshes.front().surfaceProfile!=render::RenderSurfaceProfile::Terrain) return false;
    editor.select("box2");
    resources.refresh(browser,editor);
    if (resources.surfacePreview().enabled || resources.surfaceInfo(*editor.object())) return false;
    const auto layered=renderer.staticMeshData(preview.worldMeshes.front().mesh);
    if (!layered||layered->images.size()!=3||layered->materials.at(0).normalTextureIndex!=1||
        layered->images.at(2).uri!="surface.orm.png"||layered->primitives.at(0).texcoords.at(0).y!=3) return false;
    for (const auto* id:{"box","box2","model"}) {
        editor.select(id);
        if (!resources.applyTexture(browser,editor,"paint",2)) return false;
    }
    resources.refresh(browser,editor);
    auto frame=frameFor(editor,{},Layout{800,600},false,-1,-1,&resources);
    resources.append(editor,frame);
    if (!frame.worldBoxes.empty()||frame.worldMeshes.size()!=3||resources.count()!=2||
        frame.worldMeshes[0].mesh!=frame.worldMeshes[1].mesh||frame.worldMeshes[0].mesh==frame.worldMeshes[2].mesh||
        frame.worldMeshes[0].scale.x!=4||frame.worldMeshes[0].scale.y!=2||frame.worldMeshes[0].scale.z!=1||
        frame.worldMeshes[0].position.x!=2||!frame.materialTexturesEnabled) return false;
    resources.surfacePreview()={render::RenderSurfaceProfile::ThinFoliage,.5F,0,true};
    const auto unchanged=editor.revision;
    auto comparison=frameFor(editor,{},Layout{800,600},false,-1,-1,&resources);
    resources.append(editor,comparison);
    if (comparison.worldMeshes.size()!=3 || comparison.worldMeshes[0].surfaceWetness!=0 ||
        comparison.worldMeshes[1].surfaceWetness!=0 || comparison.worldMeshes[2].surfaceWetness!=.5F ||
        comparison.worldMeshes[2].surfaceProfile!=render::RenderSurfaceProfile::ThinFoliage ||
        editor.revision!=unchanged) return false;
    const auto old=frame.worldMeshes[2].mesh;
    const auto revision=editor.revision;
    if (!resources.previewTexture(browser,editor,"paint",4)||
        !resources.previewTexture(browser,editor,resources.textureTrial()->textureAssetId,5)||
        resources.count()!=3||resources.previewReplacement(browser,editor,"model")) return false;
    submitted={};
    resources.append(editor,submitted);
    if (submitted.worldMeshes.size()!=1||submitted.worldMeshes.front().mesh==old||
        editor.object()->textureTiling!=2||editor.revision!=revision) return false;
    resources.cancelTexture();
    resources.refresh(browser,editor);
    if (!resources.surfacePreview().enabled||resources.count()!=2||renderer.staticMeshData(submitted.worldMeshes.front().mesh)||
        !resources.previewTexture(browser,editor,"paint",6)||browser.load("surfaces.json",root)||
        resources.commitTexture(browser,editor)||resources.textureTrial()||editor.revision!=revision) return false;
    // A catalog reload replaces every handle. Use the refreshed source for the eviction check.
    frame={};
    resources.append(editor,frame);
    if (frame.worldMeshes.size()!=1) return false;
    const auto reloaded=frame.worldMeshes.front().mesh;
    if (resources.applyTexture(browser,editor,"model",2)||editor.revision!=revision||
        !resources.applyTexture(browser,editor,"paint",3)) return false;
    resources.refresh(browser,editor);
    frame={};
    resources.append(editor,frame);
    if (frame.worldMeshes.size()!=1||frame.worldMeshes.front().mesh==reloaded||renderer.staticMeshData(reloaded)) return false;
    const auto hit=resources.pickMesh(editor.doc,{0,1,-5},{0,0,1},10);
    if (!hit||hit->objectId!="model") return false;
    // Simulate reopening after the cooked texture becomes unavailable.
    std::filesystem::remove(root/"surface.png");
    if (browser.load("surfaces.json",root)) return false;
    resources.refresh(browser,editor);
    frame=frameFor(editor,{},Layout{800,600},false,-1,-1,&resources);
    resources.append(editor,frame);
    return !resources.error().empty()&&frame.worldBoxes.size()==2&&frame.worldMeshes.size()==1&&
           resources.count()==1&&renderer.meshResourceStats().registeredResources==1;
}
}
// Shared by the headless Studio interaction and asset contracts.
void writeStudioTriangleFixture(const std::filesystem::path& file) { fixture(file); }
void writeStudioWideFixture(const std::filesystem::path& file) { fixture(file,true); }
void writeStudioSurfaceFixture(const std::filesystem::path& root) { writeSurface(root); }

namespace {
bool meadowContract() {
    MeadowPalette palette{"base","mat",{"patchA","patchB"},{"tuftA","tuftB"},{"herbA","herbB"},8192};
    const auto plan=makeMeadow(palette,{1,1,1,17});
    const auto larger=makeMeadow(palette,{2,3,1,17});
    const auto open=makeMeadow(palette,{1,1,0,17});
    const auto dense=makeMeadow(palette,{1,1,2,17});
    if (open.parts.size()!=12||dense.parts.size()!=28||plan.parts.size()!=19||
        larger.parts.size()!=6*plan.parts.size()||makeMeadow(palette,{0,8,2,0}).parts.size()) return false;
    const auto mesh=[](const auto& o)->const auto& {return std::get<world::WorldMeshInstance>(o.data);};
    for (std::size_t i=0;i<plan.parts.size();++i) {
        const auto& a=plan.parts[i];const auto& b=larger.parts[i];
        if ((a.position-b.position).lengthSquared()||mesh(a).assetId!=mesh(b).assetId||
            (mesh(a).scale-mesh(b).scale).lengthSquared()||a.position.y!=0) return false;
    }
    if (mesh(open.parts[6]).scale.y<=mesh(open.parts[7]).scale.y||
        mesh(open.parts[7]).scale.y<=mesh(open.parts[8]).scale.y) return false;
    for (std::size_t i=0;i<=16;++i)
        if (mesh(dense.parts[i]).scale.x!=1||mesh(dense.parts[i]).scale.z!=1) return false;
    EditorSession e;
    const auto before=e.doc.objects.size();
    if (!e.applyMeadow(plan,{2,1,-4},90)||e.history.size()!=1||
        e.selectionOrder().size()!=plan.parts.size()||e.doc.schemaVersion!=2) return false;
    const auto anchor=e.doc.objects[before].id;
    const auto group=meadowSelection(*e.object());
    if (!group || group->anchor!=anchor || group->settings.seed!=17) return false;
    std::string json;
    if (world::serializeWorldJson(e.doc,json)||world::deserializeWorldJson(json,e.doc)) return false;
    if (!e.applyMeadow(larger,{},0,&plan)||e.doc.objects.size()!=before+larger.parts.size()||
        e.doc.objects[before].id!=anchor||e.doc.objects.back().position.y!=1) return false;
    if (!e.applyMeadow(open,{},0,&larger)||e.doc.objects.size()!=before+open.parts.size()) return false;
    e.undo();e.undo();e.undo();
    if (e.doc.objects.size()!=before||e.doc.schemaVersion!=1||e.dirty) return false;
    e.redo();
    auto limited=larger;
    limited.limit=before+plan.parts.size();
    if (e.applyMeadow(limited,{},0,&plan)||e.cursor!=1) return false;
    e.object()->position.y+=.25F;
    return !e.applyMeadow(larger,{},0,&plan)&&e.cursor==1&&e.object()->position.y==1.25F;
}
} // namespace


int assetBrowserTest() {
    if (!meadowContract()) { std::cerr<<"Meadow grid contract failed\n"; return 46; }
    namespace fs=std::filesystem;
    std::error_code ec;
    const auto root=fs::temp_directory_path(ec)/("novacore-asset-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (ec||!fs::create_directory(root,ec)) return 1;
    struct Cleanup { fs::path root; ~Cleanup(){std::error_code e; fs::remove_all(root,e);} } cleanup{root};
    if (!catalogNavigationContract(root)) { std::cerr<<"Asset folder/thumbnail contract failed\n"; return 43; }
    if (!largeAtlasContract(root)) { std::cerr<<"Large thumbnail atlas contract failed\n"; return 45; }
    if (!categoryContract(root)) { std::cerr<<"Asset category counts and filtering failed\n"; return 44; }
    if (!characterVisibilityContract(root)) {
        std::cerr<<"Character preview visibility contract failed\n";
        return 38;
    }
    writeStudioTriangleFixture(root/"triangle.glb");
    if (!surfaceOverrideContract(root)) {
        std::cerr<<"World surface override draw/cache/fallback contract failed\n";
        return 42;
    }
    {std::ofstream f(root/"catalog.json"); f<<R"({"manifest":{"name":"test","root":"."},"assets":[{"id":"test_mesh","kind":"mesh","cooked":"triangle.glb","tags":["Environment","Wall"]},{"id":"test_material","kind":"material","tags":["Wall"]},{"id":"missing","kind":"mesh","cooked":"missing.glb"},{"id":"escape","kind":"mesh","cooked":"../triangle.glb"}]})";}
    AssetBrowser browser;
    if (browser.load("catalog.json",root)||browser.records().size()!=4) return 2;
    if (browser.filter("ENVIRONMENT",assets::AssetKind::Mesh,"Wall").size()!=1||
        browser.filter("wall",{},"Wall").size()!=2||
        !browser.filter("wall",assets::AssetKind::Audio,{}).empty()) return 3;
    if (!browser.load("missing.json",root)||browser.records().size()!=4) return 4;
    assets::GltfMeshData mesh;
    PreviewBounds bounds;
    if (auto error=browser.loadStaticPreview("test_mesh",mesh,bounds)) { std::cerr<<*error<<'\n'; return 5; }
    if (mesh.vertexCount()!=3||mesh.indexCount()!=3||bounds.center.y!=1||bounds.halfExtents.x!=1) return 6;
    for (auto id:{"missing","escape","test_material","unknown"})
        if (!browser.loadStaticPreview(id,mesh,bounds)||mesh.vertexCount()!=3) return 7;
    EditorSession editor;
    render::Renderer renderer; // CPU mesh registration, no window/backend
    WorldMeshResources resources(renderer);
    if (!resources.arm(browser,editor,"test_mesh")||!editor.pendingMesh) return 8;
    render::RenderCamera3D camera; camera.position={0,4,-4}; camera.pitchDegrees=-45;
    const auto point=meshPlacementOnGrid(camera,1280,800,640,400,editor.pendingMesh->originHeight);
    if (!point||point->x!=0||point->z!=0||point->y!=0) return 9;
    // A drag preview shares the registered asset and never commits an edit.
    const auto beforeCount=editor.doc.objects.size();
    render::RenderFrameInfo ghost;
    if (!resources.appendPlacementPreview(editor,*point,ghost)||ghost.worldMeshes.size()!=1||
        resources.count()!=1||editor.doc.objects.size()!=beforeCount||editor.dirty||
        editor.cursor!=0||editor.doc.schemaVersion!=world::kWorldSchemaVersion) return 22;
    MeshPlacementGesture gesture;
    using Drop=MeshPlacementGesture::Result;
    if (gesture.advance(false,true,false)!=Drop::Idle) return 23;
    gesture.begin(true);
    if (gesture.advance(true,false,false)!=Drop::Hold||!gesture.previewAllowed()||
        gesture.advance(true,true,false)!=Drop::Hold||gesture.advance(false,true,false)!=Drop::Place||
        gesture.active()||gesture.advance(false,true,false)!=Drop::Idle) return 24;
    gesture.begin(true);
    if (gesture.advance(false,false,false)!=Drop::Cancel) return 25;
    gesture.begin(true);
    if (gesture.advance(true,true,true)!=Drop::Hold||gesture.previewAllowed()||
        gesture.advance(false,true,false)!=Drop::Cancel) return 26;
    gesture.begin(false);
    if (gesture.previewAllowed()||gesture.advance(true,true,false)!=Drop::Hold||
        gesture.advance(false,true,false)!=Drop::Cancel) return 27;
    if (!editor.addMesh("test_mesh",*point)||editor.doc.schemaVersion!=world::kWorldMeshSchemaVersion) return 10;
    if (editor.cursor!=1||editor.doc.objects.size()!=beforeCount+1||editor.pendingMesh) return 28;
    editor.setValue(4,45); editor.setValue(6,2);
    editor.duplicateObject();
    resources.refresh(browser,editor);
    render::RenderFrameInfo frame;
    resources.append(editor,frame);
    if (frame.worldMeshes.size()!=2||resources.count()!=1||renderer.meshResourceStats().registeredResources!=1||
        frame.worldMeshes[0].mesh!=frame.worldMeshes[1].mesh||frame.worldMeshes[0].yawDegrees!=45||frame.worldMeshes[1].scale.x!=2) return 11;
    // The imported local bounds start at Y=0, with X [-1,1]. Check their
    // first edge after 2x X scale, 45-degree yaw and instance translation.
    const auto& instance=*editor.object();
    const auto extent=std::sqrt(2.0F);
    if (frame.worldLines.size()!=12||!frame.materialTexturesEnabled||
        frame.worldMeshes[0].color!=frame.worldMeshes[1].color||
        math::length(frame.worldLines[0].start-instance.position-math::Vec3{-extent,0,extent})>1.e-4F||
        math::length(frame.worldLines[0].end-instance.position-math::Vec3{extent,0,-extent})>1.e-4F) return 41;
    const auto selectedInstance=editor.selected;
    editor.select({});
    render::RenderFrameInfo unselected;
    resources.append(editor,unselected);
    editor.select(selectedInstance);
    if (!unselected.worldLines.empty()||unselected.worldMeshes.size()!=frame.worldMeshes.size()||
        unselected.worldMeshes[1].color!=frame.worldMeshes[1].color) return 42;
    // Query the actual imported triangle. Bounds alone would incorrectly
    // select the empty top-right corner. Non-unit ray and non-uniform TRS
    // must preserve distances in metres.
    world::WorldObject triangle{"triangle","Triangle",{0,0,0},world::WorldMeshInstance{"test_mesh"}};
    const auto straight=meshRayDistance(triangle,mesh,bounds,{0,1,-5},{0,0,2},10);
    if (!straight||std::abs(*straight-5)>1.e-6||
        meshRayDistance(triangle,mesh,bounds,{0.9F,1.9F,-5},{0,0,1},10)||
        meshRayDistance(triangle,mesh,bounds,{0,1,-5},{0,0,1},4.9)) return 16;
    triangle.position={5,1,2};
    auto& transform=std::get<world::WorldMeshInstance>(triangle.data);
    transform.rotationDegrees={90,90,90}; transform.scale={2,3,0.5F};
    const auto rotated=meshRayDistance(triangle,mesh,bounds,{5,6,5},{0,-2,0},10);
    if (!rotated||std::abs(*rotated-5)>1.e-5) return 17;

    // The viewport uses the nearest actual mesh/box hit, including a stable
    // tie-break for coincident instances. Cached resources are shared.
    world::WorldDocument selection{world::kWorldMeshSchemaVersion,"selection",{
        {"z-near","Near",{0,0,0},world::WorldMeshInstance{"test_mesh"}},
        {"a-near","Near",{0,0,0},world::WorldMeshInstance{"test_mesh"}},
        {"far","Far",{0,0,2},world::WorldMeshInstance{"test_mesh"}},
        {"missing","Missing",{0,0,-1},world::WorldMeshInstance{"unresolved"}}}};
    render::RenderCamera3D pickCamera;
    pickCamera.enabled=true; pickCamera.position={0,1,-5};
    auto selected=pick(selection,pickCamera,1280,800,640,400,&resources);
    if (!selected||selected->objectId!="a-near") return 18;
    selection.objects.push_back({"wall","Wall",{0,1,-2},world::WorldBox{}});
    selected=pick(selection,pickCamera,1280,800,640,400,&resources);
    if (!selected||selected->objectId!="wall") return 19;
    // Real imported triangle rotated onto a raised horizontal surface.
    // A nonuniform scale must preserve the world-space hit and unit normal.
    world::WorldObject platform{"platform","Platform",{0,3,0},world::WorldMeshInstance{"test_mesh",{90,0,0},{2,3,0.5F}}};
    const auto surfaceHit=meshRayHit(platform,mesh,bounds,{0,8,2},{0,-2,0},10);
    if (!surfaceHit||std::abs(surfaceHit->distance-5)>1.e-5||
        std::abs(surfaceHit->normal.y-1)>1.e-5) return 29;
    EditorSession placement;
    placement.doc={world::kWorldMeshSchemaVersion,"placement",{
        {"floor","Floor",{0,0,2},world::WorldBox{{5,0.5F,5},true}},platform}};
    placement.pendingMesh=PendingMesh{"test_mesh",0.75F};
    placement.placement.surface=true;
    placement.placement.yawDegrees=30;
    render::RenderCamera3D above;
    above.position={0,8,2}; above.pitchDegrees=-90;
    auto surfacePoint=meshPlacementPosition(placement,&resources,above,1280,800,640,400);
    if (!surfacePoint||std::abs(surfacePoint->y-3.75F)>1.e-4||
        std::abs(surfacePoint->z-2)>1.e-4) return 30;
    placement.doc.objects.pop_back();
    surfacePoint=meshPlacementPosition(placement,&resources,above,1280,800,640,400);
    if (!surfacePoint||std::abs(surfacePoint->y-1.25F)>1.e-4) return 31;
    // The nearest wall occludes a floor: do not place through it.
    placement.doc.objects.push_back({"wall","Wall",{0,3,0},world::WorldBox{{5,3,0.1F},true}});
    render::RenderCamera3D oblique;
    oblique.position={0,5,-4}; oblique.pitchDegrees=-45;
    if (meshPlacementPosition(placement,&resources,oblique,1280,800,640,400)) return 32;
    placement.doc.objects.pop_back();
    placement.placement.surface=false;
    placement.placement.gridStep=1;
    above.position.x=0.6F;
    const auto gridPoint=meshPlacementPosition(placement,&resources,above,1280,800,640,400);
    if (!gridPoint||gridPoint->x!=1||gridPoint->y!=0.75F) return 33;
    render::RenderFrameInfo rotatedGhost;
    if (!resources.appendPlacementPreview(placement,*gridPoint,rotatedGhost)||
        rotatedGhost.worldMeshes.size()!=1||rotatedGhost.worldMeshes[0].yawDegrees!=30||
        placement.cursor!=0||placement.dirty) return 34;
    if (!placement.addMesh("test_mesh",*gridPoint,placement.placement.rotation())||
        placement.cursor!=1||std::get<world::WorldMeshInstance>(placement.object()->data).rotationDegrees.y!=30)
        return 35;
    placement.undo();
    if (placement.doc.objects.size()!=1||placement.dirty) return 36;
    placement.redo();
    if (std::get<world::WorldMeshInstance>(placement.object()->data).rotationDegrees.y!=30) return 37;
    const auto handle=frame.worldMeshes[0].mesh;
    const auto snapshot=renderer.staticMeshData(handle);
    if (!snapshot||snapshot->vertexCount()!=3) return 20;
    std::string json;
    if (world::serializeWorldJson(editor.doc,json)) return 12;
    world::WorldDocument reopened;
    if (world::deserializeWorldJson(json,reopened)||reopened.schemaVersion!=2) return 13;
    editor.undo(); editor.undo(); editor.undo(); editor.undo();
    if (editor.doc.schemaVersion!=1||editor.dirty) return 14;
    resources.refresh(browser,editor);
    if (resources.count()!=0||renderer.meshResourceStats().registeredResources!=0) return 15;
    if (renderer.staticMeshData(handle)||snapshot->vertexCount()!=3) return 21;
    std::cout<<"Asset browser: manifest search, actual GLB import, bounds, missing/traversal rejection passed\n";
    return 0;
}
} // namespace novacore::editor
