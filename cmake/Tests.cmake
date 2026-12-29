# NovaCore test registration by subsystem.
#
# Each subsystem registers its own contract/regression tests here.

if(NOT NOVACORE_BUILD_TESTS)
    return()
endif()

add_executable(novacore_ecs_contract_tests tests/ecs/world_contract_tests.cpp)
target_link_libraries(novacore_ecs_contract_tests PRIVATE Novacore::Engine)
novacore_copy_mingw_runtime(novacore_ecs_contract_tests)
add_test(NAME novacore_ecs_contract_tests COMMAND novacore_ecs_contract_tests)

# --- Terrain tests ---

add_executable(novacore_radial_terrain_tests tests/radial_terrain_tests.cpp)
target_link_libraries(novacore_radial_terrain_tests PRIVATE Novacore::Engine)
novacore_copy_mingw_runtime(novacore_radial_terrain_tests)
add_test(NAME novacore_radial_terrain_tests COMMAND novacore_radial_terrain_tests)
if(TARGET novacore_terrain_mesh)
    add_dependencies(novacore_radial_terrain_tests novacore_terrain_mesh)
    add_test(NAME novacore_terrain_export
        COMMAND novacore_terrain_mesh crater 6 1.8 0.65 64 2
                "${CMAKE_CURRENT_BINARY_DIR}/terrain-test.obj")
    add_test(NAME novacore_terrain_rejects_odd_grid
        COMMAND novacore_terrain_mesh hill 6 1.6 0 17 2
                "${CMAKE_CURRENT_BINARY_DIR}/terrain-invalid.obj")
    set_tests_properties(novacore_terrain_rejects_odd_grid PROPERTIES WILL_FAIL TRUE)
endif()

# --- Rendering tests ---

add_executable(novacore_atmospheric_particle_tests tests/atmospheric_particle_tests.cpp)
target_link_libraries(novacore_atmospheric_particle_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_atmospheric_particle_tests)
add_test(NAME novacore_atmospheric_particle_tests COMMAND novacore_atmospheric_particle_tests)

add_executable(novacore_vulkan_transfer_completion_tests tests/vulkan_transfer_completion_tests.cpp)
novacore_copy_mingw_runtime(novacore_vulkan_transfer_completion_tests)
add_test(NAME novacore_vulkan_transfer_completion_tests COMMAND novacore_vulkan_transfer_completion_tests)

# Native diagnostics are explicitly built by the software/physical Vulkan lanes.
foreach(probe IN ITEMS studio_pipeline_probe studio_swapchain_probe studio_upload_probe world_box_visibility_probe mesh_visibility_probe)
    add_executable(novacore_${probe} EXCLUDE_FROM_ALL tests/${probe}.cpp)
    target_link_libraries(novacore_${probe} PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_${probe})
endforeach()

add_executable(novacore_vulkan_backend_lifetime_tests tests/vulkan_backend_lifetime_tests.cpp)
target_link_libraries(novacore_vulkan_backend_lifetime_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_vulkan_backend_lifetime_tests)
add_test(NAME novacore_vulkan_backend_lifetime_tests COMMAND novacore_vulkan_backend_lifetime_tests)

add_executable(novacore_vulkan_enumeration_tests tests/vulkan_enumeration_tests.cpp)
novacore_copy_mingw_runtime(novacore_vulkan_enumeration_tests)
add_test(NAME novacore_vulkan_enumeration_tests COMMAND novacore_vulkan_enumeration_tests)

if(NOVACORE_HAS_VULKAN)
    add_executable(novacore_vulkan_device_creation_tests tests/vulkan_device_creation_tests.cpp)
    target_link_libraries(novacore_vulkan_device_creation_tests PRIVATE Vulkan::Headers)
    novacore_copy_mingw_runtime(novacore_vulkan_device_creation_tests)
    add_test(NAME novacore_vulkan_device_creation_tests COMMAND novacore_vulkan_device_creation_tests)

    add_executable(novacore_vulkan_presentation_tests tests/vulkan_presentation_tests.cpp)
    target_link_libraries(novacore_vulkan_presentation_tests PRIVATE Vulkan::Headers)
    novacore_copy_mingw_runtime(novacore_vulkan_presentation_tests)
    add_test(NAME novacore_vulkan_presentation_tests COMMAND novacore_vulkan_presentation_tests)
endif()

# Manual device fixture, run with the Vulkan SDK screenshot layer on a private test display.
add_executable(novacore_surface_inspection_probe EXCLUDE_FROM_ALL tests/surface_inspection_probe.cpp)
target_link_libraries(novacore_surface_inspection_probe PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_surface_inspection_probe)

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

