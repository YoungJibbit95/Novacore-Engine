#pragma once

#include "novacore/ecs/Query.hpp"

#include <cstdint>
#include <unordered_map>
#include <utility>

namespace novacore::ecs::detail {

struct StoreBase {
    virtual ~StoreBase() = default;
    virtual bool erase(std::uint64_t key) noexcept = 0;
    [[nodiscard]] virtual bool contains(std::uint64_t key) const = 0;
};

template<Component T>
struct ComponentRecord final {
    T value;
    std::uint64_t revision;
    // A caller of the legacy mutable API can keep a pointer across ticks.
    // Never incorrectly report that record as clean.
    bool borrowed = false;

    template<class U>
    ComponentRecord(U&& initial, std::uint64_t version)
        : value(std::forward<U>(initial)), revision(version) {}
};

template<Component T>
struct ComponentStore final : StoreBase {
    std::unordered_map<std::uint64_t, ComponentRecord<T>> values;

    bool erase(std::uint64_t key) noexcept override {
        return values.erase(key) != 0;
    }

    [[nodiscard]] bool contains(std::uint64_t key) const override {
        return values.contains(key);
    }

    [[nodiscard]] const ComponentRecord<T>* find(std::uint64_t key) const {
        const auto it = values.find(key);
        return it == values.end() ? nullptr : &it->second;
    }

    [[nodiscard]] ComponentRecord<T>* find(std::uint64_t key) {
        return const_cast<ComponentRecord<T>*>(std::as_const(*this).find(key));
    }
};

} // namespace novacore::ecs::detail
