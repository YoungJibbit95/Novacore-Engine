# Included from the engine root to preserve the existing executable path in
# standalone builds and when NovaCore is a game subdirectory.
if(NOT NOVACORE_BUILD_WORLD_EDITOR)
    return()
endif()

if(NOVACORE_REQUIRE_EDITOR_NATIVE AND (NOT NOVACORE_HAS_SDL3 OR NOT NOVACORE_HAS_VULKAN OR NOT Vulkan_GLSLC_EXECUTABLE))
    message(FATAL_ERROR "Native editor requires SDL3, Vulkan and glslc")
endif()

add_executable(novacore_world_editor)
target_sources(novacore_world_editor PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/main.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/app/EditorApplication.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/input/EditorKeymap.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/input/InputRouting.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/input/EditorCommands.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/input/EditorControls.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/viewport/EditorCamera.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/viewport/MeshPlacement.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/viewport/MeshPicking.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/ui/InputHints.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/assets/Meadow.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/document/EditorSession.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/document/BuildingSelection.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/document/Selection.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/document/MeshReplacement.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/document/TransformEdit.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/construction/WallTool.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/construction/PartitionGeometry.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/construction/PartitionRun.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/construction/PartitionPreview.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/PoseTake.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/PoseTakeFile.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/construction/RoomTool.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/viewport/gizmos/TransformGizmo.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/document/WorldFile.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/ui/EditorPanels.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/viewport/EditorViewport.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/platform/EditorPlatform.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/project/PlaytestLaunch.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/EditorContracts.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/PartitionContracts.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/PoseTakeContracts.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/SelectionContracts.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/InputContracts.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/assets/AssetBrowser.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/assets/MapAssetUsage.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/MapAssetContracts.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/assets/CatalogThumbnails.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/assets/AssetPreview.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/assets/WorldMeshResources.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/assets/MeshSwapPreview.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/MeshReplacementContracts.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/AssetBrowserContracts.cpp"
)
target_include_directories(novacore_world_editor PRIVATE "${CMAKE_CURRENT_LIST_DIR}")
target_link_libraries(novacore_world_editor PRIVATE Novacore::Engine)
novacore_copy_mingw_runtime(novacore_world_editor)

option(NOVACORE_EDITOR_IMGUI "Build the optional native docked Studio UI candidate" OFF)
target_compile_definitions(novacore_world_editor PRIVATE NOVACORE_EDITOR_IMGUI=$<BOOL:${NOVACORE_EDITOR_IMGUI}>)
if(NOVACORE_EDITOR_IMGUI)
    if(NOT NOVACORE_HAS_SDL3 OR NOT NOVACORE_HAS_VULKAN OR NOT Vulkan_GLSLC_EXECUTABLE)
        message(FATAL_ERROR "Studio UI requires native SDL3, Vulkan and glslc")
    endif()
    include("${CMAKE_CURRENT_LIST_DIR}/ui/studio/ImGui.cmake")
    # Keep both licenses and the upstream Git blob manifest beside the binaries.
    set(studio_fonts "")
    foreach(font IN ITEMS Manrope.ttf Manrope-OFL.txt Sora.ttf Sora-OFL.txt manifest.jsonl)
        list(APPEND studio_fonts "${CMAKE_CURRENT_LIST_DIR}/studio-fonts/${font}")
    endforeach()
    set_property(TARGET novacore_world_editor APPEND PROPERTY LINK_DEPENDS "${studio_fonts}")
    add_custom_command(TARGET novacore_world_editor POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:novacore_world_editor>/studio-fonts"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${studio_fonts} "$<TARGET_FILE_DIR:novacore_world_editor>/studio-fonts"
        VERBATIM)
    install(FILES ${studio_fonts} DESTINATION bin/studio-fonts COMPONENT Studio EXCLUDE_FROM_ALL)
    unset(studio_fonts)
    target_sources(novacore_world_editor PRIVATE
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioDrawData.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioTheme.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioAgent.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioAgentDialog.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tests/StudioAgentContracts.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioChrome.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioDockLayout.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioPanels.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioConstruction.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioMeshAudit.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioReplacement.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioNumericField.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioMeadow.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioAssetBrowser.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioUi.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioLightingPreview.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ui/studio/StudioShading.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/WorkspaceTabs.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/CharacterPreview.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/CharacterGrip.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/CharacterGripInspector.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/CharacterWorkspace.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/CharacterTimeline.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/TakeInspector.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/character/TakeKeys.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tests/TakeInspectorContracts.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/workspaces/diagnostics/DiagnosticsWorkspace.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/platform/StudioEventQueue.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tests/StudioUiContracts.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tests/StudioConstructionContracts.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tests/SceneHierarchyContracts.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tests/StudioLightingContracts.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tests/StudioShadingContracts.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tests/CharacterPoseContracts.cpp"
    )
endif()

if(NOVACORE_BUILD_TESTS)
    add_test(NAME novacore_world_editor_cpu COMMAND novacore_world_editor --self-test)
    add_test(NAME novacore_world_editor_help COMMAND novacore_world_editor --help)
    add_test(NAME novacore_world_editor_input COMMAND novacore_world_editor --input-test)
    add_test(NAME novacore_world_editor_assets COMMAND novacore_world_editor --asset-test)
    if(NOVACORE_EDITOR_IMGUI)
        add_test(NAME novacore_world_editor_studio_ui COMMAND novacore_world_editor --studio-ui-test)
    endif()
endif()
