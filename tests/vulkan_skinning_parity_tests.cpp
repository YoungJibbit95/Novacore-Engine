#include "../engine/src/render/vulkan/resources/mesh/GpuSkinningData.hpp"

#include <vulkan/vulkan.h>

#include <array>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

using namespace novacore;
using namespace novacore::render::detail;

void check(VkResult result) {
    if (result != VK_SUCCESS) throw std::runtime_error("Vulkan result " + std::to_string(result));
}

struct TestGpu final {
    struct Buffer final {
        VkBuffer buffer = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
        VkDeviceSize size = 0;
        void* mapped = nullptr;
    };

    VkInstance instance = VK_NULL_HANDLE;
    VkPhysicalDevice physical = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    VkShaderModule shader = VK_NULL_HANDLE;
    VkDescriptorSetLayout descriptors = VK_NULL_HANDLE;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkPipeline pipeline = VK_NULL_HANDLE;
    VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
    VkCommandPool commands = VK_NULL_HANDLE;
    std::vector<Buffer> buffers;

    ~TestGpu() {
        if (device) {
            (void)vkDeviceWaitIdle(device);
            if (commands) vkDestroyCommandPool(device, commands, nullptr);
            if (descriptorPool) vkDestroyDescriptorPool(device, descriptorPool, nullptr);
            if (pipeline) vkDestroyPipeline(device, pipeline, nullptr);
            if (layout) vkDestroyPipelineLayout(device, layout, nullptr);
            if (descriptors) vkDestroyDescriptorSetLayout(device, descriptors, nullptr);
            if (shader) vkDestroyShaderModule(device, shader, nullptr);
            for (const auto& buffer : buffers) {
                if (buffer.mapped) vkUnmapMemory(device, buffer.memory);
                if (buffer.buffer) vkDestroyBuffer(device, buffer.buffer, nullptr);
                if (buffer.memory) vkFreeMemory(device, buffer.memory, nullptr);
            }
            vkDestroyDevice(device, nullptr);
        }
        if (instance) vkDestroyInstance(instance, nullptr);
    }

