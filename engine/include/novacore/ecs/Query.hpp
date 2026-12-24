#pragma once

#include "novacore/ecs/Entity.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace novacore::ecs {

struct WorldRevision final {
    WorldId owner{};
    std::uint64_t structure = 0;
    std::uint64_t mutation = 0;

    friend constexpr bool operator==(WorldRevision, WorldRevision) = default;
};

struct QueryResult final {
    WorldRevision revision;
    std::size_t visited = 0;
    // Replace the previous extraction, including absent rows, instead of patching it.
    bool rebuild = false;
};

template<class T>
concept Component = std::same_as<T, std::remove_cvref_t<T>> &&
                    std::is_object_v<T> && !std::is_array_v<T> && std::is_nothrow_destructible_v<T>;

template<Component T> struct Read final { using Type = T; };
template<Component T> struct Write final { using Type = T; };
template<Component T> struct Exclude final { using Type = T; };

namespace detail {

template<class...> inline constexpr bool distinct = true;
template<class T, class... Rest>
inline constexpr bool distinct<T, Rest...> = (!std::same_as<T, Rest> && ...) && distinct<Rest...>;

template<class A> inline constexpr bool writes = std::same_as<A, Write<typename A::Type>>;
template<class A> inline constexpr bool excludes = std::same_as<A, Exclude<typename A::Type>>;

template<class A>
concept Access = requires { typename A::Type; } &&
    (writes<A> || excludes<A> || std::same_as<A, Read<typename A::Type>>);

template<class... A>
concept Selection = (Access<A> && ...) && distinct<typename A::Type...> && (!excludes<A> || ...);

template<class... A>
concept ReadSelection = Selection<A...> && (!writes<A> && ...);

} // namespace detail
} // namespace novacore::ecs
