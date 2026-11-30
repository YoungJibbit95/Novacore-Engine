#pragma once

#include <cstdint>
#include <type_traits>

namespace novacore::render::detail {

template <typename Handle>
[[nodiscard]] std::uint64_t vulkanObjectHandle(Handle handle) {
    if constexpr (std::is_pointer_v<Handle>) {
        return reinterpret_cast<std::uint64_t>(handle);
    } else {
        return static_cast<std::uint64_t>(handle);
    }
}

} // namespace novacore::render::detail
