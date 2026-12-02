# Only authoring targets opt into external tools. None link to novacore_engine.
option(NOVACORE_BUILD_FBX_INSPECTOR "Build the offline ufbx scene inspector" OFF)
option(NOVACORE_TEST_ASSET_COOKERS "Exercise the offline mesh, material and texture recipes" OFF)

function(novacore_check_cooker_source source expected_digest)
    file(READ "${source}" content)
    string(REPLACE "\r\n" "\n" content "${content}")
    string(SHA256 actual_digest "${content}")
    if(NOT actual_digest STREQUAL expected_digest)
        message(FATAL_ERROR "Unexpected pinned asset-cooker source: ${source}")
    endif()
endfunction()

if(NOVACORE_BUILD_FBX_INSPECTOR)
    set(NOVACORE_UFBX_SOURCE_DIR "" CACHE PATH "Directory containing pinned ufbx 0.23.1 sources")
    novacore_check_cooker_source("${NOVACORE_UFBX_SOURCE_DIR}/ufbx.c"
        "4a956c26a708e40d82ecb0aeaee54da709d5ba7c144c9642174970059bda7e1d")
    novacore_check_cooker_source("${NOVACORE_UFBX_SOURCE_DIR}/ufbx.h"
        "f787be529af577efc04f3e3e735844a08556718dbb613d1211c2b313d72895dc")
    enable_language(C)
    add_executable(novacore_fbx_inspect
        "${CMAKE_CURRENT_LIST_DIR}/../tools/asset_cook/fbx_inspect.cpp"
        "${NOVACORE_UFBX_SOURCE_DIR}/ufbx.c")
    target_include_directories(novacore_fbx_inspect PRIVATE "${NOVACORE_UFBX_SOURCE_DIR}")
    novacore_copy_mingw_runtime(novacore_fbx_inspect)
    if(NOVACORE_BUILD_TESTS)
        add_test(NAME novacore_fbx_centimetre_triangle COMMAND novacore_fbx_inspect
            "${CMAKE_CURRENT_LIST_DIR}/../tools/asset_cook/centimetre_triangle.fbx")
        set_tests_properties(novacore_fbx_centimetre_triangle PROPERTIES
            PASS_REGULAR_EXPRESSION [=["bind_geometry_bounds_m":\[\[0,0,0\],\[1,1,0\]\]]=])
        add_test(NAME novacore_fbx_reject_non_fbx COMMAND novacore_fbx_inspect
            "${CMAKE_CURRENT_LIST_DIR}/../tools/asset_cook/brushed_metal.mtlx")
        set_tests_properties(novacore_fbx_reject_non_fbx PROPERTIES WILL_FAIL TRUE)
        set(NOVACORE_FBX_BLENDER_EXECUTABLE "" CACHE FILEPATH "Optional Blender 5.1.0 for FBX-to-GLB contracts")
        if(NOVACORE_FBX_BLENDER_EXECUTABLE)
            if(NOT TARGET novacore_asset_inspect)
                message(FATAL_ERROR "FBX conversion tests require NovaCore's top-level GLB inspector")
            endif()
            add_dependencies(novacore_fbx_inspect novacore_asset_inspect)
            add_test(NAME novacore_fbx_cook COMMAND "${NOVACORE_FBX_BLENDER_EXECUTABLE}"
                --background --factory-startup --disable-autoexec --threads 2 --python-exit-code 1
                --python "${CMAKE_CURRENT_LIST_DIR}/../tools/asset_cook/test_fbx_cook.py"
                -- "$<TARGET_FILE:novacore_fbx_inspect>" "$<TARGET_FILE:novacore_asset_inspect>")
        endif()
    endif()
endif()

if(NOVACORE_TEST_ASSET_COOKERS)
    if(NOT NOVACORE_BUILD_TESTS)
        message(FATAL_ERROR "Asset cooker contracts require NOVACORE_BUILD_TESTS")
    endif()
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    find_program(NOVACORE_KTX_EXECUTABLE ktx REQUIRED)
    find_program(NOVACORE_GLSLC_EXECUTABLE glslc HINTS "$ENV{VULKAN_SDK}/Bin" REQUIRED)
    # Upstream v1.1.1 exports the shorter CMake version 1.1.
    find_package(meshoptimizer 1.1 EXACT CONFIG REQUIRED)
    get_target_property(meshoptimizer_includes meshoptimizer::meshoptimizer INTERFACE_INCLUDE_DIRECTORIES)
    find_file(meshoptimizer_header meshoptimizer.h PATHS ${meshoptimizer_includes} NO_CACHE NO_DEFAULT_PATH REQUIRED)
    novacore_check_cooker_source("${meshoptimizer_header}"
        "497a1d8db6d9549bb4b0346d5f34a9bd67a15fe41d458cdd6a27eb608421f46c")
    get_target_property(meshoptimizer_type meshoptimizer::meshoptimizer TYPE)
    if(NOT meshoptimizer_type STREQUAL "SHARED_LIBRARY")
        message(FATAL_ERROR "The offline Python mesh cook requires the shared meshoptimizer library")
    endif()
    add_test(NAME novacore_asset_cooker_contracts
        COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_LIST_DIR}/../tools/asset_cook/test_cookers.py"
                "$<TARGET_FILE:meshoptimizer::meshoptimizer>" "${NOVACORE_KTX_EXECUTABLE}"
                "${NOVACORE_GLSLC_EXECUTABLE}")
endif()
