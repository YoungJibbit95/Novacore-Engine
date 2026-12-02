#include "ui/studio/StudioTheme.hpp"
#include "imgui.h"
#include <cstdlib>
#include <filesystem>

namespace novacore::editor {

void loadStudioFont(ImFontAtlas& atlas) {
    ImFontConfig config;
    config.SizePixels=16;
    std::filesystem::path font;
#ifdef _WIN32
    if (const char* windows=std::getenv("SystemRoot")) font=std::filesystem::path(windows)/"Fonts"/"segoeui.ttf";
#elif defined(__APPLE__)
    font="/System/Library/Fonts/Supplemental/Arial.ttf";
#else
    font="/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
#endif
    std::error_code ec;
    if (!font.empty()&&std::filesystem::is_regular_file(font,ec)) {
        const auto utf8=font.u8string();
        if (atlas.AddFontFromFileTTF(reinterpret_cast<const char*>(utf8.c_str()),config.SizePixels,&config)) return;
    }
    atlas.AddFontDefault(&config);
}

void applyStudioTheme() {
    ImGui::StyleColorsDark();
    auto& s=ImGui::GetStyle();
    s.WindowPadding={10,8}; s.FramePadding={8,4}; s.ItemSpacing={7,5};
    s.ItemInnerSpacing={5,4}; s.IndentSpacing=16; s.ScrollbarSize=12;
    s.WindowRounding=3; s.ChildRounding=2; s.FrameRounding=3;
    s.PopupRounding=4; s.GrabRounding=2; s.TabRounding=3;
    s.WindowBorderSize=1; s.ChildBorderSize=1; s.FrameBorderSize=1;
    s.TabBorderSize=1; s.DockingSeparatorSize=3;
    auto& c=s.Colors;
    const ImVec4 bg{0.100F,0.101F,0.133F,1}, panel{0.079F,0.080F,0.108F,1};
    const ImVec4 raised{0.133F,0.136F,0.174F,1}, hover{0.218F,0.213F,0.280F,1};
    const ImVec4 active{0.306F,0.185F,0.453F,1}, accent{0.710F,0.510F,0.960F,1};
    c[ImGuiCol_Text]={0.905F,0.920F,0.95F,1};
    c[ImGuiCol_TextDisabled]={0.66F,0.66F,0.73F,1};
    c[ImGuiCol_WindowBg]=bg; c[ImGuiCol_ChildBg]=bg; c[ImGuiCol_PopupBg]=panel;
    c[ImGuiCol_Border]={0.244F,0.239F,0.310F,1};
    c[ImGuiCol_FrameBg]=raised; c[ImGuiCol_FrameBgHovered]=hover;
    c[ImGuiCol_FrameBgActive]=active; c[ImGuiCol_TitleBg]=panel;
    c[ImGuiCol_TitleBgActive]=raised; c[ImGuiCol_MenuBarBg]=panel;
    c[ImGuiCol_Button]=raised; c[ImGuiCol_ButtonHovered]=hover; c[ImGuiCol_ButtonActive]=active;
    c[ImGuiCol_Header]=active; c[ImGuiCol_HeaderHovered]=hover; c[ImGuiCol_HeaderActive]=active;
    c[ImGuiCol_CheckMark]=accent; c[ImGuiCol_SliderGrab]=accent; c[ImGuiCol_SliderGrabActive]=active;
    c[ImGuiCol_Separator]=c[ImGuiCol_Border]; c[ImGuiCol_SeparatorHovered]=accent;
    c[ImGuiCol_Tab]=panel; c[ImGuiCol_TabHovered]=hover;
    c[ImGuiCol_TabSelected]=active; c[ImGuiCol_TabSelectedOverline]=accent;
    c[ImGuiCol_TabDimmed]=panel; c[ImGuiCol_TabDimmedSelected]={0.184F,0.152F,0.242F,1};
    c[ImGuiCol_TabDimmedSelectedOverline]={0.39F,0.30F,0.51F,1};
    c[ImGuiCol_NavCursor]=accent;
    c[ImGuiCol_DockingPreview]={accent.x,accent.y,accent.z,0.7F};
    c[ImGuiCol_DockingEmptyBg]=bg;
    c[ImGuiCol_TextSelectedBg]={active.x,active.y,active.z,0.85F};
}

} // namespace novacore::editor