    void create(const char* spirv) {
        VkInstanceCreateInfo instanceInfo{};
        instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        check(vkCreateInstance(&instanceInfo, nullptr, &instance));
        std::uint32_t deviceCount = 0;
        check(vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr));
        std::vector<VkPhysicalDevice> devices(deviceCount);
        check(vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data()));
        std::uint32_t family = 0;
        for (const auto candidate : devices) {
            std::uint32_t count = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &count, nullptr);
            std::vector<VkQueueFamilyProperties> families(count);
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &count, families.data());
            const auto found = std::ranges::find_if(families, [](auto properties) {
                return (properties.queueFlags & VK_QUEUE_COMPUTE_BIT) != 0;
            });
            if (found != families.end()) {
                physical = candidate;
                family = static_cast<std::uint32_t>(found - families.begin());
                break;
            }
        }
        if (!physical) throw std::runtime_error("No Vulkan compute queue");
        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(physical, &properties);
        std::cout << "Device " << properties.deviceName << '\n';
        const float priority = 1.0F;
        const VkDeviceQueueCreateInfo queueInfo{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, nullptr, 0, family, 1, &priority};
        VkDeviceCreateInfo deviceInfo{};
        deviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        deviceInfo.queueCreateInfoCount = 1;
        deviceInfo.pQueueCreateInfos = &queueInfo;
        check(vkCreateDevice(physical, &deviceInfo, nullptr, &device));
        vkGetDeviceQueue(device, family, 0, &queue);

        std::ifstream file(spirv, std::ios::binary | std::ios::ate);
        const auto size = file.tellg();
        if (size <= 0 || size % 4 != 0) throw std::runtime_error("Invalid compute SPIR-V file");
        std::vector<std::uint32_t> code(static_cast<std::size_t>(size) / 4);
        if (!file.seekg(0).read(reinterpret_cast<char*>(code.data()), size)) throw std::runtime_error("SPIR-V read failed");
        const VkShaderModuleCreateInfo shaderInfo{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO, nullptr, 0,
                                                   static_cast<std::size_t>(size), code.data()};
        check(vkCreateShaderModule(device, &shaderInfo, nullptr, &shader));
        const std::array<VkDescriptorSetLayoutBinding, 3> bindings{{
            {0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
            {1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
            {2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        }};
        const VkDescriptorSetLayoutCreateInfo descriptorInfo{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
            nullptr, 0, static_cast<std::uint32_t>(bindings.size()), bindings.data()};
        check(vkCreateDescriptorSetLayout(device, &descriptorInfo, nullptr, &descriptors));
        const VkPushConstantRange pushConstants{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(std::uint32_t)};
        const VkPipelineLayoutCreateInfo layoutInfo{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, nullptr, 0, 1,
            &descriptors, 1, &pushConstants};
        check(vkCreatePipelineLayout(device, &layoutInfo, nullptr, &layout));
        const VkPipelineShaderStageCreateInfo stage{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0,
            VK_SHADER_STAGE_COMPUTE_BIT, shader, "main", nullptr};
        const VkComputePipelineCreateInfo pipelineInfo{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO, nullptr, 0,
            stage, layout, VK_NULL_HANDLE, -1};
        check(vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &pipeline));
        const VkDescriptorPoolSize descriptorSize{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 6};
        const VkDescriptorPoolCreateInfo poolInfo{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, nullptr, 0, 2, 1,
            &descriptorSize};
        check(vkCreateDescriptorPool(device, &poolInfo, nullptr, &descriptorPool));
        const VkCommandPoolCreateInfo commandsInfo{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, nullptr, 0, family};
        check(vkCreateCommandPool(device, &commandsInfo, nullptr, &commands));
        buffers.reserve(5);
    }

    Buffer createBuffer(const void* contents, VkDeviceSize bytes) {
        auto& out = buffers.emplace_back();
        out.size = bytes;
        VkBufferCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        info.size = bytes;
        info.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
        check(vkCreateBuffer(device, &info, nullptr, &out.buffer));
        VkMemoryRequirements requirements{};
        vkGetBufferMemoryRequirements(device, out.buffer, &requirements);
        VkPhysicalDeviceMemoryProperties memory{};
        vkGetPhysicalDeviceMemoryProperties(physical, &memory);
        constexpr auto host = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
        std::uint32_t type = 0;
        while (type < memory.memoryTypeCount && (!(requirements.memoryTypeBits & (1U << type)) ||
               (memory.memoryTypes[type].propertyFlags & host) != host)) ++type;
        if (type == memory.memoryTypeCount) throw std::runtime_error("No coherent readback memory");
        const VkMemoryAllocateInfo allocation{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, nullptr, requirements.size, type};
        check(vkAllocateMemory(device, &allocation, nullptr, &out.memory));
        check(vkBindBufferMemory(device, out.buffer, out.memory, 0));
        check(vkMapMemory(device, out.memory, 0, bytes, 0, &out.mapped));
        std::memcpy(out.mapped, contents, static_cast<std::size_t>(bytes));
        return out;
    }

    void dispatch(const Buffer& input, const Buffer& palette, const Buffer& output, std::uint32_t vertices) const {
        VkDescriptorSet set = VK_NULL_HANDLE;
        const VkDescriptorSetAllocateInfo setInfo{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, nullptr,
            descriptorPool, 1, &descriptors};
        check(vkAllocateDescriptorSets(device, &setInfo, &set));
        const std::array<VkDescriptorBufferInfo, 3> infos{{
            {input.buffer, 0, input.size}, {palette.buffer, 0, palette.size}, {output.buffer, 0, output.size},
        }};
        std::array<VkWriteDescriptorSet, 3> writes{};
        for (std::uint32_t binding = 0; binding < writes.size(); ++binding) {
            writes[binding] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, set, binding, 0, 1,
                VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, nullptr, &infos[binding], nullptr};
        }
        vkUpdateDescriptorSets(device, static_cast<std::uint32_t>(writes.size()), writes.data(), 0, nullptr);
        VkCommandBuffer command = VK_NULL_HANDLE;
        const VkCommandBufferAllocateInfo allocation{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, nullptr,
            commands, VK_COMMAND_BUFFER_LEVEL_PRIMARY, 1};
        check(vkAllocateCommandBuffers(device, &allocation, &command));
        const VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, nullptr,
            VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT, nullptr};
        check(vkBeginCommandBuffer(command, &begin));
        vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
        vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
        vkCmdPushConstants(command, layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(vertices), &vertices);
        vkCmdDispatch(command, (vertices + kSkinningWorkgroupSize - 1) / kSkinningWorkgroupSize, 1, 1);
        const VkMemoryBarrier readback{VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, VK_ACCESS_SHADER_WRITE_BIT,
            VK_ACCESS_HOST_READ_BIT};
        vkCmdPipelineBarrier(command, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_HOST_BIT,
                             0, 1, &readback, 0, nullptr, 0, nullptr);
        check(vkEndCommandBuffer(command));
        VkSubmitInfo submission{};
        submission.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submission.commandBufferCount = 1;
        submission.pCommandBuffers = &command;
        check(vkQueueSubmit(queue, 1, &submission, VK_NULL_HANDLE));
    }
};

