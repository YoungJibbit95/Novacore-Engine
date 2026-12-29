"""Build the sky and all affected material stages, without a graphics device."""

import argparse
import copy
import json
from pathlib import Path
import tempfile

from check_mesh_light_reuse import compile_one, verify_pairs


ROOT = Path(__file__).resolve().parents[1]
VK = Path("shaders/vulkan")


def require(ok, message):
    if not ok:
        raise ValueError(message)


def check_layout(entry, layout):
    # Return the old layout for ABI comparison after validating the extension.
    legacy = copy.deepcopy(layout)
    if entry.name == "sky.frag":
        members = layout["push_constants"][0]["type"]
        require([x["offset"] for x in members] == list(range(0, 128, 16)), "sky push range")
        require(all(x["type"] == "vec4" for x in members), "sky push types")
        return legacy
    frames = [b for b in legacy["ubos"] if b["set"] == 1 and b["binding"] == 0]
    require(len(frames) == 1, entry.name + " missing material frame")
    frame = frames[0]
    require(frame["block_size"] == 1024, entry.name + " material size")
    grass = frame["type"][-5:]
    require([(f["offset"], f["type"]) for f in grass] ==
            [(688, "vec4"), (704, "vec4"), (720, "vec4"), (768, "vec4"), (896, "vec4")] and
            all(f["array"] == [n] and f["array_stride"] == 16 for f, n in zip(grass[2:], (3, 8, 8))),
            "grass frame offsets")
    del frame["type"][-5:]
    paths, bank, terrain = frame["type"][-3:]
    require(paths["array"] == [8] and paths["array_stride"] == 16 and
            [(f["offset"], f["type"]) for f in (paths, bank, terrain)] ==
            [(528, "vec4"), (656, "vec4"), (672, "vec4")], "terrain frame offsets")
    require([(f["offset"], f["type"]) for f in frame["type"][-6:-3]] ==
            [(480, "vec4"), (496, "vec4"), (512, "vec4")], "sky anchor offsets")
    del frame["type"][-6:]
    frame["block_size"] = 480
    return legacy


def exercise(work, reference):
    entries = [Path("environment/sky/sky.frag"), Path("world_box.frag"), Path("world_box_shadowed.frag")]
    entries += sorted(p.relative_to(ROOT / VK) for p in (ROOT / VK).glob("world_mesh*")
                      if p.suffix in (".vert", ".frag"))
    require(len(entries) == 17, "review mesh shader coverage")
    result, pairs = {}, {}
    for entry in entries:
        current, layout, _ = compile_one(ROOT / VK / entry, work / (entry.name + ".spv"), [])
        old_layout = check_layout(entry, layout)
        if entry.name.startswith("world_mesh"):
            pairs[entry.name] = layout
        result[entry.name] = {"candidate": current}
        if reference:
            old, before, _ = compile_one(reference / VK / entry, work / "original.spv", [])
            require(old_layout == before, entry.name + " unrelated shader interface change")
            require(current["images"] == old["images"], entry.name + " image instructions")
            result[entry.name]["before"] = old
        print(entry.name, current["ops"], current["branches"], flush=True)
    verify_pairs(pairs)
    # Check alternative atmospheric shading as well as the default path.
    for entry in ("environment/sky/sky.frag", "world_mesh_textured_shadowed_environment.frag"):
        row, signature, _ = compile_one(ROOT / VK / entry, work / "alternate.spv",
                                        ["-DNOVACORE_REFERENCE_LOOK=0"])
        check_layout(Path(entry), signature)
        result[Path(entry).name]["alternate"] = row
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--control-root", type=Path, help="Pre-daylight engine sources")
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--report", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=args.build_dir) as folder:
        result = exercise(Path(folder), args.control_root)
    if args.report:
        args.report.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
