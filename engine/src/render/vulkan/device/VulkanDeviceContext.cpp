#include "VulkanDeviceContext.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "VulkanDeviceCapabilities.hpp"
#include "VulkanDeviceCreation.hpp"
#include "../diagnostics/VulkanDiagnostics.hpp"
#include "../presentation/VulkanPresentTiming.hpp"
#include "novacore/core/Log.hpp"
#include "novacore/platform/Window.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <algorithm>
#include <chrono>
#include <thread>
#include <vector>

namespace novacore::render::detail {

namespace {

// Keep the original features, extensions and optional present timing chain
// untouched for a raster retry. No device children exist during negotiation.
[[nodiscard]] VkResult tryCreateRayQueryDevice(
    VkPhysicalDevice physical, const VkDeviceCreateInfo& base, VkDevice& device) {
    std::vector<const char*> extensions(base.ppEnabledExtensionNames,
                                         base.ppEnabledExtensionNames + base.enabledExtensionCount);
    extensions.insert(extensions.end(), rayQueryExtensions.begin(), rayQueryExtensions.end());
    VkPhysicalDeviceBufferDeviceAddressFeatures address{};
    address.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES;
    address.bufferDeviceAddress = VK_TRUE;
    address.pNext = const_cast<void*>(base.pNext); // Vulkan uses mutable feature structs for both input and output.
    VkPhysicalDeviceAccelerationStructureFeaturesKHR acceleration{};
    acceleration.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR;
    acceleration.accelerationStructure = VK_TRUE;
    acceleration.pNext = &address;
    VkPhysicalDeviceRayQueryFeaturesKHR query{};
    query.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR;
    query.rayQuery = VK_TRUE;
    query.pNext = &acceleration;

    auto info = base;
    info.enabledExtensionCount = static_cast<std::uint32_t>(extensions.size());
    info.ppEnabledExtensionNames = extensions.data();
    info.pNext = &query;
    VkDevice candidate = VK_NULL_HANDLE;
    const auto result = vkCreateDevice(physical, &info, nullptr, &candidate);
    if (result != VK_SUCCESS) return result;
    if (candidate == VK_NULL_HANDLE) return VK_ERROR_INITIALIZATION_FAILED;
    for (const char* command : {"vkGetBufferDeviceAddress", "vkCreateAccelerationStructureKHR",
                                "vkDestroyAccelerationStructureKHR", "vkGetAccelerationStructureBuildSizesKHR",
                                "vkCmdBuildAccelerationStructuresKHR", "vkGetAccelerationStructureDeviceAddressKHR"}) {
        if (!vkGetDeviceProcAddr(candidate, command)) {
            vkDestroyDevice(candidate, nullptr);
            core::logWarning("render", std::string("Missing ray query command: ") + command);
            return VK_ERROR_FEATURE_NOT_PRESENT;
        }
    }
    device = candidate;
    return VK_SUCCESS;
}

} // namespace

VulkanDeviceContext::~VulkanDeviceContext() {
    shutdown();
}

bool VulkanDeviceContext::initialize(
    platform::Window& window, VulkanPresentTiming* presentTiming, bool requestRayQueries) {
    if (!createInstance(presentTiming) || !createSurface(window)) return false;
    const auto selection = detail::selectPhysicalDevice(instance_, surface_, requestRayQueries);
    if (!selection) return false;
    physicalDevice_ = selection->device;
    graphicsFamily_ = selection->graphicsFamily;
    presentFamily_ = selection->presentFamily;
    selectedDeviceName_ = selection->name;
    core::logInfo("render", "Vulkan physical device selected: " + selection->name + " (" + selection->type + ")");
    if (requestRayQueries && !selection->rayQueries) {
        core::logInfo("render", "Vulkan ray queries unavailable (requires Vulkan 1.2, graphics+compute, BDA, AS, "
                                "deferred host operations and ray query). Using raster.");
    }
    return createLogicalDevice(presentTiming, selection->rayQueries);
}

[[nodiscard]] bool VulkanDeviceContext::createInstance(VulkanPresentTiming* presentTiming) {
#if !defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    (void)presentTiming;
#endif
    std::uint32_t extensionCount = 0;
    const char* const* sdlExtensions = SDL_Vulkan_GetInstanceExtensions(&extensionCount);
    if (sdlExtensions == nullptr || extensionCount == 0) {
        core::logWarning("render", "SDL did not provide Vulkan instance extensions: " + std::string(SDL_GetError()));
        return false;
    }

    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "NovaCore";
    appInfo.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.pEngineName = "NovaCore";
    appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.apiVersion = VK_API_VERSION_1_2;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    std::vector<const char*> extensions(sdlExtensions, sdlExtensions + extensionCount);
    if (hasInstanceExtension(VK_EXT_DEBUG_UTILS_EXTENSION_NAME)) {
        extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        debugUtilsRequested_ = true;
    }
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    if (presentTiming) presentTiming->addInstanceExtensions(extensions, hasInstanceExtension);
#endif
    createInfo.enabledExtensionCount = static_cast<std::uint32_t>(extensions.size());
    createInfo.ppEnabledExtensionNames = extensions.data();

    return vkOk(vkCreateInstance(&createInfo, nullptr, &instance_), "vkCreateInstance");
}

[[nodiscard]] bool VulkanDeviceContext::createSurface(platform::Window& window) {
    auto* sdlWindow = static_cast<SDL_Window*>(window.nativeHandle());
    if (sdlWindow == nullptr) {
        core::logWarning("render", "Cannot create Vulkan surface without an SDL window");
        return false;
    }

    if (!SDL_Vulkan_CreateSurface(sdlWindow, instance_, nullptr, &surface_)) {
        core::logWarning("render", "SDL_Vulkan_CreateSurface failed: " + std::string(SDL_GetError()));
        return false;
    }
    return true;
}

[[nodiscard]] bool VulkanDeviceContext::createLogicalDevice(VulkanPresentTiming* presentTiming, bool tryRayQueries) {
#if !defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    (void)presentTiming;
#endif
    const float queuePriority = 1.0F;
    std::array<std::uint32_t, 2> uniqueFamilies{graphicsFamily_, presentFamily_};
    std::uint32_t queueCreateInfoCount = 1;
    if (graphicsFamily_ != presentFamily_) {
        queueCreateInfoCount = 2;
    }

    std::array<VkDeviceQueueCreateInfo, 2> queueCreateInfos{};
    for (std::uint32_t index = 0; index < queueCreateInfoCount; ++index) {
        queueCreateInfos[index].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfos[index].queueFamilyIndex = uniqueFamilies[index];
        queueCreateInfos[index].queueCount = 1;
        queueCreateInfos[index].pQueuePriorities = &queuePriority;
    }

    VkPhysicalDeviceFeatures supportedFeatures{};
    vkGetPhysicalDeviceFeatures(physicalDevice_, &supportedFeatures);
    VkPhysicalDeviceFeatures features{};
    features.samplerAnisotropy = supportedFeatures.samplerAnisotropy;
    features.textureCompressionBC = supportedFeatures.textureCompressionBC;
    features.drawIndirectFirstInstance = supportedFeatures.drawIndirectFirstInstance;
    features.multiDrawIndirect = supportedFeatures.multiDrawIndirect;
    std::vector<const char*> deviceExtensions{VK_KHR_SWAPCHAIN_EXTENSION_NAME};
    const bool drawCountSupported = features.drawIndirectFirstInstance && features.multiDrawIndirect &&
        hasDeviceExtension(physicalDevice_, VK_KHR_DRAW_INDIRECT_COUNT_EXTENSION_NAME);
    if (drawCountSupported) deviceExtensions.push_back(VK_KHR_DRAW_INDIRECT_COUNT_EXTENSION_NAME);

    VkDeviceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    createInfo.queueCreateInfoCount = queueCreateInfoCount;
    createInfo.pQueueCreateInfos = queueCreateInfos.data();
    createInfo.pEnabledFeatures = &features;
    createInfo.enabledExtensionCount = static_cast<std::uint32_t>(deviceExtensions.size());
    createInfo.ppEnabledExtensionNames = deviceExtensions.data();

    const VkDeviceCreateInfo* withTiming = nullptr;
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    VkDeviceCreateInfo timingInfo = createInfo;
    auto timingExtensions = deviceExtensions;
    if (presentTiming && presentTiming->prepareDevice(physicalDevice_)) {
        const auto& extra = VulkanPresentTiming::deviceExtensions;
        timingExtensions.insert(timingExtensions.end(), extra.begin(), extra.end());
        timingInfo.enabledExtensionCount = static_cast<std::uint32_t>(timingExtensions.size());
        timingInfo.ppEnabledExtensionNames = timingExtensions.data();
        timingInfo.pNext = presentTiming->enabledFeatures();
        withTiming = &timingInfo;
    }
#endif
    bool enabledRayQueries = false;
    const auto create = [&](VkPhysicalDevice physical, const VkDeviceCreateInfo* info,
                            const VkAllocationCallbacks* allocator, VkDevice* output) {
        if (tryRayQueries) {
            const auto result = tryCreateRayQueryDevice(physical, *info, *output);
            if (result == VK_SUCCESS) {
                enabledRayQueries = true;
                return result;
            }
            // Preserve the single shared loss retry and its delay. Other errors
            // may come from present timing, so let its existing fallback run.
            if (result == VK_ERROR_DEVICE_LOST) {
                tryRayQueries = false;
                return result;
            }
            core::logWarning("render", "Vulkan ray query initialization returned " + vkResultName(result) +
                                        ". Retrying without ray queries.");
        }
        return vkCreateDevice(physical, info, allocator, output);
    };
    const auto creation = createStartupDevice(
        physicalDevice_, createInfo, withTiming, create, [this](VkResult reason) {
            const auto context = "vkCreateDevice on " + selectedDeviceName_ + " returned " + vkResultName(reason);
            if (reason == VK_ERROR_DEVICE_LOST) {
                constexpr auto delay = std::chrono::milliseconds{250};
                core::logWarning("render", context + ". Retrying startup once on the same GPU in " +
                    std::to_string(delay.count()) + " ms.");
                std::this_thread::sleep_for(delay);
            } else {
                core::logWarning("render", context + ". Retrying without optional present timing capture.");
            }
        });
#if defined(NOVACORE_VULKAN_HAS_PRESENT_TIMING)
    if (withTiming && !creation.presentTiming) {
        presentTiming->disableDevice();
    }
#endif
    if (!vkOk(creation.result, "vkCreateDevice")) {
        if (creation.retriedLoss) {
            core::logWarning("render", "Vulkan startup retry exhausted on " + selectedDeviceName_ +
                ". Relaunch the application. If device loss persists, check the GPU driver and system logs.");
        }
        return false;
    }
    device_ = creation.device;
    rayQueriesEnabled_ = enabledRayQueries;
    if (rayQueriesEnabled_) core::logInfo("render", "Vulkan ray queries enabled (BDA + AS + KHR ray query)");
    if (drawCountSupported) {
        drawIndexedIndirectCount_ = reinterpret_cast<PFN_vkCmdDrawIndexedIndirectCountKHR>(
            vkGetDeviceProcAddr(device_, "vkCmdDrawIndexedIndirectCountKHR"));
    }
    if (creation.retriedLoss) {
        core::logInfo("render", "vkCreateDevice succeeded after startup retry on " + selectedDeviceName_);
    }
    materialSamplerAnisotropyEnabled_ = features.samplerAnisotropy != VK_FALSE;
    materialBlockCompressionEnabled_ = features.textureCompressionBC != VK_FALSE;

    vkGetDeviceQueue(device_, graphicsFamily_, 0, &graphicsQueue_);
    vkGetDeviceQueue(device_, presentFamily_, 0, &presentQueue_);
    loadDebugUtils();
    setObjectName(reinterpret_cast<std::uint64_t>(device_), VK_OBJECT_TYPE_DEVICE, "NovaCore Logical Device");
    return true;
}

void VulkanDeviceContext::loadDebugUtils() {
    if (!debugUtilsRequested_ || device_ == VK_NULL_HANDLE) {
        return;
    }

    setDebugUtilsObjectName_ = reinterpret_cast<PFN_vkSetDebugUtilsObjectNameEXT>(
        vkGetDeviceProcAddr(device_, "vkSetDebugUtilsObjectNameEXT"));
    cmdBeginDebugUtilsLabel_ = reinterpret_cast<PFN_vkCmdBeginDebugUtilsLabelEXT>(
        vkGetDeviceProcAddr(device_, "vkCmdBeginDebugUtilsLabelEXT"));
    cmdEndDebugUtilsLabel_ = reinterpret_cast<PFN_vkCmdEndDebugUtilsLabelEXT>(
        vkGetDeviceProcAddr(device_, "vkCmdEndDebugUtilsLabelEXT"));
    debugLabelsAvailable_ =
        setDebugUtilsObjectName_ != nullptr &&
        cmdBeginDebugUtilsLabel_ != nullptr &&
        cmdEndDebugUtilsLabel_ != nullptr;
    if (debugLabelsAvailable_) {
        core::logInfo("render", "Vulkan debug labels available");
    }
}

void VulkanDeviceContext::setObjectName(std::uint64_t handle, VkObjectType type, std::string_view name) {
    if (!debugLabelsAvailable_ || setDebugUtilsObjectName_ == nullptr || handle == 0 || name.empty()) {
        return;
    }

    const std::string ownedName{name};
    VkDebugUtilsObjectNameInfoEXT info{};
    info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
    info.objectType = type;
    info.objectHandle = handle;
    info.pObjectName = ownedName.c_str();
    if (setDebugUtilsObjectName_(device_, &info) == VK_SUCCESS) {
        ++debugObjectNameCount_;
    }
}

void VulkanDeviceContext::beginDebugRegion(
    VkCommandBuffer commandBuffer,
    std::string_view name,
    std::array<float, 4> color) {
    if (!debugLabelsAvailable_ || cmdBeginDebugUtilsLabel_ == nullptr || commandBuffer == VK_NULL_HANDLE || name.empty()) {
        return;
    }

    const std::string ownedName{name};
    VkDebugUtilsLabelEXT label{};
    label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
    label.pLabelName = ownedName.c_str();
    label.color[0] = color[0];
    label.color[1] = color[1];
    label.color[2] = color[2];
    label.color[3] = color[3];
    cmdBeginDebugUtilsLabel_(commandBuffer, &label);
    ++debugRegionCount_;
}

void VulkanDeviceContext::endDebugRegion(VkCommandBuffer commandBuffer) const {
    if (!debugLabelsAvailable_ || cmdEndDebugUtilsLabel_ == nullptr || commandBuffer == VK_NULL_HANDLE) {
        return;
    }
    cmdEndDebugUtilsLabel_(commandBuffer);
}

void VulkanDeviceContext::shutdown() {
    if (device_ != VK_NULL_HANDLE) {
        vkDestroyDevice(device_, nullptr);
        device_ = VK_NULL_HANDLE;
    }
    if (surface_ != VK_NULL_HANDLE && instance_ != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(instance_, surface_, nullptr);
        surface_ = VK_NULL_HANDLE;
    }
    if (instance_ != VK_NULL_HANDLE) {
        vkDestroyInstance(instance_, nullptr);
        instance_ = VK_NULL_HANDLE;
    }
    physicalDevice_ = VK_NULL_HANDLE;
    materialSamplerAnisotropyEnabled_ = false;
    materialBlockCompressionEnabled_ = false;
    rayQueriesEnabled_ = false;
    drawIndexedIndirectCount_ = nullptr;
    deviceLost_ = false;
    graphicsQueue_ = VK_NULL_HANDLE;
    presentQueue_ = VK_NULL_HANDLE;
    graphicsFamily_ = 0;
    presentFamily_ = 0;
    debugObjectNameCount_ = 0;
    debugRegionCount_ = 0;
    debugUtilsRequested_ = false;
    debugLabelsAvailable_ = false;
    setDebugUtilsObjectName_ = nullptr;
    cmdBeginDebugUtilsLabel_ = nullptr;
    cmdEndDebugUtilsLabel_ = nullptr;
    selectedDeviceName_ = "none";
}

} // namespace novacore::render::detail

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
