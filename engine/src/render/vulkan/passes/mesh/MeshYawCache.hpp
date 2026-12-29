#pragma once

#include <array>
#include <bitset>
#include <cstddef>

namespace novacore::render::detail::mesh_draw {

// Many upright placements share exact integer headings but have different
// translations and scales. Memoize only the rotation, never the instance.
// Each recording call owns its tables. No device, asset or frame lifetime.
template <std::size_t Components>
class MeshYawCache final {
public:
    using Rotation = std::array<float, Components>;

    MeshYawCache() = default;
    MeshYawCache(const MeshYawCache&) = delete;
    MeshYawCache& operator=(const MeshYawCache&) = delete;

    template <class Compute>
    [[nodiscard]] Rotation resolve(float degrees, Compute compute) {
        // Check before conversion. No rounding, modulo or signed-zero folding.
        if (!(degrees >= 1.0F && degrees <= 359.0F)) return compute();
        const auto key = static_cast<std::size_t>(degrees);
        if (static_cast<float>(key) != degrees) return compute();
        if (!ready_[key]) {
            values_[key] = compute();
            ready_[key] = true;
        }
        return values_[key];
    }

private:
    // Default-initialize the rows without clearing them on each layer.
    // Only the validity mask needs initialization, even on an empty pass.
    std::array<Rotation, 360> values_;
    std::bitset<360> ready_{};
};

} // namespace novacore::render::detail::mesh_draw
