#include "ui/studio/StudioTheme.hpp"
#include "imgui.h"

namespace novacore::editor {

void applyStudioTheme() {
    ImGui::StyleColorsDark();
    auto& s=ImGui::GetStyle();
    s.WindowPadding={12,10}; s.FramePadding={9,6}; s.ItemSpacing={8,7};
    s.ItemInnerSpacing={6,5}; s.IndentSpacing=18; s.ScrollbarSize=13;
    s.WindowRounding=5; s.ChildRounding=4; s.FrameRounding=4;
    s.PopupRounding=5; s.GrabRounding=4; s.TabRounding=4;
    s.WindowBorderSize=1; s.ChildBorderSize=1; s.FrameBorderSize=0;
    s.DockingSeparatorSize=3;
    auto& c=s.Colors;
    const ImVec4 bg{0.090F,0.100F,0.125F,1}, panel{0.115F,0.125F,0.153F,1};
    const ImVec4 raised{0.162F,0.177F,0.214F,1}, hover{0.245F,0.257F,0.320F,1};
    const ImVec4 active{0.365F,0.278F,0.565F,1}, accent{0.635F,0.510F,0.910F,1};
    c[ImGuiCol_Text]={0.905F,0.920F,0.95F,1};
    c[ImGuiCol_TextDisabled]={0.58F,0.62F,0.70F,1};
    c[ImGuiCol_WindowBg]=bg; c[ImGuiCol_ChildBg]=bg; c[ImGuiCol_PopupBg]=panel;
    c[ImGuiCol_Border]={0.235F,0.250F,0.300F,1};
    c[ImGuiCol_FrameBg]=raised; c[ImGuiCol_FrameBgHovered]=hover;
    c[ImGuiCol_FrameBgActive]=active; c[ImGuiCol_TitleBg]=panel;
    c[ImGuiCol_TitleBgActive]=raised; c[ImGuiCol_MenuBarBg]=panel;
    c[ImGuiCol_Button]=raised; c[ImGuiCol_ButtonHovered]=hover; c[ImGuiCol_ButtonActive]=active;
    c[ImGuiCol_Header]=active; c[ImGuiCol_HeaderHovered]=hover; c[ImGuiCol_HeaderActive]=active;
    c[ImGuiCol_CheckMark]=accent; c[ImGuiCol_SliderGrab]=accent; c[ImGuiCol_SliderGrabActive]=active;
    c[ImGuiCol_Separator]=c[ImGuiCol_Border]; c[ImGuiCol_SeparatorHovered]=accent;
    c[ImGuiCol_Tab]=panel; c[ImGuiCol_TabHovered]=hover;
    c[ImGuiCol_TabSelected]=active; c[ImGuiCol_TabSelectedOverline]=accent;
    c[ImGuiCol_DockingPreview]={accent.x,accent.y,accent.z,0.7F};
    c[ImGuiCol_DockingEmptyBg]=bg;
    c[ImGuiCol_TextSelectedBg]={active.x,active.y,active.z,0.85F};
}

} // namespace novacore::editor
