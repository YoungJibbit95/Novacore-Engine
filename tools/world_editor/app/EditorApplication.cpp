#include "app/EditorApplication.hpp"
#include <algorithm>
#include "document/EditorSession.hpp"
#include "input/EditorControls.hpp"
#include "viewport/EditorCamera.hpp"
#include "ui/InputHints.hpp"
#if NOVACORE_EDITOR_IMGUI
#include "document/ArrangeSelection.hpp"
#include "document/ProjectBodyLinks.hpp"
#include "ui/studio/StudioUi.hpp"
#include "ui/studio/StudioAssetBrowserDrag.hpp"
#include "assets/AssetPreview.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#ifdef NOVACORE_EDITOR_PLAYTEST_PROFILE
#include NOVACORE_EDITOR_PLAYTEST_PROFILE
#endif
#include "viewport/MeshPlacement.hpp"
#include <sstream>
#include <iomanip>
#include <locale>
#endif
#include "platform/EditorPlatform.hpp"
#include "ui/EditorPanels.hpp"
#include "viewport/EditorViewport.hpp"
#include "novacore/render/CameraProjection.hpp"
#include "novacore/render/Renderer.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iostream>
#include <thread>

namespace novacore::editor {
using namespace world;
using math::Vec3;

int run(EditorSession& editor,const EditorKeymap& bindings,bool vulkanSmoke,const StudioOptions& options) {
#if !NOVACORE_EDITOR_IMGUI
    if (options.enabled) { std::cerr<<"Build with -DNOVACORE_EDITOR_IMGUI=ON to use Studio UI\n"; return 6; }
#endif
    const auto authoredMeshes=static_cast<std::size_t>(std::ranges::count_if(editor.doc.objects,
        [](const auto& object){ return std::holds_alternative<WorldMeshInstance>(object.data)||!object.textureAssetId.empty(); }));
    if (!options.enabled && authoredMeshes!=0) {
        std::cerr<<"Maps with meshes or textures require Studio UI and the project asset manifest\n"; return 7;
    }
    platform::Window window;
    render::Renderer renderer;
    render::RendererCreateInfo rendererSettings{.preferVulkan=true,.requireVulkan=true};
#if defined(NOVACORE_RENDER_HAS_MATERIAL_ANISOTROPY)
    if (options.enabled) rendererSettings.materialAnisotropy=16;
#endif
    if (!window.create({"NovaCore World Editor - Candidate",1280,800,true}) || window.isHeadless() ||
        !renderer.create(window,rendererSettings) ||
        renderer.backendName()!="vulkan-world") {
        std::cerr<<"A real SDL3/Vulkan backend is required. No fallback editor.\n"; return 1;
    }
    NativeServices services(window);
#if NOVACORE_EDITOR_IMGUI
    std::unique_ptr<StudioUi> studio;
    bool firstPersonCatalog=false;
    AssetBrowser assetBrowser;
    AssetPreview assetPreview(renderer);
    CharacterPreview body(renderer),hands(renderer);
    AssetBrowser firstPerson;
    WorldMeshResources mapMeshes(renderer);
    StudioAssetDrag meshDrag;
    std::size_t reportedInstances=0;
    std::weak_ptr<const Arrangement> reportedGroup;
    std::string lastPlacementReport;
    std::string reportedAsset;
    std::string uiError,lastProbeReport,lastWorkspaceReport,lastCharacterReport,lastRenderReport;
    if (options.enabled) {
        if (!options.assetManifest.empty()) if (auto error=assetBrowser.load(options.assetManifest,options.projectRoot)) {
            std::cerr<<"Asset catalog: "<<*error<<'\n'; return 7;
        }
        services.bindPlaytestCatalog(options.assetManifest,assetBrowser.manifestBytes());
        editor.bodyLinks=loadBodyLinks(options.projectRoot);
        // Native Studio shortcuts can use the project-prepared secondary catalog.
        // Never replace the map's catalog or the current body take with it.
        auto fp=options.firstPersonManifest;
        firstPersonCatalog=std::ranges::any_of(assetBrowser.records(),[](const auto& item) {
            return std::ranges::find(item.tags,"studio_fpv")!=item.tags.end();
        });
        if (fp.empty()&&assetBrowser.loaded()&&!firstPersonCatalog) {
            std::error_code ec;
            const std::filesystem::path candidate="build/studio-first-person/assets.json";
            if (std::filesystem::is_regular_file(options.projectRoot/candidate,ec)) fp=candidate;
        }
        if (!fp.empty()) {
            if (const auto error=firstPerson.load(fp,options.projectRoot))
                std::cerr<<"First-person preview disabled: "<<*error<<'\n';
        }
        studio=std::make_unique<StudioUi>();
        if (!studio->initialize(window,options.layoutFile,options.probe,uiError,options.workspace)) {
            std::cerr<<uiError<<'\n'; return 6;
        }
    }
#endif
    platform::InputSystem input;
    platform::InputSnapshot editorKeys;
    EditorControls controls(bindings);
    auto camera=options.initialView.value_or(initialCamera());
    auto shownCamera=camera;
    unsigned shownW=0,shownH=0;
    Rect shownViewport{};
#if NOVACORE_EDITOR_IMGUI
    const auto frameStart=[&](const char* reason) {
        if (!framePlayerStart(camera,editor.doc)) return false;
        // A click can only use coordinates from a frame already presented.
        shownW=shownH=0;
        shownViewport={};
        if (options.probe) {
            std::cout<<"NOVACORE_STUDIO_CAMERA_VIEW reason="<<reason<<" x="<<camera.position.x
                     <<" y="<<camera.position.y<<" z="<<camera.position.z<<" yaw="<<camera.yawDegrees
                     <<" pitch="<<camera.pitchDegrees<<'\n'<<std::flush;
        }
        return true;
    };
    if (studio&&options.initialView) {
        if (options.probe)
            std::cout<<"NOVACORE_STUDIO_CAMERA_VIEW reason=studio-view x="<<camera.position.x
                     <<" y="<<camera.position.y<<" z="<<camera.position.z<<" yaw="<<camera.yawDegrees
                     <<" pitch="<<camera.pitchDegrees<<" fov="<<camera.verticalFovDegrees<<'\n'<<std::flush;
    } else if (studio&&editor.projectMapSource) (void)frameStart("startup");
#endif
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
            bool unsavedTake=false;
#if NOVACORE_EDITOR_IMGUI
            for (auto* rig:{&body,&hands}) {
                rig->endJointDrag(true);
                unsavedTake|=(rig->take() && rig->take()->dirty()) || rig->grip.dirty();
            }
#endif
            if (services.mayClose(editor,unsavedTake)) break;
            window.cancelCloseRequest();
        }
#if NOVACORE_EDITOR_IMGUI
        const auto previousDocument=editor.documentGeneration;
#endif
        const bool blockedByDialog=services.poll(editor);
#if NOVACORE_EDITOR_IMGUI
        if (studio&&editor.projectMapSource&&editor.documentGeneration!=previousDocument) {
            assetPreview.close();
            (void)frameStart("open");
        }
#endif
        const auto now=std::chrono::steady_clock::now();
        const float dt=std::clamp(std::chrono::duration<float>(now-previous).count(),0.0F,0.05F);
        previous=now;
        auto n=nativeInput(window,editorKeys);
        if (vulkanSmoke) n.focused=false; // An unattended smoke must never edit its input document.
        const bool drawable=!n.minimized&&n.width&&n.height&&n.pixelWidth&&n.pixelHeight;
        Layout l(n.pixelWidth,n.pixelHeight);
        if (blockedByDialog||!drawable) {
#if NOVACORE_EDITOR_IMGUI
            if (studio) studio->discardInput();
            if (meshDrag.active()) meshDrag.cancel(editor,n.left);
#endif
            controls.update(window,editor,camera,shownCamera,n,editorKeys,l,false,shownW,shownH,dt);
            std::this_thread::sleep_for(std::chrono::milliseconds(20)); continue;
        }
        EditorUiCapture ui;
        bool matchingRegion=true;
#if NOVACORE_EDITOR_IMGUI
        StudioFrame studioFrame;
        if (studio) {
            if (!studio->build(editor,bindings,n,controls.navigating(),controls.helpVisible(),studioFrame,uiError,
                assetBrowser.loaded()?&assetBrowser:nullptr,assetBrowser.loaded()?&assetPreview:nullptr,&mapMeshes,meshDrag.active(),renderer,options,body,dt,firstPerson.loaded()?&firstPerson:nullptr,&hands)) {
                controls.suspend(window,editor,camera);
                std::cerr<<uiError<<'\n'; return 6;
            }
            if (studioFrame.framePlayerStartRequested)
                editor.status=frameStart("manual")?"PLAYER START IN VIEW":"NO CLEAR VIEW OF PLAYER START";
            l.viewportOverride=studioFrame.viewportPixels;
            controls.setHelpVisible(studioFrame.help);
            ui={false,studioFrame.pointerBlocked,studioFrame.keyboardBlocked,studioFrame.keyboardNavigation};
            const auto v=l.viewport();
            if (studioFrame.frameRoute&&studioFrame.frameRoute->frame(camera,n.pixelWidth,n.pixelHeight,
                                                                     studioFrame.routeRegion,true)) shownW=shownH=0;
            if (studioFrame.arrangement&&(studioFrame.frameArrangement||studioFrame.arrangementOverview)) {
                ViewExtent bounds;
                if (studioFrame.arrangementOverview) {
                    for (const auto& o:editor.doc.objects) bounds.include(o,mapMeshes.localBounds(o));
                } else {
                    const auto& plan=*studioFrame.arrangement;
                    bounds=plan.previewBounds.populated?plan.previewBounds:plan.sourceBounds;
                }
                if (bounds.frame(camera,n.pixelWidth,n.pixelHeight,v,true)) shownW=shownH=0;
            }
            if (studioFrame.frameSelectionRequested && v.w>0 && v.h>0) {
                if (const auto* object=editor.object()) {
                    focusCamera(camera,*object,n.pixelWidth,n.pixelHeight,mapMeshes.localBounds(*object),&v);
                    editor.status="FOCUSED SELECTION";
                    shownW=shownH=0;
                    if (options.probe)
                        std::cout<<"NOVACORE_STUDIO_CAMERA_VIEW reason=selection id="<<object->id
                                 <<" x="<<camera.position.x<<" y="<<camera.position.y<<" z="<<camera.position.z
                                 <<" yaw="<<camera.yawDegrees<<" pitch="<<camera.pitchDegrees<<'\n'<<std::flush;
                }
            }
            // A resized/moved dock region must first be submitted before
            // its pixels become valid input coordinates.
            matchingRegion=v.w>0&&v.h>0&&std::abs(v.x-shownViewport.x)<0.5F&&
                std::abs(v.y-shownViewport.y)<0.5F&&std::abs(v.w-shownViewport.w)<0.5F&&
                std::abs(v.h-shownViewport.h)<0.5F;
        }
#endif
        bool worldWorkspace=true;
#if NOVACORE_EDITOR_IMGUI
        if (studio) worldWorkspace=studioFrame.workspace==Workspace::World;
#endif
        bool mapInput=matchingRegion&&worldWorkspace;
#if NOVACORE_EDITOR_IMGUI
        if (studio&&(studioFrame.workspaceChanged||studioFrame.arrangement)) mapInput=false;
#endif
        const WorldMeshResources* pickMeshes=nullptr;
#if NOVACORE_EDITOR_IMGUI
        if (assetPreview.active()) mapInput=false;
        else if (studio&&worldWorkspace) pickMeshes=&mapMeshes;
        std::optional<math::Vec3> dragPoint;
        bool dragFrame=false;
        const float mx=n.width?n.mouseX*static_cast<float>(n.pixelWidth)/n.width:0;
        const float my=n.height?n.mouseY*static_cast<float>(n.pixelHeight)/n.height:0;
        // Consume release and cancelled holds as well as the Content source
        // frame. None of these are fresh scene clicks.
        dragFrame=studio && (meshDrag.active() || studioFrame.dragAsset);
        if (dragFrame) {
            mapInput=false;
            dragPoint=meshDrag.update(editor,mapMeshes,studioFrame,n,shownCamera,
                matchingRegion && shownW==n.pixelWidth && shownH==n.pixelHeight,
                editorKeys.wasPressed({platform::InputControlKind::KeyboardKey,keyEscape}));
        }
#endif
        controls.update(window,editor,camera,shownCamera,n,editorKeys,l,
                        mapInput,shownW,shownH,dt,ui,pickMeshes);
#if NOVACORE_EDITOR_IMGUI
        if (studio&&controls.groupCopyRequested()) studio->requestGroupCopy();
#ifdef NOVACORE_EDITOR_PLAYTEST_PROFILE
        if (studio&&editor.request==FileRequest::Play&&editor.playtest.retry&&assetBrowser.loaded()) {
            editor.playtest.retry=false;
            if (auto error=assetBrowser.load(project_playtest::catalog,options.projectRoot)) {
                editor.request=FileRequest::None;
                editor.status="PLAY MAP BLOCKED / Cannot reload the project catalog";
                editor.playtest.error=std::string(project_playtest::catalog)+"\n"+*error;
            } else {
                services.bindPlaytestCatalog(project_playtest::catalog,assetBrowser.manifestBytes());
                assetPreview.close();
                mapMeshes.refresh(assetBrowser,editor);
            }
        }
#endif
#endif
        services.dispatch(editor);
        const auto before=renderer.backendFrameStats().submittedFrames;
        const bool hoverGizmo=mapInput&&!ui.pointerBlocked&&!ui.keyboardBlocked&&!controls.navigating()&&n.focused&&!n.relative;
        const float hoverX=hoverGizmo&&n.width?n.mouseX*static_cast<float>(n.pixelWidth)/n.width:-1;
        const float hoverY=hoverGizmo&&n.height?n.mouseY*static_cast<float>(n.pixelHeight)/n.height:-1;
        render::RenderFrameInfo frame;
        const Arrangement* draft=nullptr;
#if NOVACORE_EDITOR_IMGUI
        if (studio&&worldWorkspace) mapMeshes.refresh(assetBrowser,editor);
        draft=studioFrame.arrangement.get();
#endif
        if (worldWorkspace) frame=frameFor(editor,camera,l,!options.enabled,hoverX,hoverY,pickMeshes,draft);
        else {
            frame.clearColor={0.10F,0.11F,0.14F,1};
            frame.cpuTimingEnabled=true;
            frame.gpuTimingEnabled=true;
        }
#if NOVACORE_EDITOR_IMGUI
        bool placementPreviewDrawn=false,arrangementDrawn=false;
        if (studio&&worldWorkspace) {
            // Click-to-Place uses the same target and transform as drag.
            const bool clickPreview=!dragFrame&&editor.pendingMesh&&!controls.navigating()&&
                !n.relative&&n.focused&&matchingRegion&&shownW==n.pixelWidth&&shownH==n.pixelHeight&&
                !studioFrame.pointerBlocked&&!studioFrame.keyboardBlocked&&l.viewport().contains(mx,my);
            if (clickPreview)
                dragPoint=meshPlacementPosition(editor,&mapMeshes,shownCamera,shownW,shownH,mx,my);
            if (assetPreview.active()) frame=assetPreview.frame(n.pixelWidth,n.pixelHeight,l.viewport());
            else {
                mapMeshes.append(editor,frame,false,draft);
                if (studioFrame.arrangement)
                    arrangementDrawn=mapMeshes.appendArrangement(editor,*studioFrame.arrangement,frame);
                placementPreviewDrawn=dragPoint&&mapMeshes.appendPlacementPreview(editor,*dragPoint,frame);
                if ((clickPreview||meshDrag.previewAllowed())&&!studioFrame.workspaceChanged&&matchingRegion&&
                    l.viewport().contains(mx,my)&&!studioFrame.dropBlocked) {
                    // The same framebuffer coordinates as picking. The
                    // cross indicates validity even for a ray that misses Y=0.
                    const std::array<float,4> color=placementPreviewDrawn?
                        std::array<float,4>{0.35F,1.0F,0.55F,1.0F}:
                        std::array<float,4>{1.0F,0.36F,0.32F,1.0F};
                    frame.debugLines.push_back({mx-7,my,mx+7,my,color});
                    frame.debugLines.push_back({mx,my-7,mx,my+7,color});
                }
            }
        }
        if (studio&&studioFrame.kitPreview)
            frame=mapMeshes.kitFrame(assetPreview,n.pixelWidth,n.pixelHeight,l.viewport());
        else if (studio&&studioFrame.workspace==Workspace::Content&&assetPreview.active())
            frame=assetPreview.frame(n.pixelWidth,n.pixelHeight,l.viewport());
        if (studio&&(studioFrame.workspace==Workspace::Character||studioFrame.workspace==Workspace::Animation)) {
            auto& character=studioFrame.firstPerson?hands:body;
            character.advance(dt);
            if (character.active()) frame=character.frame(n.pixelWidth,n.pixelHeight,l.viewport());
        }
        if (studio&&worldWorkspace) studioFrame.shading.apply(frame);
        if (studio) frame.ui=std::move(studioFrame.geometry);
#endif
        if (!options.enabled) drawInputHints(frame,l,bindings,controls.navigating(),controls.helpVisible());
        renderer.beginFrame(frame); renderer.endFrame();
        const auto stats=renderer.backendFrameStats();
        if (stats.submittedFrames>before) {
#if NOVACORE_EDITOR_IMGUI
            meshDrag.submitted(placementPreviewDrawn);
            if (studio&&worldWorkspace) {
                bool previewReady=false;
                if ((arrangementDrawn||studioFrame.costPreview||studioFrame.surfacePreview)&&
                    stats.swapchainReady&&!stats.pipelineCreateFailureCount&&
                    stats.lastWorldMeshCount==frame.worldMeshes.size()&&stats.lastWorldBoxCount==frame.worldBoxes.size()) {
                    const auto resources=renderer.meshResourceStats();
                    previewReady=resources.failedResources==0&&resources.pendingUploadResources==0;
                }
                studio->submittedWorld(studioFrame,camera,stats.swapchainWidth,stats.swapchainHeight,previewReady);
                if (options.probe&&arrangementDrawn&&previewReady&&reportedGroup.lock()!=studioFrame.arrangement) {
                    reportedGroup=studioFrame.arrangement;
                    const auto& active=draft->objects.back();
                    const auto* mesh=std::get_if<WorldMeshInstance>(&active.data);
                    std::ostringstream report;
                    report.imbue(std::locale::classic());
                    report<<std::setprecision(9)<<"NOVACORE_STUDIO_GROUP_PREVIEW count="<<draft->objects.size()
                          <<" drawn="<<draft->objects.size()
                          <<" active="<<active.id<<" x="<<active.position.x<<" y="<<active.position.y
                          <<" z="<<active.position.z<<" yaw="<<(mesh?mesh->rotationDegrees.y:0.F);
                    std::cout<<report.str()<<'\n'<<std::flush;
                }
            }
#endif
            shownCamera=camera; shownW=stats.swapchainWidth; shownH=stats.swapchainHeight;
            shownViewport=l.viewport();
        }
        if (renderer.backendName()!="vulkan-world") { std::cerr<<"Vulkan backend lost\n"; return 2; }
        // Readiness is a process protocol, not an incidental logger message.
        // Require a new submitted frame, matching framebuffer, actual scene
        // and UI submissions, and no pipeline creation failure. Empty maps
        // are valid; their grid and inspector still have to render.
        const bool uiReady=options.enabled?
            (stats.uiGeometryReady&&!frame.ui.commands.empty()&&stats.lastUiGeometryDrawCount==frame.ui.commands.size()&&
             l.viewport().w>0&&l.viewport().h>0):
            (stats.lastUiRectCount>0&&stats.lastUiTextCount>0);
        bool frameReady=stats.submittedFrames>before && stats.submittedFrames>=3 &&
            stats.swapchainReady && stats.swapchainWidth==n.pixelWidth && stats.swapchainHeight==n.pixelHeight &&
            stats.lastWorldBoxCount==frame.worldBoxes.size() &&
            stats.lastWorldLineCount==frame.worldLines.size() && (!worldWorkspace||stats.lastWorldLineCount>0) &&
            uiReady && !stats.pipelineCreateFailureCount;
#if NOVACORE_EDITOR_IMGUI
        if (vulkanSmoke&&studio) {
            const auto resources=renderer.meshResourceStats();
            if (!mapMeshes.error().empty()) {
                std::cerr<<"Studio smoke map mesh: "<<mapMeshes.error()<<'\n'; return 7;
            }
            if (resources.failedResources!=0) {
                std::cerr<<"Studio smoke failed to upload "<<resources.failedResources<<" mesh resources\n"; return 7;
            }
            if (options.workspace==Workspace::Animation) {
                const auto& rig=studioFrame.firstPerson?hands:body;
                const auto* asset=rig.animationAsset();
                if (rig.active() && firstPersonCatalog && !rig.hasEye) {
                    std::cerr<<"Animation smoke fell back to a body rig instead of the first-person rig\n";
                    return 7;
                }
                frameReady=frameReady && studioFrame.workspace==Workspace::Animation && !editor.dirty &&
                    rig.drawable() && asset && !asset->skeleton.joints.empty() && !asset->clips.empty() &&
                    resources.pendingUploadResources==0 && !frame.worldMeshes.empty() &&
                    stats.lastWorldMeshCount==frame.worldMeshes.size() && stats.worldMeshVisibility.indexedDraws>0;
            } else if (options.workspace==Workspace::Content) {
                // Content does not submit the map. Wait for the actual searchable
                // catalog, not the frame that creates the docking host.
                if (assetBrowser.records().empty()) {
                    std::cerr<<"Content smoke loaded an empty catalog\n"; return 7;
                }
                const auto searchVisible=std::ranges::any_of(studioFrame.probes,[](const auto& widget) {
                    return widget.id=="asset-search" && widget.logicalRect.w>0 && widget.logicalRect.h>0;
                });
                frameReady=frameReady && studioFrame.workspace==Workspace::Content && searchVisible &&
                    !editor.dirty && resources.pendingUploadResources==0;
            } else {
                frameReady=frameReady&&resources.pendingUploadResources==0&&
                    resources.residentResources==mapMeshes.count()&&stats.lastWorldMeshCount==authoredMeshes&&
                    stats.worldMeshVisibility.residentInstances==authoredMeshes;
            }
        }
        if (frameReady&&assetPreview.active()) {
            const auto resources=renderer.meshResourceStats();
            if (resources.failedResources) {
                assetPreview.close();
                editor.status="Asset preview GPU upload failed";
            } else if (resources.residentResources==mapMeshes.count()+1&&stats.lastWorldMeshCount==1&&reportedAsset!=assetPreview.assetId()) {
                reportedAsset=assetPreview.assetId();
                std::cout<<"NOVACORE_STUDIO_ASSET_PREVIEW asset="<<reportedAsset
                         <<" resident="<<resources.residentResources<<" vertices="<<resources.totalVertices
                         <<" indices="<<resources.totalIndices<<'\n'<<std::flush;
            }
        } else if (!assetPreview.active()) reportedAsset.clear();
        if (!placementPreviewDrawn) lastPlacementReport.clear();
        if (frameReady&&studio&&options.probe&&placementPreviewDrawn&&editor.pendingMesh&&dragPoint&&
            stats.lastWorldMeshCount==frame.worldMeshes.size()) {
            const auto resources=renderer.meshResourceStats();
            if (resources.failedResources==0&&resources.residentResources==mapMeshes.count()) {
                std::ostringstream report;
                report.imbue(std::locale::classic());
                report<<std::setprecision(9)<<"NOVACORE_STUDIO_PLACEMENT_PREVIEW asset="<<editor.pendingMesh->assetId
                    <<" yaw="<<editor.placement.yawDegrees<<" x="<<dragPoint->x
                    <<" y="<<dragPoint->y<<" z="<<dragPoint->z;
                const auto line=report.str();
                if (line!=lastPlacementReport) {
                    std::cout<<line<<'\n'<<std::flush;
                    lastPlacementReport=line;
                }
            }
        }
        if (frameReady&&studio&&worldWorkspace&&!assetPreview.active()&&!dragFrame&&!placementPreviewDrawn) {
            const auto resources=renderer.meshResourceStats();
            if (mapMeshes.error().empty()&&resources.failedResources==0&&resources.residentResources==mapMeshes.count()&&
                stats.lastWorldMeshCount==frame.worldMeshes.size()&&reportedInstances!=frame.worldMeshes.size()) {
                reportedInstances=frame.worldMeshes.size();
                std::cout<<"NOVACORE_STUDIO_MAP_MESHES instances="<<reportedInstances<<" resources="<<mapMeshes.count()<<'\n'<<std::flush;
            }
        }
        const auto& character=studioFrame.firstPerson?hands:body;
        if (frameReady&&studio&&options.probe&&
            (studioFrame.workspace==Workspace::Character||studioFrame.workspace==Workspace::Animation)&&character.drawable()&&
            stats.lastWorldMeshCount==frame.worldMeshes.size()&&stats.worldMeshVisibility.indexedDraws>0) {
            const auto resources=renderer.meshResourceStats();
            if (resources.failedResources==0&&resources.pendingUploadResources==0) {
                std::ostringstream report;
                report.imbue(std::locale::classic());
                const auto* asset=character.animationAsset();
                report<<std::setprecision(8)<<"NOVACORE_STUDIO_CHARACTER asset="<<character.id()
                    <<" joints="<<asset->skeleton.joints.size()<<" clips="<<asset->clips.size()
                    <<" clip="<<character.clip()<<" time="<<character.time()<<" deformation="<<character.deformationHash()
                    <<" vertex_updates="<<resources.dynamicVertexUpdateSuccessCount;
                const auto line=report.str();
                if (line!=lastCharacterReport) { std::cout<<line<<'\n'<<std::flush; lastCharacterReport=line; }
            }
        } else if (!studio||(studioFrame.workspace!=Workspace::Character&&studioFrame.workspace!=Workspace::Animation)) lastCharacterReport.clear();
        if (frameReady&&studio&&options.probe) {
            const std::string workspaceName(workspaceKey(studioFrame.workspace));
            if (workspaceName!=lastWorkspaceReport) {
                std::cout<<"NOVACORE_STUDIO_WORKSPACE "<<workspaceName<<" frames="<<stats.submittedFrames
                    <<" objects="<<editor.doc.objects.size()<<" dirty="<<editor.dirty<<'\n'<<std::flush;
                lastWorkspaceReport=workspaceName;
            }
            if (worldWorkspace) {
                std::ostringstream renderReport;
                renderReport.imbue(std::locale::classic());
                renderReport<<"NOVACORE_STUDIO_RENDER sky="<<frame.sky.enabled<<" sky_draws="<<stats.lastSkyDrawCount
                    <<" shadows="<<frame.directionalShadows.enabled<<" shadow_px="
                    <<(stats.directionalShadowsReady?stats.directionalShadowResolution:0)
                    <<" shadow_draws="<<stats.lastDirectionalShadowCasterDrawCount
                    <<" fxaa="<<stats.fxaaRequested<<" fxaa_active="<<stats.fxaaActive
                    <<" maps="<<frame.materialTexturesEnabled<<" map_draws="<<stats.lastMaterialTextureDrawCount
                    <<" reflections="<<frame.skyEnvironmentReflectionsEnabled
                    <<" reflection_draws="<<stats.lastSkyEnvironmentDrawCount
                    <<" haze_density="<<frame.lighting.heightFog.density<<" dirty="<<editor.dirty
                    <<" lighting="<<studioLightingPresetLabel(studioFrame.shading.lightingPreset)
                    <<" exposure="<<frame.sky.exposure;
#if defined(NOVACORE_RENDER_HAS_MATERIAL_ANISOTROPY)
                renderReport<<" anisotropy="<<stats.materialAnisotropyEnabled
                    <<" anisotropic_draws="<<stats.lastMaterialAnisotropicDrawCount;
#endif
                const auto line=renderReport.str();
                if (line!=lastRenderReport) {
                    std::cout<<line<<'\n'<<std::flush;
                    lastRenderReport=line;
                }
            } else lastRenderReport.clear();
            std::ostringstream report;
            report.imbue(std::locale::classic());
            report<<std::fixed<<std::setprecision(1);
            report<<"NOVACORE_STUDIO_WIDGETS";
            for (const auto& widget:studioFrame.probes) {
                const auto r=widget.logicalRect;
                report<<' '<<widget.id<<'='<<r.x<<','<<r.y<<','<<r.w<<','<<r.h;
            }
            const auto line=report.str();
            if (line!=lastProbeReport) {
                std::cout<<line<<'\n'<<std::flush;
                lastProbeReport=line;
            }
        }
#endif
        if (frameReady && !readyAnnounced) {
            std::cout<<"NOVACORE_EDITOR_READY backend=vulkan-world frames="<<stats.submittedFrames
                     <<" boxes="<<stats.lastWorldBoxCount<<" lines="<<stats.lastWorldLineCount
                     <<" extent="<<stats.swapchainWidth<<"x"<<stats.swapchainHeight<<'\n'<<std::flush;
            if (options.enabled) {
                const auto v=l.viewport();
                std::cout<<"NOVACORE_STUDIO_READY ui_draws="<<stats.lastUiGeometryDrawCount
                         <<" viewport="<<v.x<<","<<v.y<<","<<v.w<<","<<v.h<<'\n'<<std::flush;
            }
            readyAnnounced=true;
        }
        if (vulkanSmoke && frameReady && (options.enabled||stats.lastWorldBoxCount>0)) {
#if NOVACORE_EDITOR_IMGUI
            if (studio) {
                std::cout<<"NOVACORE_STUDIO_PROJECT world="<<editor.doc.id<<" objects="<<editor.doc.objects.size()
                         <<" catalog_records="<<assetBrowser.records().size()
                         <<" mesh_instances="<<stats.worldMeshVisibility.residentInstances
                         <<" mesh_resources="<<mapMeshes.count()<<'\n';
            }
#endif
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
