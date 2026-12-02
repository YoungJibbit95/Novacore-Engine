#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorKeymap.hpp"
#include <filesystem>
#include <iostream>
#include <string_view>

using novacore::editor::EditorSession;
using novacore::editor::run;
using novacore::editor::selfTest;

int main(int argc,char** argv) {
    novacore::editor::EditorKeymap bindings;
    if (argc==2 && std::string_view(argv[1])=="--self-test") return selfTest();
    if (argc==2 && std::string_view(argv[1])=="--input-test") return novacore::editor::inputTest();
    if (argc==2 && std::string_view(argv[1])=="--asset-test") return novacore::editor::assetBrowserTest();
    if (argc==2 && std::string_view(argv[1])=="--studio-smoke") {
        EditorSession editor; return run(editor,bindings,true,{.enabled=true});
    }
#if NOVACORE_EDITOR_IMGUI
    if (argc==2 && std::string_view(argv[1])=="--studio-ui-test") return novacore::editor::studioUiTest();
#endif
    if (argc==2 && std::string_view(argv[1])=="--vulkan-smoke") {
        EditorSession editor; return run(editor,bindings,true);
    }
    if (argc==2 && std::string_view(argv[1])=="--help") {
        std::cout<<"novacore_world_editor [--map FILE] [--save-as FILE] [--game EXE] [--keymap FILE] [--studio-ui] [--studio-layout FILE] [--asset-manifest FILE] [--project-root DIR] [--workspace world|character|animation|diagnostics] [--engine-revision SHA] [--game-revision SHA] [--build-configuration NAME]\n"
            <<"SDL3/Vulkan required. Hold Space or RMB in viewport to fly; release to edit. F1 shows shortcuts.\n"
            <<"--save-as explicitly authorizes replacing that file on Save. --self-test is CPU-only.\n"
            <<"Play Map needs --game and the project root as the current working directory.\n"
            <<"--vulkan-smoke requires real Vulkan submission and exits after three rendered frames.\n"
            <<"--studio-ui opts into the built-in docked candidate (if compiled); --studio-layout explicitly saves/loads a personal .ini.\n";
        return 0;
    }
    EditorSession editor;
    std::filesystem::path map,keymap;
    novacore::editor::StudioOptions studio;
    for (int i=1;i<argc;++i) {
        const std::string_view arg=argv[i];
        if (arg=="--studio-ui") { studio.enabled=true; continue; }
        if (arg=="--studio-probe") { studio.probe=true; continue; }
        if ((arg=="--map" || arg=="--save-as" || arg=="--game" || arg=="--keymap" || arg=="--studio-layout" || arg=="--asset-manifest" || arg=="--project-root" || arg=="--workspace" || arg=="--engine-revision" || arg=="--game-revision" || arg=="--build-configuration") && i+1<argc) {
            if (arg=="--map") map=argv[++i];
            else if (arg=="--game") editor.game=argv[++i];
            else if (arg=="--keymap") keymap=argv[++i];
            else if (arg=="--studio-layout") studio.layoutFile=argv[++i];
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
    if ((!studio.layoutFile.empty()||studio.probe||!studio.assetManifest.empty()||studio.workspace!=novacore::editor::Workspace::World)&&!studio.enabled) { std::cerr<<"--studio-layout/--studio-probe require --studio-ui\n"; return 2; }
    if (!keymap.empty()) if (auto error=bindings.load(keymap)) {
        std::cerr<<*error<<'\n'; return 4;
    }
    if (!map.empty() && !editor.load(map)) { std::cerr<<editor.status<<'\n'; return 3; }
    return run(editor,bindings,false,studio);
}
