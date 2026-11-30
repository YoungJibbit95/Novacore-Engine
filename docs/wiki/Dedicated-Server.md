# Dedicated server · Headless runtime

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/diagrams/dedicated-server.svg" alt="Server authority boundary: Commands → Server tick → World state → Replication" width="1040"></p>

<sub>Target integration contract — standalone server is a tick foundation.</sub>

> Use the reusable fixed-tick foundation without confusing it with a complete game server.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

## Current standalone executable

The inspected [server entry point](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/server/src/main.cpp) constructs `ServerWorld` and ticks it from an application delegate. The standalone process uses 60 Hz fixed ticks and exits after 120 frames unless `--forever` is supplied.

```powershell
cmake --preset windows-vs2022-no-deps
cmake --build --preset windows-vs2022-no-deps --target novacore_server
.\build\windows-vs2022-no-deps\Debug\novacore_server.exe
```

Use `--forever` only for an intentional long-running runtime check; stop the process when done.

> [!IMPORTANT]
> `ServerConfig` and `ServerWorld` in [Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/Server.hpp) are a foundation, not a complete authoritative match host. The inspected class tracks configuration/ticks; do not infer a listening, authenticated, playable network service from the configured port or player capacity.

## Authority architecture

```mermaid
flowchart TD
    C["Validated client input"] --> S["Server-owned fixed tick"]
    S --> G["Game rules · collision · combat"]
    G --> W["Authoritative state"]
    W --> N["Replication"]
    N --> P["Client prediction / presentation"]
```

This is the target integration contract. Nemisis owns concrete match rules, server-approved damage, spawns, scoring and win conditions. NovaCore owns reusable runtime, generic networking, physics and server primitives.

## Host an actual game

For the supported game-server configuration and client join commands, use the [Nemisis hosting guide](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/HOSTING.md). Build against the [exact pinned engine revision](https://github.com/YoungJibbit95/Nemisis/blob/main/cmake/novacore-revision.txt) and follow the [two-player match acceptance criteria](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/recovery/ROADMAP.md#two-player-match-acceptance).

## Acceptance gates

| Gate | Evidence |
| :--- | :--- |
| Headless boot | No window/GPU dependency; successful bounded run |
| Transport | Endpoints, malformed packets, sequence/timeout behavior |
| Authority | Server owns gameplay outcomes, clients converge after correction |
| Match | Two real clients complete an authoritative round with consistent state |
| Performance | Measured tick duration and network behavior under documented load |

See [server architecture design](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/09_SERVER_ARCHITECTURE.md) and [Networking](./Networking.md). Authentication, scalable hosting and production matchmaking are not certified by the foundation.

---

← [Networking](./Networking.md) · [Handbook home](./Home.md) · [Testing & diagnostics](./Validation.md) →
