#include "CharacterContacts.hpp"
#include "CharacterGeometry.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace novacore::physics {
namespace {
constexpr std::uint64_t kFnvOffset = 14695981039346656037ULL;
constexpr std::uint64_t kFnvPrime = 1099511628211ULL;

void hashByte(std::uint64_t& hash, std::uint8_t value) {
    hash ^= value;
    hash *= kFnvPrime;
}

void hashU64(std::uint64_t& hash, std::uint64_t value) {
    for (std::uint32_t shift = 0; shift < 64U; shift += 8U) {
        hashByte(hash, static_cast<std::uint8_t>((value >> shift) & 0xFFU));
    }
}

void hashString(std::uint64_t& hash, std::string_view value) {
    hashU64(hash, value.size());
    for (const char character : value) {
        hashByte(hash, static_cast<std::uint8_t>(character));
    }
}

void hashFloat(std::uint64_t& hash, float value) {
    constexpr double kPrecision = 10000.0;
    const auto quantized = std::isfinite(value)
        ? static_cast<std::int64_t>(std::llround(static_cast<double>(value) * kPrecision))
        : std::numeric_limits<std::int64_t>::min();
    hashU64(hash, static_cast<std::uint64_t>(quantized));
}

void hashVec3(std::uint64_t& hash, math::Vec3 value) {
    hashFloat(hash, value.x);
    hashFloat(hash, value.y);
    hashFloat(hash, value.z);
}

} // namespace

namespace detail::character {
void appendContact(CharacterResolveResult& result, CharacterContact contact) {
    if (contact.colliderId.empty()) {
        return;
    }

    contact.normal = normalizeOrZero(contact.normal);
    for (auto& existing : result.contacts) {
        if (existing.colliderId == contact.colliderId && existing.role == contact.role) {
            if (contact.distance <= existing.distance || contact.penetrationDepth >= existing.penetrationDepth) {
                existing = std::move(contact);
            }
            return;
        }
    }

    result.contacts.push_back(std::move(contact));
}

void finalizeContacts(CharacterResolveResult& result) {
    std::stable_sort(
        result.contacts.begin(),
        result.contacts.end(),
        [](const CharacterContact& lhs, const CharacterContact& rhs) {
            if (lhs.role != rhs.role) {
                return lhs.role < rhs.role;
            }
            if (lhs.colliderId != rhs.colliderId) {
                return lhs.colliderId < rhs.colliderId;
            }
            if (std::abs(lhs.fraction - rhs.fraction) > 0.00001F) {
                return lhs.fraction < rhs.fraction;
            }
            if (std::abs(lhs.normal.x - rhs.normal.x) > 0.00001F) {
                return lhs.normal.x < rhs.normal.x;
            }
            if (std::abs(lhs.normal.y - rhs.normal.y) > 0.00001F) {
                return lhs.normal.y < rhs.normal.y;
            }
            return lhs.normal.z < rhs.normal.z;
        });

    result.blockingContactCount = 0;
    result.walkableContactCount = 0;
    for (const auto& contact : result.contacts) {
        result.blockingContactCount += contact.blocking ? 1U : 0U;
        result.walkableContactCount += contact.walkable ? 1U : 0U;
    }
    result.contactHash = hashCharacterContacts(result.contacts);
}

} // namespace detail::character

std::uint64_t hashCharacterContacts(std::span<const CharacterContact> contacts) {
    std::uint64_t hash = kFnvOffset;
    hashU64(hash, contacts.size());
    for (const auto& contact : contacts) {
        hashString(hash, contact.colliderId);
        hashU64(hash, static_cast<std::uint64_t>(contact.surfaceKind));
        hashU64(hash, static_cast<std::uint64_t>(contact.role));
        hashVec3(hash, contact.point);
        hashVec3(hash, contact.normal);
        hashFloat(hash, contact.distance);
        hashFloat(hash, contact.fraction);
        hashFloat(hash, contact.penetrationDepth);
        hashU64(hash, contact.blocking ? 1U : 0U);
        hashU64(hash, contact.walkable ? 1U : 0U);
        hashVec3(hash, contact.surfaceVelocity);
        hashU64(hash, contact.iteration);
    }
    return hash;
}

} // namespace novacore::physics
