#include "ContactScene.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "ContactGeometry.hpp"
#include "../device/VulkanDeviceContext.hpp"
#include <new>
#include <unordered_map>

namespace novacore::render::detail {
namespace contact_scene {

using Entries = std::unordered_map<std::uint64_t, std::shared_ptr<Bottom>>;
inline constexpr std::size_t maxStaticEntries = 320;
inline constexpr std::size_t maxPoseEntries = 24;
inline constexpr std::size_t maxStaticBuilds = 12;
inline constexpr std::size_t maxPoseBuilds = 8;

struct Job final {
    Bottom* bottom{};
    const GpuMeshAsset* asset{}; // Borrowed only until staging has completed.
    VkDeviceSize hostBase{}, poseBase{}, scratchBase{};
};

struct Slot final {
    // Shared references pin each unique static BLAS until the graphics fence.
    // Mutable BLAS are private to this slot and can be refitted in place.
    Entries animated;
    std::vector<std::shared_ptr<Bottom>> retained;
    std::vector<Job> jobs;
    std::vector<PoseCopy> copies;
    std::vector<VkAccelerationStructureInstanceKHR> instances;
    Buffer host, poses, scratch;
    Acceleration top;
    VkAccelerationStructureGeometryKHR geometry{};
    VkDeviceAddress scratchStart{};
    bool ready{}, bottomRecorded{}, topRecorded{};

    void retire(bool enabled) {
        ready = bottomRecorded = topRecorded = false;
        if (!enabled) {
            top.clear();
            host.clear();
            poses.clear();
            scratch.clear();
            animated.clear();
        }
        jobs.clear();
        copies.clear();
        instances.clear();
        retained.clear();
    }

    [[nodiscard]] VkAccelerationStructureBuildGeometryInfoKHR info() const {
        VkAccelerationStructureBuildGeometryInfoKHR build{};
        build.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
        build.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
        build.flags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR;
        build.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
        build.geometryCount = 1;
        build.pGeometries = &geometry;
        return build;
    }

    bool stage(Device& device, std::uint32_t slot, VkDeviceSize hostBytes, VkDeviceSize poseBytes,
               VkDeviceSize scratchBytes) {
        if (instances.empty()) return false;
        constexpr VkDeviceSize alignment = 16;
        const auto instanceBytes = instances.size() * sizeof(VkAccelerationStructureInstanceKHR);
        const auto required = hostBytes + instanceBytes + alignment - 1;
        if (required > hostLimit || !host.ensure(device, std::bit_ceil(required), inputUsage, true)) return false;
        if (poseBytes && !poses.ensure(device, std::bit_ceil(poseBytes),
                                      inputUsage | VK_BUFFER_USAGE_TRANSFER_DST_BIT, false)) return false;
        if (host.address % 4 || poses.address % 4) return false;
        const auto start = alignTo(host.address, alignment) - host.address;
        std::memcpy(host.mapped + start, instances.data(), instanceBytes);
        for (auto& job : jobs) {
            if (!job.bottom->stage(job.asset, slot, host, start + instanceBytes + job.hostBase,
                                   poses, job.poseBase, copies)) return false;
            job.asset = nullptr;
        }

        geometry = {};
        geometry.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
        geometry.geometryType = VK_GEOMETRY_TYPE_INSTANCES_KHR;
        auto& data = geometry.geometry.instances;
        data.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR;
        data.data.deviceAddress = host.address + start;
        const auto build = info();
        const auto count = static_cast<std::uint32_t>(instances.size());
        VkAccelerationStructureBuildSizesInfoKHR sizes{};
        sizes.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;
        device.sizes(device.handle, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &build, &count, &sizes);
        if (sizes.accelerationStructureSize > tlasLimit ||
            !top.ensure(device, build.type, alignTo(sizes.accelerationStructureSize, 64 * 1024))) return false;
        const auto align = device.limits.minAccelerationStructureScratchOffsetAlignment;
        if (sizes.buildScratchSize > scratchLimit) return false;
        const auto total = std::max(sizes.buildScratchSize, scratchBytes) + align;
        if (total > scratchLimit ||
            !scratch.ensure(device, std::bit_ceil(total), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, false)) return false;
        scratchStart = alignTo(scratch.address, align);
        return true;
    }

