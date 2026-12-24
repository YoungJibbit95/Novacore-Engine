#pragma once

namespace novacore::ecs::detail {

template<Access A, class Record>
auto borrow(Record* record, std::uint64_t revision) {
    if constexpr (excludes<A>) {
        return std::tuple<>{};
    } else if constexpr (writes<A>) {
        record->revision = revision;
        return std::tie(record->value);
    } else {
        return std::tie(std::as_const(record->value));
    }
}

template<Access A, class Record>
bool changed(const Record* record, std::uint64_t since) {
    if constexpr (excludes<A>) return false;
    else return record->borrowed || record->revision > since;
}

} // namespace novacore::ecs::detail

namespace novacore::ecs {

template<class... A, class Self, class F>
QueryResult World::visit(Self& world, std::optional<WorldRevision> since,
                         std::optional<EntityRef> single, F& fn) {
    constexpr bool writable = (detail::writes<A> || ...);
    const Phase guard(world, writable);
    const auto start = world.revision_;
    const bool rebuild = !since || since->owner != start.owner ||
                         since->structure != start.structure || since->mutation > start.mutation;
    QueryResult result{start, 0, rebuild};
    if (single && !world.isAlive(*single)) return result;

    // Look up each type once. Slot order is independent of hash iteration,
    // component insertion order and store rehashing.
    const auto stores = std::tuple{world.template findStore<typename A::Type>()...};
    std::apply([&](auto*... store) {
        if (((!detail::excludes<A> && store == nullptr) || ...)) return;
        auto inspect = [&](EntityId id) {
            const auto key = id.packed();
            auto present = [&](auto*... entry) {
                if (((detail::excludes<A> == (entry != nullptr)) || ...)) return;
                if (!rebuild && !(detail::changed<A>(entry, since->mutation) || ...)) return;
                if constexpr (writable) {
                    if (result.visited == 0) {
                        world.requireVersion();
                        result.revision.mutation = ++world.revision_.mutation;
                    }
                }
                ++result.visited;
                std::apply([&](auto&... components) {
                    std::invoke(fn, EntityRef{start.owner, id}, components...);
                }, std::tuple_cat(detail::borrow<A>(entry, result.revision.mutation)...));
            };
            present((store ? store->find(key) : nullptr)...);
        };
        if (single) {
            inspect(single->id);
        } else {
            for (std::size_t i = 0; i < world.slots_.size(); ++i) {
                const auto& slot = world.slots_[i];
                if (slot.alive) inspect(EntityId{static_cast<std::uint32_t>(i), slot.generation});
            }
        }
    }, stores);
    return result;
}

} // namespace novacore::ecs
