#include <vulkan/vulkan.h>
#define VMA_IMPLEMENTATION
#include <vk_mem_alloc.h>

#include <algorithm>
#include <array>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
void check(VkResult result, const char* operation) {
    if (result != VK_SUCCESS) {
        throw std::runtime_error(std::string(operation) + " VkResult=" + std::to_string(result));
    }
}

// One allocation probe owns its whole device. No surface or swapchain is needed.
struct Probe {
    VkInstance instance{};
    VkPhysicalDevice physical{};
    VkDevice device{};
    VmaAllocator allocator{};
    VmaPool pool{};
    VkBuffer buffer{};
    VmaAllocation bufferAllocation{};
    VkImage image{};
    VmaAllocation imageAllocation{};

    ~Probe() {
        if (image) vmaDestroyImage(allocator, image, imageAllocation);
        if (buffer) vmaDestroyBuffer(allocator, buffer, bufferAllocation);
        if (pool) vmaDestroyPool(allocator, pool);
        if (allocator) vmaDestroyAllocator(allocator);
        if (device) vkDestroyDevice(device, nullptr);
        if (instance) vkDestroyInstance(instance, nullptr);
    }

    bool initialize() {
        VkApplicationInfo application{VK_STRUCTURE_TYPE_APPLICATION_INFO};
        application.pApplicationName = "NovaCore VMA allocation contract";
        application.apiVersion = VK_API_VERSION_1_1;
        VkInstanceCreateInfo instanceInfo{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
        instanceInfo.pApplicationInfo = &application;
        check(vkCreateInstance(&instanceInfo, nullptr, &instance), "vkCreateInstance");
        uint32_t count = 0;
        check(vkEnumeratePhysicalDevices(instance, &count, nullptr), "enumerate device count");
        if (!count) throw std::runtime_error("No Vulkan physical device");
        std::vector<VkPhysicalDevice> devices(count);
        check(vkEnumeratePhysicalDevices(instance, &count, devices.data()), "enumerate devices");
        uint32_t queueFamily = 0;
        for (auto candidate : devices) {
            VkPhysicalDeviceProperties properties{};
            vkGetPhysicalDeviceProperties(candidate, &properties);
            if (properties.apiVersion < VK_API_VERSION_1_1 || properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU)
                continue;
            uint32_t families = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &families, nullptr);
            std::vector<VkQueueFamilyProperties> queues(families);
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &families, queues.data());
            auto graphics = std::find_if(queues.begin(), queues.end(), [](const auto& queue) {
                return queue.queueCount && (queue.queueFlags & VK_QUEUE_GRAPHICS_BIT);
            });
            if (graphics != queues.end()) {
                physical = candidate;
                queueFamily = static_cast<uint32_t>(graphics - queues.begin());
                std::cout << "device=" << properties.deviceName << " driver=" << properties.driverVersion << '\n';
                break;
            }
        }
        if (!physical) throw std::runtime_error("No hardware Vulkan 1.1 graphics device");
        check(vkEnumerateDeviceExtensionProperties(physical, nullptr, &count, nullptr), "count extensions");
        std::vector<VkExtensionProperties> extensions(count);
        check(vkEnumerateDeviceExtensionProperties(physical, nullptr, &count, extensions.data()), "enumerate extensions");
        const char* budgetName = VK_EXT_MEMORY_BUDGET_EXTENSION_NAME;
        const bool budget = std::any_of(extensions.begin(), extensions.end(), [&](const auto& ext) {
            return std::strcmp(ext.extensionName, budgetName) == 0;
        });
        const float priority = 1.0F;
        VkDeviceQueueCreateInfo queueInfo{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
        queueInfo.queueFamilyIndex = queueFamily;
        queueInfo.queueCount = 1;
        queueInfo.pQueuePriorities = &priority;
        VkDeviceCreateInfo deviceInfo{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
        deviceInfo.queueCreateInfoCount = 1;
        deviceInfo.pQueueCreateInfos = &queueInfo;
        deviceInfo.enabledExtensionCount = budget ? 1U : 0U;
        deviceInfo.ppEnabledExtensionNames = budget ? &budgetName : nullptr;
        check(vkCreateDevice(physical, &deviceInfo, nullptr, &device), "vkCreateDevice");
        VmaAllocatorCreateInfo info{};
        info.instance = instance;
        info.physicalDevice = physical;
        info.device = device;
        info.vulkanApiVersion = VK_API_VERSION_1_1;
        if (budget) info.flags |= VMA_ALLOCATOR_CREATE_EXT_MEMORY_BUDGET_BIT;
        check(vmaCreateAllocator(&info, &allocator), "vmaCreateAllocator");
        return budget;
    }

    void allocate() {
        VkBufferCreateInfo bufferInfo{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        bufferInfo.size = 65536;
        bufferInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
        VmaAllocationCreateInfo host{};
        host.requiredFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
        uint32_t memoryType = 0;
        check(vmaFindMemoryTypeIndexForBufferInfo(allocator, &bufferInfo, &host, &memoryType), "choose buffer memory type");
        VmaPoolCreateInfo poolInfo{};
        poolInfo.memoryTypeIndex = memoryType;
        poolInfo.blockSize = 1024 * 1024;
        poolInfo.maxBlockCount = 1;
        check(vmaCreatePool(allocator, &poolInfo, &pool), "create upload pool");

        host.pool = pool;
        host.flags = VMA_ALLOCATION_CREATE_MAPPED_BIT;
        VmaAllocationInfo placement{};
        check(vmaCreateBuffer(allocator, &bufferInfo, &host, &buffer, &bufferAllocation, &placement), "create pooled buffer");
        if (!placement.pMappedData) throw std::runtime_error("Expected host-mapped allocation");
        std::memset(placement.pMappedData, 0x5a, static_cast<size_t>(bufferInfo.size));
        check(vmaFlushAllocation(allocator, bufferAllocation, 0, VK_WHOLE_SIZE), "flush mapped buffer");

        VkImageCreateInfo imageInfo{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.format = VK_FORMAT_R8G8B8A8_UNORM;
        imageInfo.extent = {128, 128, 1};
        imageInfo.mipLevels = imageInfo.arrayLayers = 1;
        imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        imageInfo.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        VmaAllocationCreateInfo gpu{};
        gpu.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        check(vmaCreateImage(allocator, &imageInfo, &gpu, &image, &imageAllocation, nullptr), "create device image");
    }

    void checkAccounting(bool nativeBudget) {
        VmaTotalStatistics stats{};
        vmaCalculateStatistics(allocator, &stats);
        if (stats.total.statistics.allocationCount != 2) throw std::runtime_error("Unexpected live allocation count");
        std::array<VmaBudget, VK_MAX_MEMORY_HEAPS> heaps{};
        vmaGetHeapBudgets(allocator, heaps.data());
        VkPhysicalDeviceMemoryProperties memory{};
        vkGetPhysicalDeviceMemoryProperties(physical, &memory);
        VkDeviceSize trackedBytes = 0;
        for (uint32_t i = 0; i < memory.memoryHeapCount; ++i) {
            const auto& heap = heaps[i];
            trackedBytes += heap.statistics.allocationBytes;
            std::cout << "heap=" << i << " allocated=" << heap.statistics.allocationBytes
                      << " usage=" << heap.usage << " budget=" << heap.budget
                      << " source=" << (nativeBudget ? "VK_EXT_memory_budget" : "VMA estimate") << '\n';
            if (heap.statistics.allocationCount && !heap.budget) throw std::runtime_error("Missing active heap budget");
        }
        if (trackedBytes != stats.total.statistics.allocationBytes || trackedBytes < 2 * 65536)
            throw std::runtime_error("Heap and allocator totals disagree");

        vmaDestroyImage(allocator, image, imageAllocation);
        image = VK_NULL_HANDLE;
        vmaDestroyBuffer(allocator, buffer, bufferAllocation);
        buffer = VK_NULL_HANDLE;
        vmaDestroyPool(allocator, pool);
        pool = VK_NULL_HANDLE;
        vmaCalculateStatistics(allocator, &stats);
        if (stats.total.statistics.allocationCount || stats.total.statistics.allocationBytes)
            throw std::runtime_error("Live allocations after releasing image and buffer");
        std::cout << "released_allocations=2 live_allocations=0\n";
    }
};
}

int main() {
    try {
        Probe probe;
        const bool nativeBudget = probe.initialize();
        probe.allocate();
        probe.checkAccounting(nativeBudget);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
