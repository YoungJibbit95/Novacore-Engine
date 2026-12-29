# NovaCore Vulkan shader compilation configuration
#
# Compiles GLSL shaders to SPIR-V when glslc is available.
# Results are consumed by novacore_engine via add_dependencies.

if(NOT NOVACORE_SHADER_BINARY_DIR)
    set(NOVACORE_SHADER_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/novacore/shaders")
endif()

function(novacore_configure_shaders)
    if(NOT Vulkan_FOUND OR NOT Vulkan_GLSLC_EXECUTABLE)
        message(WARNING "Vulkan SDK was found, but glslc was not found. Vulkan backend will run without compiled debug shaders.")
        return()
    endif()

    set(NOVACORE_SHADER_SPV_FILES "")
    foreach(shader_source IN ITEMS
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/debug_triangle.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/debug_triangle.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/environment/sky/sky.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/environment/sky/sky.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/occlusion/gtao.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/hdr/hdr_resolve.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/hdr/hdr_reduce.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/hdr/hdr_exposure.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/world_history.comp"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/ray_contact.comp"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/ray_contact_filter.comp"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/pose_history.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/pose_history.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_cull.comp"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/mesh_cull.comp"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_instanced.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_shadowed_instanced.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/bloom/bloom.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/antialiasing/fxaa/fxaa.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/effects/particles/atmospheric_particle.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/effects/particles/atmospheric_particle.frag"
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
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/shadow_mesh_instanced.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_instanced.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_shadowed_instanced.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured_instanced.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured_shadowed_instanced.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/shadow_box.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_shadowed.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_shadowed.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_shadowed.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_shadowed.frag"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_textured.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/planar_capture.frag"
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
        set(shader_dependencies "")
        set(shader_options "")
        if(shader_name STREQUAL "world_history.comp")
            set(shader_dependencies
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/reprojection.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/indirect.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/reflections.glsl")
            # All variants use the same entry point and the same dispatch.
            foreach(variant IN ITEMS debug mist mist_debug pose pose_debug pose_mist pose_mist_debug
                                     contact contact_mist pose_contact pose_contact_mist
                                     contact_ray contact_ray_mist pose_contact_ray pose_contact_ray_mist)
                set(history_flags "")
                set(history_dependencies ${shader_dependencies})
                if(variant MATCHES "pose")
                    list(APPEND history_flags -DNOVACORE_HISTORY_POSE=1 -DNOVACORE_HISTORY_LAYER_SUPPORT=1
                                              -DNOVACORE_HISTORY_LIGHT_BOUNDS=1)
                endif()
                if(variant MATCHES "debug")
                    list(APPEND history_flags -DNOVACORE_HISTORY_DEBUG=1)
                endif()
                if(variant MATCHES "contact|mist")
                    list(APPEND history_dependencies
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/history_sun.glsl")
                endif()
                if(variant MATCHES "contact")
                    list(APPEND history_flags -DNOVACORE_HISTORY_CONTACT=1)
                    list(APPEND history_dependencies
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/lighting/contact_solar.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/contact_work.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/contact_trace.glsl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/contact_stability.glsl")
                endif()
                if(variant MATCHES "ray")
                    list(APPEND history_flags -DNOVACORE_HISTORY_RAY_QUERY=1)
                endif()
                if(variant MATCHES "mist")
                    list(APPEND history_flags -DNOVACORE_LOCAL_MIST=1)
                    list(APPEND history_dependencies
                        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/local_mist.glsl")
                endif()
                set(history_output "${NOVACORE_SHADER_BINARY_DIR}/world_history_${variant}.comp.spv")
                add_custom_command(
                    OUTPUT "${history_output}"
                    COMMAND ${CMAKE_COMMAND} -E make_directory "${NOVACORE_SHADER_BINARY_DIR}"
                    COMMAND "${Vulkan_GLSLC_EXECUTABLE}" -O ${history_flags} "${shader_source}" -o "${history_output}"
                    DEPENDS "${shader_source}" ${history_dependencies}
                    VERBATIM)
                list(APPEND NOVACORE_SHADER_SPV_FILES "${history_output}")
            endforeach()
        elseif(shader_name MATCHES "^ray_contact(_filter)?[.]comp$")
            list(APPEND shader_dependencies
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/ray_contact.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/lighting/contact_solar.glsl")
            if(shader_name STREQUAL "ray_contact.comp")
                list(APPEND shader_options --target-env=vulkan1.2)
            endif()
        elseif(shader_name STREQUAL "hdr_resolve.frag")
            set(composite_output "${NOVACORE_SHADER_BINARY_DIR}/hdr_composite.frag.spv")
            add_custom_command(
                OUTPUT "${composite_output}"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${NOVACORE_SHADER_BINARY_DIR}"
                COMMAND "${Vulkan_GLSLC_EXECUTABLE}" -O -DNOVACORE_HDR_COMPOSITE=1 "${shader_source}" -o "${composite_output}"
                DEPENDS "${shader_source}" "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/hdr/photometry.glsl"
                VERBATIM
            )
            list(APPEND NOVACORE_SHADER_SPV_FILES "${composite_output}")
        elseif(shader_name MATCHES "^hdr_(reduce|exposure)[.]frag$")
            set(shader_dependencies "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/hdr/photometry.glsl")
        elseif(shader_name STREQUAL "mesh_cull.comp")
            set(shader_dependencies
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/mesh_hiz.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/mesh_instance_runs.glsl")
            set(dense_output "${NOVACORE_SHADER_BINARY_DIR}/mesh_cull_dense.comp.spv")
            add_custom_command(
                OUTPUT "${dense_output}"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${NOVACORE_SHADER_BINARY_DIR}"
                COMMAND "${Vulkan_GLSLC_EXECUTABLE}" -O -DNOVACORE_MESH_HIZ_REFINE=1
                    -DNOVACORE_MESH_INSTANCE_RUNS=1 -DNOVACORE_MESH_LINK_STATS=1
                    "${shader_source}" -o "${dense_output}"
                DEPENDS "${shader_source}" ${shader_dependencies}
                VERBATIM)
            list(APPEND NOVACORE_SHADER_SPV_FILES "${dense_output}")
        endif()
        add_custom_command(
            OUTPUT "${shader_output}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${NOVACORE_SHADER_BINARY_DIR}"
            COMMAND "${Vulkan_GLSLC_EXECUTABLE}" -O ${shader_options} "${shader_source}" -o "${shader_output}"
            DEPENDS "${shader_source}" ${shader_dependencies}
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/box_geometry.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_vert.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_vert.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_frag.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/lighting/contact_solar.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/surface_inspection.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/shadow_data.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/shadow_sampling.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_frame.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_filter.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/height_fog.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_textures.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/base_color.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/surface_ripples.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/water_light.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/shore_bed.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/weather_response.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/outdoor.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/terrain_layers.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_direct_light.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/lighting/diffuse_ambient.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/lighting/local_irradiance.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/lighting/downlight.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_environment.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/environment/atmosphere/solar_atmosphere.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/environment/atmosphere/daylight_transport.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/environment/atmosphere/cloud_shadow_math.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/environment/atmosphere/fog_transport.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/environment/atmosphere/solar_fog.glsl"
            VERBATIM
        )
        list(APPEND NOVACORE_SHADER_SPV_FILES "${shader_output}")
    endforeach()

    add_custom_target(novacore_shaders DEPENDS ${NOVACORE_SHADER_SPV_FILES})
    add_dependencies(novacore_engine novacore_shaders)
    message(STATUS "NovaCore Vulkan shader compilation enabled via ${Vulkan_GLSLC_EXECUTABLE}.")
endfunction()
