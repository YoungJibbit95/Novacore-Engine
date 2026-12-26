"""CPU water optics and Vulkan interfaces. This never opens a graphics device."""

import argparse
from pathlib import Path
import re
import subprocess
import tempfile

from check_mesh_light_reuse import compile_one, verify_pairs


ROOT = Path(__file__).resolve().parents[1]
VK = ROOT / "shaders/vulkan"


def check_optics(out, compiler):
    source = (VK / "materials/water_light.glsl").read_text(encoding="utf-8")
    source = re.sub(r"^layout\(.*$", "", source, flags=re.MULTILINE)
    source = re.sub(r"(?<![\w.])(\d+\.\d+)(?![\w.])", r"\1f", source)
    (out / "water_light.inc").write_text(source, encoding="utf-8")
    exe = out / "planar_water.exe"
    subprocess.run([compiler, "-std=c++23", "-O2", "-Wall", "-Wextra", "-Wpedantic",
                    "-I", ROOT / "engine/include", "-I", out, ROOT / "tests/fixtures/planar_water.cpp",
                    "-o", exe], cwd=out, check=True)
    subprocess.run([exe], cwd=out, check=True)


def check_stages(out):
    layouts = {}
    stages = sorted(VK.glob("world_mesh*.frag")) + sorted(VK.glob("world_mesh*.vert"))
    if len(stages) != 14:
        raise ValueError("Check mesh stage coverage")
    for entry in stages:
        row, layout, _ = compile_one(entry, out / (entry.name + ".spv"), [])
        layouts[entry.name] = layout
        env = {(t["binding"], t["type"]) for t in layout["textures"] if t["set"] == 2}
        expected = {(0, "samplerCube"), (1, "sampler2D"), (2, "sampler2D")} if "_environment" in entry.name else set()
        if env != expected:
            raise ValueError((entry.name, env))
        if entry.name.endswith("_environment.frag"):
            for switch in ("NOVACORE_MESH_LIGHT_REUSE", "NOVACORE_REFERENCE_LOOK"):
                _, variant, _ = compile_one(entry, out / "variant.spv", ["-D" + switch + "=0"])
                if layout != variant:
                    raise ValueError((entry.name, switch))
        print(entry.name, row["ops"], row["images"], row["layout"], flush=True)
    verify_pairs(layouts)
    row, capture, _ = compile_one(VK / "planar_capture.frag", out / "planar_capture.frag.spv", [])
    vert = layouts["world_mesh_textured.vert"]
    if not all(item in vert["outputs"] for item in capture["inputs"]):
        raise ValueError("Capture input mismatch")
    if {(t["set"], t["binding"]) for t in capture["textures"]} != {(1, 2), (1, 5)}:
        raise ValueError("Capture must use only base color and emission")
    if {(t["set"], t["binding"]) for t in capture["ubos"]} != {(1, 0), (1, 1)}:
        raise ValueError("Capture must reuse the material descriptors")
    if capture["push_constants"] or len(vert["push_constants"]) != 1:
        raise ValueError("Unexpected capture push range")
    if [m["offset"] for m in vert["push_constants"][0]["type"]] != [0, 64, 80, 96, 108, 112]:
        raise ValueError("Unexpected 128-byte mesh layout")
    print("planar_capture.frag", row["ops"], row["images"], row["layout"])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--cpu-only", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        check_optics(Path(work), args.compiler)
        if not args.cpu_only:
            check_stages(Path(work))
