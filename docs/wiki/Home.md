<p align="center"><img src="../branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<h1 align="center">NovaCore Engine Handbook</h1>
<p align="center"><strong>Understand the engine. Build worlds. Extend the technology.</strong></p>
<p align="center">Architecture · Authoring · Rendering · Simulation · Multiplayer</p>

---

## From world editing to a running frame

[Inspect a mesh](./World-Editor.md) → [compare lighting](./Rendering.md) → [measure frame time](./Validation.md)

[Runtime and ECS](./Runtime-and-ECS.md) covers transactional spawning. [Animation and assets](./Animation-and-Assets.md) explains the separate operator and weapon rigs. The [December change log](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/PROJECT_STATUS.md) links each change to its implementation.

## Start here

| Learn | Build |
| :--- | :--- |
| 🧭 [Engine architecture](./Architecture.md) — ownership and dependency direction | 🚀 [Getting started](./Getting-Started.md) — configure and build |
| 🧱 [World Editor / Map Editor](./World-Editor.md) — author a first world | 🧪 [Testing & diagnostics](./Validation.md) — reproduce and verify |

<br>

<p align="center"><img src="../branding/focus.svg" alt="Rendering, simulation, worlds and multiplayer" width="1040"></p>

## Systems reference

| Area | What you will find |
| :--- | :--- |
| 🎨 [Rendering](./Rendering.md) | Frame data, Vulkan resource ownership, shader and UI paths |
| ⚙️ [Physics](./Physics.md) | Character motor, collision, optional rigid bodies |
| 🧩 [Runtime & ECS](./Runtime-and-ECS.md) | Fixed ticks, entity identity, component access |
| 🦴 [Animation & assets](./Animation-and-Assets.md) | Skeletons, clips, sockets, glTF/GLB and streaming |
| 🌐 [Networking](./Networking.md) | Transport, protocol, replication and reconciliation |
| 🖥️ [Dedicated server](./Dedicated-Server.md) | Headless runtime, authority and game integration |

> [!IMPORTANT]
> This handbook describes the main-branch foundations inspected on 2026-11-30. The engine and World Editor are under development. A **contract** is an engineering requirement, not necessarily proof that every implementation already satisfies it. **Candidate** means a path requires its own integration or acceptance. Historical design documents are not a current feature checklist.

<br>

## Where to find the truth

| Question | Authoritative source |
| :--- | :--- |
| What can I call today? | [Public headers](https://github.com/YoungJibbit95/Novacore-Engine/tree/main/engine/include/novacore) and contract tests |
| How must changes be structured? | [Modular architecture](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/architecture/MODULAR_ARCHITECTURE.md) · [AGENTS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/AGENTS.md) |
| What was actually verified? | [Recovery progress](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md) |
| What is the active milestone? | [Recovery roadmap](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md) |
| How is the game using the engine? | [Project Nemisis](https://github.com/YoungJibbit95/Nemisis) · [pinned engine revision](https://github.com/YoungJibbit95/Nemisis/blob/main/cmake/novacore-revision.txt) |

The handbook is a navigation and explanation layer over existing contracts, source and validation records. Keep those documents authoritative. Do not copy private logs, unreleased assets or undocumented performance claims into public pages.

<p align="center"><sub>NovaCore Engine · Public developer handbook · Versioned with the repository</sub></p>
