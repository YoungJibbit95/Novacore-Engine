#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <type_traits>
#include <utility>

namespace novacore::render::detail {

enum class UploadProgress { Complete, Busy, Unknown, DeviceLost };

// Submitted resources cannot depend on a later heap allocation succeeding.
// Each entry owns everything referenced by one transfer on the graphics queue.
// Release a contiguous prefix. Newer work may finish sooner, but cannot cause
// an older staging allocation to be recycled without its own completion.
template<class Ticket, std::size_t Slots, std::uint64_t Bytes>
class UploadWindow final {
    static_assert(Slots > 0 && Bytes > 0 && std::is_nothrow_move_constructible_v<Ticket>);

    struct Entry {
        Ticket ticket;
        std::uint64_t bytes;
    };
    std::array<std::optional<Entry>, Slots> entries_{};
    std::size_t first_ = 0;
    std::size_t count_ = 0;
    std::uint64_t bytes_ = 0;

public:
    static constexpr std::uint64_t capacityBytes = Bytes;
    [[nodiscard]] std::size_t count() const noexcept { return count_; }
    [[nodiscard]] std::uint64_t bytes() const noexcept { return bytes_; }
    // Image ownership changes only on the render thread. A weak cache
    // entry does not count. A lone ticket still consumes real GPU memory,
    // but must not affect lasting residency decisions after a failed bind.
    [[nodiscard]] bool retainsUnownedImage() const noexcept {
        for (std::size_t offset = 0; offset < count_; ++offset) {
            if (entries_[(first_ + offset) % Slots]->ticket.image.use_count() == 1) return true;
        }
        return false;
    }

    template <class Poll>
    [[nodiscard]] bool budgetReady(Poll&& poll) noexcept {
        return !retainsUnownedImage() || (poll() && !retainsUnownedImage());
    }

    [[nodiscard]] bool fits(std::uint64_t size) const noexcept {
        return size && size <= Bytes - bytes_ && count_ < Slots;
    }

    // Only the single render thread submits and commits. Admission is
    // resolved before allocation and cannot change until the submit returns.
    void retain(Ticket&& ticket, std::uint64_t size) noexcept {
        assert(fits(size));
        auto& next = entries_[(first_ + count_) % Slots];
        assert(!next.has_value());
        next.emplace(Entry{std::move(ticket), size});
        bytes_ += size;
        ++count_;
    }

    // A nonblocking pass leaves busy entries untouched. Under pressure
    // wait only until the incoming allocation fits. Oversized transfers
    // require an empty window and use the blocking path outside this class.
    template<class Probe, class Release>
    [[nodiscard]] UploadProgress collect(std::uint64_t incoming, bool drain,
                                         Probe&& probe, Release&& release) noexcept {
        while (count_) {
            auto& current = *entries_[first_];
            const bool wait = drain || (incoming && !fits(incoming));
            const auto state = probe(current.ticket, wait);
            if (state != UploadProgress::Complete && state != UploadProgress::DeviceLost) {
                if (state == UploadProgress::Busy && wait) return UploadProgress::Unknown;
                return state;
            }
            release(current.ticket);
            bytes_ -= current.bytes;
            entries_[first_].reset();
            first_ = (first_ + 1) % Slots;
            --count_;
            if (state == UploadProgress::DeviceLost) {
                // All entries belong to this same lost logical device.
                while (count_) {
                    release(entries_[first_]->ticket);
                    entries_[first_].reset();
                    first_ = (first_ + 1) % Slots;
                    --count_;
                }
                bytes_ = 0;
                return state;
            }
            if (incoming && !drain && fits(incoming)) break;
        }
        return UploadProgress::Complete;
    }
};

} // namespace novacore::render::detail
