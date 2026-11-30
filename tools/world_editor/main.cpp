#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include <filesystem>
#include <iostream>
#include <string_view>

using novacore::editor::EditorSession;
using novacore::editor::run;
using novacore::editor::selfTest;

int main(int argc,char** argv) {
    if (argc==2 && std::string_view(argv[1])=="--self-test") return selfTest();
    if (argc==2 && std::string_view(argv[1])=="--vulkan-smoke") {
        EditorSession editor; return run(editor,true);
    }
    if (argc==2 && std::string_view(argv[1])=="--help") {
        std::cout<<"novacore_world_editor [--map FILE] [--save-as FILE] [--game EXE]\n"
            <<"SDL3/Vulkan required. RMB look/fly, LMB select/drag axis tip, click numeric value to edit.\n"
            <<"--save-as explicitly authorizes replacing that file on Save. --self-test is CPU-only.\n"
            <<"Play Map needs --game and the Nemisis checkout as the current working directory.\n"
            <<"--vulkan-smoke requires real Vulkan submission and exits after three rendered frames.\n";
        return 0;
    }
    EditorSession editor;
    std::filesystem::path map;
    for (int i=1;i<argc;++i) {
        const std::string_view arg=argv[i];
        if ((arg=="--map" || arg=="--save-as" || arg=="--game") && i+1<argc) {
            if (arg=="--map") map=argv[++i];
            else if (arg=="--game") editor.game=argv[++i];
            else editor.output=argv[++i];
        } else { std::cerr<<"Unknown or incomplete argument: "<<arg<<'\n'; return 2; }
    }
    if (!map.empty() && !editor.load(map)) { std::cerr<<editor.status<<'\n'; return 3; }
    return run(editor);
}
