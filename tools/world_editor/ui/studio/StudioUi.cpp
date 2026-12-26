#include "ui/studio/StudioUi.hpp"
#include "ui/studio/StudioAgent.hpp"
#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioChrome.hpp"
#include "assets/AssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "ui/studio/StudioReplacement.hpp"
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
#include "imgui_internal.h"
#include "imgui_impl_sdl3.h"
#include <algorithm>
#include <cmath>
#include <utility>

namespace novacore::editor {
struct StudioUi::Impl {
    ImGuiContext* context=nullptr;
    bool backend=false,accepting=false;
    std::unique_ptr<StudioEventQueue> events;
    std::shared_ptr<const render::UiTexture> font;
    StudioPanelState panels;
    WorkspaceState workspace;
    CharacterWorkspaceState characterState,handState;
    DiagnosticsWorkspaceState diagnostics;
    bool returnToWorld=false;
    bool discardedPoseInput=false,poseMouseReady=false;
    Rect poseRegion{};
    unsigned poseWidth=0,poseHeight=0;
    AgentDialog agent;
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
    io.ConfigFlags|=ImGuiConfigFlags_DockingEnable|ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigNavCaptureKeyboard=false;
    io.ConfigWindowsMoveFromTitleBarOnly=true;
    io.IniFilename=p.layoutPath.empty()?nullptr:p.layoutPath.c_str();
    io.LogFilename=nullptr;
    io.BackendFlags|=ImGuiBackendFlags_RendererHasVtxOffset;
    applyStudioTheme();
    loadStudioFont(*io.Fonts);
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
    p.discardedPoseInput=true;
    p.poseMouseReady=false;
}
void StudioFrame::readKeyboardCapture(bool popup,bool navigating,bool dragging) {
    const auto& io=ImGui::GetIO();
    const bool panelInput=!help&&!navigating&&!dragging;
    keyboardBlocked=workspace!=Workspace::World||workspaceChanged||(panelInput&&
        (popup||io.WantTextInput||io.WantCaptureKeyboard||ImGui::IsAnyItemActive()));
    // ImGui leaves the keyboard focus outline visible after Enter/Escape.
    // While visible it owns navigation keys, but a committed field owns no text.
    keyboardNavigation=panelInput&&io.NavVisible;
}

void navigateStudioAssetPreview(AssetPreview& preview,Rect region) {
    const auto& io=ImGui::GetIO();
    const auto origin=ImGui::GetMainViewport()->Pos;
    const auto inside=[&](ImVec2 p) { return region.contains(p.x-origin.x,p.y-origin.y); };
    if (!preview.active() || !inside(io.MousePos) || io.WantCaptureMouse || io.WantTextInput ||
        ImGui::IsAnyItemActive() || ImGui::IsWindowHovered(ImGuiHoveredFlags_AnyWindow) ||
        ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopupId|ImGuiPopupFlags_AnyPopupLevel)) return;
    if (ImGui::IsMouseDragging(ImGuiMouseButton_Right) && inside(io.MouseClickedPos[ImGuiMouseButton_Right])) {
        preview.yaw=std::remainder(preview.yaw+io.MouseDelta.x*.35F,360.F);
        preview.pitch=std::clamp(preview.pitch-io.MouseDelta.y*.35F,-80.F,80.F);
    }
    if (io.MouseWheel!=0) preview.zoom=std::clamp(preview.zoom*std::exp(-io.MouseWheel*.14F),.6F,3.F);
}

