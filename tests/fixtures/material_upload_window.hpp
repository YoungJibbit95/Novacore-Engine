#pragma once

#include "../../engine/src/render/vulkan/materials/streaming/UploadWindow.hpp"
#include "../../engine/src/render/vulkan/materials/MaterialStreaming.hpp"
#include "../../engine/src/render/materials/MaterialTextureMath.hpp"
#if __has_include(<vulkan/vulkan.h>)
#include "../../engine/src/render/vulkan/resources/CreateDeviceObject.hpp"
#endif

#include <array>
#include <cstdint>
#include <limits>
#include <memory>
#include <utility>

namespace novacore::render::detail::test {

inline void exerciseMaterialFailurePaths(void (*check)(bool, const char*)) {
#if __has_include(<vulkan/vulkan.h>)
    // A failed single-object create is allowed to scribble on its output.
    // The owner must see a null handle and must still be able to retry.
    int poisoned{}, working{};
    int* visible = nullptr;
    const auto create = [&](VkDevice, const bool* succeed, const VkAllocationCallbacks*, int** output) {
        *output = *succeed ? &working : &poisoned;
        return *succeed ? VK_SUCCESS : VK_ERROR_OUT_OF_HOST_MEMORY;
    };
    check(createDeviceObject(VK_NULL_HANDLE, false, visible, create) == VK_ERROR_OUT_OF_HOST_MEMORY &&
          !visible, "do not destroy or reuse undefined driver output");
    check(createDeviceObject(VK_NULL_HANDLE, true, visible, create) == VK_SUCCESS &&
          visible == &working, "publish only a successful retry");
#endif
    // A owns the last free allocation. After a sampler or descriptor
    // failure the ticket keeps it alive until retirement. B must receive
    // the same mip budget as it would on the synchronous path.
    struct Ticket { std::shared_ptr<MaterialImageAllocation> image; };
    for (const bool complete : {false, true}) {
        UploadWindow<Ticket, 2, 128> pending;
        auto budget = std::make_shared<MaterialImageBudget>();
        budget->limit = 64;
        auto a = std::make_shared<MaterialImageAllocation>();
        check(a->reserve(budget, 64), "reserve A");
        a->markCached();
        pending.retain(Ticket{a}, 32);
        bool done = complete;
        unsigned polls = 0;
        const auto poll = [&]() noexcept {
            ++polls;
            const auto outcome = pending.collect(0, false, [&](Ticket&, bool wait) noexcept {
                if (wait) return UploadProgress::Unknown;
                return done ? UploadProgress::Complete : UploadProgress::Busy;
            }, [](Ticket&) noexcept {});
            return outcome == UploadProgress::Complete || outcome == UploadProgress::Busy;
        };
        check(pending.budgetReady(poll) && polls == 0, "bound transfers should not require polling");
        a.reset();
        if (!complete) {
            check(!pending.budgetReady(poll) && budget->used == 64 && budget->cachedImages == 1 &&
                  !budget->rejected, "defer B while only the ticket owns A");
            done = true;
        }
        MaterialImageAllocation b;
        check(pending.budgetReady(poll) && budget->used == 0 && budget->cachedImages == 0 &&
              b.reserve(budget, 64) && !budget->rejected, "retire A before choosing B's base mip");
    }
}

inline void exerciseMaterialWindow(void (*check)(bool, const char*)) {
    exerciseMaterialFailurePaths(check);
    struct Transfer {
        std::unique_ptr<unsigned> staging;
        std::shared_ptr<unsigned> image;
    };
    using Queue = UploadWindow<Transfer, 3, 100>;
    Queue queue;
    std::array<UploadProgress, 9> replies{};
    replies.fill(UploadProgress::Busy);
    std::array<unsigned, 9> released{};
    unsigned removed{}, polled{}, waited{};
    const auto probe = [&](const Transfer& entry, bool blocking) noexcept {
        if (blocking) ++waited;
        else ++polled;
        return replies[*entry.staging];
    };
    const auto release = [&](const Transfer& entry) noexcept {
        released[removed++] = *entry.staging;
    };
    const auto add = [&](unsigned id, std::uint64_t size) {
        check(queue.fits(size), "ticket must fit before submission");
        Transfer entry{std::make_unique<unsigned>(id), std::make_shared<unsigned>(id)};
        std::weak_ptr<unsigned> watch = entry.image;
        queue.retain(std::move(entry), size);
        return watch;
    };
    const auto collect = [&](std::uint64_t size = 0, bool drain = false) {
        return queue.collect(size, drain, probe, release);
    };

    check(!queue.fits(0) && queue.fits(100) && !queue.fits(101) &&
          !queue.fits(std::numeric_limits<std::uint64_t>::max()), "invalid staging request");
    auto first = add(1, 25);
    auto second = add(2, 45);
    auto third = add(3, 30);
    auto descriptor = third.lock();
    replies[2] = UploadProgress::Complete;
    check(collect() == UploadProgress::Busy && removed == 0 && polled == 1 && waited == 0 &&
          queue.bytes() == 100 && !queue.fits(1) && !first.expired() && !second.expired(),
          "do not reclaim a busy prefix or block normal frame preparation");
    replies[1] = UploadProgress::Complete;
    check(collect(20) == UploadProgress::Complete && waited == 1 && removed == 1 &&
          first.expired() && !second.expired() && queue.bytes() == 75,
          "pressure waits must stop after enough space becomes available");
    auto fourth = add(4, 20);
    check(!queue.fits(1) && queue.bytes() == 95, "slot pressure is independent of byte pressure");
    replies[3] = UploadProgress::Unknown;
    check(collect() == UploadProgress::Unknown && second.expired() && queue.count() == 2 &&
          queue.bytes() == 50 && !fourth.expired(), "unknown completion retains the entire remaining suffix");
    replies[3] = UploadProgress::Complete;
    check(collect() == UploadProgress::Busy && !third.expired() && queue.count() == 1 &&
          released[0] == 1 && released[1] == 2 && released[2] == 3, "descriptor ownership and FIFO");
    descriptor.reset();
    check(third.expired(), "retirement cannot pin an otherwise unused image");
    check(collect(0, true) == UploadProgress::Unknown && !fourth.expired(),
          "a blocking wait that did not complete must not release its ticket");
    replies[4] = UploadProgress::Complete;
    check(collect(101) == UploadProgress::Complete && fourth.expired() && !queue.fits(101) &&
          queue.bytes() == 0 && queue.count() == 0, "oversize uploads must drain and use the serial path");
    auto fifth = add(5, 65);
    auto sixth = add(6, 25);
    replies[5] = UploadProgress::DeviceLost;
    check(collect() == UploadProgress::DeviceLost && queue.count() == 0 && queue.bytes() == 0 &&
          fifth.expired() && sixth.expired() && removed == 6 && released[5] == 6, "device loss releases the suffix");

    MaterialStreamBudget budget{2};
    MaterialStreamCursor<unsigned, 2> cursor;
    unsigned decodes{};
    const auto tryLater = [&]() -> std::shared_ptr<unsigned> {
        budget.defer();
        return {};
    };
    const auto decode = [&]() -> std::shared_ptr<unsigned> {
        if (!budget.startImage()) return {};
        return std::make_shared<unsigned>(++decodes);
    };
    check(cursor.resolve(0, budget, decode) != nullptr, "first decode missing");
    check(cursor.resolve(1, budget, tryLater) == nullptr && !cursor.resolved[1] && budget.used == 1,
          "transfer pressure must not consume a decoder slot or cache a failed image");
    budget.defer();
    check(!budget.startImage() && budget.deferrals == 1, "one backpressure event per frame");
    budget.beginFrame();
    check(cursor.resolve(0, budget, decode) != nullptr && cursor.resolve(1, budget, decode) != nullptr &&
          budget.used == 1 && decodes == 2, "resume from the interrupted texture slot");
}

} // namespace novacore::render::detail::test
