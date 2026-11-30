# Physics · Character controller & rigid bodies

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<p align="center"><img src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/diagrams/physics.svg" alt="Fixed-step physics boundary: Tick inputs → KCC / solver → State → Presentation" width="1040"></p>

<sub>KCC and optional rigid bodies are separate mechanisms.</sub>

> Keep competitive movement deterministic and use optional rigid-body physics through engine-owned contracts.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

## Two cooperating systems

```mermaid
flowchart TD
    M["Game movement policy / fixed-tick input"] --> K["Character motor / KCC"]
    G["Canonical static collider geometry"] --> K
    G --> B["Optional RigidBodyWorld"]
    B --> Q["Queries · snapshots · contacts"]
    K --> S["Simulation state / diagnostics"]
    Q --> S
    S --> R["Render extraction"]
```

The character controller and optional Jolt rigid-body solver are separate mechanisms. Do not replace the competitive KCC with an unrelated dynamic-body controller.

| Area | Foundation |
| :--- | :--- |
| Character queries | Capsule sweeps, contact and depenetration handling, grounding, steps, snap, slopes, wall/mantle probes |
| Character motor | Velocity, crouch transition, jumping, buffering/coyote time, landing and support tracking |
| Static world | Authored blocking/nonblocking colliders and ramp shapes, moving support geometry |
| Rigid bodies | Optional private solver integration; static, kinematic and dynamic box/sphere/capsule descriptors, filtering and handles |
| Diagnostics | Contact/sweep information, motor events and rigid-body snapshots/query contracts |

## Which API should I use?

- [CharacterController.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/physics/CharacterController.hpp) for capsule query and collision mechanics.
- [PhysicsSystem.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/physics/PhysicsSystem.hpp) for world/motor configuration and state.
- [MovementSimulation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/physics/MovementSimulation.hpp) for generic movement simulation.
- [RigidBodyWorld.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/physics/RigidBodyWorld.hpp) for optional rigid bodies; native solver types stay private.

The rigid-body descriptor expresses metre-space shape origins, +Y up, unit quaternion rotations and explicit velocities/material coefficients. A native solver ID is never an authored/network identity.

## Integrate responsibly

1. Author collision geometry once and adapt it into the relevant physics representations.
2. Feed the motor fixed-tick inputs; game-owned speed/ability policy remains in Nemisis.
3. Keep camera motion, recoil and cosmetic animation separate from authoritative position.
4. Check ground/slope/step behavior, support velocity, blocked crouch and replay consistency.
5. Enable optional solver paths only with the documented integration and test gate.

> [!WARNING]
> Do not claim cross-platform rigid-body determinism, general rollback or replicated dynamic props from the presence of a solver. These require their own acceptance. See the [physics adoption gate](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PHYSICS_ADOPTION.md) and [recovery progress](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md).

**Tests:** [physics_kcc_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/physics_kcc_tests.cpp) · [rigid_body_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/rigid_body_tests.cpp).

---

← [Rendering](./Rendering.md) · [Handbook home](./Home.md) · [Runtime & ECS](./Runtime-and-ECS.md) →
