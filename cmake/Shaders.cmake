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
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/world_history.comp"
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
        if(shader_name STREQUAL "world_history.comp")
            set(shader_dependencies
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/reprojection.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/indirect.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/postprocessing/history/reflections.glsl")
        elseif(shader_name STREQUAL "mesh_cull.comp")
            set(shader_dependencies "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/mesh_hiz.glsl")
        endif()
        add_custom_command(
            OUTPUT "${shader_output}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${NOVACORE_SHADER_BINARY_DIR}"
            COMMAND "${Vulkan_GLSLC_EXECUTABLE}" -O "${shader_source}" -o "${shader_output}"
            DEPENDS "${shader_source}" ${shader_dependencies}
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/box_geometry.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_box_vert.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_vert.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/world_mesh_frag.glsl"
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
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/weather_response.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/materials/outdoor.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/material_direct_light.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/shaders/vulkan/lighting/diffuse_ambient.glsl"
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
