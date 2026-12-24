#pragma once

#include <cstdint>
#include <limits>

namespace novacore::ecs {

// Compact local value. Valid only in the originating World between resets.
struct EntityId final {
    static constexpr auto invalidIndex = std::numeric_limits<std::uint32_t>::max();

    std::uint32_t index = invalidIndex;
    std::uint32_t generation = 0;

    [[nodiscard]] constexpr bool isNull() const noexcept {
        return index == invalidIndex || generation == 0;
    }

    [[nodiscard]] constexpr std::uint64_t packed() const noexcept {
        return (static_cast<std::uint64_t>(generation) << 32U) | index;
    }

    friend constexpr bool operator==(EntityId, EntityId) = default;
};

// Process-local identity. Never persist as a map object ID or send as a player ID.
struct WorldId final {
    std::uint64_t instance = 0;
    std::uint64_t epoch = 0;

    friend constexpr bool operator==(WorldId, WorldId) = default;
};

struct EntityRef final {
    WorldId world{};
    EntityId id{};

    [[nodiscard]] constexpr bool isNull() const noexcept {
        return world.instance == 0 || world.epoch == 0 || id.isNull();
    }

    friend constexpr bool operator==(EntityRef, EntityRef) = default;
};

struct WorldLimits final {
    std::uint32_t slots = EntityId::invalidIndex;
    std::uint32_t lastGeneration = std::numeric_limits<std::uint32_t>::max();
};

} // namespace novacore::ecs
