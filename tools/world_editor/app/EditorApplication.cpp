#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include "platform/EditorPlatform.hpp"
#include "ui/EditorPanels.hpp"
#include "viewport/EditorViewport.hpp"
#include "novacore/render/CameraProjection.hpp"
#include "novacore/render/Renderer.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <thread>

namespace novacore::editor {
using namespace world;
using math::Vec3;

int run(EditorSession& editor,bool vulkanSmoke) {
    platform::Window window;
    render::Renderer renderer;
    if (!window.create({"NovaCore World Editor - Candidate",1280,800,true}) || window.isHeadless() ||
        !renderer.create(window,{.preferVulkan=true,.requireVulkan=true}) ||
        renderer.backendName()!="vulkan-world") {
        std::cerr<<"A real SDL3/Vulkan backend is required. No fallback editor.\n"; return 1;
    }
    NativeServices services(window);
    platform::InputSystem input;
    render::RenderCamera3D camera;
    camera.enabled=true; camera.position={8,7,-11}; camera.yawDegrees=-36; camera.pitchDegrees=-25;
    camera.verticalFovDegrees=65; camera.farPlane=250;
    auto shownCamera=camera;
    unsigned shownW=0,shownH=0;
    bool readyAnnounced=false;
    bool focused=false,left=false,right=false,navigating=false;
    auto previous=std::chrono::steady_clock::now();
    const auto smokeDeadline=previous+std::chrono::seconds(30);

    while (true) {
        window.pollEvents(input);
        if (vulkanSmoke && std::chrono::steady_clock::now()>smokeDeadline) {
            std::cerr<<"Vulkan smoke timed out waiting for submitted world/UI frames\n"; return 4;
        }
        if (window.shouldClose()) {
            editor.finishDrag(true);
            if (navigating) (void)window.setRelativeMouseMode(false);
            navigating=false;
            if (services.mayClose(editor)) break;
            window.cancelCloseRequest();
            focused=false;
        }
        const bool blockedByDialog=services.poll(editor);
        const auto now=std::chrono::steady_clock::now();
        const float dt=std::clamp(std::chrono::duration<float>(now-previous).count(),0.0F,0.05F);
        previous=now;
        const auto n=nativeInput(window);
        if (blockedByDialog) {
            if (navigating) (void)window.setRelativeMouseMode(false);
            navigating=false; focused=false; left=n.left; right=n.right;
            editor.numericRow.reset(); editor.finishDrag(true);
            std::this_thread::sleep_for(std::chrono::milliseconds(20)); continue;
        }
        if (!n.focused || !n.right) {
            if (navigating) (void)window.setRelativeMouseMode(false);
            navigating=false;
        }
        if (!n.focused || n.right) { editor.finishDrag(true); editor.numericRow.reset(); }
        if (n.minimized || !n.width || !n.height || !n.pixelWidth || !n.pixelHeight) {
            editor.finishDrag(true);
            focused=false; left=n.left; right=n.right;
            std::this_thread::sleep_for(std::chrono::milliseconds(20)); continue;
        }
        const Layout l(n.pixelWidth,n.pixelHeight);
        const float mx=n.mouseX*static_cast<float>(n.pixelWidth)/static_cast<float>(n.width);
        const float my=n.mouseY*static_cast<float>(n.pixelHeight)/static_cast<float>(n.height);
        const bool matching=shownW==n.pixelWidth && shownH==n.pixelHeight;
        if (editor.drag) {
            if (!matching || n.right || !n.focused || window.inputSnapshot().wasPressed({platform::InputControlKind::KeyboardKey,27}))
                editor.finishDrag(true);
            else if (n.left) editor.updateDrag(mx,my);
            else editor.finishDrag(false);
        }
        if (n.focused && !n.right && !navigating && !editor.drag)
            numericInput(editor,window.inputSnapshot());
        if (focused && n.focused && matching && n.right && !right && l.viewport().contains(mx,my))
            navigating=window.setRelativeMouseMode(true);
        if (focused && n.focused && matching && n.left && !left && !n.right && !navigating) {
            if (!clickPanels(editor,l,mx,my) && !hitAxis(editor,shownCamera,l,mx,my)) {
                auto hit=pick(editor.doc,shownCamera,shownW,shownH,mx,my);
                editor.select(hit?hit->objectId:std::string{});
            }
        }
        services.dispatch(editor);
        if (navigating && n.focused) {
            const auto& snapInput=window.inputSnapshot();
            if (right) {
                camera.yawDegrees=std::remainder(camera.yawDegrees-
                    snapInput.axisValue({platform::InputControlKind::MouseAxis,0})*0.13F,360.0F);
                camera.pitchDegrees=std::clamp(camera.pitchDegrees-
                    snapInput.axisValue({platform::InputControlKind::MouseAxis,1})*0.13F,-89.0F,89.0F);
            }
            const auto axes=render::cameraFrame(camera);
            auto move=axes.forward*n.forward+axes.right*n.strafe+Vec3{0,n.vertical,0};
            const float len=math::length(move);
            if (len>0) camera.position=camera.position+move*(6*dt/std::max(1.0F,len));
        }
        left=n.left; right=n.right; focused=n.focused;
        const auto before=renderer.backendFrameStats().submittedFrames;
        const auto frame=frameFor(editor,camera,l);
        renderer.beginFrame(frame); renderer.endFrame();
        const auto stats=renderer.backendFrameStats();
        if (stats.submittedFrames>before) {
            shownCamera=camera; shownW=stats.swapchainWidth; shownH=stats.swapchainHeight;
        }
        if (renderer.backendName()!="vulkan-world") { std::cerr<<"Vulkan backend lost\n"; return 2; }
        // Readiness is a process protocol, not an incidental logger message.
        // Require a new submitted frame, matching framebuffer, actual scene
        // and UI submissions, and no pipeline creation failure. Empty maps
        // are valid; their grid and inspector still have to render.
        const bool frameReady=stats.submittedFrames>before && stats.submittedFrames>=3 &&
            stats.swapchainReady && stats.swapchainWidth==n.pixelWidth && stats.swapchainHeight==n.pixelHeight &&
            stats.lastWorldBoxCount==frame.worldBoxes.size() &&
            stats.lastWorldLineCount==frame.worldLines.size() && stats.lastWorldLineCount>0 &&
            stats.lastUiRectCount>0 && stats.lastUiTextCount>0 && !stats.pipelineCreateFailureCount;
        if (frameReady && !readyAnnounced) {
            std::cout<<"NOVACORE_EDITOR_READY backend=vulkan-world frames="<<stats.submittedFrames
                     <<" boxes="<<stats.lastWorldBoxCount<<" lines="<<stats.lastWorldLineCount
                     <<" extent="<<stats.swapchainWidth<<"x"<<stats.swapchainHeight<<'\n'<<std::flush;
            readyAnnounced=true;
        }
        if (vulkanSmoke && frameReady && stats.lastWorldBoxCount>0) {
            std::cout<<"Vulkan editor smoke passed: backend="<<renderer.backendName()
                     <<" frames="<<stats.submittedFrames<<" boxes="<<stats.lastWorldBoxCount
                     <<" lines="<<stats.lastWorldLineCount<<" extent="<<stats.swapchainWidth<<"x"<<stats.swapchainHeight<<"\n";
            return 0;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    editor.finishDrag(true);
    if (editor.dirty) std::cerr<<"Unsaved document changes; no automatic overwrite performed.\n";
    if (navigating) (void)window.setRelativeMouseMode(false);
    return vulkanSmoke?5:0;
}

} // namespace novacore::editor
