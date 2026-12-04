---
name: novacore-jolt-physics
description: Diagnose NovaCore Jolt rigid-body, mirrored-collider and CharacterVirtual comparison results when investigating contacts, stairs or controller adoption.
---

# NovaCore Jolt physics

Trace which solver produced the observation. The game character uses the foot-space capsule sweep declared in `engine/include/novacore/physics/CharacterController.hpp`. The optional Jolt rigid-body adapter exposes queries and events through `engine/include/novacore/physics/RigidBodyWorld.hpp`. The side-by-side character fixture in `tests/character_virtual_comparison.cpp` drives native sweeps and Jolt CharacterVirtual against the same boxes. A change to that fixture alone leaves game movement untouched.

## Select evidence for the affected path

- For shared map geometry, follow the authored collider through `tests/authored_collision_tests.cpp`. Its Jolt assertions depend on `RigidBodyWorld::backendAvailable()`. Record the backend flag printed by that test when reporting ray or surface-normal agreement.
- For rigid-body stepping or events, consult `docs/recovery/PHYSICS_ADOPTION.md` and `tests/rigid_body_tests.cpp`. Read the pinned source revision and build options in `cmake/Physics.cmake`. Record the compiler, configuration and linked Jolt package or source revision alongside the result.
- For character parity, use the Jolt-enabled build recipe in `docs/integrations/contracts/physics-memory.md`. Run the comparison separately so another passing test cannot mask a missing comparator. With the matching build directory and configuration, run:

  ```powershell
  ctest --test-dir <jolt-build> -C Release -R '^novacore_character_virtual_comparison$' --no-tests=error -V
  ```

## Interpret a green comparison

Read each route's endpoints, ground flags, peak separation and first tick beyond the tolerance. The 0.32 m curb has separate expected endpoints. At the documented baseline the two solvers first differed by more than 35 mm on tick 24 and ended about 135 mm apart horizontally. A passing run on that baseline **reproduces the discrepancy**. If the discrepancy changes, inspect the first affected sweep and Jolt stair update before revising either expectation.

For a proposed game-controller change, preserve the foot origin, capsule dimensions, contact margin, fixed tick, geometry and input sequence when replaying the affected route. Report the engine revision used by the Nemisis host and predicted client. The synthetic box course establishes only the measured controller behavior on its five routes.
