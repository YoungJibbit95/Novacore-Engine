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
    std::size_t shutdownWaits = 0;
    const auto shutdown = awaitTransferCompletion([&]() noexcept {
        ++shutdownWaits;
        return W::Unknown;
    });
    expect(shutdown == W::Unknown && shutdownWaits == 3, "shutdown cannot treat unknown wait as idle");
    if (!failures) std::cout << "Vulkan transfer completion contracts passed\n";
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
