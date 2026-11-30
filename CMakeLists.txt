cmake_minimum_required(VERSION 3.27)

project(NovaCore
    VERSION 0.1.0
    DESCRIPTION "Ground-up C++23 Vulkan-first FPS Engine"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/EHsc)
endif()

include(FetchContent)

option(NOVACORE_ENABLE_SDL3 "Enable SDL3 platform window/input backend when available" ON)
option(NOVACORE_FETCH_SDL3 "Fetch and build SDL3 when no installed SDL3 package is found" ON)
option(NOVACORE_ENABLE_VULKAN "Enable Vulkan renderer backend when available" ON)
option(NOVACORE_BUILD_SERVER "Build the NovaCore dedicated server executable" ON)
option(NOVACORE_BUILD_SANDBOX "Build the standalone NovaCore engine sandbox executable" ON)
option(NOVACORE_BUILD_TESTS "Build NovaCore contract and integration test suites" ON)
option(NOVACORE_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
set(NOVACORE_SDL3_FETCH_TAG "release-3.2.22" CACHE STRING "SDL3 git tag used by the CMake FetchContent fallback")
set(NOVACORE_SHADER_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/novacore/shaders")

function(novacore_copy_mingw_runtime target_name)
    if(NOT MINGW)
        return()
    endif()

    get_filename_component(NOVACORE_MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    foreach(runtime_dll IN ITEMS
        libatomic-1.dll
        libgcc_s_seh-1.dll
        libgomp-1.dll
        libssp-0.dll
        libstdc++-6.dll
        libwinpthread-1.dll
    )
        if(EXISTS "${NOVACORE_MINGW_BIN_DIR}/${runtime_dll}")
            add_custom_command(TARGET ${target_name} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${NOVACORE_MINGW_BIN_DIR}/${runtime_dll}"
                    "$<TARGET_FILE_DIR:${target_name}>/${runtime_dll}"
                VERBATIM
            )
        endif()
    endforeach()
endfunction()

add_library(novacore_engine
    engine/src/animation/AnimationClip.cpp
    engine/src/animation/AnimationRuntime.cpp
    engine/src/animation/AnimationTypes.cpp
    engine/src/animation/Skeleton.cpp
    engine/src/assets/GltfAnimationBridge.cpp
    engine/src/assets/GltfDocument.cpp
    engine/src/assets/GltfMetadata.cpp
    engine/src/assets/ImageDecoder.cpp
    engine/src/assets/AssetManifest.cpp
    engine/src/assets/AssetRegistry.cpp
    engine/src/assets/AssetStreamer.cpp
    engine/src/assets/AssetTypes.cpp
    engine/src/core/Application.cpp
    engine/src/core/Config.cpp
    engine/src/core/ConfigDocument.cpp
    engine/src/core/ConfigRegistry.cpp
    engine/src/core/FixedStep.cpp
    engine/src/core/Log.cpp
    engine/src/ecs/World.cpp
    engine/src/io/FileSystem.cpp
    engine/src/net/BitStream.cpp
    engine/src/net/Client.cpp
    engine/src/net/LocalDatagram.cpp
    engine/src/net/Loopback.cpp
    engine/src/net/Protocol.cpp
    engine/src/net/Server.cpp
    engine/src/net/SnapshotReplication.cpp
    engine/src/physics/CharacterController.cpp
    engine/src/physics/MovementSimulation.cpp
    engine/src/physics/PhysicsSystem.cpp
    engine/src/platform/AudioOutput.cpp
    engine/src/platform/InputAction.cpp
    engine/src/platform/Input.cpp
    engine/src/platform/Window.cpp
    engine/src/render/Mesh.cpp
    engine/src/render/UiDrawData.cpp
    engine/src/render/VulkanUiRenderer.cpp
    engine/src/render/VulkanDirectionalShadowMap.cpp
    engine/src/render/VulkanBloom.cpp
    engine/src/render/VulkanMaterialTextures.cpp
    engine/src/render/SkyEnvironment.cpp
    engine/src/render/Renderer.cpp
    engine/src/render/VulkanBackend.cpp
    engine/src/render/VulkanDiagnostics.cpp
    engine/src/render/vulkan/device/VulkanDeviceCapabilities.cpp
    engine/src/render/vulkan/device/VulkanDeviceContext.cpp
    engine/src/render/ShaderModule.cpp
    engine/src/render/vulkan/pipelines/SkyPipelines.cpp
    engine/src/render/vulkan/pipelines/ShadowPipelines.cpp
    engine/src/render/vulkan/pipelines/WorldGeometryPipelines.cpp
    engine/src/render/vulkan/pipelines/MeshPipelines.cpp
    engine/src/render/vulkan/pipelines/UiPipelines.cpp
    engine/src/render/vulkan/pipelines/SkinningPipeline.cpp
    engine/src/render/vulkan/presentation/VulkanSwapchain.cpp
    engine/src/render/vulkan/presentation/VulkanRenderTargets.cpp
    engine/src/render/vulkan/resources/VulkanBufferOperations.cpp
    engine/src/render/vulkan/resources/VulkanTransferCommands.cpp
    engine/src/render/vulkan/resources/VulkanBufferUploader.cpp
    engine/src/render/vulkan/passes/DebugOverlayPass.cpp
    engine/src/render/vulkan/passes/environment/EnvironmentPass.cpp
    engine/src/render/VulkanRuntime.cpp
    engine/src/sandbox/EngineSandbox.cpp
)

target_include_directories(novacore_engine
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/engine/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(novacore_engine PUBLIC cxx_std_23)
target_include_directories(novacore_engine SYSTEM PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/third_party/stb")
add_library(Novacore::Engine ALIAS novacore_engine)
if(WIN32)
    target_link_libraries(novacore_engine PRIVATE ws2_32)
endif()
set_target_properties(novacore_engine PROPERTIES EXPORT_NAME Engine)

if(MSVC)
    target_compile_options(novacore_engine PRIVATE /W4 /permissive-)
    if(NOVACORE_WARNINGS_AS_ERRORS)
        target_compile_options(novacore_engine PRIVATE /WX)
    endif()
else()
    target_compile_options(novacore_engine PRIVATE -Wall -Wextra -Wpedantic)
    if(NOVACORE_WARNINGS_AS_ERRORS)
        target_compile_options(novacore_engine PRIVATE -Werror)
    endif()
endif()

set(NOVACORE_HAS_SDL3 0)
set(NOVACORE_SDL3_TARGET "")
if(NOVACORE_ENABLE_SDL3)
    find_package(SDL3 CONFIG QUIET)

    if(NOT SDL3_FOUND AND NOVACORE_FETCH_SDL3)
        message(STATUS "SDL3 package was not found. Fetching SDL3 ${NOVACORE_SDL3_FETCH_TAG} for visible dev builds.")
        set(SDL_SHARED OFF CACHE BOOL "Build SDL3 shared library" FORCE)
        set(SDL_STATIC ON CACHE BOOL "Build SDL3 static library" FORCE)
        set(SDL_TEST_LIBRARY OFF CACHE BOOL "Build SDL3 test library" FORCE)
        set(SDL_TESTS OFF CACHE BOOL "Build SDL3 tests" FORCE)
        set(SDL_INSTALL OFF CACHE BOOL "Install SDL3" FORCE)
        FetchContent_Declare(
            SDL3
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG ${NOVACORE_SDL3_FETCH_TAG}
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(SDL3)
    endif()

    foreach(candidate IN ITEMS SDL3::SDL3 SDL3::SDL3-static SDL3::SDL3-shared SDL3-static SDL3-shared)
        if(NOT NOVACORE_SDL3_TARGET AND TARGET "${candidate}")
            set(NOVACORE_SDL3_TARGET "${candidate}")
        endif()
    endforeach()

    if(NOVACORE_SDL3_TARGET)
        set(NOVACORE_HAS_SDL3 1)
        target_link_libraries(novacore_engine PUBLIC "$<BUILD_INTERFACE:${NOVACORE_SDL3_TARGET}>")
        message(STATUS "NovaCore SDL3 platform backend enabled via ${NOVACORE_SDL3_TARGET}.")
    else()
        message(WARNING "SDL3 was not found or fetched. Building with headless platform fallback.")
    endif()
endif()

set(NOVACORE_HAS_VULKAN 0)
if(NOVACORE_ENABLE_VULKAN)
    find_package(Vulkan QUIET)
    if(Vulkan_FOUND)
        set(NOVACORE_HAS_VULKAN 1)
        target_link_libraries(novacore_engine PUBLIC Vulkan::Vulkan)

        if(Vulkan_GLSLC_EXECUTABLE)
            set(NOVACORE_SHADER_SPV_FILES "")
            foreach(shader_source IN ITEMS
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/debug_triangle.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/debug_triangle.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/sky.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/sky.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/bloom.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/contact_shadow.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/contact_shadow.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_line.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_line.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/skin_mesh.comp"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/shadow_mesh.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/shadow_box.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_shadowed.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_shadowed.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_shadowed.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_shadowed.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured_shadowed.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured_shadowed.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured_environment.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured_shadowed_environment.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/ui_geometry.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/ui_geometry.frag"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/ui_rect.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/ui_line.vert"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/ui_flat.frag"
            )
                get_filename_component(shader_name "${shader_source}" NAME)
                set(shader_output "${NOVACORE_SHADER_BINARY_DIR}/${shader_name}.spv")
                add_custom_command(
                    OUTPUT "${shader_output}"
                    COMMAND ${CMAKE_COMMAND} -E make_directory "${NOVACORE_SHADER_BINARY_DIR}"
                    COMMAND "${Vulkan_GLSLC_EXECUTABLE}" -O "${shader_source}" -o "${shader_output}"
                    DEPENDS "${shader_source}"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/box_geometry.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_vert.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_vert.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_frag.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/shadow_data.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/shadow_sampling.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_frame.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_filter.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/height_fog.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_textures.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_direct_light.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_environment.glsl"
                    VERBATIM
                )
                list(APPEND NOVACORE_SHADER_SPV_FILES "${shader_output}")
            endforeach()

            add_custom_target(novacore_shaders DEPENDS ${NOVACORE_SHADER_SPV_FILES})
            add_dependencies(novacore_engine novacore_shaders)
            message(STATUS "NovaCore Vulkan shader compilation enabled via ${Vulkan_GLSLC_EXECUTABLE}.")
        else()
            message(WARNING "Vulkan SDK was found, but glslc was not found. Vulkan backend will run without compiled debug shaders.")
        endif()
    else()
        message(WARNING "Vulkan SDK was not found. Building with null renderer fallback.")
    endif()
endif()

target_compile_definitions(novacore_engine
    PUBLIC
        NOVACORE_UI_GEOMETRY_API=1
        NOVACORE_HAS_SDL3=${NOVACORE_HAS_SDL3}
        NOVACORE_HAS_VULKAN=${NOVACORE_HAS_VULKAN}
        NOVACORE_PROJECT_VERSION="${PROJECT_VERSION}"
        NOVACORE_SHADER_BINARY_DIR="${NOVACORE_SHADER_BINARY_DIR}"
)

if(NOVACORE_BUILD_SERVER)
    add_executable(novacore_server server/src/main.cpp)
    target_link_libraries(novacore_server PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_server)
endif()

if(NOVACORE_BUILD_SANDBOX)
    add_executable(novacore_engine_sandbox sandbox/src/main.cpp)
    target_link_libraries(novacore_engine_sandbox PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_engine_sandbox)
endif()

if(PROJECT_IS_TOP_LEVEL)
    add_executable(novacore_asset_inspect EXCLUDE_FROM_ALL tools/asset_inspect.cpp)
    target_link_libraries(novacore_asset_inspect PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_asset_inspect)
endif()

enable_testing()

include(cmake/Physics.cmake)

if(NOVACORE_BUILD_TESTS)
    add_executable(novacore_studio_upload_probe EXCLUDE_FROM_ALL tests/studio_upload_probe.cpp)
    target_link_libraries(novacore_studio_upload_probe PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_studio_upload_probe)

    add_executable(novacore_studio_swapchain_probe EXCLUDE_FROM_ALL tests/studio_swapchain_probe.cpp)
    target_link_libraries(novacore_studio_swapchain_probe PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_studio_swapchain_probe)

    add_executable(novacore_studio_pipeline_probe EXCLUDE_FROM_ALL tests/studio_pipeline_probe.cpp)
    target_link_libraries(novacore_studio_pipeline_probe PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_studio_pipeline_probe)

    add_executable(novacore_surface_inspection_probe EXCLUDE_FROM_ALL tests/surface_inspection_probe.cpp)
    target_link_libraries(novacore_surface_inspection_probe PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_surface_inspection_probe)

    add_executable(novacore_vulkan_transfer_completion_tests tests/vulkan_transfer_completion_tests.cpp)
    novacore_copy_mingw_runtime(novacore_vulkan_transfer_completion_tests)
    add_test(NAME novacore_vulkan_transfer_completion_tests COMMAND novacore_vulkan_transfer_completion_tests)

    add_executable(novacore_vulkan_enumeration_tests tests/vulkan_enumeration_tests.cpp)
    novacore_copy_mingw_runtime(novacore_vulkan_enumeration_tests)
    add_test(NAME novacore_vulkan_enumeration_tests COMMAND novacore_vulkan_enumeration_tests)

    add_executable(novacore_vulkan_backend_lifetime_tests tests/vulkan_backend_lifetime_tests.cpp)
    target_link_libraries(novacore_vulkan_backend_lifetime_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_vulkan_backend_lifetime_tests)
    add_test(NAME novacore_vulkan_backend_lifetime_tests COMMAND novacore_vulkan_backend_lifetime_tests)

    add_executable(novacore_render_normal_tests tests/render_normal_tests.cpp)
    target_link_libraries(novacore_render_normal_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_render_normal_tests)
    add_test(NAME novacore_render_normal_tests COMMAND novacore_render_normal_tests)

    add_executable(novacore_render_projection_tests tests/render_projection_tests.cpp)
    target_link_libraries(novacore_render_projection_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_render_projection_tests)
    add_test(NAME novacore_render_projection_tests COMMAND novacore_render_projection_tests)

    add_executable(novacore_directional_shadow_tests tests/directional_shadow_tests.cpp)
    target_link_libraries(novacore_directional_shadow_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_directional_shadow_tests)
    add_test(NAME novacore_directional_shadow_tests COMMAND novacore_directional_shadow_tests)

    add_executable(novacore_gltf_material_texture_tests tests/gltf_material_texture_tests.cpp)
    target_link_libraries(novacore_gltf_material_texture_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_gltf_material_texture_tests)
    add_test(NAME novacore_gltf_material_texture_tests COMMAND novacore_gltf_material_texture_tests)
    add_executable(novacore_sky_environment_tests tests/sky_environment_tests.cpp)
    target_link_libraries(novacore_sky_environment_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_sky_environment_tests)
    add_test(NAME novacore_sky_environment_tests COMMAND novacore_sky_environment_tests)

    add_executable(novacore_smoke_tests tests/novacore_smoke_tests.cpp)
    target_link_libraries(novacore_smoke_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_smoke_tests)
    add_test(NAME novacore_smoke_tests COMMAND novacore_smoke_tests)

    if(TARGET novacore_shaders)
        # Explicitly run this diagnostic on a free GPU. The regular CTest suite can remain headless and GPU-free.
        add_executable(novacore_vulkan_skinning_parity_tests EXCLUDE_FROM_ALL tests/vulkan_skinning_parity_tests.cpp)
        target_link_libraries(novacore_vulkan_skinning_parity_tests PRIVATE novacore_engine Vulkan::Vulkan)
        add_dependencies(novacore_vulkan_skinning_parity_tests novacore_shaders)
        novacore_copy_mingw_runtime(novacore_vulkan_skinning_parity_tests)
    endif()

    add_executable(novacore_animation_runtime_tests tests/animation_runtime_tests.cpp)
    target_link_libraries(novacore_animation_runtime_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_animation_runtime_tests)
    add_test(NAME novacore_animation_runtime_tests COMMAND novacore_animation_runtime_tests)

    add_executable(novacore_gltf_animation_import_tests tests/gltf_animation_import_tests.cpp)
    target_link_libraries(novacore_gltf_animation_import_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_gltf_animation_import_tests)
    add_test(NAME novacore_gltf_animation_import_tests COMMAND novacore_gltf_animation_import_tests)

    add_executable(novacore_netcode_tests tests/netcode_tests.cpp)
    target_link_libraries(novacore_netcode_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_netcode_tests)
    add_test(NAME novacore_netcode_tests COMMAND novacore_netcode_tests)

    add_executable(novacore_physics_kcc_tests tests/physics_kcc_tests.cpp)
    target_link_libraries(novacore_physics_kcc_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_physics_kcc_tests)
    add_test(NAME novacore_physics_kcc_tests COMMAND novacore_physics_kcc_tests)
endif()

include(CMakePackageConfigHelpers)
install(FILES third_party/stb/LICENSE third_party/stb/README.md DESTINATION share/Novacore/licenses/stb)

install(
    TARGETS novacore_engine
    EXPORT NovacoreTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(
    DIRECTORY engine/include/
    DESTINATION include
)

install(
    EXPORT NovacoreTargets
    NAMESPACE Novacore::
    DESTINATION lib/cmake/Novacore
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/NovacoreConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/NovacoreConfig.cmake
    INSTALL_DESTINATION lib/cmake/Novacore
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/NovacoreConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/NovacoreConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/NovacoreConfigVersion.cmake
    DESTINATION lib/cmake/Novacore
)