    void recordBlas(Device& device, VkCommandBuffer command) {
        if (!ready || bottomRecorded) return;
        if (!copies.empty()) {
            barrier(command, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_HOST_BIT,
                    VK_ACCESS_SHADER_WRITE_BIT | VK_ACCESS_HOST_WRITE_BIT,
                    VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_READ_BIT);
            for (const auto& copy : copies) vkCmdCopyBuffer(command, copy.input, poses.handle, 1, &copy.region);
        }
        // AS build *input* is a shader read. Include the instance stream on
        // host-only frames, even if all static BLAS were already resident.
        barrier(command, VK_PIPELINE_STAGE_HOST_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT,
                VK_ACCESS_HOST_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT, buildStage, VK_ACCESS_SHADER_READ_BIT);
        for (const auto& job : jobs) job.bottom->record(device, command, scratchStart + job.scratchBase);
        bottomRecorded = true;
    }

    void recordTlas(Device& device, VkCommandBuffer command) {
        if (!ready || !bottomRecorded || topRecorded) return;
        // Order AS reads after all fresh BLAS writes, then reuse their scratch
        // for the TLAS. Rebuild membership as casters enter or leave the set.
        barrier(command, buildStage, asRead | asWrite, buildStage, asRead | asWrite);
        auto build = info();
        build.dstAccelerationStructure = top.handle;
        build.scratchData.deviceAddress = scratchStart;
        const VkAccelerationStructureBuildRangeInfoKHR range{
            static_cast<std::uint32_t>(instances.size()), 0, 0, 0};
        const auto* ranges = &range;
        device.build(command, 1, &build, &ranges);
        barrier(command, buildStage, asWrite,
                VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, asRead);
        topRecorded = true;
    }
};

struct Budget final {
    std::uint32_t staticTriangles{}, poseTriangles{};
    std::size_t staticBuilds{}, poseBuilds{};
    std::size_t staticDescriptions{}, poseDescriptions{};
    VkDeviceSize host{}, poses{}, scratch{};
    bool waitingForFence{};

    bool schedule(Device& device, Slot& slot, Bottom& bottom, const GpuMeshAsset* asset, auto&& makeRoom) {
        if (!bottom.dynamic && bottom.built) return true;
        const auto& sizes = bottom.sizes;
        const auto align = device.limits.minAccelerationStructureScratchOffsetAlignment;
        const auto base = alignTo(scratch, align);
        const auto bytes = bottom.built ? sizes.updateScratchSize : sizes.buildScratchSize;
        const auto reserved = maxInstances * sizeof(VkAccelerationStructureInstanceKHR) + 16;
        auto& triangles = bottom.dynamic ? poseTriangles : staticTriangles;
        auto& builds = bottom.dynamic ? poseBuilds : staticBuilds;
        if (!sizes.accelerationStructureSize ||
            builds >= (bottom.dynamic ? maxPoseBuilds : maxStaticBuilds) ||
            triangles + bottom.triangles > (bottom.dynamic ? maxPoseTriangles : maxStaticTriangles) ||
            host + bottom.hostBytes + reserved > hostLimit || poses + bottom.poseBytes > poseLimit ||
            base + bytes + align > scratchLimit) return false;
        // Bound retries even on allocation failure, and never evict a resident
        // object for a replacement that cannot fit the current build batch.
        ++builds;
        if (!makeRoom() || !bottom.acceleration.ensure(device, VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR,
                                                       sizes.accelerationStructureSize)) return false;
        slot.jobs.push_back({&bottom, asset, host, poses, base});
        triangles += bottom.triangles;
        host += bottom.hostBytes;
        poses += bottom.poseBytes;
        scratch = base + bytes;
        return true;
    }
};

struct Cache final {
    Device device; // Destroyed last, after all slot and cache allocations.
    Entries statics;
    // Negative results must never take residency slots from usable geometry.
    std::unordered_map<std::uint64_t, std::weak_ptr<const assets::GltfMeshData>> unsupported;
    std::array<Slot, kDynamicMeshFrameCount> slots;
    std::vector<Candidate> candidates;
    std::uint64_t serial{};
    std::uint32_t submittedInstances{};

