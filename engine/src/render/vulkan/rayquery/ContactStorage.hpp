#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include <vulkan/vulkan.h>
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>

namespace novacore::render::detail::contact_scene {

inline constexpr VkDeviceSize MiB = 1024U * 1024U;
inline constexpr VkDeviceSize memoryLimit = 128 * MiB;
inline constexpr VkDeviceSize blasLimit = 56 * MiB;
inline constexpr VkDeviceSize scratchLimit = 16 * MiB;
inline constexpr VkDeviceSize inputLimit = 16 * MiB;
inline constexpr VkDeviceSize tlasLimit = 3 * MiB;

inline VkDeviceSize alignTo(VkDeviceSize bytes, VkDeviceSize alignment) {
    return (bytes + alignment - 1) & ~(alignment - 1);
}

struct Device final {
    VkDevice handle{};
    VkPhysicalDeviceMemoryProperties memory{};
    VkPhysicalDeviceAccelerationStructurePropertiesKHR limits{};
    PFN_vkGetBufferDeviceAddress address{};
    PFN_vkCreateAccelerationStructureKHR create{};
    PFN_vkDestroyAccelerationStructureKHR destroy{};
    PFN_vkGetAccelerationStructureDeviceAddressKHR asAddress{};
    PFN_vkGetAccelerationStructureBuildSizesKHR sizes{};
    PFN_vkCmdBuildAccelerationStructuresKHR build{};
    VkDeviceSize allocated{};
    VkDeviceSize blasAllocated{};

    template<class T> void load(T& proc, const char* name) const {
        proc = std::bit_cast<T>(vkGetDeviceProcAddr(handle, name));
    }

    bool initialize(VkDevice device, VkPhysicalDevice physical) {
        handle = device;
        load(address, "vkGetBufferDeviceAddress");
        if (!address) load(address, "vkGetBufferDeviceAddressKHR");
        load(create, "vkCreateAccelerationStructureKHR");
        load(destroy, "vkDestroyAccelerationStructureKHR");
        load(asAddress, "vkGetAccelerationStructureDeviceAddressKHR");
        load(sizes, "vkGetAccelerationStructureBuildSizesKHR");
        load(build, "vkCmdBuildAccelerationStructuresKHR");
        if (!address || !create || !destroy || !asAddress || !sizes || !build) return false;
        vkGetPhysicalDeviceMemoryProperties(physical, &memory);
        VkPhysicalDeviceProperties2 properties{};
        properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
        limits.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR;
        properties.pNext = &limits;
        vkGetPhysicalDeviceProperties2(physical, &properties);
        VkFormatProperties format{};
        vkGetPhysicalDeviceFormatProperties(physical, VK_FORMAT_R32G32B32_SFLOAT, &format);
        return (format.bufferFeatures & VK_FORMAT_FEATURE_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR) &&
               std::has_single_bit(limits.minAccelerationStructureScratchOffsetAlignment) &&
               limits.maxInstanceCount && limits.maxPrimitiveCount && limits.maxGeometryCount;
    }
};

// Slot-owned buffers are grown only after their fence. BLAS storage can be
// shared by several TLASes and is accounted until its last slot retires.
struct Buffer final {
    Device* owner{};
    VkBuffer handle{};
    VkDeviceMemory memory{};
    VkDeviceAddress address{};
    VkDeviceSize capacity{}, allocation{};
    std::byte* mapped{};
    bool blas{};

    Buffer() = default;
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;
    ~Buffer() { clear(); }

    void clear() {
        if (!owner) return;
        if (mapped) vkUnmapMemory(owner->handle, memory);
        if (handle) vkDestroyBuffer(owner->handle, handle, nullptr);
        if (memory) vkFreeMemory(owner->handle, memory, nullptr);
        owner->allocated -= allocation;
        if (blas) owner->blasAllocated -= allocation;
        handle = VK_NULL_HANDLE;
        memory = VK_NULL_HANDLE;
        mapped = nullptr;
        address = capacity = allocation = 0;
        owner = nullptr;
    }

