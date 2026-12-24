# Testing · Diagnostics

## Read a route benchmark

At 165 FPS the per-frame budget is 6.06 ms. A fast average can conceal slow turns. In six 1080p development runs of the Aurelia study the park approach took 7.85–8.97 ms at p99. The tight turn averaged 122.9–148.0 FPS. No run exhausted the texture budget. These are private-desktop render timings from one development setup, not physical display latency or a hardware-independent performance guarantee. A known wall crossing outside the turn limits the full-route comparison.

<p align="center"><img src="../branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<p align="center"><img src="../branding/diagrams/validation.svg" alt="Evidence ladder: Headless → Graphical → Integration → Review" width="1040"></p>

<sub>Headless success does not establish physical GPU or manual acceptance.</sub>

> Make claims only at the level actually demonstrated by reproducible evidence.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

## Validation ladder

| Level | What it proves |
| :--- | :--- |
| CPU / headless | Runtime and deterministic contract behavior under a specified toolchain |
| Graphical build | Graphics code compiles and links |
| Native smoke | Required backend actually initializes/submits expected work |
| Physical GPU review | Device-specific behavior, validation output and visible scene quality |
| Consumer integration | Nemisis builds/tests with the exact NovaCore revision |
| Manual match/editor acceptance | Real interaction, usable content and end-to-end behavior |

Do not substitute one level for another.

```bash
cmake --preset ci-headless-linux
cmake --build --preset ci-headless-linux --parallel 2
ctest --preset ci-headless-linux --output-on-failure
```

For Windows MSVC use `ci-headless-windows`. For the local Ninja toolchain use `ci-headless`.

## Inspect relevant tests

| Area | Test source |
| :--- | :--- |
| Core / ECS | [novacore_smoke_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/novacore_smoke_tests.cpp) |
| Render math / material | [render_normal_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/render_normal_tests.cpp) · [render_projection_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/render_projection_tests.cpp) · [directional_shadow_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/directional_shadow_tests.cpp) |
| Physics | [physics_kcc_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/physics_kcc_tests.cpp) · [rigid_body_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/rigid_body_tests.cpp) |
| Animation | [animation_runtime_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/animation_runtime_tests.cpp) |
| Netcode | [netcode_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/netcode_tests.cpp) |
| World documents | [world_document_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/world_document_tests.cpp) · [world_json_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/world_json_tests.cpp) |

## Record a reproducible result

```text
Engine commit:
Consumer commit and exact engine pin (when relevant):
Build preset / configuration / compiler:
Hardware and backend:
Commands and exit status:
Passed / failed / not run / blocked:
Evidence link and known limitations:
```

For performance comparisons hold content, input sequence, configuration, resolution and hardware constant; disclose warmup and sampling methodology. CPU timing is not GPU timing. A successful software Vulkan smoke is not physical GPU/visual acceptance.

**Authoritative records:** [Testing strategy](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/13_TESTING_ACCEPTANCE.md) · [Test audit](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/TEST_AUDIT.md) · [Recovery progress](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md).

---

← [Dedicated server](./Dedicated-Server.md) · [Handbook home](./Home.md)
