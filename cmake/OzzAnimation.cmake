include_guard(GLOBAL)
option(NOVACORE_ENABLE_OZZ "Build the optional compressed animation adapter" OFF)
if(NOT NOVACORE_ENABLE_OZZ)
    return()
endif()
if(CMAKE_VERSION VERSION_LESS 3.30)
    message(FATAL_ERROR "NOVACORE_ENABLE_OZZ requires CMake 3.30 or newer")
endif()

# The FetchContent name and digest match Nemisis's optional hand IK backend.
function(novacore_populate_ozz)
    foreach(feature IN ITEMS tools fbx gltf data samples howtos tests)
        set(ozz_build_${feature} OFF)
    endforeach()
    if(MSVC AND DEFINED CMAKE_MSVC_RUNTIME_LIBRARY AND NOT CMAKE_MSVC_RUNTIME_LIBRARY MATCHES "DLL")
        set(ozz_build_msvc_rt_dll OFF)
    else()
        set(ozz_build_msvc_rt_dll ON)
    endif()
    FetchContent_Declare(ozz
        URL https://codeload.github.com/guillaumeblanc/ozz-animation/tar.gz/744eb9d99f606eda849acb0b1204f7a3dc20bca1
        URL_HASH SHA256=a29a8a014b571487d9a6dabebeed57627fc19bf1f0ebf531b0c76384840c3b74
        EXCLUDE_FROM_ALL)
    FetchContent_MakeAvailable(ozz)
    foreach(target IN ITEMS ozz_base ozz_animation ozz_animation_offline)
        set_target_properties(${target} PROPERTIES COMPILE_WARNING_AS_ERROR OFF)
    endforeach()
    install(FILES "${ozz_SOURCE_DIR}/LICENSE.md" DESTINATION share/Novacore/licenses/ozz)
endfunction()
novacore_populate_ozz()

add_library(novacore_ozz_animation STATIC
    engine/src/animation/ozz/CompressedAnimation.cpp
    engine/src/animation/ozz/InverseKinematics.cpp
    engine/src/animation/ozz/OzzPoseEvaluator.cpp)
add_library(Novacore::OzzAnimation ALIAS novacore_ozz_animation)
set_target_properties(novacore_ozz_animation PROPERTIES EXPORT_NAME OzzAnimation)
target_link_libraries(novacore_ozz_animation PUBLIC novacore_engine PRIVATE ozz_animation_offline)
install(TARGETS novacore_ozz_animation EXPORT NovacoreTargets ARCHIVE DESTINATION lib)
install(TARGETS ozz_base ozz_animation ozz_animation_offline EXPORT NovacoreTargets
    ARCHIVE DESTINATION lib LIBRARY DESTINATION lib RUNTIME DESTINATION bin
    FILE_SET HEADERS DESTINATION include)

if(NOVACORE_BUILD_TESTS)
    add_executable(novacore_ozz_animation_tests tests/ozz_animation_tests.cpp)
    target_link_libraries(novacore_ozz_animation_tests PRIVATE Novacore::OzzAnimation)
    novacore_copy_mingw_runtime(novacore_ozz_animation_tests)
    add_test(NAME novacore_ozz_animation_tests COMMAND novacore_ozz_animation_tests)
endif()