    bool ensure(Device& device, VkDeviceSize bytes, VkBufferUsageFlags usage, bool host, bool bottom = false) {
        if (!bytes || bytes > memoryLimit) return false;
        if (bytes <= capacity) return true;
        clear();
        owner = &device;
        blas = bottom;
        const auto fail = [&]() { clear(); return false; };
        VkBufferCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        info.size = bytes;
        info.usage = usage | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;
        info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        if (vkCreateBuffer(device.handle, &info, nullptr, &handle) != VK_SUCCESS) {
            handle = VK_NULL_HANDLE;
            return fail();
        }
        VkMemoryRequirements requirements{};
        vkGetBufferMemoryRequirements(device.handle, handle, &requirements);
        if (requirements.size > memoryLimit - device.allocated ||
            (blas && requirements.size > blasLimit - device.blasAllocated)) return fail();
        const VkMemoryPropertyFlags wanted = host
            ? VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
            : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
        std::uint32_t type = 0;
        while (type < device.memory.memoryTypeCount &&
                (!(requirements.memoryTypeBits & (1U << type)) ||
                 (device.memory.memoryTypes[type].propertyFlags & wanted) != wanted)) ++type;
        if (type >= device.memory.memoryTypeCount) return fail();
        const VkMemoryAllocateFlagsInfo flags{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO, nullptr,
                                              VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT, 0};
        const VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, &flags, requirements.size, type};
        if (vkAllocateMemory(device.handle, &alloc, nullptr, &memory) != VK_SUCCESS) {
            memory = VK_NULL_HANDLE;
            return fail();
        }
        allocation = requirements.size;
        device.allocated += allocation;
        if (blas) device.blasAllocated += allocation;
        if (vkBindBufferMemory(device.handle, handle, memory, 0) != VK_SUCCESS) return fail();
        const VkBufferDeviceAddressInfo query{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO, nullptr, handle};
        address = device.address(device.handle, &query);
        if (!address) return fail();
        if (host) {
            void* ptr{};
            if (vkMapMemory(device.handle, memory, 0, bytes, 0, &ptr) != VK_SUCCESS) return fail();
            mapped = static_cast<std::byte*>(ptr);
        }
        capacity = bytes;
        return true;
    }
};

struct Acceleration final {
    Buffer storage;
    VkAccelerationStructureKHR handle{};
    VkDeviceAddress address{};

    Acceleration() = default;
    Acceleration(const Acceleration&) = delete;
    Acceleration& operator=(const Acceleration&) = delete;
    ~Acceleration() { clear(); }

    void clear() {
        if (handle) storage.owner->destroy(storage.owner->handle, handle, nullptr);
        handle = VK_NULL_HANDLE;
        address = 0;
        storage.clear();
    }

    bool ensure(Device& device, VkAccelerationStructureTypeKHR type, VkDeviceSize bytes) {
        const bool bottom = type == VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
        if (!bytes || bytes > (bottom ? blasLimit : tlasLimit)) return false;
        if (handle && bytes <= storage.capacity) return true;
        clear();
        if (!storage.ensure(device, bytes, VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR,
                            false, bottom)) return false;
        VkAccelerationStructureCreateInfoKHR info{};
        info.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR;
        info.buffer = storage.handle;
        info.size = bytes;
        info.type = type;
        if (device.create(device.handle, &info, nullptr, &handle) != VK_SUCCESS) {
            handle = VK_NULL_HANDLE;
            clear();
            return false;
        }
        if (bottom) {
            const VkAccelerationStructureDeviceAddressInfoKHR query{
                VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR, nullptr, handle};
            address = device.asAddress(device.handle, &query);
            if (!address) {
                clear();
                return false;
            }
        }
        return true;
    }
};

} // namespace novacore::render::detail::contact_scene
#endif
