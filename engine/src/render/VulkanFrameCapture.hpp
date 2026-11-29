#pragma once

#include "novacore/core/Log.hpp"

#include <vulkan/vulkan.h>

#include <array>
#include <atomic>
#include <charconv>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <cstdio>
#include <fcntl.h>
#include <sys/stat.h>
#if defined(_WIN32)
#include <io.h>
#include <windows.h>
#else
#include <unistd.h>
#endif
#include <mutex>
#include <limits>
#include <optional>
#include <string_view>
#include <thread>

namespace novacore::render::detail {

// A staging allocation always belongs to exactly one of the renderer, an in-flight
// submission, or the file writer. A slow disk applies back-pressure instead of dropping frames.
template <std::size_t FrameSlots, typename Buffer>
class VulkanFrameCapture final {
    using Clock = std::chrono::steady_clock;
    struct Pending {
        std::size_t buffer;
        std::uint64_t ordinal;
    };

public:
    std::array<Buffer, FrameSlots + 2> buffers{};
    std::size_t frameBytes = 0;

    bool open(const char* path, const char* count, VkExtent2D extent, VkFormat format, bool transferSource,
              const char* rate, const char* delayMs, const char* minimum) {
        const std::string_view limit = count ? count : "";
        const auto parsed = std::from_chars(limit.data(), limit.data() + limit.size(), target_);
        const auto bytes = static_cast<std::uint64_t>(extent.width) * extent.height * 4;
        if (parsed.ec != std::errc{} || parsed.ptr != limit.data() + limit.size() || !target_ ||
            !extent.width || !extent.height || bytes > 128ULL * 1024 * 1024 ||
            target_ > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) / bytes ||
            !validFormat(format, transferSource)) {
            core::logError("render", "capture_failed invalid frame count, extent or BGRA8 transfer-source surface");
            return false;
        }
        minimum_ = target_;
        if (rate || delayMs || minimum) {
            unsigned hz = 0, delay = 0;
            if (!readUnsigned(rate, hz) || hz < 1 || hz > 1000 ||
                (delayMs && (!readUnsigned(delayMs, delay) || delay > 3600000))) {
                core::logError("render", "capture_failed invalid capture rate or delay");
                return false;
            }
            if (minimum) {
                unsigned minCount = 0;
                if (!readUnsigned(minimum, minCount) || !minCount || minCount > target_) {
                    core::logError("render", "capture_failed invalid minimum frame count");
                    return false;
                }
                minimum_ = minCount;
            }
            period_ = std::chrono::nanoseconds(1000000000 / hz);
            delay_ = std::chrono::milliseconds(delay);
        }
        extent_ = extent;
        format_ = format;
        frameBytes = static_cast<std::size_t>(bytes);
        path_ = std::filesystem::path(reinterpret_cast<const char8_t*>(path));
        // Some Windows C runtimes ignore or reject fopen's C11 'x' mode.
        // Create the file exclusively at the OS boundary before attaching stdio.
#if defined(_WIN32)
        const int fd = _wopen(path_.c_str(), _O_CREAT | _O_EXCL | _O_WRONLY | _O_BINARY | _O_SHORT_LIVED | _O_SEQUENTIAL, _S_IREAD | _S_IWRITE);
        if (fd >= 0) {
            // Reserve the raw movie's clusters up front. The logical length still
            // tracks completed writes, so an interrupted output cannot look complete.
            FILE_ALLOCATION_INFO reservation{};
            reservation.AllocationSize.QuadPart = static_cast<LONGLONG>(target_ * bytes);
            const auto file = reinterpret_cast<HANDLE>(_get_osfhandle(fd));
            (void)SetFileInformationByHandle(file, FileAllocationInfo, &reservation, sizeof(reservation));
            output_ = _fdopen(fd, "wb");
            if (!output_) _close(fd);
        }
#else
        const int fd = ::open(path_.c_str(), O_CREAT | O_EXCL | O_WRONLY, 0600);
        if (fd >= 0) {
            output_ = fdopen(fd, "wb");
            if (!output_) ::close(fd);
        }
#endif
        ownsFile_ = output_ != nullptr;
        if (fd >= 0 && !ownsFile_) {
            std::error_code ec;
            std::filesystem::remove(path_, ec);
        }
        if (!ownsFile_) core::logError("render", "capture_failed cannot exclusively create output");
        return ownsFile_;
    }

    void start() {
        for (std::size_t i = 0; i < buffers.size(); ++i) free_.push_back(i);
        writer_ = std::thread([this] { writeFrames(); });
    }

    void checkSurface(VkExtent2D extent, VkFormat format, bool transferSource) {
        if (submitted_ < target_ && (extent.width != extent_.width || extent.height != extent_.height ||
                                     format != format_ || !validFormat(format, transferSource))) {
            failed_ = true;
            core::logError("render", "capture_failed swapchain extent or encoding changed");
        }
    }

