#include "../engine/src/render/vulkan/resources/TransferCompletion.hpp"

#include <array>
#include <cstdlib>
#include <iostream>
#include <string_view>

namespace {
using namespace novacore::render::detail;
int failures = 0;
void expect(bool condition, std::string_view name) {
    if (!condition) {
        ++failures;
        std::cerr << "[fail] " << name << '\n';
    }
}
template<std::size_t N>
void check(TransferSubmission submission, std::array<TransferWait, N> results,
           TransferOutcome expected, std::size_t expectedWaits, std::string_view name) {
    std::size_t waits = 0;
    const auto outcome = resolveTransferSubmission(submission, [&]() noexcept {
        if (waits >= results.size()) std::abort();
        return results[waits++];
    });
    expect(outcome == expected && waits == expectedWaits, name);
    expect(transferMayRetire(outcome) == (expected != TransferOutcome::Unconfirmed), "retirement gate");
    expect(transferMayPublish(outcome) == (expected == TransferOutcome::Complete), "publication gate");
}
}

int main() {
    using enum TransferSubmission;
    using W = TransferWait;
    using O = TransferOutcome;
    check(Accepted, std::array{W::Complete}, O::Complete, 1, "successful submit and completion");
    check(Rejected, std::array<W, 0>{}, O::Rejected, 0, "OOM submit rejection never waits");
    check(DeviceLost, std::array<W, 0>{}, O::DeviceLost, 0, "submit device loss retires but never publishes");
    check(Accepted, std::array{W::DeviceLost}, O::DeviceLost, 1, "wait device loss never publishes");
    check(Accepted, std::array{W::Unknown, W::Complete}, O::Complete, 2, "transient wait failure retries");
    check(Accepted, std::array{W::Unknown, W::Unknown, W::DeviceLost}, O::DeviceLost, 3, "lost on final retry");
    check(Accepted, std::array{W::Unknown, W::Unknown, W::Unknown}, O::Unconfirmed, 3, "unconfirmed completion forbids retirement");
    check(Unknown, std::array{W::Complete}, O::Rejected, 1, "unknown submit can retire after idle but never publish");
    check(Unknown, std::array{W::Unknown, W::Unknown, W::Unknown}, O::Unconfirmed, 3, "unknown submit and wait forbid retirement");
    int fenceWaits = 0;
    int idleWaits = 0;
    const auto fallback = resolveFenceTransferSubmission(Accepted,
        [&]() noexcept { ++fenceWaits; return W::Unknown; },
        [&]() noexcept { ++idleWaits; return W::Complete; });
    expect(fallback == O::Complete && fenceWaits == 2 && idleWaits == 1, "accepted fence fallback");
    fenceWaits = idleWaits = 0;
    const auto ambiguous = resolveFenceTransferSubmission(Unknown,
        [&]() noexcept { ++fenceWaits; return W::Complete; },
        [&]() noexcept { ++idleWaits; return W::Complete; });
    expect(ambiguous == O::Rejected && fenceWaits == 0 && idleWaits == 1, "ambiguous submit never waits its fence");
    fenceWaits = idleWaits = 0;
    const auto stalled = resolveFenceTransferSubmission(Accepted,
        [&]() noexcept { ++fenceWaits; return W::Unknown; },
        [&]() noexcept { ++idleWaits; return W::Unknown; });
    expect(stalled == O::Unconfirmed && fenceWaits == 2 && idleWaits == 1 &&
        !transferMayRetire(stalled), "failed fence and idle do not retire");
    std::size_t shutdownWaits = 0;
    const auto shutdown = awaitTransferCompletion([&]() noexcept {
        ++shutdownWaits;
        return W::Unknown;
    });
    expect(shutdown == W::Unknown && shutdownWaits == 3, "shutdown cannot treat unknown wait as idle");
    if (!failures) std::cout << "Vulkan transfer completion contracts passed\n";
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