    void prune(Entries& entries, const GpuMeshResourceMap& meshes) const {
        std::erase_if(entries, [&](const auto& pair) {
            const auto& [key, bottom] = pair;
            if (serial - bottom->lastFrame > 120) return true;
            if (key == boxKey) return false;
            const auto found = meshes.find(key);
            return found == meshes.end() || found->second.state != GpuMeshState::Resident ||
                   bottom->source.lock() != found->second.textureSource;
        });
    }

    // Candidates arrive nearest first. Keep everything already chosen in this
    // frame, expire the least recently needed geometry, then the farthest.
    // Removing the cache reference never invalidates a submitted slot's TLAS.
    bool evict(Entries& entries, bool requireStorage, VkDeviceSize& retiring) {
        auto victim = entries.end();
        for (auto it = entries.begin(); it != entries.end(); ++it) {
            const auto& item = *it->second;
            if (item.lastFrame == serial || (requireStorage && !item.acceleration.handle)) continue;
            if (victim == entries.end() || item.lastFrame < victim->second->lastFrame ||
                (item.lastFrame == victim->second->lastFrame && item.distance2 > victim->second->distance2))
                victim = it;
        }
        if (victim == entries.end()) return false;
        if (victim->second.use_count() > 1) retiring += victim->second->acceleration.storage.allocation;
        entries.erase(victim);
        return true;
    }

    bool makeRoom(Slot& slot, Budget& budget, const Bottom& bottom) {
        if (bottom.acceleration.handle) return true;
        if (budget.waitingForFence) return false;
        const auto needed = alignTo(bottom.sizes.accelerationStructureSize, 64 * 1024);
        VkDeviceSize retiring = 0;
        while (needed > blasLimit - device.blasAllocated + retiring) {
            if (!evict(statics, true, retiring) && !evict(slot.animated, true, retiring)) break;
        }
        // Avoid re-inserting an evicted far caster before its old slot retires.
        budget.waitingForFence = retiring != 0;
        return !budget.waitingForFence && needed <= blasLimit - device.blasAllocated;
    }

    Bottom* accept(Slot& slot, Budget& budget, const Candidate& candidate) {
        const auto* asset = candidate.asset;
        const bool dynamic = asset && asset->usage == MeshResourceUsage::DynamicVertices;
        auto& entries = dynamic ? slot.animated : statics;
        const auto key = candidate.key();
        auto found = entries.find(key);
        if (found == entries.end()) {
            if (budget.waitingForFence || unsupported.contains(key) ||
                (dynamic ? budget.poseBuilds >= maxPoseBuilds : budget.staticBuilds >= maxStaticBuilds)) return nullptr;
            // Metadata checks include validating the complete index stream.
            // Cold, unsupported and over-capacity assets share this work cap.
            auto& descriptions = dynamic ? budget.poseDescriptions : budget.staticDescriptions;
            if (descriptions >= 2 * (dynamic ? maxPoseBuilds : maxStaticBuilds)) return nullptr;
            ++descriptions;
            auto bottom = std::make_shared<Bottom>();
            if (!bottom->describe(device, asset)) {
                if (asset && unsupported.size() < maxStaticEntries) unsupported.emplace(key, asset->textureSource);
                return nullptr;
            }
            VkDeviceSize retiring = 0;
            if (entries.size() >= (dynamic ? maxPoseEntries : maxStaticEntries) &&
                !evict(entries, false, retiring)) return nullptr;
            found = entries.emplace(key, std::move(bottom)).first;
        }
        auto& bottom = *found->second;
        if (bottom.lastFrame != serial) {
            bottom.lastFrame = serial;
            bottom.distance2 = candidate.distance2;
            bottom.accepted = budget.schedule(device, slot, bottom, asset,
                [&] { return makeRoom(slot, budget, bottom); });
            if (bottom.accepted) slot.retained.push_back(found->second);
        }
        return bottom.accepted ? &bottom : nullptr;
    }

