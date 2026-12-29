#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>

namespace novacore::render::detail {

// One allowance for all glTF meshes in a frame. Only cache misses enter
// the decoder. Invalid images still consume their attempt. No byte estimate
// replaces the separate hard limit on actual Vulkan allocations.
struct MaterialStreamBudget final {
    std::uint32_t limit = 0;
    std::uint32_t used = 0;
    std::uint64_t deferrals = 0;
    bool deferred = false;

    void beginFrame() {
        used = 0;
        deferred = false;
    }

    void defer() noexcept {
        if (!deferred) ++deferrals;
        deferred = true;
    }

    [[nodiscard]] bool startImage() {
        if (!limit) return true;
        if (deferred || used == limit) {
            defer();
            return false;
        }
        ++used;
        return true;
    }
};

// Keep only the unfinished material's slots. Completed materials already
// own their images through the private descriptor asset. An engaged null
// entry remembers a failed decode so a quota of one cannot starve the next
// slot. A deferred attempt never commits that entry.
template <typename Image, std::size_t Slots>
struct MaterialStreamCursor final {
    std::size_t material = 0;
    std::array<std::optional<std::shared_ptr<Image>>, Slots> resolved{};

    template <typename Load>
    std::shared_ptr<Image> resolve(std::size_t slot, const MaterialStreamBudget& budget, Load load) {
        if (!budget.limit) return load();
        if (resolved[slot]) return *resolved[slot];
        auto image = load();
        if (!budget.deferred) resolved[slot] = image;
        return image;
    }

    void advance() {
        ++material;
        resolved = {};
    }
};

} // namespace novacore::render::detail