add_executable(novacore_cascade_projection_tests tests/cascade_projection_tests.cpp)
target_link_libraries(novacore_cascade_projection_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_cascade_projection_tests)
add_test(NAME novacore_cascade_projection_tests COMMAND novacore_cascade_projection_tests)

add_executable(novacore_local_irradiance_bake_tests tests/local_irradiance_bake_tests.cpp)
target_link_libraries(novacore_local_irradiance_bake_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_local_irradiance_bake_tests)
add_test(NAME novacore_local_irradiance_bake_tests COMMAND novacore_local_irradiance_bake_tests)

add_executable(novacore_gltf_material_texture_tests tests/gltf_material_texture_tests.cpp)
target_link_libraries(novacore_gltf_material_texture_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_gltf_material_texture_tests)
add_test(NAME novacore_gltf_material_texture_tests COMMAND novacore_gltf_material_texture_tests)

foreach(contract IN ITEMS gpu_world_box gpu_mesh_draw mesh_batch mesh_hiz mesh_lod_history vulkan_hdr_contract world_history material_streaming)
    add_executable(novacore_${contract}_tests tests/${contract}_tests.cpp)
    target_link_libraries(novacore_${contract}_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_${contract}_tests)
    add_test(NAME novacore_${contract}_tests COMMAND novacore_${contract}_tests)
endforeach()

add_executable(novacore_daylight_weather_tests tests/daylight_weather_tests.cpp)
target_link_libraries(novacore_daylight_weather_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_daylight_weather_tests)
add_test(NAME novacore_daylight_weather_tests COMMAND novacore_daylight_weather_tests)

add_executable(novacore_sky_environment_tests tests/sky_environment_tests.cpp)
target_link_libraries(novacore_sky_environment_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_sky_environment_tests)
add_test(NAME novacore_sky_environment_tests COMMAND novacore_sky_environment_tests)

add_executable(novacore_material_frame_tests tests/material_frame_tests.cpp)
target_link_libraries(novacore_material_frame_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_material_frame_tests)
add_test(NAME novacore_material_frame_tests COMMAND novacore_material_frame_tests)

# --- Asset tests ---

add_executable(novacore_world_document_tests tests/world_document_tests.cpp)
target_link_libraries(novacore_world_document_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_world_document_tests)
add_test(NAME novacore_world_document_tests COMMAND novacore_world_document_tests)

add_executable(novacore_world_surface_tests tests/world_surface_tests.cpp)
target_link_libraries(novacore_world_surface_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_world_surface_tests)
add_test(NAME novacore_world_surface_tests COMMAND novacore_world_surface_tests)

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

if(TARGET novacore_server)
    add_executable(novacore_server_tick_tests tests/server_tick_tests.cpp)
    target_include_directories(novacore_server_tick_tests PRIVATE server/src)
    target_link_libraries(novacore_server_tick_tests PRIVATE novacore_engine)
    novacore_copy_mingw_runtime(novacore_server_tick_tests)
    add_test(NAME novacore_server_tick_tests COMMAND novacore_server_tick_tests)
    add_test(NAME novacore_server_process_smoke
        COMMAND ${CMAKE_COMMAND} "-DSERVER=$<TARGET_FILE:novacore_server>"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/server_process_smoke.cmake")
endif()

# --- Physics tests ---

add_executable(novacore_authored_collision_tests tests/authored_collision_tests.cpp)
target_link_libraries(novacore_authored_collision_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_authored_collision_tests)
add_test(NAME novacore_authored_collision_tests COMMAND novacore_authored_collision_tests)

add_executable(novacore_physics_kcc_tests tests/physics_kcc_tests.cpp)
target_link_libraries(novacore_physics_kcc_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_physics_kcc_tests)
add_test(NAME novacore_physics_kcc_tests COMMAND novacore_physics_kcc_tests)

# --- Smoke test (full engine integration) ---

add_executable(novacore_smoke_tests tests/novacore_smoke_tests.cpp)
target_link_libraries(novacore_smoke_tests PRIVATE novacore_engine)
novacore_copy_mingw_runtime(novacore_smoke_tests)
add_test(NAME novacore_smoke_tests COMMAND novacore_smoke_tests)

if(TARGET novacore_shaders)
    # Explicitly build and run this diagnostic on a free GPU.
    add_executable(novacore_vulkan_skinning_parity_tests EXCLUDE_FROM_ALL tests/vulkan_skinning_parity_tests.cpp)
    target_link_libraries(novacore_vulkan_skinning_parity_tests PRIVATE novacore_engine Vulkan::Vulkan)
    add_dependencies(novacore_vulkan_skinning_parity_tests novacore_shaders)
    novacore_copy_mingw_runtime(novacore_vulkan_skinning_parity_tests)
endif()