    void record(VkCommandBuffer cmd, VkImage image) {
        if (submitted_ == target_ || failed_) return;
        if (period_.count()) {
            const auto now = Clock::now();
            if (!start_) {
                start_ = now;
                nextSample_ = now + delay_;
            }
            if (now < nextSample_) return;
            recordedAt_ = now;
            // Skip missed deadlines so a stall cannot create a burst of near-identical images.
            nextSample_ += period_ * (1 + (now - nextSample_) / period_);
        }
        {
            std::unique_lock lock(mutex_);
            changed_.wait(lock, [&] { return !free_.empty() || failed_; });
            if (failed_) return;
            recording_ = free_.front();
            free_.pop_front();
        }
        VkImageMemoryBarrier transition{};
        transition.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        transition.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        transition.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
        transition.oldLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        transition.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        transition.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        transition.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        transition.image = image;
        transition.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                             0, 0, nullptr, 0, nullptr, 1, &transition);
        VkBufferImageCopy copy{};
        copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        copy.imageExtent = {extent_.width, extent_.height, 1};
        vkCmdCopyImageToBuffer(cmd, image, transition.newLayout, buffers[*recording_].buffer, 1, &copy);

        VkBufferMemoryBarrier host{};
        host.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
        host.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        host.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
        host.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        host.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        host.buffer = buffers[*recording_].buffer;
        host.size = VK_WHOLE_SIZE;
        transition.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
        transition.dstAccessMask = 0;
        std::swap(transition.oldLayout, transition.newLayout);
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT | VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
                             0, 0, nullptr, 1, &host, 1, &transition);
    }

    // Only a successful graphics submit transfers ownership to the frame fence.
    void submitted(std::size_t slot) {
        if (recording_) {
            if (start_) {
                const auto micros = std::chrono::duration_cast<std::chrono::microseconds>(recordedAt_ - *start_);
                core::logInfo("render", "capture_sample," + std::to_string(submitted_) + "," +
                              std::to_string(swapchainSubmissions_) + "," + std::to_string(micros.count()));
            }
            pending_[slot] = Pending{*recording_, submitted_++};
            recording_.reset();
        }
        ++swapchainSubmissions_;
    }

    void retire(std::size_t slot) {
        if (pending_[slot]) {
            std::lock_guard lock(mutex_);
            ready_.push_back(pending_[slot]->buffer);
            pending_[slot].reset();
            changed_.notify_all();
        }
    }

    void finish(bool deviceIdle) {
        if (!ownsFile_) return;
        if (!deviceIdle) failed_ = true;
        if (deviceIdle) {
            // The final slot can wrap. Drain submitted images in ordinal order.
            for (;;) {
                std::optional<std::size_t> first;
                for (std::size_t s = 0; s < pending_.size(); ++s) {
                    if (pending_[s] && (!first || pending_[s]->ordinal < pending_[*first]->ordinal)) first = s;
                }
                if (!first) break;
                retire(*first);
            }
        }
        {
            std::lock_guard lock(mutex_);
            closing_ = true;
            changed_.notify_all();
        }
        if (writer_.joinable()) writer_.join();
        const bool closed = std::fclose(output_) == 0;
        output_ = nullptr;
        if (written_ == submitted_ && written_ >= minimum_ && !failed_ && closed && deviceIdle) {
            core::logInfo("render", "capture_complete frames=" + std::to_string(written_) +
                          " width=" + std::to_string(extent_.width) + " height=" + std::to_string(extent_.height) +
                          " format=bgra8");
        } else {
            core::logError("render", "capture_failed incomplete output, frames=" + std::to_string(written_));
            std::error_code ec;
            std::filesystem::remove(path_, ec);
        }
        ownsFile_ = false;
    }

private:
    static bool readUnsigned(const char* text, unsigned& value) {
        const std::string_view input = text ? text : "";
        const auto parsed = std::from_chars(input.data(), input.data() + input.size(), value);
        return parsed.ec == std::errc{} && parsed.ptr == input.data() + input.size();
    }
    static bool validFormat(VkFormat format, bool transferSource) {
        return transferSource && (format == VK_FORMAT_B8G8R8A8_SRGB || format == VK_FORMAT_B8G8R8A8_UNORM);
    }
    void writeFrames() {
        for (;;) {
            std::size_t index;
            {
                std::unique_lock lock(mutex_);
                changed_.wait(lock, [&] { return closing_ || !ready_.empty(); });
                if (ready_.empty()) return;
                index = ready_.front();
                ready_.pop_front();
            }
            if (!failed_) {
                if (std::fwrite(buffers[index].persistentMapping, 1, frameBytes, output_) == frameBytes) ++written_;
                else failed_ = true;
            }
            {
                std::lock_guard lock(mutex_);
                free_.push_back(index);
                changed_.notify_all();
            }
        }
    }

    VkExtent2D extent_{};
    VkFormat format_ = VK_FORMAT_UNDEFINED;
    std::filesystem::path path_;
    std::FILE* output_ = nullptr;
    std::thread writer_;
    std::mutex mutex_;
    std::condition_variable changed_;
    std::deque<std::size_t> free_, ready_;
    std::array<std::optional<Pending>, FrameSlots> pending_{};
    std::optional<std::size_t> recording_;
    std::uint64_t target_ = 0, minimum_ = 0, submitted_ = 0, written_ = 0;
    std::uint64_t swapchainSubmissions_ = 0;
    std::chrono::nanoseconds period_{};
    std::chrono::milliseconds delay_{};
    std::optional<Clock::time_point> start_;
    Clock::time_point nextSample_{}, recordedAt_{};
    std::atomic<bool> failed_ = false;
    bool closing_ = false, ownsFile_ = false;
};
} // namespace novacore::render::detail