    bool prepare(const RenderFrameInfo& frame, const GpuMeshResourceMap& meshes, std::uint32_t slotIndex) {
        auto& slot = slots[slotIndex];
        ++serial;
        prune(statics, meshes);
        prune(slot.animated, meshes);
        std::erase_if(unsupported, [&](const auto& pair) {
            const auto found = meshes.find(pair.first);
            return found == meshes.end() || found->second.textureSource != pair.second.lock();
        });
        selectCasters(frame, meshes, slotIndex, candidates);
        Budget budget;
        for (const auto& candidate : candidates) {
            if (slot.instances.size() >= device.limits.maxInstanceCount) break;
            const auto* bottom = accept(slot, budget, candidate);
            if (!bottom) continue;
            VkAccelerationStructureInstanceKHR instance{};
            instance.transform = candidate.transform;
            instance.mask = mask;
            instance.flags = VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR;
            instance.accelerationStructureReference = bottom->acceleration.address;
            slot.instances.push_back(instance);
        }
        candidates.clear();
        if (!slot.stage(device, slotIndex, budget.host, budget.poses, budget.scratch)) return false;
        submittedInstances = static_cast<std::uint32_t>(slot.instances.size());
        slot.ready = true;
        return true;
    }
};

} // namespace contact_scene

ContactScene::ContactScene() = default;
ContactScene::~ContactScene() = default;

void ContactScene::retire(std::uint32_t slot, bool enabled) {
    if (!cache_ || slot >= cache_->slots.size()) return;
    cache_->submittedInstances = 0;
    cache_->slots[slot].retire(enabled);
    if (!enabled) {
        cache_->statics.clear();
        cache_->unsupported.clear();
    }
}

bool ContactScene::prepare(VulkanDeviceContext& context, const RenderFrameInfo& frame,
                           const GpuMeshResourceMap& meshes, std::uint32_t slot) {
    if (slot >= kDynamicMeshFrameCount) return false;
    retire(slot, context.rayQueriesEnabled());
    if (!context.rayQueriesEnabled()) return false;
    try {
        if (!cache_) {
            auto cache = std::make_unique<contact_scene::Cache>();
            if (!cache->device.initialize(context.device(), context.physicalDevice())) return false;
            cache_ = std::move(cache);
        }
        if (cache_->device.handle != context.device()) return false;
        if (cache_->prepare(frame, meshes, slot)) return true;
    } catch (const std::bad_alloc&) {
        // This optional pass must not invalidate the already prepared raster frame.
    }
    retire(slot, true);
    return false;
}

void ContactScene::recordBlas(VkCommandBuffer command, std::uint32_t slot) {
    if (cache_ && slot < cache_->slots.size()) cache_->slots[slot].recordBlas(cache_->device, command);
}

void ContactScene::recordTlas(VkCommandBuffer command, std::uint32_t slot) {
    if (cache_ && slot < cache_->slots.size()) cache_->slots[slot].recordTlas(cache_->device, command);
}

VkAccelerationStructureKHR ContactScene::tlas(std::uint32_t slot) const {
    return cache_ && slot < cache_->slots.size() && cache_->slots[slot].ready
        ? cache_->slots[slot].top.handle : VK_NULL_HANDLE;
}

std::uint64_t ContactScene::residentBytes() const { return cache_ ? cache_->device.allocated : 0; }
std::uint32_t ContactScene::instanceCount() const { return cache_ ? cache_->submittedInstances : 0; }

void ContactScene::destroy(VkDevice device) {
    if (cache_ && cache_->device.handle == device) cache_.reset();
}

} // namespace novacore::render::detail
#endif
