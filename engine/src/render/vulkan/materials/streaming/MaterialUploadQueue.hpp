#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "novacore/render/Renderer.hpp"
#include "../MaterialTextureResources.hpp"
#include "UploadWindow.hpp"
#include "../../resources/VulkanTransferResult.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <memory>
#include <optional>
#include <utility>

namespace novacore::render::detail {

// Shared descriptors may still be in use when a sky image changes. Only
// fresh assets with private, unpublished descriptor sets can opt into overlap.
enum class UploadScope { Shared, NewMaterial };

struct MaterialUploadTicket final {
    VkCommandPool pool{};
    VkQueue queue{};
    VkCommandBuffer command{};
    VkFence fence{};
    std::unique_ptr<TextureBuffer> staging;
    std::shared_ptr<TextureImage> image;
};

// The upload and the consuming frame submit on the same graphics queue.
// Image barriers order transfer writes before fragment sampling. Fences
// protect CPU-side resource reclamation only. This is not a transfer queue.
class MaterialUploadQueue final {
    using Window = UploadWindow<MaterialUploadTicket, 12, 64ULL * 1024 * 1024>;
    VkDevice device_{};
    VkQueue queue_{};
    Window window_;
    // An ambiguous submit might never signal a fence. Keep it separate.
    std::optional<MaterialUploadTicket> uncertain_;
    bool lost_ = false;
    bool stalled_ = false;
    bool enabled_ = false;
    std::uint64_t queued_ = 0, waits_ = 0, drains_ = 0, peakBytes_ = 0, recoveries_ = 0;
    std::size_t peakCount_ = 0;

    void release(MaterialUploadTicket& ticket) noexcept {
        vkFreeCommandBuffers(device_, ticket.pool, 1, &ticket.command);
        if (ticket.fence) vkDestroyFence(device_, ticket.fence, nullptr);
    }

    [[nodiscard]] UploadProgress status(MaterialUploadTicket& ticket, bool wait, bool drain) noexcept {
        if (lost_) return UploadProgress::DeviceLost;
        const auto result = vkGetFenceStatus(device_, ticket.fence);
        if (result == VK_SUCCESS) return UploadProgress::Complete;
        if (result == VK_ERROR_DEVICE_LOST) return UploadProgress::DeviceLost;
        if (result == VK_NOT_READY && !wait) return UploadProgress::Busy;
        if (result == VK_NOT_READY) {
            if (drain) ++drains_;
            else ++waits_;
            const auto waited = vkWaitForFences(device_, 1, &ticket.fence, VK_TRUE,
                                                std::numeric_limits<std::uint64_t>::max());
            if (waited == VK_SUCCESS) return UploadProgress::Complete;
            if (waited == VK_ERROR_DEVICE_LOST) return UploadProgress::DeviceLost;
            logTransferFailure("vkWaitForFences(material)", waited);
        } else {
            logTransferFailure("vkGetFenceStatus(material)", result);
        }
        ++recoveries_;
        const auto idle = vkQueueWaitIdle(ticket.queue);
        if (idle == VK_SUCCESS) return UploadProgress::Complete;
        if (idle == VK_ERROR_DEVICE_LOST) return UploadProgress::DeviceLost;
        return UploadProgress::Unknown;
    }

    [[nodiscard]] bool collect(VkDeviceSize bytes, bool drain) noexcept {
        const auto progress = window_.collect(bytes, drain,
            [&](auto& t, bool wait) noexcept { return status(t, wait, drain); },
            [&](auto& t) noexcept { release(t); });
        if (progress == UploadProgress::DeviceLost) lost_ = true;
        stalled_ = progress == UploadProgress::Unknown;
        return !stalled_;
    }

public:
    void initialize(VkDevice device, bool enabled) noexcept {
        device_ = device;
        enabled_ = enabled;
    }
    [[nodiscard]] bool blocked() const noexcept { return lost_ || stalled_ || uncertain_.has_value(); }

