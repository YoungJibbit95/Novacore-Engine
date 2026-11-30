# Getting started

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

> Configure the engine, choose the correct backend and reproduce a local baseline.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

## 1. Install the toolchain

| Requirement | Notes |
| :--- | :--- |
| C++23 compiler | Visual Studio 2022 C++ tools on Windows; Clang/GCC where supported |
| CMake 3.27+ | Configure using a checked-in preset |
| Ninja | Required by Ninja presets; not by Visual Studio generator presets |
| Vulkan SDK and glslc | Needed for Vulkan shader development and graphical editor |
| SDL3 | Installed or fetched in supported graphical configurations |
| vcpkg | Only for the corresponding presets; follow the runbook |

## 2. Clone and configure

```powershell
git clone https://github.com/YoungJibbit95/Novacore-Engine.git
cd Novacore-Engine
cmake --preset windows-msvc-debug
cmake --build --preset windows-msvc-debug
```

For a fresh consumer checkout, use the revision specified in Nemisis rather than assuming both main branches are compatible.

## 3. Run the dependency-light baseline

```bash
cmake --preset ci-headless-linux
cmake --build --preset ci-headless-linux --parallel 2
ctest --preset ci-headless-linux --output-on-failure
```

Use `ci-headless-windows` for MSVC or `ci-headless` for the local Ninja toolchain. See [CMakePresets.json](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/CMakePresets.json) for other configure/build presets.

## 4. Choose your executable

| CMake target | Role |
| :--- | :--- |
| `novacore_engine` | Reusable engine library |
| `novacore_engine_sandbox` | Standalone engine validation |
| `novacore_server` | Headless server runtime foundation |
| `novacore_world_editor` | Optional graphical authoring candidate |

Build the editor with the instructions in [World Editor](./World-Editor.md); don't expect it to appear in the default build.

> [!WARNING]
> A successful headless build cannot establish Vulkan availability, physical GPU performance or graphical acceptance. Check the actual backend before drawing conclusions.

## Troubleshooting

- Compiler or generator not found: select a preset matching installed tools.
- Vulkan unavailable: check SDK, loader, GPU drivers and shader compiler; inspect the backend name instead of silently accepting a fallback.
- Game and engine APIs disagree: check Nemisis's exact pin and CMake engine root, then use a clean, separate build directory.
- A test fails: preserve output and reproduce with the same preset, revision and configuration.

**Further reading:** [IDE & toolchain runbook](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/14_IDE_AND_TOOLCHAIN_RUNBOOK.md) · [Testing and acceptance](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/13_TESTING_ACCEPTANCE.md).

---

← [Home](./Home.md) · [Handbook home](./Home.md) · [Engine architecture](./Architecture.md) →
