#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorKeymap.hpp"
#include "viewport/EditorCamera.hpp"
#include <filesystem>
#include <iostream>
#include <string_view>
#include <system_error>

using novacore::editor::EditorSession;
using novacore::editor::run;
using novacore::editor::selfTest;

int main(int argc,char** argv) {
    novacore::editor::EditorKeymap bindings;
    if (argc==2 && std::string_view(argv[1])=="--self-test") return selfTest();
    if (argc==2 && std::string_view(argv[1])=="--input-test") return novacore::editor::inputTest();
    if (argc==2 && std::string_view(argv[1])=="--asset-test") return novacore::editor::assetBrowserTest();
#if NOVACORE_EDITOR_IMGUI
    if (argc==2 && std::string_view(argv[1])=="--studio-ui-test") return novacore::editor::studioUiTest();
    if (argc==6 && std::string_view(argv[1])=="--pose-test")
        return novacore::editor::characterPoseTest(argv[2],argv[3],argv[4],argv[5]);
#endif
    if (argc==2 && std::string_view(argv[1])=="--vulkan-smoke") {
        EditorSession editor; return run(editor,bindings,true);
    }
    if (argc==2 && std::string_view(argv[1])=="--help") {
        std::cout<<"novacore_world_editor [--map FILE] [--save-as FILE] [--game EXE] [--keymap FILE] [--studio-ui] [--studio-smoke] [--studio-layout FILE] [--asset-manifest FILE] [--first-person-manifest FILE] [--project-root DIR] [--workspace world|character|animation|diagnostics|content] [--engine-revision SHA] [--game-revision SHA] [--build-configuration NAME]\n"
            <<"SDL3/Vulkan required. Hold Space or RMB in viewport to fly; release to edit. F1 shows shortcuts.\n"
            <<"--save-as explicitly authorizes replacing that file on Save. --self-test is CPU-only.\n"
            <<"Play Map starts --game in --project-root. Relative map, manifest and game paths use that root.\n"
            <<"--vulkan-smoke requires real Vulkan submission and exits after three rendered frames.\n"
            <<"--studio-smoke checks World meshes, Content search or an Animation rig. Relative map, manifest and game paths use --project-root.\n"
            <<"--studio-ui opts into the built-in docked candidate (if compiled); --studio-layout explicitly saves/loads a personal .ini.\n"
            <<"--studio-view X Y Z YAW PITCH FOV sets the initial World camera in Studio. Angles in degrees, pitch -89..89, vertical FOV 1..179.\n";
        return 0;
    }
    EditorSession editor;
    std::filesystem::path map,keymap;
    novacore::editor::StudioOptions studio;
    bool studioSmoke=false;
    for (int i=1;i<argc;++i) {
        const std::string_view arg=argv[i];
        if (arg=="--studio-ui") { studio.enabled=true; continue; }
        if (arg=="--studio-smoke") { studioSmoke=true; studio.enabled=true; continue; }
        if (arg=="--studio-probe") { studio.probe=true; continue; }
        if (arg=="--studio-view") {
            if (studio.initialView||argc-i<=6) {
                std::cerr<<"Expected one --studio-view X Y Z YAW PITCH FOV\n"; return 2;
            }
            studio.initialView=novacore::editor::parseStudioView({argv+i+1,6});
            if (!studio.initialView) { std::cerr<<"Invalid --studio-view values. See --help.\n"; return 2; }
            i+=6;
            continue;
        }
        if ((arg=="--map" || arg=="--save-as" || arg=="--game" || arg=="--keymap" || arg=="--studio-layout" || arg=="--first-person-manifest" || arg=="--asset-manifest" || arg=="--project-root" || arg=="--workspace" || arg=="--engine-revision" || arg=="--game-revision" || arg=="--build-configuration") && i+1<argc) {
            if (arg=="--map") map=argv[++i];
            else if (arg=="--game") editor.game=argv[++i];
            else if (arg=="--keymap") keymap=argv[++i];
            else if (arg=="--studio-layout") studio.layoutFile=argv[++i];
            else if (arg=="--first-person-manifest") studio.firstPersonManifest=argv[++i];
            else if (arg=="--asset-manifest") studio.assetManifest=argv[++i];
            else if (arg=="--project-root") studio.projectRoot=argv[++i];
            else if (arg=="--workspace") {
                const auto workspace=novacore::editor::parseWorkspace(argv[++i]);
                if (!workspace) { std::cerr<<"Unsupported Studio workspace\n"; return 2; }
                studio.workspace=*workspace;
            }
            else if (arg=="--engine-revision") studio.engineRevision=argv[++i];
            else if (arg=="--game-revision") studio.gameRevision=argv[++i];
            else if (arg=="--build-configuration") studio.buildConfiguration=argv[++i];
            else editor.output=argv[++i];
        } else { std::cerr<<"Unknown or incomplete argument: "<<arg<<'\n'; return 2; }
    }
    if ((!studio.layoutFile.empty()||studio.probe||!studio.firstPersonManifest.empty()||!studio.assetManifest.empty()||studio.workspace!=novacore::editor::Workspace::World)&&!studio.enabled) { std::cerr<<"--studio-layout/--studio-probe require --studio-ui\n"; return 2; }
    if (studio.initialView&&(!studio.enabled||studio.workspace!=novacore::editor::Workspace::World)) {
        std::cerr<<"--studio-view requires Studio in the World workspace\n"; return 2;
    }
    if (!keymap.empty()) if (auto error=bindings.load(keymap)) {
        std::cerr<<*error<<'\n'; return 4;
    }
    if (studio.enabled) {
        // Preserve caller-relative personal files before establishing the working
        // directory inherited by the Play Map child and its asset loaders.
        std::error_code error;
        for (auto* path:{&editor.output,&studio.layoutFile}) {
            if (!path->empty()&&path->is_relative()) {
                *path=std::filesystem::absolute(*path,error);
                if (error) { std::cerr<<error.message()<<'\n'; return 3; }
            }
        }
        std::filesystem::current_path(studio.projectRoot,error);
        if (error) { std::cerr<<"Cannot open Studio project root: "<<studio.projectRoot<<": "<<error.message()<<'\n'; return 3; }
        studio.projectRoot=".";
    }
    if (studioSmoke) {
        // Unattended checks must never overwrite a developer's docking layout.
        studio.layoutFile.clear();
        if (studio.workspace==novacore::editor::Workspace::Content ||
            studio.workspace==novacore::editor::Workspace::Animation) {
            if (studio.assetManifest.empty()) {
                std::cerr<<"Content and Animation smoke require --asset-manifest\n"; return 2;
            }
            studio.probe=true;
        } else if (studio.workspace!=novacore::editor::Workspace::World) {
            std::cerr<<"--studio-smoke requires the World, Content or Animation workspace\n"; return 2;
        }
        if (!editor.game.empty()) {
            std::error_code error;
            if (!std::filesystem::is_regular_file(editor.game,error)) {
                std::cerr<<"Studio smoke game executable unavailable: "<<editor.game<<'\n'; return 3;
            }
        }
    }
    if (!map.empty() && !editor.load(map)) { std::cerr<<editor.status<<'\n'; return 3; }
    if (editor.projectMapSource&&editor.output.empty()) editor.output=editor.source;
    return run(editor,bindings,studioSmoke,studio);
}
