# Engine architecture

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/diagrams/architecture.svg" alt="Ownership and public interfaces: Consumers → Public API → Subsystems → Evidence" width="1040"></p>

<sub>Conceptual boundary — not a literal CMake dependency graph.</sub>

> Explicit ownership, public contracts and a one-way dependency from game to engine.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

## System map

```mermaid
flowchart TD
    N["Nemisis · gameplay and content"] --> A["NovaCore public API"]
    E["World Editor / sandbox"] --> A
    S["Headless server"] --> A
    A --> C["Core · math · ECS"]
    A --> P["Physics · animation"]
    A --> R["Renderer · platform"]
    A --> T["Assets · IO · world documents"]
    A --> M["Netcode"]
```

The diagram shows consumers and ownership groups, not a literal CMake link graph.

| NovaCore owns | Nemisis owns |
| :--- | :--- |
| Fixed-step runtime, math, platform, entity lifetime | Gameplay sequencing and game policy |
| Collision/KCC mechanisms and animation runtime | Movement tuning, gameplay abilities, rig presentation |
| GPU resources, generic render submission, import | Maps, art, assets, HUD and art direction |
| Protocol, transport and generic replication | Commands, damage, score, spawns, match rules |
| Generic authored world data and editor tooling | Game-specific marker semantics and playable map adaptation |

## Runtime boundary

```mermaid
flowchart LR
    I["Input / commands"] --> T["Fixed simulation ticks"]
    T --> W["Authoritative state"]
    W --> X["Presentation extraction"]
    X --> R["Variable-rate rendering"]
    W --> N["Replication extraction"]
```

This is the intended contract: camera and UI presentation do not determine authoritative physics or gameplay. Headless consumers must not require a window, audio or GPU.

## How to extend a module

1. Identify the owner and public extension point before editing.
2. Keep subsystem orchestration separate from cohesive implementation details.
3. Preserve public APIs, deterministic behavior, handles and resource lifetimes.
4. Add contract coverage and validate a relevant consumer at the exact revision.
5. Document ownership and dependencies rather than adding speculative frameworks.

| Source | Role |
| :--- | :--- |
| [engine/include/novacore](https://github.com/YoungJibbit95/Novacore-Engine/tree/main/engine/include/novacore) | Public interface |
| [engine/src](https://github.com/YoungJibbit95/Novacore-Engine/tree/main/engine/src) | Private implementation |
| [tools/world_editor](https://github.com/YoungJibbit95/Novacore-Engine/tree/main/tools/world_editor) | Native authoring tool |
| [tests](https://github.com/YoungJibbit95/Novacore-Engine/tree/main/tests) | Regression and contract coverage |

> [!NOTE]
> The older architecture and renderer documents contain design targets. Current modular rules prohibit introducing a new render graph and discourage broad rewrites. Inspect actual headers and implementation before depending on a planned subsystem.

**Contracts:** [Modular architecture](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/architecture/MODULAR_ARCHITECTURE.md) · [Repository ownership](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/00_REPOSITORY_ARCHITECTURE.md) · [Engine architecture design](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/01_ENGINE_ARCHITECTURE.md) · [Working rules](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/AGENTS.md).

---

← [Getting started](./Getting-Started.md) · [Handbook home](./Home.md) · [World Editor / map authoring](./World-Editor.md) →
