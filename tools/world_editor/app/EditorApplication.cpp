#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorControls.hpp"
#include "viewport/EditorCamera.hpp"
#include "ui/InputHints.hpp"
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

int run(EditorSession& editor,const EditorKeymap& bindings,bool vulkanSmoke) {
    platform::Window window;
    render::Renderer renderer;
    if (!window.create({"NovaCore World Editor - Candidate",1280,800,true}) || window.isHeadless() ||
        !renderer.create(window,{.preferVulkan=true,.requireVulkan=true}) ||
        renderer.backendName()!="vulkan-world") {
        std::cerr<<"A real SDL3/Vulkan backend is required. No fallback editor.\n"; return 1;
    }
    NativeServices services(window);
    platform::InputSystem input;
    platform::InputSnapshot editorKeys;
    EditorControls controls(bindings);
    auto camera=initialCamera();
    auto shownCamera=camera;
    unsigned shownW=0,shownH=0;
    bool readyAnnounced=false;
    auto previous=std::chrono::steady_clock::now();
    const auto smokeDeadline=previous+std::chrono::seconds(30);

    while (true) {
        window.pollEvents(input);
        if (vulkanSmoke && std::chrono::steady_clock::now()>smokeDeadline) {
            std::cerr<<"Vulkan smoke timed out waiting for submitted world/UI frames\n"; return 4;
        }
        if (window.shouldClose()) {
            controls.suspend(window,editor,camera);
            if (services.mayClose(editor)) break;
            window.cancelCloseRequest();
        }
        const bool blockedByDialog=services.poll(editor);
        const auto now=std::chrono::steady_clock::now();
        const float dt=std::clamp(std::chrono::duration<float>(now-previous).count(),0.0F,0.05F);
        previous=now;
        const auto n=nativeInput(window,editorKeys);
        const bool drawable=!n.minimized&&n.width&&n.height&&n.pixelWidth&&n.pixelHeight;
        const Layout l(n.pixelWidth,n.pixelHeight);
        controls.update(window,editor,camera,shownCamera,n,editorKeys,l,
                        drawable&&!blockedByDialog,shownW,shownH,dt);
        if (blockedByDialog||!drawable) {
            std::this_thread::sleep_for(std::chrono::milliseconds(20)); continue;
        }
        services.dispatch(editor);
        const auto before=renderer.backendFrameStats().submittedFrames;
        auto frame=frameFor(editor,camera,l);
        drawInputHints(frame,l,bindings,controls.navigating(),controls.helpVisible());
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
    controls.suspend(window,editor,camera);
    if (editor.dirty) std::cerr<<"Unsaved document changes; no automatic overwrite performed.\n";
    return vulkanSmoke?5:0;
}

} // namespace novacore::editor
