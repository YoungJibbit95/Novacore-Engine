# NovaCore Studio

<!-- impeccable:product-schema 1 -->

## Platform

Native desktop. The editor uses C++23, SDL, Dear ImGui docking and the NovaCore renderer. Windows is the owner's development environment. The Linux native interaction suite also exercises the editor on software Vulkan.

## Users

Level designers build and playtest maps. Character artists inspect imported rigs and animation. Engine and game developers use the same project content to diagnose rendering, runtime data and integration failures.

## Product Purpose

A designer can edit a map, inspect a project character, return to the unsaved map and play it through the real game. The editor must preserve the document, selection, history and camera across that trip. The first production consumer is Nemisis. Its gameplay rules and content profiles belong in the game repository.

## Operating Context

The viewport shows the content under inspection. Docked panels provide access to assets, properties and commands. The map author works with a mouse and keyboard and can save a personal window layout. Imported character and clip data remain read-only during preview.

The [Studio production plan](docs/architecture/studio/STUDIO_PRODUCTION_PLAN.md) owns the roadmap. The [workspace contract](docs/architecture/studio/WORKSPACES.md) and [character preview contract](docs/architecture/studio/CHARACTER_PREVIEW.md) describe their implementation slices. The [design guide](DESIGN.md) records how to review the native surfaces.
