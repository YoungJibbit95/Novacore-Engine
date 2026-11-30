# NovaCore test registration by subsystem.
#
# Each subsystem registers its own contract/regression tests here.

if(NOT NOVACORE_BUILD_TESTS)
    return()
endif()

# --- Rendering tests ---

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

# --- Asset tests ---

add_executable(novacore_world_document_tests tests/world_document_tests.cpp)
target_link_libraries(novacore_world_document_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_world_document_tests)
add_test(NAME novacore_world_document_tests COMMAND novacore_world_document_tests)

add_executable(novacore_world_json_tests tests/world_json_tests.cpp)
target_link_libraries(novacore_world_json_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_world_json_tests)
add_test(NAME novacore_world_json_tests COMMAND novacore_world_json_tests)

add_executable(novacore_animation_runtime_tests tests/animation_runtime_tests.cpp)
target_link_libraries(novacore_animation_runtime_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_animation_runtime_tests)
add_test(NAME novacore_animation_runtime_tests COMMAND novacore_animation_runtime_tests)

add_executable(novacore_gltf_animation_import_tests tests/gltf_animation_import_tests.cpp)
target_link_libraries(novacore_gltf_animation_import_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_gltf_animation_import_tests)
add_test(NAME novacore_gltf_animation_import_tests COMMAND novacore_gltf_animation_import_tests)

# --- Networking tests ---

add_executable(novacore_netcode_tests tests/netcode_tests.cpp)
target_link_libraries(novacore_netcode_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_netcode_tests)
add_test(NAME novacore_netcode_tests COMMAND novacore_netcode_tests)

# --- Physics tests ---

add_executable(novacore_physics_kcc_tests tests/physics_kcc_tests.cpp)
target_link_libraries(novacore_physics_kcc_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_physics_kcc_tests)
add_test(NAME novacore_physics_kcc_tests COMMAND novacore_physics_kcc_tests)

# --- Smoke test (full engine integration) ---

add_executable(novacore_smoke_tests tests/novacore_smoke_tests.cpp)
target_link_libraries(novacore_smoke_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_smoke_tests)
add_test(NAME novacore_smoke_tests COMMAND novacore_smoke_tests)

# --- Optional Vulkan GPU test ---

if(TARGET novacore_shaders)
    # Explicitly run this diagnostic on a free GPU. The regular CTest suite can remain headless and GPU-free.
    add_executable(novacore_vulkan_skinning_parity_tests EXCLUDE_FROM_ALL tests/vulkan_skinning_parity_tests.cpp)
    target_link_libraries(novacore_vulkan_skinning_parity_tests PRIVATE novacore_engine Vulkan::Vulkan)
    add_dependencies(novacore_vulkan_skinning_parity_tests novacore_shaders)
    novacore_copy_mingw_runtime(novacore_vulkan_skinning_parity_tests)
endif()
