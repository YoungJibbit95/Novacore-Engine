#!/usr/bin/env python3
"""Check or regenerate the private NovaCore source map."""

import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re


REPO = Path(__file__).resolve().parents[1]
SOURCE_ROOT = REPO / "engine/src"
MAP = REPO / "docs/architecture/ENGINE_SOURCE_MAP.md"
SOURCE_EXTENSIONS = {".cpp", ".cc", ".cxx"}
PRIVATE_EXTENSIONS = SOURCE_EXTENSIONS | {".hpp", ".h", ".inl", ".ipp"}
SOURCE_ENTRY = re.compile(r"\bengine/src/[\w./-]+\.(?:cpp|cc|cxx)\b")
ROOT_LIST = re.compile(r"(?m)^[ \t]*include\((engine/src/[\w/-]+/CMakeLists\.txt|cmake/[\w-]+\.cmake)\)")
LOCAL_LIST = re.compile(r'(?m)^\s*include\("\$\{CMAKE_CURRENT_LIST_DIR\}/([\w/-]+/CMakeLists\.txt)"\)')
EXTENSION_POINTS = {
    "animation": "Put clip sampling in `playback`, pose scheduling in `runtime`, joint data in `skeleton` and rig profiles in `rig`. Register the optional Ozz backend through `cmake/OzzAnimation.cmake`.",
    "assets": "Use `catalog` for asset identity and manifests, `streaming` for load scheduling and `import` for decoding. Preserve the separation between CPU assets and Vulkan uploads.",
    "core": "Put lifecycle and fixed-step orchestration in `runtime`, configuration documents in `config` and logging in `diagnostics`.",
    "ecs": "Add scene-independent identity and entity lifetime code in `world`. Keep game-specific components and systems in their consumer.",
    "io": "Use `filesystem` for one-shot file operations and `watch` for remembered snapshots and change polling.",
    "net": "Put framing and bit encodings in `protocol`, snapshot state in `replication`, peer coordination in `session` and datagram I/O in `transport`.",
    "physics": "Add character sweeps and contacts in `character`, rigid-body backend details in `rigidbody`, authored geometry conversion in `authoring` and stepping in `simulation`. Keep replay fixtures in `replay`.",
    "platform": "Keep the window and its backend integration in `window`. Put device input in `input` and output-device handling in `audio`.",
    "render": "Compose frames through `Renderer.cpp` and `vulkan/backend`. Give a postprocess effect a named folder under `postprocessing` and register its source there. GPU resource lifetime belongs to `vulkan/resources` or the subsystem that owns the resource. The optional VMA staging source is registered through `cmake/VmaStaging.cmake`.",
    "sandbox": "Put execution and scenario orchestration in `runtime` and result formatting in `reporting`. Keep these diagnostics above the runtime subsystems they exercise.",
    "world": "Use `document` for the shared world model, `serialization` for formats and `terrain` for geometry generation.",
}


def files_by_module():
    modules = defaultdict(list)
    for path in sorted(SOURCE_ROOT.rglob("*")):
        if path.is_file() and path.suffix in PRIVATE_EXTENSIONS:
            relative = path.relative_to(SOURCE_ROOT)
            modules[relative.parts[0]].append(relative)
    return modules


def validate_registration(modules):
    sources = {
        "engine/src/" + path.as_posix()
        for paths in modules.values()
        for path in paths
        if path.suffix in SOURCE_EXTENSIONS
    }
    root = (REPO / "CMakeLists.txt").read_text(encoding="utf-8")
    lists = [REPO / entry for entry in ROOT_LIST.findall(root)]
    entries = Counter()
    visited = set()
    while lists:
        path = lists.pop()
        if path in visited:
            raise SystemExit(f"Source list is included more than once: {path.relative_to(REPO)}")
        visited.add(path)
        code = "\n".join(line.split("#", 1)[0] for line in path.read_text(encoding="utf-8").splitlines())
        entries.update(SOURCE_ENTRY.findall(code))
        lists.extend(path.parent / entry for entry in LOCAL_LIST.findall(code))

    errors = []
    errors.extend(f"Unreachable source list: {path.relative_to(REPO)}" for path in sorted(set(SOURCE_ROOT.rglob("CMakeLists.txt")) - visited))
    errors.extend(f"Unregistered source: {name}" for name in sorted(sources - entries.keys()))
    errors.extend(f"Registered source is missing: {name}" for name in sorted(entries.keys() - sources))
    errors.extend(f"Registered {count} times: {name}" for name, count in sorted(entries.items()) if count > 1)
    errors.extend(f"Module needs a documented extension point: {name}" for name in sorted(modules.keys() - EXTENSION_POINTS.keys()))
    errors.extend(f"Documented module has no source files: {name}" for name in sorted(EXTENSION_POINTS.keys() - modules.keys()))
    if errors:
        raise SystemExit("\n".join(errors))


def render_map(modules):
    lines = [
        "# NovaCore engine source map",
        "",
        "Implementation lives under [`engine/src`](../../engine/src). The public SDK stays under",
        "[`engine/include/novacore`](../../engine/include/novacore). Add a translation unit to its",
        "subsystem source list and run `python tools/check_engine_source_layout.py --update`.",
        "CI checks this map and the source registrations.",
        "",
        "[Modular architecture](MODULAR_ARCHITECTURE.md) · [Engine plan](../development/nexus/engine/README.md)",
    ]
    for name in sorted(modules):
        lines += ["", f"## {name}", "", EXTENSION_POINTS[name], ""]
        dirs = defaultdict(list)
        for path in modules[name]:
            dirs[path.parent.as_posix()].append(path.name)
        for directory in sorted(dirs):
            path = f"../../engine/src/{directory}"
            children = ", ".join(f"[{filename}]({path}/{filename})" for filename in sorted(dirs[directory]))
            lines.append(f"- [`{directory}/`]({path}) · {children}")
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--update", action="store_true", help="Rewrite the source map after a reviewed layout change")
    args = parser.parse_args()
    modules = files_by_module()
    validate_registration(modules)
    expected = render_map(modules)
    if args.update:
        MAP.write_text(expected, encoding="utf-8", newline="\n")
    elif not MAP.is_file() or MAP.read_text(encoding="utf-8") != expected:
        raise SystemExit("Engine source map is stale. Run python tools/check_engine_source_layout.py --update.")
    print(f"NovaCore source map verified: {len(modules)} modules, {sum(map(len, modules.values()))} files.")


if __name__ == "__main__":
    main()
