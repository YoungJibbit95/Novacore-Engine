#include "novacore/ecs/World.hpp"

#include <algorithm>
#include <limits>

namespace novacore::ecs {
namespace {

WorldId newIdentity() {
    static std::atomic<std::uint64_t> next{1};
    auto current = next.load(std::memory_order_relaxed);
    do {
        if (current == std::numeric_limits<std::uint64_t>::max())
            throw std::overflow_error("No World identities left");
    } while (!next.compare_exchange_weak(current, current + 1, std::memory_order_relaxed));
    return {current, 1};
}

} // namespace

World::Phase::Phase(const World& world, bool write) : world_(world), write_(write) {
    auto readers = world.phase_.load(std::memory_order_relaxed);
    do {
        if (readers < 0 || (write && readers != 0) || readers == std::numeric_limits<int>::max())
            throw std::logic_error("Conflicting World access during a visit or structural change");
    } while (!world.phase_.compare_exchange_weak(readers, write ? -1 : readers + 1,
                                                std::memory_order_acquire, std::memory_order_relaxed));
}

World::Phase::~Phase() {
    if (write_) world_.phase_.store(0, std::memory_order_release);
    else world_.phase_.fetch_sub(1, std::memory_order_release);
}

World::World() : World(WorldLimits{}) {}

World::World(WorldLimits limits) : limits_(limits), revision_{newIdentity()} {
    if (limits.lastGeneration == 0) throw std::invalid_argument("Generation zero is reserved");
}

World::World(World&& source) : World() {
    const Phase guard(source, true);
    swapContents(source);
}

World& World::operator=(World&& source) {
    if (this != &source) {
        const Phase guard(*this, true);
        World incoming(std::move(source));
        swapContents(incoming);
    }
    return *this;
}

void World::swapContents(World& other) noexcept {
    using std::swap;
    swap(limits_, other.limits_);
    swap(revision_, other.revision_);
    slots_.swap(other.slots_);
    swap(firstFree_, other.firstFree_);
    stores_.swap(other.stores_);
    swap(aliveCount_, other.aliveCount_);
    swap(retiredCount_, other.retiredCount_);
}

void World::reset() {
    const Phase guard(*this, true);
    const auto id = identity();
    const auto fresh = id.epoch == std::numeric_limits<std::uint64_t>::max()
        ? newIdentity() : WorldId{id.instance, id.epoch + 1};
    revision_ = {fresh};
    slots_.clear();
    firstFree_ = EntityId::invalidIndex;
    aliveCount_ = 0;
    retiredCount_ = 0;
    stores_.clear();
}

void World::requireVersion() const {
    // Every structural commit advances mutation too.
    if (revision_.mutation == std::numeric_limits<std::uint64_t>::max())
        throw std::overflow_error("World revision exhausted");
}

void World::structuralChange() noexcept {
    ++revision_.structure;
    ++revision_.mutation;
}

EntityId World::candidate() {
    requireVersion();
    if (firstFree_ != EntityId::invalidIndex)
        return {firstFree_, slots_[firstFree_].generation};
    if (slots_.size() >= limits_.slots) throw std::length_error("Entity slot capacity exhausted");
    const auto index = static_cast<std::uint32_t>(slots_.size());
    slots_.emplace_back();
    return {index, 1};
}

void World::publish(EntityId entity) noexcept {
    auto& slot = slots_[entity.index];
    firstFree_ = slot.nextFree;
    slot.nextFree = EntityId::invalidIndex;
    slot.alive = true;
    ++aliveCount_;
    structuralChange();
}

EntityId World::createEntity() {
    const Phase guard(*this, true);
    const auto id = candidate();
    publish(id);
    return id;
}

void World::destroyEntity(EntityId entity) {
    const Phase guard(*this, true);
    if (!isAlive(entity)) return;
    requireVersion();
    Slot& slot = slots_[entity.index];
    slot.alive = false;
    --aliveCount_;
    // Link dead slots in place. Destroy never has to allocate a free-list node.
    if (slot.generation == limits_.lastGeneration) {
        slot.generation = 0;
        ++retiredCount_;
    } else {
        ++slot.generation;
        slot.nextFree = firstFree_;
        firstFree_ = entity.index;
    }
    structuralChange();
    for (auto& [_, store] : stores_) store->erase(entity.packed());
}

bool World::isAlive(EntityId entity) const noexcept {
    if (entity.isNull() || entity.index >= slots_.size()) return false;
    const auto& slot = slots_[entity.index];
    return slot.alive && slot.generation == entity.generation;
}

std::vector<EntityRef> World::select(std::span<const std::type_index> required,
                                     std::span<const std::type_index> excluded) const {
    const Phase guard(*this, false);
    std::vector<const detail::StoreBase*> filters;
    filters.reserve(required.size() + excluded.size());
    for (const auto& key : required) {
        const auto it = stores_.find(key);
        if (it == stores_.end()) return {};
        filters.push_back(it->second.get());
    }
    for (const auto& key : excluded) {
        const auto it = stores_.find(key);
        if (it != stores_.end()) filters.push_back(it->second.get());
    }
    std::vector<EntityRef> matches;
    for (std::size_t i = 0; i < slots_.size(); ++i) {
        if (!slots_[i].alive) continue;
        const EntityId id{static_cast<std::uint32_t>(i), slots_[i].generation};
        bool accept = true;
        for (std::size_t f = 0; f < filters.size(); ++f) {
            if (filters[f]->contains(id.packed()) != (f < required.size())) {
                accept = false;
                break;
            }
        }
        if (accept) matches.push_back({identity(), id});
    }
    return matches;
}

} // namespace novacore::ecs