bool StudioUi::build(EditorSession& e,const EditorKeymap& keys,const NativeInput& native,
    bool navigating,bool help,StudioFrame& frame,std::string& error,
    const AssetBrowser* browser,AssetPreview* preview,WorldMeshResources* resources,bool placingDrag,
    const render::Renderer& renderer,const StudioOptions& options,CharacterPreview& body,float dt,
    const AssetBrowser* firstPerson,CharacterPreview* hands) {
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
    std::vector<SDL_MouseButtonEvent> leftButtons;
    if (!p.events->drain(accept,&leftButtons)) { error="Studio input queue limit exceeded"; return false; }
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    p.panels.help=help;
    p.panels.probes.clear();
    const auto previousWorkspace=p.workspace.active;
    const bool comparing=resources&&resources->replacement();
    const bool mapEditing=accept&&!placingDrag&&!(preview&&preview->active())&&!comparing;
    const bool catalogAction=p.returnToWorld;
    p.returnToWorld=false;
    if (catalogAction) {
        p.workspace.active=Workspace::World;
        p.workspace.initialSelection=true;
    }
    // Find in Assets and From map already resolve the exact ID. Route the
    // next frame through the regular workspace transition without changing
    // the active map object, multi-selection, camera or undo cursor.
    const bool reveal=std::exchange(p.assets.previewInContent,false);
    if (reveal && previousWorkspace==Workspace::World && browser && preview && resources &&
        !comparing && !e.pendingMesh && !e.wall.active && !e.drag && e.request==FileRequest::None) {
        p.workspace.active=Workspace::Content;
        p.workspace.initialSelection=true;
        p.assets.revealSelected=true;
        p.assets.details=true;
    }
    const bool agentRequested=drawStudioHeader(e,keys,p.workspace.active,browser,preview,p.panels,accept&&!placingDrag,mapEditing);
    drawAgentDialog(p.agent,agentRequested,e,browser,p.workspace.active,options,renderer,p.assets.selected,
        p.panels,accept&&!placingDrag,mapEditing);
    const bool wasFirstPerson=p.workspace.firstPerson;
    p.workspace.firstPersonAvailable=firstPerson&&hands;
    drawWorkspaceTabs(p.workspace,p.panels,accept&&!placingDrag);
    frame.firstPerson=p.workspace.firstPerson&&p.workspace.firstPersonAvailable;
    auto& character=frame.firstPerson?*hands:body;
    if (wasFirstPerson!=frame.firstPerson) {
        auto& outgoing=wasFirstPerson?*hands:body;
        outgoing.endJointDrag(true);
        outgoing.suspend();
    }
    frame.workspace=p.workspace.active;
    frame.workspaceChanged=previousWorkspace!=frame.workspace||wasFirstPerson!=frame.firstPerson;
    if (frame.workspaceChanged) {
        if (comparing&&!catalogAction) {
            resources->cancelReplacement();
            if (browser) resources->refresh(*browser,e);
            e.status="Replacement cancelled";
        }
        p.panels.lastPressedObject.clear();
        character.endJointDrag(true);
        p.poseMouseReady=false;
        if (!catalogAction) e.pendingMesh.reset();
        e.wall.leave(); e.numericRow.reset(); p.panels.help=false;
        if (preview) preview->close();
        if (frame.workspace==Workspace::Content) p.assets.inspected.clear();
        if (frame.workspace!=Workspace::Character&&frame.workspace!=Workspace::Animation) character.suspend();
        else (void)character.resume();
    }
    const bool toolbarEnabled=accept&&!placingDrag&&!frame.workspaceChanged&&!p.panels.help;
    drawStudioToolbar(e,frame.workspace,preview,character,p.panels,toolbarEnabled,mapEditing);
    if (frame.workspace==Workspace::World) {
        drawStudioRenderBar(p.panels,renderer.backendFrameStats(),toolbarEnabled);
        p.panels.shading.advance(dt);
    }
    drawStudioStatus(e,frame.workspace,renderer.backendName());
    const auto region=drawStudioDock(p.panels.resetLayout,browser!=nullptr,frame.workspace);
    p.panels.resetLayout=false;
    bool operationClosed=false;
    if (frame.workspace==Workspace::World) {
        drawStudioPanels(e,keys,p.panels,mapEditing&&!frame.workspaceChanged,navigating,browser,resources,&p.assets);
        if (browser&&preview&&resources)
            drawStudioAssets(*browser,*preview,*resources,e,p.assets,p.panels,
                accept&&!p.panels.help&&!placingDrag&&!frame.workspaceChanged&&!comparing,frame.dragAsset);
        if (browser&&resources&&!placingDrag&&!(preview&&preview->active()))
            operationClosed=drawMeshOperation(e,*browser,*resources,p.panels,region,
                accept&&!p.panels.help&&!frame.workspaceChanged);
    } else if (frame.workspace==Workspace::Content) {
        p.panels.help=false;
        if (browser&&preview&&resources) {
            p.returnToWorld=drawStudioAssets(*browser,*preview,*resources,e,p.assets,p.panels,
                accept&&!placingDrag&&!frame.workspaceChanged,frame.dragAsset,true);
        } else {
            if (ImGui::Begin("Content Browser",nullptr,ImGuiWindowFlags_NoCollapse))
                ImGui::TextWrapped("Open a project with an asset catalog to browse its content.");
            ImGui::End();
        }
        if (region.w>170&&region.h>65) {
            const auto origin=ImGui::GetMainViewport()->Pos;
            ImGui::SetNextWindowPos({origin.x+region.x+8,origin.y+region.y+8});
            ImGui::SetNextWindowBgAlpha(0.82F);
            ImGui::SetNextWindowSizeConstraints({0,0},{region.w-16,region.h-16});
            const auto flags=ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_AlwaysAutoResize|
                ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoInputs|ImGuiWindowFlags_NoDocking|
                ImGuiWindowFlags_NoFocusOnAppearing|ImGuiWindowFlags_NoNav;
            if (ImGui::Begin("##catalog-preview-label",nullptr,flags)) {
                const auto& assets=p.assets;
                const auto* label=preview&&preview->surfaceSample()?"Surface Preview / 1 m cube":
                    preview&&preview->active()&&preview->assetId()==assets.reference.id?"A  /  Reference":
                    preview&&preview->active()&&preview->assetId()==assets.candidate.id?"B  /  Candidate":"Asset Preview";
                ImGui::TextUnformatted(label);
                ImGui::TextWrapped("Drag a mesh to open World. Esc cancels.");
                if (preview&&preview->active()) {
                    auto id=preview->assetId();
                    ImGui::TextWrapped("%.*s",static_cast<int>(id.size()),id.data());
                    ImGui::TextDisabled("RMB orbit  /  Wheel zoom");
                } else ImGui::TextWrapped("Select a cooked mesh or surface texture for a 3D preview.");
            }
            ImGui::End();
        }
        if (preview && accept && !frame.workspaceChanged) navigateStudioAssetPreview(*preview,region);
    } else {
        p.panels.help=false;
        if (frame.workspace==Workspace::Diagnostics) drawDiagnosticsWorkspace(renderer,e,options,browser,p.panels,p.diagnostics);
        else drawCharacterWorkspace(frame.workspace,frame.firstPerson?firstPerson:browser,character,
                                    frame.firstPerson?p.handState:p.characterState,p.panels);
    }
    const bool popup=ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopupId|ImGuiPopupFlags_AnyPopupLevel);
    frame.help=p.panels.help;
    frame.shading=p.panels.shading;
    frame.framePlayerStartRequested=p.panels.framePlayerStartRequested&&frame.workspace==Workspace::World;
    p.panels.framePlayerStartRequested=false;
    frame.frameSelectionRequested=p.panels.frameSelectionRequested && frame.workspace==Workspace::World;
    // A Content jump first requests World. Frame exactly once after its
    // real viewport has replaced the catalog preview on the following frame.
    p.panels.frameSelectionRequested=p.returnToWorld && p.panels.frameSelectionRequested;
    // Unlike WantCaptureMouse, this allows the source row to retain its
    // active ID while the pointer is over the transparent central dock node.
    // Floating/overlapping windows and popups remain invalid drop targets.
    frame.dropBlocked=frame.help||popup||ImGui::IsWindowHovered(
        ImGuiHoveredFlags_AnyWindow|ImGuiHoveredFlags_AllowWhenBlockedByActiveItem);
    frame.pointerBlocked=frame.workspace!=Workspace::World||frame.workspaceChanged||frame.help||popup||io.WantCaptureMouse||ImGui::IsAnyItemHovered();
    frame.readKeyboardCapture(popup,navigating,e.drag.has_value());
    if (operationClosed) frame.pointerBlocked=frame.keyboardBlocked=true;
    const float sx=native.width?static_cast<float>(native.pixelWidth)/native.width:0;
    const float sy=native.height?static_cast<float>(native.pixelHeight)/native.height:0;
    if (frame.dragAsset || placingDrag) {
        frame.cancelAssetDrag=!accept || popup || frame.help || !browser || !resources || !preview ||
            e.request!=FileRequest::None || ImGui::IsKeyPressed(ImGuiKey_Escape,false);
        const auto up=std::ranges::find(leftButtons,SDL_EVENT_MOUSE_BUTTON_UP,&SDL_MouseButtonEvent::type);
        if (up!=leftButtons.end()) {
            // SDL may already report a later motion or a fresh press. Test the
            // actual release point against the same dock holes and floating
            // windows as ImGui, even if the pointer has since left that panel.
            frame.cancelAssetDrag|=native.left || leftButtons.size()!=1;
            const auto origin=ImGui::GetMainViewport()->Pos;
            ImGuiWindow *hovered=nullptr,*under=nullptr;
            ImGui::FindHoveredWindowEx({origin.x+up->x,origin.y+up->y},true,&hovered,&under);
            frame.dropBlocked=frame.help || popup || hovered;
            frame.assetReleasePixels=math::Vec2{up->x*sx,up->y*sy};
        }
        if (frame.dragAsset) {
            if (!native.left || comparing) frame.dragAsset.reset();
            else if (!frame.cancelAssetDrag) {
                // Arm exactly once before requesting World. A bad resource stays
                // in Content with its error and the prior A/B preview intact.
                e.pendingMesh.reset();
                if (resources->arm(*browser,e,*frame.dragAsset)) {
                    preview->close();
                    p.returnToWorld=frame.workspace==Workspace::Content;
                    e.status="DRAG TO TARGET / RELEASE TO PLACE / ESC CANCEL";
                }
            }
        }
        if (placingDrag && native.left && e.pendingMesh && !frame.cancelAssetDrag &&
            frame.workspace==Workspace::World && (frame.workspaceChanged || frame.dropBlocked)) {
            if (ImGui::BeginTooltip()) {
                ImGui::TextUnformatted(e.pendingMesh->assetId.c_str());
                ImGui::TextDisabled("Move into the map  /  Esc cancels");
                ImGui::EndTooltip();
            }
        }
    }
    const float x=std::clamp(region.x*sx,0.0F,static_cast<float>(native.pixelWidth));
    const float y=std::clamp(region.y*sy,0.0F,static_cast<float>(native.pixelHeight));
    const float right=std::clamp((region.x+region.w)*sx,x,static_cast<float>(native.pixelWidth));
    const float bottom=std::clamp((region.y+region.h)*sy,y,static_cast<float>(native.pixelHeight));
    frame.viewportPixels={x,y,right-x,bottom-y};
    const bool poseSpace=frame.workspace==Workspace::Character||frame.workspace==Workspace::Animation;
    const auto& viewport=frame.viewportPixels;
    const bool cameraInput=poseSpace&&character.drawable()&&accept&&
        !frame.workspaceChanged&&!p.discardedPoseInput&&sx>0&&sy>0&&viewport.w>0&&viewport.h>0;
    const bool poseInput=cameraInput&&character.skeletonOverlay;
    p.discardedPoseInput=false;
    const bool sameViewport=p.poseWidth==native.pixelWidth&&p.poseHeight==native.pixelHeight&&
        p.poseRegion.x==viewport.x&&p.poseRegion.y==viewport.y&&p.poseRegion.w==viewport.w&&p.poseRegion.h==viewport.h;
    p.poseWidth=native.pixelWidth; p.poseHeight=native.pixelHeight; p.poseRegion=viewport;
    if (cameraInput&&sameViewport&&!frame.dropBlocked&&!popup&&!io.WantCaptureMouse&&!io.WantTextInput&&
        !ImGui::IsAnyItemActive()&&!character.draggingJoint()&&!native.left&&viewport.contains(native.mouseX*sx,native.mouseY*sy)) {
        const auto dx=io.MouseDelta.x*sx,dy=io.MouseDelta.y*sy;
        if (ImGui::IsKeyPressed(ImGuiKey_F,false)) character.focusJoint();
        if (ImGui::IsKeyPressed(ImGuiKey_Home,false)) character.resetCamera();
        if (ImGui::IsMouseDown(ImGuiMouseButton_Right)) character.orbit(dx,dy);
        if (ImGui::IsMouseDown(ImGuiMouseButton_Middle))
            character.pan(dx,dy,native.pixelWidth,native.pixelHeight,viewport);
        if (io.MouseWheel!=0) character.dolly(io.MouseWheel);
    }
    const float hitRadius=8.0F*std::min(sx,sy);
    if (!poseInput||!sameViewport||ImGui::IsKeyPressed(ImGuiKey_Escape,false)) {
        character.endJointDrag(true);
        p.poseMouseReady=false;
    } else {
        // A release and subsequent pointer motion can arrive between two frames.
        // Commit at the SDL release position before considering later motion.
        for (const auto& button:leftButtons) {
            const math::Vec2 cursor{button.x*sx,button.y*sy};
            if (button.type==SDL_EVENT_MOUSE_BUTTON_UP) {
                if (character.draggingJoint()) {
                    (void)character.dragJointTo(cursor);
                    character.endJointDrag(false);
                }
                p.poseMouseReady=true;
            } else if (p.poseMouseReady) {
                p.poseMouseReady=false;
                if (!frame.dropBlocked&&!io.WantCaptureMouse&&!ImGui::IsAnyItemActive()&&viewport.contains(cursor.x,cursor.y))
                    (void)character.beginJointDrag(cursor,hitRadius,native.pixelWidth,native.pixelHeight,viewport);
            }
        }
        if (character.draggingJoint()) {
            if (native.left) (void)character.dragJointTo({native.mouseX*sx,native.mouseY*sy});
            else character.endJointDrag(false);
        }
    }
    if (poseInput&&!native.left&&!ImGui::IsMouseDown(ImGuiMouseButton_Left)) p.poseMouseReady=true;
    if (poseSpace&&p.panels.probe&&character.drawable()&&character.skeletonOverlay&&sx>0&&sy>0) {
        for (const auto& handle:character.jointHandles(native.pixelWidth,native.pixelHeight,viewport))
            p.panels.probes.push_back({"pose-point."+std::to_string(handle.joint),
                {(handle.pixel.x-hitRadius)/sx,(handle.pixel.y-hitRadius)/sy,2*hitRadius/sx,2*hitRadius/sy}});
    }
    frame.probes=std::move(p.panels.probes);
    ImGui::Render();
    const auto* draw=ImGui::GetDrawData();
    if (!draw) { error="Missing Studio draw data"; return false; }
    return convertStudioDrawData(*draw,p.font,frame.geometry,error,browser?browser->thumbnails().atlas:nullptr);
}

} // namespace novacore::editor
