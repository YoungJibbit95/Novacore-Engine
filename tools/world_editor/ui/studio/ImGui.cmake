# Optional editor-only dependency. No ImGui types or link dependencies escape
# into Novacore::Engine, the server, or the game runtime.
include(FetchContent)
FetchContent_Declare(novacore_editor_imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG 4806a1924ff6181180bf5e4b8b79ab4394118875 # v1.91.9b-docking
    GIT_SHALLOW FALSE
    GIT_SUBMODULES ""
)
FetchContent_MakeAvailable(novacore_editor_imgui)
add_library(novacore_editor_imgui STATIC
    "${novacore_editor_imgui_SOURCE_DIR}/imgui.cpp"
    "${novacore_editor_imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${novacore_editor_imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${novacore_editor_imgui_SOURCE_DIR}/imgui_widgets.cpp"
    "${novacore_editor_imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp"
)
target_include_directories(novacore_editor_imgui SYSTEM PUBLIC
    "${novacore_editor_imgui_SOURCE_DIR}"
    "${novacore_editor_imgui_SOURCE_DIR}/backends"
)
target_link_libraries(novacore_editor_imgui PRIVATE "${NOVACORE_SDL3_TARGET}")
target_link_libraries(novacore_world_editor PRIVATE novacore_editor_imgui)
