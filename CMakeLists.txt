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
option(NOVACORE_BUILD_WORLD_EDITOR "Build the optional native World Editor candidate" OFF)
option(NOVACORE_REQUIRE_EDITOR_NATIVE "Fail editor configuration unless SDL3, Vulkan and glslc are available" OFF)
option(NOVACORE_BUILD_TESTS "Build NovaCore contract and integration test suites" ON)
option(NOVACORE_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
set(NOVACORE_SDL3_FETCH_TAG "release-3.2.22" CACHE STRING "SDL3 git tag used by the CMake FetchContent fallback")
set(NOVACORE_SHADER_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/novacore/shaders")
option(NOVACORE_PORTABLE_SHADERS "Read staged SPIR-V from shaders/ under the application working directory" OFF)
set(novacore_runtime_shaders "${NOVACORE_SHADER_BINARY_DIR}")
if(NOVACORE_PORTABLE_SHADERS)
    set(novacore_runtime_shaders "shaders")
endif()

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

add_library(novacore_engine STATIC)

# Subsystem source organization. Each subsystem declares its own sources via
# target_sources on the novacore_engine target. This keeps source lists
# coherent, reviewable, and owned by the responsible subsystem directory.
include(engine/src/core/CMakeLists.txt)
include(engine/src/ecs/CMakeLists.txt)
include(engine/src/platform/CMakeLists.txt)
include(engine/src/io/CMakeLists.txt)
include(engine/src/assets/CMakeLists.txt)
include(engine/src/world/CMakeLists.txt)
include(engine/src/animation/CMakeLists.txt)
include(engine/src/render/CMakeLists.txt)
include(engine/src/physics/CMakeLists.txt)
include(engine/src/net/CMakeLists.txt)
include(engine/src/sandbox/CMakeLists.txt)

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

        include(cmake/Shaders.cmake)
        novacore_configure_shaders()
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
        NOVACORE_SHADER_BINARY_DIR="${novacore_runtime_shaders}"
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

    add_executable(novacore_terrain_mesh EXCLUDE_FROM_ALL tools/asset_cook/radial_terrain_mesh.cpp)
    target_link_libraries(novacore_terrain_mesh PRIVATE Novacore::Engine)
    novacore_copy_mingw_runtime(novacore_terrain_mesh)
endif()

enable_testing()
include(tools/world_editor/CMakeLists.txt)

include(cmake/Physics.cmake)
include(cmake/OzzAnimation.cmake)

include(cmake/Tests.cmake)
include(cmake/PhysicsTechnology.cmake)
include(cmake/AssetTechnology.cmake)
include(cmake/VmaStaging.cmake)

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
