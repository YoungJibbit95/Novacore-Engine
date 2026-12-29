"""CPU contracts for directional diffuse and near blockers. Optional Vulkan shader overlays."""

import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from check_mesh_light_reuse import compile_one, digest

ROOT = Path(__file__).resolve().parents[1]
VK = ROOT / "shaders/vulkan"
FLAGS = ("NOVACORE_MESH_DIFFUSE_AZIMUTH", "NOVACORE_MESH_SKY_GRADIENT", "NOVACORE_MESH_SKY_CONTACT")
MODES = {"control": (0, 0, 0), "rough": (1, 0, 0), "sky": (0, 1, 0), "contact": (0, 0, 1),
         "all": (1, 1, 1)}


def cpu(work, compiler):
    # Compile production code on Clang vectors. Only texture and matrix operations
    # are supplied by the fixture. The same functions run with both flag sets.
    for source, target in (("shadow_sampling.glsl", "receiver.inc"),
                           ("material_direct_light.glsl", "direct.inc"),
                           ("lighting/diffuse_ambient.glsl", "ambient.inc")):
        code = (VK / source).read_text(encoding="utf-8")
        if source == "shadow_sampling.glsl":
            code = code[code.index("vec4 blockerGap"):]
            code = code.replace("out float skyCover", "float& skyCover")
        code = re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?|\d+[Ee][+-]?\d+)(?![\w.])", r"\1f", code)
        (work / target).write_text(code, encoding="utf-8")
    exe = work / "receiver_lighting.exe"
    subprocess.run([compiler, "-std=c++23", "-O2", "-ffp-contract=off", "-I", work, "-I", VK,
                    "-I", ROOT / "engine/include", "-I", ROOT / "engine/src/render",
                    ROOT / "tests/fixtures/receiver_lighting.cpp",
                    ROOT / "engine/src/render/environment/SkyEnvironment.cpp", "-o", exe],
                   check=True, cwd=work)
    subprocess.run([exe], check=True, cwd=work)
    probe = work / "local_irradiance_shader.exe"
    subprocess.run([compiler, "-std=c++23", "-O2", "-ffp-contract=off", "-I", ROOT / "engine/include",
                    ROOT / "tests/fixtures/local_irradiance_shader.cpp", "-o", probe], check=True, cwd=work)
    subprocess.run([probe], check=True, cwd=work)


def shaders(work, destination, reference):
    entries = sorted(VK.glob("world_mesh*.frag")) + [VK / "world_box_shadowed.frag"]
    if len(entries) != 7:
        raise ValueError("Check the world shader list")
    result = {"compiler": subprocess.check_output(["glslc", "--version"], text=True).strip(),
              "flags": FLAGS, "variants": {}}
    scratch = work / "temp.spv"
    directory = work / "overlays"
    original = {}
    if reference:
        for entry in entries:
            original[entry.name] = compile_one(reference / "shaders/vulkan" / entry.name, scratch, [])[2]
        result["reference"] = {name: digest(binary) for name, binary in original.items()}
    baseline = {}
    for mode, flags in MODES.items():
        path = directory / mode
        path.mkdir(parents=True)
        options = [] if mode == "all" else [f"-D{flag}={value}" for flag, value in zip(FLAGS, flags)]
        records = {}
        for entry in entries:
            name = entry.name
            row, layout, binary = compile_one(entry, scratch, options)
            if mode == "control":
                if original and binary != original[name]:
                    raise ValueError(f"{name} control differs from reference")
                baseline[name] = (row, layout, binary)
            base, old_layout, old = baseline[name]
            changes = ("textured" in name and (flags[0] or flags[1] or (flags[2] and "shadowed" in name)))
            if (binary != old) != bool(changes) or layout != old_layout:
                raise ValueError(f"{name} {mode} scope or layout regression")
            for key in ("images", "branches", "roots", "normalizations"):
                if row[key] != base[key]:
                    raise ValueError(f"{name} {mode} changed {key}")
            if row["ops"] > base["ops"] + 85:
                raise ValueError(f"{name} {mode} review shader cost on this compiler")
            if "textured" in name:
                (path / (name + ".spv")).write_bytes(binary)
                records[name + ".spv"] = row
                print(f"{mode:7} {name:49} ops {row['ops']} ({row['ops']-base['ops']:+}) "
                      f"dots {row['dots']} branches {row['branches']}", flush=True)
        result["variants"][mode] = {"flags": flags, "modules": records}
    # These are also valid build choices. Exercise the original direct-light
    # implementation and the base (non-weather) dielectric with cover enabled.
    for mask in ("NOVACORE_MESH_LIGHT_REUSE", "NOVACORE_REFERENCE_LOOK"):
        for entry in entries:
            if "textured" in entry.name:
                _, layout, _ = compile_one(entry, scratch, [f"-D{mask}=0"])
                if layout != baseline[entry.name][1]:
                    raise ValueError(f"{entry.name} incompatible with {mask}=0")
    (directory / "manifest.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    shutil.copytree(directory, destination)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--reference", type=Path, help="Pre-change engine root for byte comparison")
    parser.add_argument("--variants-dir", type=Path, help="New directory for validated shader overlays")
    parser.add_argument("--spirv-only", action="store_true")
    args = parser.parse_args()
    if (args.spirv_only or args.reference) and not args.variants_dir:
        parser.error("--variants-dir required")
    if args.variants_dir and args.variants_dir.exists():
        parser.error("Use a fresh --variants-dir")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        if not args.spirv_only:
            cpu(work, args.compiler)
        if args.variants_dir:
            shaders(work, args.variants_dir, args.reference)


if __name__ == "__main__":
    main()
