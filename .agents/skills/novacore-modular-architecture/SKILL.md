---
name: novacore-modular-architecture
description: Apply NovaCore's mandatory modular C++23 architecture workflow when extracting engine subsystem responsibilities, reorganizing files or CMake targets, or implementing substantial engine features. Preserve public APIs, ownership, lifetimes, determinism, and exact-revision engine and Nemisis validation gates.
---

# NovaCore Modular Architecture Skill

## Purpose

This skill provides the agent with the permanent modular engine architecture workflow for NovaCore. It applies to all engine refactoring, subsystem decomposition, source-file extraction, directory restructuring, build-system modularization, and new engine feature development.

## Authority

The project owner explicitly authorizes substantial internal architectural improvements, subsystem decomposition, source-file extraction, directory restructuring, build-system modularization, documentation updates, scoped commits, GitHub pushes, pull requests, and validated merges.

This does not authorize uncontrolled rewrites, removal of working functionality, destructive Git operations, or bypassing validation.

## Core Principles

### Responsibility-Based Decomposition

Each source file, class, and internal module has a clearly identifiable primary responsibility. Separate subsystem orchestration from detailed implementation. Avoid adding unrelated functionality to already oversized files. Prefer meaningful, cohesive implementation units over giant monolithic classes.

### File Size Guidelines

Approximately 300–800 lines is the advisory range for ordinary implementation files. Investigate files approaching or exceeding 1,000 lines. Do not split coherent algorithms merely to satisfy a line-count metric. Do not create trivial one-function wrappers without architectural value.

### Dependency Discipline

Dependencies follow explicit directions. Prevent circular subsystem dependencies. Keep implementation details private. Use forward declarations. Avoid unnecessary transitive includes. Keep public headers focused and independently compilable. Do not introduce service locators, global managers, event buses, or speculative interfaces without a concrete need.

### Feature Development Rule

Before implementing a significant new engine feature:

1. Identify its owning subsystem.
2. Inspect existing modules and extension points.
3. Determine whether the feature belongs in an existing component or requires a new coherent component.
4. Document new ownership and dependency boundaries.
5. Implement the feature in the appropriate module.
6. Add or update contract tests.
7. Verify integration and performance where relevant.

New rendering features must not accumulate inside `VulkanBackend.cpp`. New physics features must not accumulate inside `CharacterController.cpp`. New asset formats must not accumulate inside a single importer.

## Preserved Contracts

- NovaCore is reusable and independent of Nemisis. Dependency direction: `Nemisis -> NovaCore`.
- Deterministic simulation, public API compatibility, resource ownership, headless support, standards-correct asset import, server authority.
- Public API in `engine/include/novacore`; implementation in `engine/src`.
- Public CMake target: `Novacore::Engine`.
- Preserve existing build presets, headless builds, dedicated server builds, compiler definitions, SDL3, Vulkan, optional Jolt, shader binary discovery, runtime dependency staging, installed SDK consumption.
- Do not introduce C++ language modules, dynamic plugins, replacement ECS, render graph, or new physics backend.
- Do not duplicate implementations across old and new paths. Remove obsolete code only after validation.

## Build System Organization

- Move subsystem source lists into coherent CMake modules or subsystem CMakeLists.txt files.
- Use explicit `target_sources` declarations.
- Organize graphics, physics, shader-build, editor/tool, and test registration configuration separately.
- Preserve optional build capabilities, installed package exports, and consumer target names.

## Renderer Modularization Target

Organize around: public renderer facade, backend coordination, device/context, swapchain/presentation, GPU resources, synchronization, pipeline creation, render passes, diagnostics/performance.

Extraction order: low-risk helpers → shader/pipeline helpers → device capability/init → swapchain lifecycle → GPU resource/upload → command recording → synchronization consolidation → public header cleanup.

## Physics Architecture

Separate: geometry/collision, collision queries, character controller, rigid bodies. Keep Jolt-specific implementation private. Preserve builds without Jolt. Preserve determinism, collision ordering, contact identity, position/velocity results, state/contact hashes.

## Asset Pipeline

Separate glTF/GLB parsing into: container parsing, JSON interpretation, buffer resolution, buffer views, accessors, vertex/index decoding, node hierarchies, transforms, mesh primitives, materials/textures, skin data, animation data, metadata, validation/diagnostics.

## Networking

Separate: datagram transport, platform sockets, loopback, packet framing, bitstream encoding, protocol validation, sequence tracking, snapshot encoding/decoding, delta generation, baseline storage, replication, prediction, reconciliation, interpolation.

## ECS

Clarify: entity identities, generations, lifecycle, component storage, typed access, removal, world ownership, iteration/queries. Do not replace with external framework or speculative archetype architecture.

## Validation Protocol

For each work package: establish baseline → identify responsibilities/scope → run baseline tests → add characterization tests → extract responsibility → verify public API → run focused tests → run full engine suites → validate against Nemisis → independent review → publish PR → merge after gates pass.

Prefer mechanical movement commits before semantic changes. Use `git mv` where appropriate. Do not claim performance improvements without measurements.

## Output Expectations

For each completed increment, produce:
- Focused topic branch
- Actual committed changes
- GitHub push
- Focused pull request with before/after structure and file sizes
- Compatibility and validation evidence
- Affected subsystem contracts
- Dependencies and remaining limitations
