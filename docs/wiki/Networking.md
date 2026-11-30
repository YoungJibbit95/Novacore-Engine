# Networking · Netcode

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/diagrams/networking.svg" alt="Authoritative replication: Client → Transport → Server → Client" width="1040"></p>

<sub>Conceptual flow — verify exact configuration and consumer integration.</sub>

> Fixed-tick commands, strict serialization and server-authoritative replication.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

## Intended multiplayer data flow

```mermaid
flowchart LR
    I["Client input"] --> P["Local prediction"]
    I --> C["Command packet"]
    C --> S["Authoritative server tick"]
    S --> R["Snapshot / delta"]
    R --> Q["Reconciliation · replay"]
    Q --> P
    R --> V["Remote interpolation"]
```

The server decides authoritative damage, score, spawns and match results; clients provide input and presentation. The engine provides reusable primitives, not all game-specific match behavior.

| Layer | Public entry point |
| :--- | :--- |
| Bit serialization | [BitStream.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/BitStream.hpp) |
| Packet envelope / validation | [Protocol.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/Protocol.hpp) |
| Sequence history | [SequenceBuffer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/SequenceBuffer.hpp) |
| Transport | [LocalDatagram.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/LocalDatagram.hpp) — nonblocking IPv4 datagram endpoints and loopback wrapper; [Loopback.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/Loopback.hpp) |
| Snapshots and deltas | [SnapshotReplication.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/SnapshotReplication.hpp) |
| Prediction correction | [Reconciliation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/Reconciliation.hpp) |
| Remote presentation | [InterpolationBuffer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/net/InterpolationBuffer.hpp) |

## Contract priorities

1. Validate packet version, lengths, flags, sequences, bounds and malformed data.
2. Use explicit ticks and wrap-safe sequence comparisons; don't use render frame counters as authority.
3. Identify a delta's exact baseline and preserve canonical ordering.
4. Correct local prediction against authoritative state; replay pending input and separate visual smoothing from simulation correction.
5. Separate transport delivery from gameplay authority; reject untrusted client outcomes.

The IPv4 socket API exposes source endpoints and supports loopback or other numeric IPv4 addresses. Transient send/read failures can drop datagrams. A transport alone does not provide connection authentication, encryption, reliable gameplay channels or Internet-scale matchmaking.

> [!NOTE]
> The [netcode design](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/08_NETCODE.md) contains intended rates, channel design and optimization goals. Confirm actual runtime configuration and game integration. No perfect hit registration, latency budget or Internet production-readiness is claimed.

**Tests:** [netcode_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/netcode_tests.cpp) · [recovery progress](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md).

---

← [Animation & assets](./Animation-and-Assets.md) · [Handbook home](./Home.md) · [Dedicated server](./Dedicated-Server.md) →
