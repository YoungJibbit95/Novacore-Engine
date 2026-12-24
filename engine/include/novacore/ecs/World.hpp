#pragma once

#include "novacore/ecs/Components.hpp"
#include "novacore/ecs/Query.hpp"
#include "novacore/ecs/detail/ComponentStorage.hpp"

#include <atomic>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

namespace novacore::ecs {

// Synchronization: schedule mutations on a single owner and externally exclude
// direct lookups, reference resolution and borrowed pointers from mutations.
// Guarded read-only queries may run concurrently on a stable world. The phase
// guard detects overlapping visits. It cannot protect a pointer after return.
class World final {
public:
    World();
    explicit World(WorldLimits limits);
    World(const World&) = delete;
    World& operator=(const World&) = delete;
    World(World&& source);
    World& operator=(World&& source);
    void reset();

    [[nodiscard]] WorldId identity() const noexcept { return revision_.owner; }
    [[nodiscard]] WorldRevision revision() const noexcept { return revision_; }
    [[nodiscard]] std::size_t aliveCount() const noexcept { return aliveCount_; }
    [[nodiscard]] std::size_t storeCount() const noexcept { return stores_.size(); }
    [[nodiscard]] std::size_t retiredCount() const noexcept { return retiredCount_; }

    EntityId createEntity();

    // All arguments are required. No slot or component is published on failure.
    template<class... Ts>
        requires (sizeof...(Ts) > 0 && (Component<std::remove_cvref_t<Ts>> && ...) &&
                  detail::distinct<std::remove_cvref_t<Ts>...>)
    EntityId createWith(Ts&&... components);

    void destroyEntity(EntityId entity);
    template<std::same_as<EntityRef> Ref>
    void destroyEntity(Ref ref) { destroyEntity(resolve(ref)); }
    [[nodiscard]] bool isAlive(EntityId entity) const noexcept;
    template<std::same_as<EntityRef> Ref>
    [[nodiscard]] bool isAlive(Ref ref) const noexcept {
        return ref.world == identity() && isAlive(ref.id);
    }
    [[nodiscard]] EntityRef reference(EntityId id) const noexcept {
        return isAlive(id) ? EntityRef{identity(), id} : EntityRef{};
    }
    [[nodiscard]] EntityId resolve(EntityRef ref) const noexcept {
        return isAlive(ref) ? ref.id : EntityId{};
    }

    template<Component T> void registerComponent();
    template<Component T> T& addComponent(EntityId entity, T value);
    template<Component T, std::same_as<EntityRef> Ref> T& addComponent(Ref ref, T value) {
        return addComponent(resolve(ref), std::move(value));
    }
    template<Component T> [[nodiscard]] T* getComponent(EntityId entity);
    template<Component T> [[nodiscard]] const T* getComponent(EntityId entity) const;
    template<Component T, std::same_as<EntityRef> Ref> [[nodiscard]] T* getComponent(Ref ref) {
        return getComponent<T>(resolve(ref));
    }
    template<Component T, std::same_as<EntityRef> Ref> [[nodiscard]] const T* getComponent(Ref ref) const {
        return getComponent<T>(resolve(ref));
    }
    template<Component T> void removeComponent(EntityId entity);
    template<Component T, std::same_as<EntityRef> Ref> void removeComponent(Ref ref) { removeComponent<T>(resolve(ref)); }

    // Callback references are borrowed until the callback returns. Structural
    // mutation is forbidden throughout the visit, including nested callbacks.
    template<class... A, class F> requires detail::Selection<A...>
    QueryResult each(F&& fn) {
        return visit<A...>(*this, {}, {}, fn);
    }

    template<class... A, class F> requires detail::ReadSelection<A...>
    QueryResult each(F&& fn) const {
        return visit<A...>(*this, {}, {}, fn);
    }

    template<class... A, class F> requires detail::ReadSelection<A...>
    QueryResult eachChanged(WorldRevision since, F&& fn) const {
        return visit<A...>(*this, since, {}, fn);
    }

    // Resolve every required component before lending any. Avoids partial
    // updates when a player or its camera has already been torn down.
    template<class... A, class F> requires detail::Selection<A...>
    bool with(EntityRef ref, F&& fn) {
        return visit<A...>(*this, {}, ref, fn).visited != 0;
    }

    template<class... A, class F> requires detail::ReadSelection<A...>
    bool with(EntityRef ref, F&& fn) const {
        return visit<A...>(*this, {}, ref, fn).visited != 0;
    }

    // For tools that choose component types at runtime. Returns values, never
    // pointers to component storage. Empty required list selects all live IDs.
    [[nodiscard]] std::vector<EntityRef> select(std::span<const std::type_index> required,
                                                std::span<const std::type_index> excluded = {}) const;

private:
    struct Slot final {
        std::uint32_t generation = 1;
        std::uint32_t nextFree = EntityId::invalidIndex;
        bool alive = false;
    };

    class Phase final {
    public:
        Phase(const World& world, bool write);
        ~Phase();
        Phase(const Phase&) = delete;
        Phase& operator=(const Phase&) = delete;

    private:
        const World& world_;
        bool write_;
    };

    void swapContents(World& other) noexcept;
    [[nodiscard]] EntityId candidate();
    void publish(EntityId entity) noexcept;
    void requireVersion() const;
    void structuralChange() noexcept;

    template<Component T> detail::ComponentStore<T>& ensureStore();
    template<Component T> [[nodiscard]] const detail::ComponentStore<T>* findStore() const;
    template<Component T> [[nodiscard]] detail::ComponentStore<T>* findStore();

    template<class... A, class Self, class F>
    static QueryResult visit(Self& world, std::optional<WorldRevision> since,
                             std::optional<EntityRef> single, F& fn);

    WorldLimits limits_;
    WorldRevision revision_;
    std::vector<Slot> slots_;
    std::uint32_t firstFree_ = EntityId::invalidIndex;
    std::unordered_map<std::type_index, std::unique_ptr<detail::StoreBase>> stores_;
    std::size_t aliveCount_ = 0;
    std::size_t retiredCount_ = 0;
    mutable std::atomic<int> phase_{0};
};

} // namespace novacore::ecs

#include "novacore/ecs/detail/ComponentAccess.inl"
#include "novacore/ecs/detail/QueryIteration.inl"
