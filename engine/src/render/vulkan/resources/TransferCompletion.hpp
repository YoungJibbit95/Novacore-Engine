#pragma once

namespace novacore::render::detail {

// Driver-independent policy used by the synchronous Vulkan transfer path.
// Only an accepted submission followed by confirmed completion may publish.
enum class TransferSubmission { Accepted, Rejected, DeviceLost, Unknown };
enum class TransferWait { Complete, DeviceLost, Unknown };
enum class TransferOutcome { Complete, Rejected, DeviceLost, Unconfirmed };

template<class Wait>
[[nodiscard]] TransferWait awaitTransferCompletion(Wait&& wait) noexcept {
    constexpr int attempts = 3;
    for (int i = 0; i < attempts; ++i) {
        const auto status = wait();
        if (status != TransferWait::Unknown) return status;
    }
    return TransferWait::Unknown;
}

template<class Wait>
[[nodiscard]] TransferOutcome resolveTransferSubmission(TransferSubmission submission, Wait&& wait) noexcept {
    if (submission == TransferSubmission::Rejected) return TransferOutcome::Rejected;
    if (submission == TransferSubmission::DeviceLost) return TransferOutcome::DeviceLost;
    const auto completion = awaitTransferCompletion(wait);
    if (completion == TransferWait::DeviceLost) return TransferOutcome::DeviceLost;
    if (completion != TransferWait::Complete) return TransferOutcome::Unconfirmed;
    return submission == TransferSubmission::Accepted ? TransferOutcome::Complete : TransferOutcome::Rejected;
}

// An ambiguous submit may never signal its fence. Only a known accepted
// submit may wait on that fence; use idle as the bounded recovery fallback.
template<class FenceWait, class IdleWait>
[[nodiscard]] TransferOutcome resolveFenceTransferSubmission(
    TransferSubmission submission, FenceWait&& waitFence, IdleWait&& waitIdle) noexcept {
    int attempt = 0;
    return resolveTransferSubmission(submission, [&]() noexcept {
        return submission == TransferSubmission::Accepted && attempt++ < 2
            ? waitFence() : waitIdle();
    });
}

[[nodiscard]] constexpr bool transferMayRetire(TransferOutcome outcome) noexcept {
    return outcome != TransferOutcome::Unconfirmed;
}
[[nodiscard]] constexpr bool transferMayPublish(TransferOutcome outcome) noexcept {
    return outcome == TransferOutcome::Complete;
}

} // namespace novacore::render::detail
