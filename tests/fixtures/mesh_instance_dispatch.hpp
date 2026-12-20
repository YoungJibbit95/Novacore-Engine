#pragma once

// Optional headless test adapter. One coherent allocation, four disjoint
// descriptor ranges. No game executable, graphics queue or swapchain.
#include <vulkan/vulkan.h>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace mesh_test {
class Dispatch final {
    VkInstance instance{};
    VkPhysicalDevice physical{};
    VkDevice device{};
    VkQueue queue{};
    VkBuffer buffer{};
    VkDeviceMemory memory{};
    void* mapped{};
    std::array<VkDescriptorBufferInfo, 4> regions{};
    VkDescriptorSetLayout bindings{};
    VkDescriptorPool descriptors{};
    VkDescriptorSet set{};
    VkShaderModule shader{};
    VkPipelineLayout layout{};
    VkPipeline pipeline{};
    VkCommandPool pool{};
    VkCommandBuffer command{};
    VkFence fence{};

    static void check(VkResult result) {
        if (result != VK_SUCCESS) throw std::runtime_error("Vulkan error " + std::to_string(result));
    }

    void open() {
        VkInstanceCreateInfo info{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
        check(vkCreateInstance(&info, nullptr, &instance));
        std::uint32_t count = 0;
        check(vkEnumeratePhysicalDevices(instance, &count, nullptr));
        std::vector<VkPhysicalDevice> devices(count);
        check(vkEnumeratePhysicalDevices(instance, &count, devices.data()));
        std::uint32_t family = 0;
        for (auto gpu : devices) {
            std::uint32_t n = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(gpu, &n, nullptr);
            std::vector<VkQueueFamilyProperties> families(n);
            vkGetPhysicalDeviceQueueFamilyProperties(gpu, &n, families.data());
            for (family = 0; family < n; ++family) {
                if (families[family].queueFlags & VK_QUEUE_COMPUTE_BIT) {
                    physical = gpu;
                    break;
                }
            }
            if (physical) break;
        }
        if (!physical) throw std::runtime_error("No Vulkan compute queue");
        const float priority = 1;
        const VkDeviceQueueCreateInfo queues{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, nullptr, 0,
                                             family, 1, &priority};
        VkDeviceCreateInfo deviceInfo{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
        deviceInfo.queueCreateInfoCount = 1;
        deviceInfo.pQueueCreateInfos = &queues;
        check(vkCreateDevice(physical, &deviceInfo, nullptr, &device));
        vkGetDeviceQueue(device, family, 0, &queue);
        const VkCommandPoolCreateInfo poolInfo{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, nullptr, 0, family};
        check(vkCreateCommandPool(device, &poolInfo, nullptr, &pool));
        const VkCommandBufferAllocateInfo alloc{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, nullptr,
                                                pool, VK_COMMAND_BUFFER_LEVEL_PRIMARY, 1};
        check(vkAllocateCommandBuffers(device, &alloc, &command));
        VkFenceCreateInfo fenceInfo{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        check(vkCreateFence(device, &fenceInfo, nullptr, &fence));
    }

    void storage(std::array<VkDeviceSize, 4> sizes) {
        VkPhysicalDeviceProperties props{};
        vkGetPhysicalDeviceProperties(physical, &props);
        std::cout << "Vulkan " << props.deviceName << " driver " << props.driverVersion << '\n';
        const auto alignment = props.limits.minStorageBufferOffsetAlignment;
        VkDeviceSize total = 0;
        for (std::size_t i = 0; i < sizes.size(); ++i) {
            total = (total + alignment - 1) / alignment * alignment;
            regions[i].offset = total;
            regions[i].range = sizes[i];
            total += sizes[i];
        }
        VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        info.size = total;
        info.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT;
        check(vkCreateBuffer(device, &info, nullptr, &buffer));
        VkMemoryRequirements req{};
        vkGetBufferMemoryRequirements(device, buffer, &req);
        VkPhysicalDeviceMemoryProperties types{};
        vkGetPhysicalDeviceMemoryProperties(physical, &types);
        constexpr auto both = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
        std::uint32_t index = 0;
        for (; index < types.memoryTypeCount; ++index) {
            if ((req.memoryTypeBits & (1u << index)) &&
                (types.memoryTypes[index].propertyFlags & both) == both) break;
        }
        if (index == types.memoryTypeCount) throw std::runtime_error("No coherent test memory");
        const VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, nullptr, req.size, index};
        check(vkAllocateMemory(device, &alloc, nullptr, &memory));
        check(vkBindBufferMemory(device, buffer, memory, 0));
        check(vkMapMemory(device, memory, 0, VK_WHOLE_SIZE, 0, &mapped));

        VkDescriptorSetLayoutBinding entries[4]{};
        for (std::uint32_t i = 0; i < 4; ++i) {
            entries[i] = {i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr};
            regions[i].buffer = buffer;
        }
        const VkDescriptorSetLayoutCreateInfo declaration{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
                                                          nullptr, 0, 4, entries};
        check(vkCreateDescriptorSetLayout(device, &declaration, nullptr, &bindings));
        const VkDescriptorPoolSize slots{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 4};
        const VkDescriptorPoolCreateInfo poolInfo{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, nullptr,
                                                  0, 1, 1, &slots};
        check(vkCreateDescriptorPool(device, &poolInfo, nullptr, &descriptors));
        const VkDescriptorSetAllocateInfo allocSet{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
                                                   nullptr, descriptors, 1, &bindings};
        check(vkAllocateDescriptorSets(device, &allocSet, &set));
        VkWriteDescriptorSet writes[4]{};
        for (std::uint32_t i = 0; i < 4; ++i) {
            writes[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, set, i, 0, 1,
                         VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, nullptr, &regions[i], nullptr};
        }
        vkUpdateDescriptorSets(device, 4, writes, 0, nullptr);
    }

public:
    Dispatch() = default;
    Dispatch(const Dispatch&) = delete;
    Dispatch& operator=(const Dispatch&) = delete;
    ~Dispatch() {
        if (device) {
            (void)vkDeviceWaitIdle(device);
            vkDestroyFence(device, fence, nullptr);
            vkDestroyCommandPool(device, pool, nullptr);
            vkDestroyPipeline(device, pipeline, nullptr);
            vkDestroyShaderModule(device, shader, nullptr);
            vkDestroyPipelineLayout(device, layout, nullptr);
            vkDestroyDescriptorPool(device, descriptors, nullptr);
            vkDestroyDescriptorSetLayout(device, bindings, nullptr);
            if (mapped) vkUnmapMemory(device, memory);
            vkDestroyBuffer(device, buffer, nullptr);
            vkFreeMemory(device, memory, nullptr);
            vkDestroyDevice(device, nullptr);
        }
        if (instance) vkDestroyInstance(instance, nullptr);
    }

    void init(const char* path, std::array<VkDeviceSize, 4> sizes) {
        open();
        storage(sizes);
        std::ifstream file(path, std::ios::binary | std::ios::ate);
        file.exceptions(std::ios::failbit | std::ios::badbit);
        const std::streamoff bytes = file.tellg();
        if (bytes < 20 || bytes % 4) throw std::runtime_error("Invalid SPIR-V size");
        std::vector<std::uint32_t> code(static_cast<std::size_t>(bytes / 4));
        file.seekg(0);
        file.read(reinterpret_cast<char*>(code.data()), bytes);
        const VkShaderModuleCreateInfo module{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO, nullptr, 0,
                                              static_cast<std::size_t>(bytes), code.data()};
        check(vkCreateShaderModule(device, &module, nullptr, &shader));
        const VkPushConstantRange range{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(std::uint32_t)};
        const VkPipelineLayoutCreateInfo signature{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
                                                   nullptr, 0, 1, &bindings, 1, &range};
        check(vkCreatePipelineLayout(device, &signature, nullptr, &layout));
        const VkPipelineShaderStageCreateInfo stage{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr,
                                                    0, VK_SHADER_STAGE_COMPUTE_BIT, shader, "main", nullptr};
        const VkComputePipelineCreateInfo info{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO, nullptr,
                                               0, stage, layout, VK_NULL_HANDLE, -1};
        check(vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &info, nullptr, &pipeline));
    }

    void run(std::uint32_t flags, void* input, void* output, void* diagnostics, void* depth) {
        void* host[]{input, output, diagnostics, depth};
        auto* bytes = static_cast<unsigned char*>(mapped);
        for (unsigned i = 0; i < 4; ++i)
            std::memcpy(bytes + regions[i].offset, host[i], regions[i].range);
        check(vkResetCommandPool(device, pool, 0));
        VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        check(vkBeginCommandBuffer(command, &begin));
        vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
        vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
        vkCmdPushConstants(command, layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(flags), &flags);
        vkCmdDispatchIndirect(command, buffer, regions[0].offset);
        const VkMemoryBarrier readback{VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr,
                                       VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_HOST_READ_BIT};
        vkCmdPipelineBarrier(command, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_HOST_BIT,
                             0, 1, &readback, 0, nullptr, 0, nullptr);
        check(vkEndCommandBuffer(command));
        VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &command;
        check(vkQueueSubmit(queue, 1, &submit, fence));
        check(vkWaitForFences(device, 1, &fence, VK_TRUE, UINT64_MAX));
        check(vkResetFences(device, 1, &fence));
        for (unsigned i : {1u, 2u})
            std::memcpy(host[i], bytes + regions[i].offset, regions[i].range);
    }
};
} // namespace mesh_test
