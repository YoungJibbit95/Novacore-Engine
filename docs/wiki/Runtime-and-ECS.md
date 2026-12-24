# Runtime · ECS

## Spawning and ownership

[The entity update](https://github.com/YoungJibbit95/Novacore-Engine/pull/190) groups creation and component setup into a transaction. Publish a reference only after success. Keep the world identity with that reference and reject stale handles after destruction. Use typed change queries when a consumer only needs updated components. Test the rollback path as well as a successful spawn.

<p align="center"><img src="../branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<p align="center"><img src="../branding/diagrams/runtime-and-ecs.svg" alt="Simulation and presentation: Input → Fixed step → Entity state → Frame" width="1040"></p>

<sub>Variable-rate frames do not own simulation time.</sub>

> Separate simulation time, stable identity and component data from presentation.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

## Fixed-step application loop

```mermaid
flowchart TD
    A["Poll events / accumulate elapsed time"] --> B{"Fixed step available?"}
    B -->|Yes| C["onFixedTick · simulation"]
    C --> B
    B -->|No| D["onFrame · presentation"]
    D --> A
```

[FixedStep.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/core/FixedStep.hpp) declares a default 60 Hz accumulator and a maximum frame duration of 0.25 seconds. Configuration can change the step; the fixed simulation clock must not depend on render frame rate.

## Entity lifetime

The inspected `ecs::World` uses slots, generation counters, a free list and per-type component stores. Recycled slots receive a changed generation; stale IDs no longer resolve to the new entity.

```cpp
#include "novacore/ecs/World.hpp"

novacore::ecs::World world;
const auto entity = world.createEntity();
world.addComponent(entity, novacore::ecs::NameComponent{"Training marker"});
if (world.isAlive(entity)) {
    const auto* name =
        world.getComponent<novacore::ecs::NameComponent>(entity);
    // Consume name while the component remains alive.
}
world.destroyEntity(entity);
```

This illustrates the public API, not a standalone compiled sample in this documentation change.

> [!IMPORTANT]
> In the inspected implementation, `destroyEntity` removes components immediately and increments the generation. Deferred destruction at a safe tick boundary is an architectural contract for systems; do not assume an automatic deferred queue or a production scheduler in the current `World`. The older ECS design includes future storage/scheduling goals.

| API | Use |
| :--- | :--- |
| [Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/core/Application.hpp) | Application lifecycle, fixed tick and frame callbacks |
| [FixedStep.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/core/FixedStep.hpp) | Timing accumulator |
| [Entity.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/ecs/Entity.hpp) | Identity |
| [World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/ecs/World.hpp) | Entity/component access |
| [Components.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/ecs/Components.hpp) | Shared component types |

### Extension rules

Keep behavior in systems, state in components and public APIs dependency-light. Don't retain component pointers through removal or destruction, don't rely on unordered container iteration for simulation ordering, and don't treat network IDs, authored IDs and ECS handles as interchangeable.

**Source:** [World.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/src/ecs/world/World.cpp) · [ECS design notes](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/03_ECS_ENTITIES.md) · [smoke tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/novacore_smoke_tests.cpp).

---

← [Physics](./Physics.md) · [Handbook home](./Home.md) · [Animation & assets](./Animation-and-Assets.md) →
