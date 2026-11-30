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
    "${CMAKE_CURRENT_LIST_DIR}/ui/InputHints.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/document/EditorSession.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/document/WorldFile.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/ui/EditorPanels.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/viewport/EditorViewport.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/platform/EditorPlatform.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/project/PlaytestLaunch.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/EditorContracts.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/tests/InputContracts.cpp"
)
target_include_directories(novacore_world_editor PRIVATE "${CMAKE_CURRENT_LIST_DIR}")
target_link_libraries(novacore_world_editor PRIVATE Novacore::Engine)
novacore_copy_mingw_runtime(novacore_world_editor)

if(NOVACORE_BUILD_TESTS)
    add_test(NAME novacore_world_editor_cpu COMMAND novacore_world_editor --self-test)
    add_test(NAME novacore_world_editor_help COMMAND novacore_world_editor --help)
    add_test(NAME novacore_world_editor_input COMMAND novacore_world_editor --input-test)
endif()
