# NovaCore Engine

A C++23 engine for real-time multiplayer worlds, with a Vulkan renderer and native authoring tools.

[Build](#getting-started) · [Handbook](docs/wiki/Home.md) · [Wiki](https://github.com/YoungJibbit95/Novacore-Engine/wiki) · [Architecture](#architecture) · [Validation](#validation) · [Nemisis](https://github.com/YoungJibbit95/Nemisis)

<a href="docs/screenshots/studio-world.png"><img src="docs/screenshots/studio-world.png" alt="Aurelia in NovaCore Studio with the scene hierarchy, asset drawer and world inspector" width="100%"></a>

<sub>NovaCore Studio · Aurelia market square  /  Authoring preview from <a href="https://github.com/YoungJibbit95/Novacore-Engine/pull/192">#192</a></sub>

<a href="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/ci.yml"><img alt="Headless CI" src="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/ci.yml/badge.svg"></a> <a href="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/physics.yml"><img alt="Optional rigid-body CI" src="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/physics.yml/badge.svg"></a> <a href="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/editor-native.yml"><img alt="Native editor CI" src="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/editor-native.yml/badge.svg"></a>

## A scene under changing light

<table>
<tr><td width="50%"><a href="docs/screenshots/pavilion-dusk.webp"><img src="docs/screenshots/pavilion-dusk.webp" alt="Sunset reflected in the paving by the Aurelia pavilion" width="100%"></a></td><td width="50%"><a href="docs/screenshots/pavilion-snow.webp"><img src="docs/screenshots/pavilion-snow.webp" alt="The same pavilion with snow on the ground and grasses" width="100%"></a></td></tr>
<tr><td>Low sun · dusk</td><td>Overcast · snow</td></tr>
</table>

Both images use the same camera in the Nemisis development map. Compare the paving, the grass around the path and the pavilion roof. [Rendering](docs/wiki/Rendering.md) explains what comes from the sky, what comes from surface materials and how to measure the cost.

<details>
<summary>Inspect an operator in the animation workspace</summary>

<a href="docs/screenshots/studio-animation.png"><img src="docs/screenshots/studio-animation.png" alt="Operator, skeleton hierarchy, timeline and equipped M4 in the animation workspace" width="100%"></a>

This [Studio preview](docs/wiki/World-Editor.md) shows the whole operator. The first-person arms use a separate rig and attachment profile.

</details>

## Engine at a glance

**NovaCore** is the reusable technology foundation for [Project Nemisis](https://github.com/YoungJibbit95/Nemisis), built to remain independent of any particular game. Its focus is explicit ownership, reproducible simulation and a modular runtime that can evolve without coupling game code to graphics or platform internals.

| Subsystem | Current foundation |
| :--- | :--- |
| 🎨 **Rendering** | Vulkan instance/device/swapchain, GPU mesh resources, depth-tested world rendering, sky and material presentation paths; SDL debug and null backends |
| ⚙️ **Runtime & ECS** | Fixed-step application loop, math, entity lifetime and stable handles, configuration and logging |
| 🧭 **Platform & input** | SDL3 window and input snapshots, relative mouse input, headless operation |
| 🧱 **Physics** | Capsule character controller, collision sweeps, contact/grounding and moving-support mechanics; Jolt integration paths |
| 🦴 **Animation** | Skeletons, pose sampling and blending, glTF skins, sockets, root motion and CPU skinning |
| 📦 **Assets** | Manifests, registry, glTF/GLB import, mesh handles and asynchronous streaming foundations |
| 🌐 **Networking** | Packet serialization, acknowledgements, snapshots, interpolation and prediction/reconciliation primitives; dedicated-server runtime |
| 🛠️ **Tooling** | Standalone sandbox and a native World Editor development candidate |

> [!NOTE]
> NovaCore is in active development. These are implemented foundations, not a claim that every subsystem is feature-complete or production-certified. See the [current recovery progress](docs/recovery/PROGRESS.md) and [roadmap](docs/recovery/ROADMAP.md) for acceptance evidence and open work.

### Direction

The long-term vision is a high-performance, extensible engine for visually compelling multiplayer games: richer lighting, shadows and materials; robust physics and animation; efficient asset residency; reliable networking; and intuitive world-authoring tools. Current work follows concrete product needs, verified contracts and incremental modularization rather than speculative rewrites.


<br>

## Architecture

<p align="center"><img src="docs/branding/diagrams/architecture.svg" alt="Consumers use public APIs, private subsystems and contract tests" width="1040"></p>

NovaCore owns reusable engine mechanisms; the consuming game owns content and gameplay policy. The dependency goes in one direction only.

```mermaid
flowchart TD
    Game["Nemisis · gameplay, maps, UI, assets"] --> API["NovaCore public API"]
    API --> Core["Runtime · ECS · simulation"]
    API --> Render["Rendering · resources · platform"]
    API --> Physics["Physics · animation"]
    API --> Net["Networking · headless runtime"]
    API --> Assets["Asset import · streaming"]
    Editor["World Editor / sandbox"] --> API
```

| Location | Responsibility |
| :--- | :--- |
| [`engine/include/novacore/`](engine/include/novacore) | Public engine API |
| [`engine/src/`](engine/src) | Subsystem implementations |
| [`shaders/`](shaders) | Vulkan shader sources |
| [`server/`](server) · [`sandbox/`](sandbox) | Dedicated server and standalone validation application |
| [`tools/world_editor/`](tools/world_editor) | World-authoring candidate |
| [`configs/`](configs) · [`tests/`](tests) | Runtime defaults and contract tests |
| [`docs/`](docs) | Architecture, subsystem guides and development evidence |

**Architecture rules:** [Modular engine architecture](docs/architecture/MODULAR_ARCHITECTURE.md) · [Repository ownership](docs/00_REPOSITORY_ARCHITECTURE.md) · [Engine architecture](docs/01_ENGINE_ARCHITECTURE.md)

### World Editor

The native [World Editor](tools/world_editor/README.md) is a development candidate using NovaCore's SDL3 window and Vulkan world renderer. It provides an early hierarchy, inspector, object editing and map save/open workflow. The documented Play Map integration and graphical acceptance have their own candidate revisions and requirements.

> [!IMPORTANT]
> The editor is not a stable release. Check its linked build guide and acceptance checklist before using it for production maps.


<br>

## Getting started

**Requirements:** C++23 compiler (Visual Studio 2022 or Clang/GCC), CMake 3.27+, and the appropriate generator for your preset. Vulkan development requires the Vulkan SDK; SDL3 is fetched or provided where applicable.

### Windows · Visual Studio

```powershell
git clone https://github.com/YoungJibbit95/Novacore-Engine.git
cd Novacore-Engine
cmake --preset windows-msvc-debug
cmake --build --preset windows-msvc-debug
```

<details>
<summary><strong>Alternative build presets · vcpkg, Ninja, Linux and no-dependency</strong></summary>

<br>

| Environment | Configure / build preset |
| :--- | :--- |
| Visual Studio + vcpkg | `windows-msvc-vcpkg-debug` |
| Ninja + vcpkg | `windows-ninja-vcpkg-debug` |
| Linux / Clang | `linux-clang-debug` |
| Linux / Clang + vcpkg | `linux-clang-vcpkg-debug` |
| Visual Studio, no dependencies | `windows-vs2022-no-deps` |
| Local Ninja, no dependencies | `local-debug-no-deps` |

For example, for the minimal local build:

```powershell
cmake --preset local-debug-no-deps
cmake --build --preset local-debug-no-deps
ctest --test-dir build/local-debug-no-deps --output-on-failure
```

For any other preset in the table, use its name for both `cmake --preset` and `cmake --build --preset`. See [CMakePresets.json](CMakePresets.json) and the [IDE and toolchain runbook](docs/14_IDE_AND_TOOLCHAIN_RUNBOOK.md) for dependencies and setup.

</details>


<br>

## Validation

The recovery baseline uses `ci-headless-linux` (Ubuntu/Clang), `ci-headless-windows` (Windows/MSVC) or `ci-headless` (local Ninja). Configure, build and test with the same preset:

```bash
cmake --preset ci-headless-linux
cmake --build --preset ci-headless-linux --parallel 2
ctest --preset ci-headless-linux
```

The dependency-light suites cover runtime and ECS contracts, timing, configuration, asset import and handles, animation, physics, networking and platform behavior. Review the [testing strategy](docs/13_TESTING_ACCEPTANCE.md) for scope.

> [!WARNING]
> Headless presets disable SDL3/Vulkan and do not validate GPU rendering. Actual graphics, device lifecycle, editor interaction and visual acceptance require separate graphical validation.


<br>

## Documentation

**[📘 NovaCore Engine Handbook](docs/wiki/Home.md)** — a guided reference for engine architecture, World Editor, Vulkan rendering, physics, ECS, animation, assets, netcode and dedicated servers.

| Start here | Deep dive |
| :--- | :--- |
| [Current recovery progress](docs/recovery/PROGRESS.md) | [Project status / historical milestones](docs/PROJECT_STATUS.md) |
| [Active recovery roadmap](docs/recovery/ROADMAP.md) | [Testing and acceptance](docs/13_TESTING_ACCEPTANCE.md) |
| [Modular architecture](docs/architecture/MODULAR_ARCHITECTURE.md) | [Engine architecture](docs/01_ENGINE_ARCHITECTURE.md) |
| [Vulkan renderer](docs/02_RENDERER_VULKAN.md) | [ECS and entities](docs/03_ECS_ENTITIES.md) |
| [Networking](docs/08_NETCODE.md) | [Dedicated server](docs/09_SERVER_ARCHITECTURE.md) |
| [Asset pipeline and streaming](docs/12_ASSET_PIPELINE_STREAMING.md) | [Toolchain and IDE setup](docs/14_IDE_AND_TOOLCHAIN_RUNBOOK.md) |
| [World Editor guide](tools/world_editor/README.md) | [Project working rules](AGENTS.md) |


<br>

## Project ecosystem

<table>
  <tr>
    <td width="50%" align="center">
      <h3>NovaCore Engine</h3>
      <p>Reusable engine technology and authoring tools.</p>
      <strong>You are here</strong>
    </td>
    <td width="50%" align="center">
      <h3>Project Nemisis</h3>
      <p>Competitive arena FPS, gameplay, maps and assets.</p>
      <a href="https://github.com/YoungJibbit95/Nemisis"><strong>Explore the game ↗</strong></a>
    </td>
  </tr>
</table>

<sub>Public repository; no repository-level license is currently published. Third-party license notices are retained in <a href="third_party/licenses">third_party/licenses</a> and their respective source directories.</sub>

---

<p align="center">
  <strong>NovaCore Engine</strong><br>
  <sub>Build the foundation. Keep the boundaries clean.</sub><br><br>
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/issues">Issues</a> ·
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/pulls">Pull requests</a> ·
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/commits/main/">Development activity</a>
</p>
