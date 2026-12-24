#include "ui/studio/StudioTheme.hpp"
#include <SDL3/SDL_filesystem.h>
#include <filesystem>
#include <fstream>
#include <vector>
#include <cstring>
#include <cstdio>

namespace novacore::editor {
namespace {
ImFont* bundledFont(ImFontAtlas& atlas, const char* file, const char* label, int size, unsigned checksum) {
    const auto* base=SDL_GetBasePath();
    if (!base) return nullptr;
    // UTF-8 executable directory, independent of the project and working directory.
    const std::filesystem::path path{std::u8string_view(reinterpret_cast<const char8_t*>(base))};
    std::ifstream input(path/"studio-fonts"/file,std::ios::binary|std::ios::ate);
    if (!input || input.tellg()!=size) return nullptr;
    std::vector<char> bytes(static_cast<std::size_t>(size));
    input.seekg(0);
    if (!input.read(bytes.data(),size) || std::memcmp(bytes.data(),"\0\1\0\0",4)!=0) return nullptr;
    // Reject damaged bundles before passing bytes to the TrueType parser.
    unsigned hash=2166136261U;
    for (unsigned char byte:bytes) hash=(hash^byte)*16777619U;
    if (hash!=checksum) return nullptr;
    ImFontConfig cfg;
    cfg.FontDataOwnedByAtlas=false; // ImGui 1.91 copies caller-owned data into the atlas.
    cfg.OversampleH=2;
    cfg.RasterizerMultiply=1.18F;
    std::snprintf(cfg.Name,sizeof(cfg.Name),"%s",label);
    return atlas.AddFontFromMemoryTTF(bytes.data(),size,16.F,&cfg);
}
}

void loadStudioFont(ImFontAtlas& atlas) {
    if (!bundledFont(atlas,"Manrope.ttf","Manrope",164700,0x282548a0U)) {
        ImFontConfig cfg;
        cfg.SizePixels=16;
        atlas.AddFontDefault(&cfg);
    }
    bundledFont(atlas,"Sora.ttf","Sora",111400,0x1ca3883aU);
}

ImFont* studioHeading() {
    const auto& fonts=ImGui::GetIO().Fonts->Fonts;
    return fonts.Size>1?fonts[1]:fonts[0];
}

ImVec4 workspaceAccent(Workspace workspace) {
    switch (workspace) {
    case Workspace::World: return {0.35F,0.87F,0.90F,1};
    case Workspace::Character: return {1,0.69F,0.45F,1};
    case Workspace::Animation: return {0.79F,0.65F,1,1};
    case Workspace::Diagnostics: return {0.48F,0.89F,0.67F,1};
    case Workspace::Content: return {0.50F,0.73F,1,1};
    }
    return {1,1,1,1};
}

void studioRibbon(Workspace workspace,float strength) {
    auto* draw=ImGui::GetWindowDrawList();
    const auto p=ImGui::GetWindowPos(),size=ImGui::GetWindowSize();
    auto accent=workspaceAccent(workspace);
    accent.w=0.15F*strength;
    const auto a=ImGui::GetColorU32(accent);
    const auto b=ImGui::GetColorU32(ImVec4{0.51F,0.41F,1,0.08F*strength});
    const auto end=ImVec2{p.x+size.x,p.y+size.y};
    draw->AddRectFilledMultiColor(p,end,a,b,0,b);
    draw->AddRectFilledMultiColor({p.x,end.y-1},end,a,0,b,a);
}

// Feathered falloff in draw geometry. No framebuffer reads or new render passes.
void studioHalo(ImDrawList& draw,ImVec2 min,ImVec2 max,ImU32 color,float rounding) {
    for (int i=3;i>0;--i) {
        const float d=static_cast<float>(i);
        const auto alpha=((color>>IM_COL32_A_SHIFT)*(4-i))/34U;
        draw.AddRect({min.x-d,min.y-d},{max.x+d,max.y+d},
            (color&~IM_COL32_A_MASK)|(alpha<<IM_COL32_A_SHIFT),rounding+d,0,1.5F);
    }
}

void applyStudioTheme() {
    ImGui::StyleColorsDark();
    auto& s=ImGui::GetStyle();
    s.WindowPadding={10,8}; s.FramePadding={8,4}; s.ItemSpacing={7,5};
    s.ItemInnerSpacing={5,4}; s.IndentSpacing=16; s.ScrollbarSize=12;
    s.WindowRounding=10; s.ChildRounding=9; s.FrameRounding=6;
    s.PopupRounding=10; s.GrabRounding=6; s.TabRounding=7; s.ScrollbarRounding=7;
    s.WindowBorderSize=1; s.ChildBorderSize=1; s.FrameBorderSize=0;
    s.TabBorderSize=0; s.DockingSeparatorSize=4; s.TabBarBorderSize=1;
    auto& c=s.Colors;
    const ImVec4 ink{0.043F,0.054F,0.085F,1}, panel{0.068F,0.082F,0.124F,1};
    const ImVec4 raised{0.117F,0.145F,0.208F,1}, hover{0.185F,0.233F,0.332F,1};
    const ImVec4 active{0.144F,0.264F,0.390F,1}, accent=workspaceAccent(Workspace::World);
    const ImVec4 line{0.181F,0.213F,0.292F,1};
    c[ImGuiCol_Text]={0.931F,0.951F,1,1};
    c[ImGuiCol_TextDisabled]={0.641F,0.703F,0.805F,1};
    c[ImGuiCol_WindowBg]=panel; c[ImGuiCol_ChildBg]=ink; c[ImGuiCol_PopupBg]={0.09F,0.115F,0.175F,0.99F};
    c[ImGuiCol_Border]=line;
    c[ImGuiCol_FrameBg]=raised; c[ImGuiCol_FrameBgHovered]=hover;
    c[ImGuiCol_FrameBgActive]=active; c[ImGuiCol_TitleBg]=ink;
    c[ImGuiCol_TitleBgActive]=raised; c[ImGuiCol_MenuBarBg]=ink;
    c[ImGuiCol_Button]=raised; c[ImGuiCol_ButtonHovered]=hover; c[ImGuiCol_ButtonActive]=active;
    c[ImGuiCol_Header]=active; c[ImGuiCol_HeaderHovered]=hover; c[ImGuiCol_HeaderActive]=active;
    c[ImGuiCol_CheckMark]=accent; c[ImGuiCol_SliderGrab]=accent;
    c[ImGuiCol_SliderGrabActive]=workspaceAccent(Workspace::Content);
    c[ImGuiCol_Separator]=line; c[ImGuiCol_SeparatorHovered]=accent;
    c[ImGuiCol_Tab]=ink; c[ImGuiCol_TabHovered]=hover;
    c[ImGuiCol_TabSelected]=active; c[ImGuiCol_TabSelectedOverline]=accent;
    c[ImGuiCol_TabDimmed]=ink; c[ImGuiCol_TabDimmedSelected]=raised;
    c[ImGuiCol_TabDimmedSelectedOverline]=hover;
    c[ImGuiCol_NavCursor]=accent;
    c[ImGuiCol_DockingPreview]={accent.x,accent.y,accent.z,0.55F};
    c[ImGuiCol_DockingEmptyBg]=ink;
    c[ImGuiCol_TextSelectedBg]={0.25F,0.43F,0.66F,0.75F};
    c[ImGuiCol_TableHeaderBg]=raised; c[ImGuiCol_TableBorderStrong]=line;
    c[ImGuiCol_TableBorderLight]=panel; c[ImGuiCol_TableRowBgAlt]={0.48F,0.60F,1,0.048F};
    c[ImGuiCol_ScrollbarBg]=ink; c[ImGuiCol_ScrollbarGrab]=line;
    c[ImGuiCol_ScrollbarGrabHovered]=hover; c[ImGuiCol_ScrollbarGrabActive]=active;
    c[ImGuiCol_TextLink]=workspaceAccent(Workspace::Content);
    c[ImGuiCol_ModalWindowDimBg]={0.012F,0.022F,0.05F,0.68F};
}

} // namespace novacore::editor
