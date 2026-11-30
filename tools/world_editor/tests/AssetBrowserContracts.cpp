#include "app/EditorApplication.hpp"
#include "assets/AssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "viewport/MeshPlacement.hpp"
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
void fixture(const std::filesystem::path& path) {
    std::string json=R"({"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0]}],"nodes":[{"mesh":0}],"meshes":[{"primitives":[{"attributes":{"POSITION":0},"indices":1}]}],"buffers":[{"byteLength":44}],"bufferViews":[{"buffer":0,"byteOffset":0,"byteLength":36,"target":34962},{"buffer":0,"byteOffset":36,"byteLength":6,"target":34963}],"accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3","min":[-1,0,0],"max":[1,2,0]},{"bufferView":1,"componentType":5123,"count":3,"type":"SCALAR"}]})";
    while (json.size()%4) json+=' ';
    std::vector<std::uint8_t> b;
    append32(b,0x46546C67); append32(b,2); append32(b,static_cast<std::uint32_t>(12+8+json.size()+8+44));
    append32(b,static_cast<std::uint32_t>(json.size())); append32(b,0x4E4F534A);
    b.insert(b.end(),json.begin(),json.end()); append32(b,44); append32(b,0x004E4942);
    for (float v:std::array<float,9>{-1,0,0,1,0,0,0,2,0}) append32(b,std::bit_cast<std::uint32_t>(v));
    b.insert(b.end(),{0,0,1,0,2,0,0,0});
    std::ofstream f(path,std::ios::binary); f.write(reinterpret_cast<const char*>(b.data()),static_cast<std::streamsize>(b.size()));
}
}
int assetBrowserTest() {
    namespace fs=std::filesystem;
    std::error_code ec;
    const auto root=fs::temp_directory_path(ec)/("novacore-asset-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (ec||!fs::create_directory(root,ec)) return 1;
    struct Cleanup { fs::path root; ~Cleanup(){std::error_code e; fs::remove_all(root,e);} } cleanup{root};
    fixture(root/"triangle.glb");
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
    if (!editor.addMesh("test_mesh",*point)||editor.doc.schemaVersion!=world::kWorldMeshSchemaVersion) return 10;
    editor.setValue(4,45); editor.setValue(6,2);
    editor.duplicateObject();
    resources.refresh(browser,editor);
    render::RenderFrameInfo frame;
    resources.append(editor,frame);
    if (frame.worldMeshes.size()!=2||resources.count()!=1||renderer.meshResourceStats().registeredResources!=1||
        frame.worldMeshes[0].mesh!=frame.worldMeshes[1].mesh||frame.worldMeshes[0].yawDegrees!=45||frame.worldMeshes[1].scale.x!=2) return 11;
    std::string json;
    if (world::serializeWorldJson(editor.doc,json)) return 12;
    world::WorldDocument reopened;
    if (world::deserializeWorldJson(json,reopened)||reopened.schemaVersion!=2) return 13;
    editor.undo(); editor.undo(); editor.undo(); editor.undo();
    if (editor.doc.schemaVersion!=1||editor.dirty) return 14;
    resources.refresh(browser,editor);
    if (resources.count()!=0||renderer.meshResourceStats().registeredResources!=0) return 15;
    std::cout<<"Asset browser: manifest search, actual GLB import, bounds, missing/traversal rejection passed\n";
    return 0;
}
} // namespace novacore::editor