void verify(const TestGpu::Buffer& out, std::size_t vertices, float translation) {
    const auto* data = static_cast<const float*>(out.mapped);
    const float inverseNormalLength = 1.0F / std::sqrt(12.5F);
    // Independent CPU oracle for four differently transformed influences and zero weights.
    const std::array<float, kSkinningVertexFloats> skinned{0.5F + translation, 5.4F, 2.15F,
        -0.5F * inverseNormalLength, 3.5F * inverseNormalLength, 0, 0.28F, 0.7F, 0.2F, 0.9F};
    const std::array<float, kSkinningVertexFloats> zeroWeight{4, 6, 8, 0, 1, 0, 4, 8, 0, 0};
    for (std::size_t vertex = 0; vertex < vertices; ++vertex) {
        const auto& expected = vertex == 1 ? zeroWeight : skinned;
        for (std::size_t component = 0; component < expected.size(); ++component) {
            if (!(std::abs(data[vertex * expected.size() + component] - expected[component]) <= 0.00002F)) {
                throw std::runtime_error("Vertex " + std::to_string(vertex) + " attribute " + std::to_string(component) +
                    " expected " + std::to_string(expected[component]) + " received " +
                    std::to_string(data[vertex * expected.size() + component]));
            }
        }
    }
    if (data[vertices * kSkinningVertexFloats] != -123.0F) throw std::runtime_error("Dispatch tail wrote past vertex count");
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        TestGpu gpu;
        gpu.create(argv[1]);
        constexpr std::uint32_t count = kSkinningWorkgroupSize + 1;
        assets::GltfPrimitiveData source;
        source.positions.assign(count, {1, 2, 3});
        source.normals.assign(count, {0, 1, 0});
        source.texcoords.assign(count, {0.28F, 0.7F});
        source.texcoords1.assign(count, {0.2F, 0.9F});
        source.joints.assign(count, {0, 1, 2, 3});
        source.weights.assign(count, {0.25F, 0.5F, 0.75F, 1.0F});
        source.positions[1] = {4, 6, 8};
        source.weights[1] = {};
        source.joints[1] = {65535, 65535, 65535, 65535};
        std::vector<GpuBindSkinVertex> packed;
        if (packGpuSkinningVertices(source, packed) != 4) throw std::runtime_error("Invalid joint requirement");
        packed[1].normal = {0, 1, 0, 0};
        packed[1].texcoords = {4, 8, 0, 0};
        const auto bind = gpu.createBuffer(packed.data(), packed.size() * sizeof(packed.front()));
        std::array<animation::Mat4, 4> palette{};
        palette[0].values = {1,0,0,4, 0,1,0,8, 0,0,1,-4, 0,0,0,1};
        palette[1].values = {0,-1,0,-3, 1,0,0,0, 0,0,1,0, 0,0,0,1};
        palette[2].values = {2,0,0,0, 0,3,0,0, 0,0,0.5F,0, 0,0,0,1};
        palette[3].at(1, 3) = 4;
        std::array<float, (count + 1) * kSkinningVertexFloats> blank{};
        blank.fill(-123.0F);
        std::array<TestGpu::Buffer, 2> outputs{};
        for (std::size_t slot = 0; slot < outputs.size(); ++slot) {
            const auto matrices = gpu.createBuffer(palette.data(), sizeof(palette));
            outputs[slot] = gpu.createBuffer(blank.data(), sizeof(blank));
            gpu.dispatch(bind, matrices, outputs[slot], count);
            for (auto& joint : palette) joint.at(0, 3) += 10.0F;
        }
        check(vkQueueWaitIdle(gpu.queue));
        verify(outputs[0], count, 0.0F);
        verify(outputs[1], count, 10.0F);
        std::cout << "CPU/GPU parity passed for 130 vertices, four influences, normals, UV0/UV1, zero weights and two slots\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
