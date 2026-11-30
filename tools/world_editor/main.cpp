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
    if (argc==2 && std::string_view(argv[1])=="--vulkan-smoke") {
        EditorSession editor; return run(editor,bindings,true);
    }
    if (argc==2 && std::string_view(argv[1])=="--help") {
        std::cout<<"novacore_world_editor [--map FILE] [--save-as FILE] [--game EXE] [--keymap FILE]\n"
            <<"SDL3/Vulkan required. Hold Space or RMB in viewport to fly; release to edit. F1 shows shortcuts.\n"
            <<"--save-as explicitly authorizes replacing that file on Save. --self-test is CPU-only.\n"
            <<"Play Map needs --game and the project root as the current working directory.\n"
            <<"--vulkan-smoke requires real Vulkan submission and exits after three rendered frames.\n";
        return 0;
    }
    EditorSession editor;
    std::filesystem::path map,keymap;
    for (int i=1;i<argc;++i) {
        const std::string_view arg=argv[i];
        if ((arg=="--map" || arg=="--save-as" || arg=="--game" || arg=="--keymap") && i+1<argc) {
            if (arg=="--map") map=argv[++i];
            else if (arg=="--game") editor.game=argv[++i];
            else if (arg=="--keymap") keymap=argv[++i];
            else editor.output=argv[++i];
        } else { std::cerr<<"Unknown or incomplete argument: "<<arg<<'\n'; return 2; }
    }
    if (!keymap.empty()) if (auto error=bindings.load(keymap)) {
        std::cerr<<*error<<'\n'; return 4;
    }
    if (!map.empty() && !editor.load(map)) { std::cerr<<editor.status<<'\n'; return 3; }
    return run(editor,bindings);
}