    // During normal frame preparation never wait for an outstanding fence.
    // On teardown keep uncertain work alive until explicitly resolved.
    [[nodiscard]] bool retire(bool drain) noexcept {
        if (uncertain_) {
            const auto result = lost_ ? VK_ERROR_DEVICE_LOST : vkQueueWaitIdle(uncertain_->queue);
            if (result != VK_SUCCESS && result != VK_ERROR_DEVICE_LOST) return false;
            if (result == VK_ERROR_DEVICE_LOST) lost_ = true;
            release(*uncertain_);
            uncertain_.reset();
        }
        return collect(0, drain);
    }

    [[nodiscard]] bool budgetReady() noexcept {
        if (blocked()) return false;
        return window_.budgetReady([&]() noexcept { return collect(0, false) && !blocked(); });
    }

    [[nodiscard]] bool canDecode() noexcept {
        if (blocked()) return false;
        if (!enabled_ || window_.fits(1)) return true;
        return collect(0, false) && !blocked() && window_.fits(1);
    }

    // Called with actual VkBuffer memory requirements before vkAllocateMemory.
    [[nodiscard]] bool makeRoom(VkDeviceSize bytes) noexcept {
        if (blocked()) return false;
        if (!enabled_ || window_.fits(bytes)) return true;
        return collect(bytes, false) && !blocked();
    }

    [[nodiscard]] bool submit(MaterialUploadTicket ticket, VkDeviceSize size, UploadScope scope) noexcept {
        // This backend always uses the graphics queue. Reject a future
        // cross-queue caller rather than relying on an absent semaphore.
        if (blocked() || (queue_ && queue_ != ticket.queue)) {
            release(ticket);
            return false;
        }
        queue_ = ticket.queue;
        if (enabled_ && scope == UploadScope::NewMaterial && size && size <= Window::capacityBytes) {
            assert(window_.fits(size));
            VkFenceCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
            VkFence fence{};
            const auto created = vkCreateFence(device_, &info, nullptr, &fence);
            if (created == VK_SUCCESS) ticket.fence = fence;
            else if (created == VK_ERROR_DEVICE_LOST) {
                lost_ = true;
                release(ticket);
                return false;
            }
            // Fence allocation failure before submission can use the eager path.
        }
        VkSubmitInfo batch{};
        batch.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        batch.commandBufferCount = 1;
        batch.pCommandBuffers = &ticket.command;
        const auto result = vkQueueSubmit(ticket.queue, 1, &batch, ticket.fence);
        const auto submitted = classifySubmission(result);
        if (submitted == TransferSubmission::Accepted && ticket.fence) {
            window_.retain(std::move(ticket), size);
            ++queued_;
            peakCount_ = std::max(peakCount_, window_.count());
            peakBytes_ = std::max(peakBytes_, window_.bytes());
            return true;
        }
        if (result != VK_SUCCESS) logTransferFailure("vkQueueSubmit(material)", result);
        const auto outcome = resolveTransferSubmission(submitted, [&]() noexcept {
            return classifyWait(vkQueueWaitIdle(ticket.queue));
        });
        if (outcome == TransferOutcome::Unconfirmed) {
            uncertain_.emplace(std::move(ticket));
            return false;
        }
        if (outcome == TransferOutcome::DeviceLost) lost_ = true;
        release(ticket);
        return outcome == TransferOutcome::Complete;
    }

    [[nodiscard]] MaterialUploadStats stats() const noexcept {
        return {enabled_, window_.count(), peakCount_, window_.bytes(), peakBytes_,
                queued_, waits_, recoveries_, drains_};
    }

    void report() const noexcept {
        if (!enabled_) return;
        std::fprintf(stderr, "Material transfers queued=%llu peak_count=%zu peak_staging_bytes=%llu "
                     "pressure_waits=%llu recovery_waits=%llu drain_waits=%llu\n", static_cast<unsigned long long>(queued_),
                     peakCount_, static_cast<unsigned long long>(peakBytes_),
                     static_cast<unsigned long long>(waits_), static_cast<unsigned long long>(recoveries_),
                     static_cast<unsigned long long>(drains_));
    }
};

} // namespace novacore::render::detail

#endif
