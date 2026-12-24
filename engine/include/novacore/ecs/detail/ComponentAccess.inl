#pragma once

#include <array>

namespace novacore::ecs {

template<Component T>
const detail::ComponentStore<T>* World::findStore() const {
    const auto it = stores_.find(typeid(T));
    return it == stores_.end() ? nullptr : static_cast<const detail::ComponentStore<T>*>(it->second.get());
}

template<Component T>
detail::ComponentStore<T>* World::findStore() {
    return const_cast<detail::ComponentStore<T>*>(std::as_const(*this).findStore<T>());
}

template<Component T>
detail::ComponentStore<T>& World::ensureStore() {
    if (auto* existing = findStore<T>()) return *existing;
    auto created = std::make_unique<detail::ComponentStore<T>>();
    auto* result = created.get();
    stores_.emplace(typeid(T), std::move(created));
    return *result;
}

template<Component T>
void World::registerComponent() {
    const Phase guard(*this, true);
    ensureStore<T>();
}

template<class... Ts>
    requires (sizeof...(Ts) > 0 && (Component<std::remove_cvref_t<Ts>> && ...) &&
              detail::distinct<std::remove_cvref_t<Ts>...>)
EntityId World::createWith(Ts&&... components) {
    const Phase guard(*this, true);
    const auto entity = candidate();
    const auto key = entity.packed();
    // candidate() reserves at most one new, still dead slot. Reused slots
    // stay on the intrusive free list until every constructor succeeds.
    const std::array existed{(findStore<std::remove_cvref_t<Ts>>() != nullptr)...};
    auto insert = [&]<class U>(U&& value) {
        auto& store = ensureStore<std::remove_cvref_t<U>>();
        store.values.try_emplace(key, std::forward<U>(value), revision_.mutation + 1);
    };
    try {
        (insert(std::forward<Ts>(components)), ...);
    } catch (...) {
        std::size_t index = 0;
        auto undo = [&]<class T>() {
            if (existed[index++]) findStore<T>()->erase(key);
            else stores_.erase(typeid(T));
        };
        (undo.template operator()<std::remove_cvref_t<Ts>>(), ...);
        if (firstFree_ == EntityId::invalidIndex) slots_.pop_back();
        throw;
    }
    publish(entity);
    return entity;
}

template<Component T>
T& World::addComponent(EntityId entity, T value) {
    const Phase guard(*this, true);
    if (!isAlive(entity)) throw std::runtime_error("Cannot add component to dead entity");
    requireVersion();
    auto& store = ensureStore<T>();
    auto [it, inserted] = store.values.try_emplace(entity.packed(), std::move(value), revision_.mutation + 1);
    auto& record = it->second;
    if (inserted) {
        structuralChange();
    } else {
        // Preserve the address on replacement. Dirty even on an assignment
        // exception: user-defined assignment may already have changed T.
        record.revision = ++revision_.mutation;
        record.value = std::move(value);
    }
    record.borrowed = true;
    return record.value;
}

template<Component T>
const T* World::getComponent(EntityId entity) const {
    if (!isAlive(entity)) return nullptr;
    const auto* store = findStore<T>();
    const auto* record = store ? store->find(entity.packed()) : nullptr;
    return record ? &record->value : nullptr;
}

template<Component T>
T* World::getComponent(EntityId entity) {
    if (phase_.load(std::memory_order_relaxed) != 0)
        throw std::logic_error("Mutable component lookup during a World visit");
    if (!isAlive(entity)) return nullptr;
    auto* store = findStore<T>();
    auto* record = store ? store->find(entity.packed()) : nullptr;
    if (!record) return nullptr;
    record->borrowed = true;
    return &record->value;
}

template<Component T>
void World::removeComponent(EntityId entity) {
    const Phase guard(*this, true);
    if (!isAlive(entity)) return;
    if (auto* store = findStore<T>(); store && store->contains(entity.packed())) {
        requireVersion();
        store->erase(entity.packed());
        structuralChange();
    }
}

} // namespace novacore::ecs
