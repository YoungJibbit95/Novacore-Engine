#include "novacore/ecs/World.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace novacore::ecs;
namespace {

void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class E, class Fn>
void rejects(Fn&& fn) {
    try {
        fn();
    } catch (const E&) {
        return;
    }
    throw std::runtime_error("Expected operation to be rejected");
}

struct Position { int x; };
struct Speed { int dx; };
struct Frozen {};
static_assert(sizeof(EntityId) == 8);
static_assert(!detail::Selection<Read<Speed>, Write<Speed>>);
static_assert(!detail::Selection<Exclude<Speed>>);
static_assert(!detail::ReadSelection<Write<Speed>>);

void lifetime() {
    World a, b;
    auto first = a.createWith(Position{14});
    auto foreign = b.reference(b.createWith(Position{87}));
    auto old = a.reference(first);
    require(first == foreign.id && !a.isAlive(foreign), "ambiguous local IDs");
    require(a.getComponent<Position>(foreign) == nullptr, "foreign read");
    a.removeComponent<Position>(foreign);
    a.destroyEntity(foreign);
    rejects<std::runtime_error>([&] { a.addComponent(foreign, Position{0}); });
    require(a.getComponent<Position>(old)->x == 14, "foreign mutation");
    World moved(std::move(a));
    require(moved.isAlive(old) && !a.isAlive(old) && a.aliveCount() == 0, "move construction");
    require(a.createEntity() == first && !a.isAlive(old), "reuse of moved-from World");
    b = std::move(moved);
    require(b.isAlive(old) && !b.isAlive(foreign) && !moved.isAlive(old), "move assignment");
    const auto previous = b.revision();
    b.reset();
    require(b.createEntity() == first && !b.isAlive(old), "reset identity");
    require(b.revision().owner.epoch != previous.owner.epoch, "reset epoch");
    require(!b.isAlive(EntityRef{}) && !b.isAlive(EntityId{0, 0}), "null");
    World tiny({1, 3});
    for (unsigned gen = 1; gen <= 3; ++gen) {
        auto id = tiny.createWith(Position{int(gen)});
        require(id == EntityId{0, gen}, "unexpected slot reuse");
        rejects<std::length_error>([&] { tiny.createEntity(); });
        require(tiny.aliveCount() == 1, "overflow damage");
        tiny.destroyEntity(id);
        tiny.destroyEntity(id);
        require(!tiny.isAlive(id) && !tiny.getComponent<Position>(id), "stale");
    }
    require(tiny.aliveCount() == 0 && tiny.retiredCount() == 1, "retirement");
    rejects<std::length_error>([&] { tiny.createEntity(); });
    rejects<std::invalid_argument>([] { World bad({1, 0}); });
    World empty({0, 1});
    rejects<std::length_error>([&] { empty.createWith(Speed{1}); });
}

struct Failed {};
struct Counts {
    int active = 0;
    int moves = 0;
    int failAt = 0;
};

template<int Index>
struct Payload final {
    Counts& counts;
    explicit Payload(Counts& c) : counts(c) { ++counts.active; }
    Payload(Payload&& other) : counts(other.counts) {
        if (++counts.moves == counts.failAt) throw Failed{};
        ++counts.active;
    }
    ~Payload() { --counts.active; }
};

template<int... I>
auto player(World& world, Counts& counts, std::integer_sequence<int, I...>) {
    return world.createWith(Payload<I>(counts)...);
}

struct Recursive final {
    World& world;
    explicit Recursive(World& owner) : world(owner) {}
    Recursive(Recursive&& src) : world(src.world) { world.createEntity(); }
};

void transactions() {
    Counts counts;
    World world({2, 4});
    auto kept = world.createWith(Position{17});
    world.registerComponent<Payload<3>>();
    world.registerComponent<Payload<3>>();
    const auto build = std::make_integer_sequence<int, 10>{};
    for (int pass = 0; pass < 2; ++pass) {
        const auto initial = world.revision();
        const auto stores = world.storeCount();
        for (int fault = 1; fault <= 10; ++fault) {
            counts = {0, 0, fault};
            rejects<Failed>([&] { player(world, counts, build); });
            require(counts.active == 0 && world.aliveCount() == 1, "partial spawn");
            require(world.revision() == initial && world.storeCount() == stores, "partial registry");
            require(std::as_const(world).getComponent<Position>(kept)->x == 17, "prior data lost");
        }
        rejects<std::logic_error>([&] { world.createWith(Recursive{world}); });
        counts = {};
        auto id = player(world, counts, build);
        require(id == EntityId{1, static_cast<unsigned>(pass + 1)}, "failed spawn consumed generation");
        require(world.aliveCount() == 2 && counts.active == 10, "missing components");
        world.destroyEntity(id);
        require(counts.active == 0 && world.aliveCount() == 1, "leaked components");
    }
}

void queries() {
    World world;
    auto id = world.createEntity();
    const auto noStores = world.revision();
    require(!world.getComponent<Speed>(id) && !std::as_const(world).getComponent<Speed>(id), "missing read");
    world.removeComponent<Speed>(id);
    auto empty = world.each<Read<Speed>>([](EntityRef, const Speed&) {});
    require(empty.visited == 0 && world.storeCount() == 0 && noStores == world.revision(), "read created store");

    const auto one = world.reference(world.createWith(Position{1}, Speed{2}));
    const auto two = world.reference(world.createWith(Position{3}, Speed{4}, Frozen{}));
    const auto three = world.reference(world.createWith(Position{5}));
    const auto initial = world.revision();
    auto result = world.each<Write<Position>, Read<Speed>, Exclude<Frozen>>(
        [&](EntityRef ref, Position& pos, const Speed& speed) {
            require(ref == one, "wrong filtered entity");
            pos.x += speed.dx;
            rejects<std::logic_error>([&] { world.destroyEntity(ref); });
            rejects<std::logic_error>([&] { world.addComponent(ref, Frozen{}); });
            rejects<std::logic_error>([&] { world.createEntity(); });
            rejects<std::logic_error>([&] { world.reset(); });
            rejects<std::logic_error>([&] { World other(std::move(world)); });
        });
    require(result.visited == 1 && result.revision.mutation == initial.mutation + 1 &&
            result.revision.structure == initial.structure, "query revisions");
    const auto& view = std::as_const(world);
    auto changed = view.eachChanged<Read<Position>>(initial, [&](EntityRef ref, const Position& pos) {
        require(ref == one && pos.x == 3, "changed range");
    });
    require(changed.visited == 1 && !changed.rebuild, "dirty rows");
    require(view.eachChanged<Read<Speed>>(initial, [](auto, const auto&) {}).visited == 0, "read marked data dirty");
    require(!world.with<Write<Position>, Read<Speed>>(three, [](auto, auto&, const auto&) {
        throw Failed{};
    }), "incomplete match");
    require(world.revision() == changed.revision, "missing member write");
    rejects<Failed>([&] {
        world.with<Write<Position>>(two, [](EntityRef, Position& p) { p.x = 8; throw Failed{}; });
    });
    require(view.eachChanged<Read<Position>>(changed.revision, [](auto, const auto&) {}).visited == 1,
            "write lost on callback failure");
    const auto afterThrow = world.revision();
    world.removeComponent<Position>(two);
    auto delta = view.eachChanged<Read<Position>>(afterThrow, [](auto, const auto&) {});
    require(delta.rebuild && delta.visited == 2, "stale extraction after removal");

    auto* mutablePointer = world.getComponent<Position>(one);
    const auto cursor = world.revision();
    mutablePointer->x = 25;
    require(view.eachChanged<Read<Position>>(cursor, [](auto, const auto&) {}).visited == 1, "escaped write missed");
    world.addComponent(one, Position{42});
    require(view.getComponent<Position>(one) == mutablePointer && mutablePointer->x == 42, "replacement address");
    world.destroyEntity(one);
    require(!world.with<Write<Position>>(one, [](auto, auto&) {}), "stale ref");
    require(!view.getComponent<Position>(one), "missing stale ref");
    require(view.eachChanged<Read<Position>>({}, [](auto, const auto&) {}).rebuild, "first publication");
}

void referenceModel() {
    World world;
    std::mt19937 rng(497);
    std::vector<EntityId> live;
    for (int i = 0; i < 2048; ++i) {
        if (!live.empty() && rng() % 3 == 0) {
            auto& target = live[rng() % live.size()];
            world.destroyEntity(target);
            target = live.back();
            live.pop_back();
        }
        auto id = world.createWith(Position{i});
        live.push_back(id);
        if (rng() % 3 == 0) world.addComponent(id, Speed{i});
        if (rng() % 5 == 0) world.addComponent(id, Frozen{});
    }
    const World& reader = world;
    std::vector<EntityRef> expected;
    for (auto id : live) {
        if (reader.getComponent<Speed>(id) && !reader.getComponent<Frozen>(id))
            expected.push_back(world.reference(id));
    }
    std::ranges::sort(expected, {}, [](EntityRef ref) { return ref.id.index; });
    const std::array required{std::type_index(typeid(Position)), std::type_index(typeid(Speed))};
    const std::array skip{std::type_index(typeid(Frozen))};
    require(reader.select(required, skip) == expected, "runtime query");
    const auto start = std::chrono::steady_clock::now();
    auto scan = [&]() {
        std::size_t next = 0;
        reader.each<Read<Position>, Read<Speed>, Exclude<Frozen>>([&](auto ref, const auto& pos, const auto& speed) {
            require(pos.x == speed.dx && ref == expected.at(next++), "typed query");
        });
        require(next == expected.size(), "incomplete query");
    };
    { std::jthread a(scan), b(scan); }
    for (int i = 0; i < 32; ++i) scan();
    std::cout << "32 scans, " << world.aliveCount() << " live, " << expected.size()
              << " matches and two concurrent reads in "
              << std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count()
              << " ms\n";
}
} // namespace

int main() {
    lifetime();
    transactions();
    queries();
    referenceModel();
    std::cout << "ECS contracts passed\n";
}
