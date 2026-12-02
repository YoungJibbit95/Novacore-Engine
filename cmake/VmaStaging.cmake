include_guard(GLOBAL)
option(NOVACORE_ENABLE_VMA_STAGING "Allocate the mesh uploader's bounded staging cache with VMA" OFF)
if(NOVACORE_ENABLE_VMA_STAGING)
    if(NOT NOVACORE_HAS_VULKAN OR NOT NOVACORE_HAS_SDL3)
        message(FATAL_ERROR "NOVACORE_ENABLE_VMA_STAGING requires the native SDL3/Vulkan backend")
    endif()
    find_package(VulkanMemoryAllocator 3.4.0 EXACT CONFIG REQUIRED)
    # This header-only dependency is private even when installing the static engine.
    target_include_directories(novacore_engine SYSTEM PRIVATE
        "$<TARGET_PROPERTY:GPUOpen::VulkanMemoryAllocator,INTERFACE_INCLUDE_DIRECTORIES>")
    target_sources(novacore_engine PRIVATE engine/src/render/vulkan/resources/VulkanVmaStaging.cpp)
    target_compile_definitions(novacore_engine PRIVATE NOVACORE_ENABLE_VMA_STAGING=1)
    if(TARGET novacore_studio_upload_probe)
        target_compile_definitions(novacore_studio_upload_probe PRIVATE NOVACORE_EXPECT_VMA_STAGING=1)
    endif()
    install(FILES "${CMAKE_CURRENT_LIST_DIR}/../third_party/licenses/VulkanMemoryAllocator-MIT.txt"
        DESTINATION share/Novacore/licenses/VulkanMemoryAllocator)
endif()
