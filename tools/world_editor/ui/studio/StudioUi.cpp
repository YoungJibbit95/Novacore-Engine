#include "ui/studio/StudioUi.hpp"
#include "ui/studio/StudioAssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "ui/studio/StudioDockLayout.hpp"
#include "ui/studio/StudioDrawData.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "ui/studio/StudioTheme.hpp"
#include "workspaces/WorkspaceTabs.hpp"
#include "workspaces/diagnostics/DiagnosticsWorkspace.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "workspaces/character/CharacterWorkspace.hpp"
#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include "platform/EditorPlatform.hpp"
#include "platform/StudioEventQueue.hpp"
#include "novacore/platform/Window.hpp"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include <algorithm>
#include <cmath>

namespace novacore::editor {
struct StudioUi::Impl {
    ImGuiContext* context=nullptr;
    bool backend=false,accepting=false;
    std::unique_ptr<StudioEventQueue> events;
    std::shared_ptr<const render::UiTexture> font;
    StudioPanelState panels;
    WorkspaceState workspace;
    CharacterWorkspaceState characterState;
    AssetBrowserState assets;
    std::string layoutPath;
    ~Impl() {
        if (!context) return;
        ImGui::SetCurrentContext(context);
        events.reset();
        if (backend) ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext(context);
    }
};
StudioUi::StudioUi():impl_(std::make_unique<Impl>()) {}
StudioUi::~StudioUi()=default;
bool StudioUi::initialize(platform::Window& window,const std::filesystem::path& layoutFile,bool probe,std::string& error,Workspace initial) {
    auto& p=*impl_;
    if (p.context) { error="Studio UI already initialized"; return false; }
    if (!window.nativeHandle()) { error="Studio UI needs a native SDL window"; return false; }
    if (!layoutFile.empty()) {
        std::error_code ec;
        auto parent=layoutFile.has_parent_path()?layoutFile.parent_path():std::filesystem::path(".");
        if (layoutFile.extension()!=".ini"||!std::filesystem::is_directory(parent,ec)||ec) {
            error="Studio layout requires an explicit .ini file in an existing directory"; return false;
        }
        const auto u=layoutFile.u8string(); p.layoutPath.assign(u.begin(),u.end());
    }
    IMGUI_CHECKVERSION();
    p.context=ImGui::CreateContext();
    if (!p.context) { error="Could not create Studio UI context"; return false; }
    p.panels.probe=probe;
    p.workspace.active=initial;
    auto& io=ImGui::GetIO();
    io.ConfigFlags|=ImGuiConfigFlags_DockingEnable;
    io.ConfigWindowsMoveFromTitleBarOnly=true;
    io.IniFilename=p.layoutPath.empty()?nullptr:p.layoutPath.c_str();
    io.LogFilename=nullptr;
    io.BackendFlags|=ImGuiBackendFlags_RendererHasVtxOffset;
    applyStudioTheme();
    ImFontConfig cfg; cfg.SizePixels=16;
    io.Fonts->AddFontDefault(&cfg);
    p.font=createStudioFontAtlas(*io.Fonts);
    if (!p.font) { error="Studio font atlas exceeds renderer limits"; return false; }
    auto* native=static_cast<SDL_Window*>(window.nativeHandle());
    p.backend=ImGui_ImplSDL3_InitForVulkan(native);
    if (!p.backend) { error="Studio SDL backend initialization failed"; return false; }
    p.events=std::make_unique<StudioEventQueue>(native);
    if (!p.events->installed()) { error="Studio input observer initialization failed"; return false; }
    return true;
}
void StudioUi::discardInput() {
    auto& p=*impl_;
    if (!p.context) return;
    ImGui::SetCurrentContext(p.context);
    auto& io=ImGui::GetIO();
    // Let the backend see button-up/focus events while rejecting the UI
    // actions themselves, so a modal cannot leave a stuck platform button.
    io.SetAppAcceptingEvents(false);
    (void)p.events->drain(false);
    io.ClearEventsQueue(); io.ClearInputKeys(); io.ClearInputMouse();
    p.accepting=false;
}
bool StudioUi::build(EditorSession& e,const EditorKeymap& keys,const NativeInput& native,
    bool navigating,bool help,StudioFrame& frame,std::string& error,
    const AssetBrowser* browser,AssetPreview* preview,WorldMeshResources* resources,bool placingDrag,const render::Renderer& renderer,const StudioOptions& options,CharacterPreview& character) {
    auto& p=*impl_;
    ImGui::SetCurrentContext(p.context);
    auto& io=ImGui::GetIO();
    const bool accept=native.focused&&!navigating&&!native.relative&&!e.drag;
    if (p.accepting!=accept) {
        io.ClearEventsQueue(); io.ClearInputKeys(); io.ClearInputMouse();
        p.accepting=accept;
    }
    io.SetAppAcceptingEvents(accept);
    if (navigating||native.relative) io.ConfigFlags|=ImGuiConfigFlags_NoMouseCursorChange;
    else io.ConfigFlags&=~ImGuiConfigFlags_NoMouseCursorChange;
    if (!p.events->drain(accept)) { error="Studio input queue limit exceeded"; return false; }
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    p.panels.help=help;
    p.panels.probes.clear();
    const auto previousWorkspace=p.workspace.active;
    const bool mapEditing=accept&&!placingDrag&&!(preview&&preview->active());
    if (previousWorkspace==Workspace::World) drawStudioMenu(e,keys,p.panels,mapEditing,preview);
    else if (ImGui::BeginMainMenuBar()) {
        ImGui::TextColored({0.75F,0.65F,0.98F,1},"NOVACORE STUDIO");
        ImGui::Separator(); ImGui::TextUnformatted(e.doc.id.c_str());
        if (e.dirty) ImGui::TextDisabled("World map has unsaved changes");
        ImGui::EndMainMenuBar();
    }
    drawWorkspaceTabs(p.workspace,p.panels,accept&&!placingDrag);
    frame.workspace=p.workspace.active;
    frame.workspaceChanged=previousWorkspace!=frame.workspace;
    if (frame.workspaceChanged) {
        e.pendingMesh.reset(); e.wall.leave(); e.numericRow.reset(); p.panels.help=false;
        if (preview) preview->close();
        if (frame.workspace==Workspace::World||frame.workspace==Workspace::Diagnostics) character.suspend();
        else (void)character.resume();
    }
    const auto region=drawStudioDock(p.panels.resetLayout,browser!=nullptr,frame.workspace);
    p.panels.resetLayout=false;
    if (frame.workspace==Workspace::World) {
        drawStudioPanels(e,keys,p.panels,mapEditing&&!frame.workspaceChanged,navigating);
        if (browser&&preview&&resources)
            drawStudioAssets(*browser,*preview,*resources,e,p.assets,p.panels,
                accept&&!p.panels.help&&!placingDrag&&!frame.workspaceChanged,frame.dragAsset);
    } else {
        p.panels.help=false;
        if (frame.workspace==Workspace::Diagnostics) drawDiagnosticsWorkspace(renderer,e,options,browser,p.panels);
        else drawCharacterWorkspace(frame.workspace,browser,character,p.characterState,p.panels);
    }
    const bool popup=ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopupId|ImGuiPopupFlags_AnyPopupLevel);
    frame.help=p.panels.help;
    // Unlike WantCaptureMouse, this allows the source row to retain its
    // active ID while the pointer is over the transparent central dock node.
    // Floating/overlapping windows and popups remain invalid drop targets.
    frame.dropBlocked=frame.help||popup||ImGui::IsWindowHovered(
        ImGuiHoveredFlags_AnyWindow|ImGuiHoveredFlags_AllowWhenBlockedByActiveItem);
    frame.probes=std::move(p.panels.probes);
    frame.pointerBlocked=frame.workspace!=Workspace::World||frame.workspaceChanged||frame.help||popup||io.WantCaptureMouse||ImGui::IsAnyItemHovered();
    frame.keyboardBlocked=frame.workspace!=Workspace::World||frame.workspaceChanged||(!frame.help&&!navigating&&!e.drag&&
        (popup||io.WantTextInput||io.WantCaptureKeyboard||ImGui::IsAnyItemActive()));
    const float sx=native.width?static_cast<float>(native.pixelWidth)/native.width:0;
    const float sy=native.height?static_cast<float>(native.pixelHeight)/native.height:0;
    const float x=std::clamp(region.x*sx,0.0F,static_cast<float>(native.pixelWidth));
    const float y=std::clamp(region.y*sy,0.0F,static_cast<float>(native.pixelHeight));
    const float right=std::clamp((region.x+region.w)*sx,x,static_cast<float>(native.pixelWidth));
    const float bottom=std::clamp((region.y+region.h)*sy,y,static_cast<float>(native.pixelHeight));
    frame.viewportPixels={x,y,right-x,bottom-y};
    ImGui::Render();
    const auto* draw=ImGui::GetDrawData();
    if (!draw) { error="Missing Studio draw data"; return false; }
    return convertStudioDrawData(*draw,p.font,frame.geometry,error);
}

} // namespace novacore::editor
