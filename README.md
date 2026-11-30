<p align="center">
  <img src="docs/branding/hero.svg" alt="NovaCore Engine — Explicit architecture. Deterministic simulation." width="1200">
</p>

<h1 align="center">NovaCore Engine</h1>

<h3 align="center">A modular C++23 game engine for real-time multiplayer worlds.</h3>
<p align="center">
  Vulkan-first rendering · Fixed-step simulation · Server-authoritative architecture
</p>

<p align="center">
  <a href="https://en.cppreference.com/w/cpp/23"><img alt="C++23" src="https://img.shields.io/badge/C%2B%2B-23-8b5cf6?style=flat-square"></a>
  <a href="https://www.vulkan.org/"><img alt="Vulkan" src="https://img.shields.io/badge/Graphics-Vulkan-6366f1?style=flat-square"></a>
  <a href="https://www.libsdl.org/"><img alt="SDL3" src="https://img.shields.io/badge/Platform-SDL3-6366f1?style=flat-square"></a>
  <a href="https://cmake.org/"><img alt="CMake" src="https://img.shields.io/badge/Build-CMake-475569?style=flat-square"></a>
</p>
<p align="center">
  <a href="docs/recovery/PROGRESS.md"><img alt="Development status: active development" src="https://img.shields.io/badge/Status-In%20Development-a78bfa?style=flat-square"></a>
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/commits/main/"><img alt="Last commit" src="https://img.shields.io/github/last-commit/YoungJibbit95/Novacore-Engine/main?style=flat-square&amp;color=8b5cf6"></a>
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/issues"><img alt="Open issues" src="https://img.shields.io/github/issues/YoungJibbit95/Novacore-Engine?style=flat-square&amp;color=6366f1"></a>
</p>

<p align="center">
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/stargazers"><img alt="Stars" src="https://img.shields.io/github/stars/YoungJibbit95/Novacore-Engine?style=flat-square&amp;color=8b5cf6"></a>
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/forks"><img alt="Forks" src="https://img.shields.io/github/forks/YoungJibbit95/Novacore-Engine?style=flat-square&amp;color=8b5cf6"></a>
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/pulls"><img alt="Open pull requests" src="https://img.shields.io/github/issues-pr/YoungJibbit95/Novacore-Engine?style=flat-square&amp;color=6366f1"></a>
</p>

<p align="center">
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/ci.yml"><img alt="Headless CI" src="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/ci.yml/badge.svg"></a>
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/physics.yml"><img alt="Optional rigid-body CI" src="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/physics.yml/badge.svg"></a>
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/editor-native.yml"><img alt="Native editor CI" src="https://github.com/YoungJibbit95/Novacore-Engine/actions/workflows/editor-native.yml/badge.svg"></a>
  <br><sub>Live workflow results · headless status is not GPU acceptance</sub>
</p>

<br>

<p align="center">
  <a href="#engine-at-a-glance">Engine</a> ·
  <a href="#architecture">Architecture</a> ·
  <a href="#getting-started">Build</a> ·
  <a href="#validation">Validation</a> ·
  <a href="docs/wiki/Home.md">Handbook</a> ·
  <a href="https://github.com/YoungJibbit95/Novacore-Engine/wiki">Wiki tab</a> ·
  <a href="#documentation">Docs</a> ·
  <a href="https://github.com/YoungJibbit95/Nemisis">Project Nemisis ↗</a>
</p>


<br>

<p align="center"><img src="docs/branding/focus.svg" alt="Technology focus: rendering, simulation, worlds and multiplayer" width="1040"></p>

## Explore the project

<table>
  <tr>
    <td width="50%" valign="top"><h3>🚀 <a href="docs/wiki/Getting-Started.md">Get started</a></h3><p>Configure NovaCore and choose a backend.</p></td>
    <td width="50%" valign="top"><h3>🧱 <a href="docs/wiki/World-Editor.md">World Editor</a></h3><p>Author a first map and learn the world format.</p></td>
  </tr>
  <tr>
    <td width="50%" valign="top"><h3>📘 <a href="docs/wiki/Home.md">Engine handbook</a></h3><p>Subsystems, public APIs and implementation references.</p></td>
    <td width="50%" valign="top"><h3>🧭 <a href="docs/recovery/ROADMAP.md">Active roadmap</a></h3><p>Milestones, acceptance and engineering priorities.</p></td>
  </tr>
</table>

<br>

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
