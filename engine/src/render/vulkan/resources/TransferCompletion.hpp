#pragma once

namespace novacore::render::detail {

enum class TransferResult { Complete, DeviceLost, Unconfirmed };

// Only successful completion permits publication. Device loss permits
// teardown but not publication. All other results retain pending resources.
template<class Wait>
[[nodiscard]] TransferResult confirmTransfer(Wait wait) {
    for (int attempt = 0; attempt < 3; ++attempt) {
        const auto result = wait();
        if (result != TransferResult::Unconfirmed) return result;
    }
    return TransferResult::Unconfirmed;
}

} // namespace novacore::render::detail
