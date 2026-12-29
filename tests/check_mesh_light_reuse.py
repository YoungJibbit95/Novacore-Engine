"""Run world-mesh lighting parity tests. Optionally validate and emit four A/B shader sets."""

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
VK = Path("shaders/vulkan")
PATCH = {"world_mesh_vert.glsl", "world_mesh_frag.glsl", "material_direct_light.glsl"}
SWITCHES = ("NOVACORE_MESH_COMPACT_OCT", "NOVACORE_MESH_LIGHT_REUSE")
MODES = {"control": (0, 0), "vertex": (1, 0), "lighting": (0, 1), "both": (1, 1)}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def stage(root, dest):
    sources = {}
    stages = sorted(p.name for p in (root / VK).glob("world_mesh*") if p.suffix in (".vert", ".frag"))
    if len(stages) != 14 or sum(s.endswith(".vert") for s in stages) != 8:
        raise ValueError("Check coverage of the world mesh stages")

    def copy(rel):
        key = rel.as_posix()
        if key in sources:
            return
        if rel.is_absolute() or ".." in rel.parts:
            raise ValueError(key)
        data = ((ROOT if key in PATCH else root) / VK / rel).read_bytes()
        sources[key] = digest(data)
        target = dest / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)
        for inc in re.findall(r'^\s*#include\s+"([^"]+)"', data.decode("utf-8"), re.M):
            copy(rel.parent / inc)

    for name in stages:
        copy(Path(name))
    if not PATCH <= sources.keys():
        raise ValueError("Missing world material include")
    return stages, sources


def cpu(work, shaders, compiler):
    # Compile both branches of the production GLSL on deterministic material inputs.
    vert = (shaders / "world_mesh_vert.glsl").read_text(encoding="utf-8")
    frag = (shaders / "world_mesh_frag.glsl").read_text(encoding="utf-8")
    direct = (shaders / "material_direct_light.glsl").read_text(encoding="utf-8")
    environment = (shaders / "material_environment.glsl").read_text(encoding="utf-8")

    def between(s, start, end):
        i = s.index(start)
        return s[i:s.index(end, i)]

    def emit(name, code):
        code = re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?|\d+[Ee][+-]?\d+)(?![\w.])", r"\1f", code)
        (work / name).write_text(code, encoding="utf-8")

    emit("decode.inc", between(vert, "vec3 unpackDirection(", "vec3 rotateNormal("))
    water = environment.index("float waterVisibleLobe(")
    emit("environment.inc", environment[environment.rindex("#if NOVACORE_REFERENCE_LOOK", 0, water):])
    helper = between(frag, "vec3 meshDirectLighting(", "\n#endif\n\nvec2 panoramaUv(")
    scene = between(frag, "vec3 view = materialSafeDirection(", "vec3 indirect = materialDiffuseAmbient(")
    emit("direct.inc", direct + "\n#if NOVACORE_MESH_LIGHT_REUSE\n" + helper + "\n#endif\n")
    emit("scene.inc", scene)
    emit("ambient.inc", between(frag, "vec3 indirect = materialDiffuseAmbient(", "lit += indirect * ambientVisibility;"))
    # Compare surface hints before optional contact packing (check_contact_trace).
    emit("hint.inc", between(frag, "float hint = roughness;", "#ifdef DIRECTIONAL_SHADOW_RECEIVER"))
    exe = work / "mesh_light_reuse.exe"
    subprocess.run([compiler, "-std=c++23", "-O2", "-ffp-contract=off", "-I", work, "-I", shaders,
                    ROOT / "tests/fixtures/mesh_light_reuse.cpp", "-o", exe], cwd=work, check=True)
    subprocess.run([exe], cwd=work, check=True)


def signature(path, asm):
    info = json.loads(subprocess.check_output(["spirv-cross", path, "--reflect"]))
    types = info.get("types", {})

    def shape(record):
        fields = {k: v for k, v in record.items() if k not in ("name", "type", "variable_id")}
        kind = record.get("type")
        fields["type"] = [shape(m) for m in types[kind]["members"]] if kind in types else kind
        return fields

    result = {k: sorted((shape(item) for item in info.get(k, [])), key=str)
              for k in ("inputs", "outputs", "ubos", "ssbos", "textures", "images", "push_constants",
                        "specialization_constants", "separate_images", "separate_samplers")}
    locations = dict(re.findall(r"OpDecorate\s+(%\S+)\s+Location\s+(\d+)", asm))
    storage = dict(re.findall(r"(%\S+) = OpVariable %\S+ (Input|Output)", asm))
    decorations = re.findall(r"OpDecorate (%\S+) (Flat|NoPerspective|Centroid|Sample)\b", asm)
    result["interpolation"] = sorted((storage[i], int(locations[i]), mode) for i, mode in decorations
                                     if i in storage and i in locations)
    return result


def compile_one(entry, output, option):
    subprocess.run(["glslc", "-O", *option, entry, "-o", output], check=True)
    subprocess.run(["spirv-val", "--target-env", "vulkan1.0", output], check=True)
    asm = subprocess.check_output(["spirv-dis", output], text=True)
    binary = output.read_bytes()
    layout = signature(output, asm)
    ops = Counter(re.findall(r"\bOp\w+", asm))
    row = {"sha256": digest(binary), "bytes": len(binary), "ops": sum(ops.values()),
           "layout": digest(json.dumps(layout, sort_keys=True).encode()),
           "images": {k: v for k, v in ops.items() if k.startswith("OpImage")},
           "branches": ops["OpBranchConditional"], "dots": ops["OpDot"],
           "roots": len(re.findall(r"\bSqrt\b", asm)), "normalizations": asm.count(" Normalize ")}
    return row, layout, binary


def verify_pairs(layouts):
    def interface(stage, io, items):
        return {v["location"]: (v["type"], sorted(mode for direction, loc, mode in stage["interpolation"]
                                                  if direction == io and loc == v["location"]))
                for v in stage[items]}

    for name, frag in layouts.items():
        if not name.endswith(".frag"):
            continue
        required = interface(frag, "Input", "inputs")
        for suffix in (".vert", "_instanced.vert"):
            vert = layouts[name.removesuffix(".frag").removesuffix("_environment") + suffix]
            provided = interface(vert, "Output", "outputs")
            if any(provided.get(k) != v for k, v in required.items()):
                raise ValueError(f"{name} cannot consume {suffix} varyings")


def overlays(args, work, shaders, stages, sources):
    pin = None
    if args.reference_manifest:
        pin = json.loads(args.reference_manifest.read_text(encoding="utf-8-sig"))["shaders"]
    report = {"compiler": subprocess.check_output(["glslc", "--version"], text=True).strip(),
              "defines": SWITCHES, "sources": sources, "variants": {}}
    dest = work / "variants"
    controls, active = {}, {}
    layouts = {}
    for entry in stages:
        vs = entry.endswith(".vert")
        flag = SWITCHES[0 if vs else 1]
        name = entry + ".spv"
        base, layout, old = compile_one(shaders / entry, work / name, [f"-D{flag}=0"])
        test, candidate, new = compile_one(shaders / entry, work / name, [])
        changed = vs or "textured" in name
        if pin is not None and base["sha256"] != pin[name]:
            raise ValueError(f"{name} control differs from reference binary")
        if (old != new) != changed or layout != candidate or base["images"] != test["images"]:
            raise ValueError(f"{name}: scope, interface or image instruction mismatch")
        if test["normalizations"] != base["normalizations"]:
            raise ValueError(f"{name}: normalization changed")
        if changed and (test["ops"] >= base["ops"] or test["branches"] > base["branches"]):
            raise ValueError(f"{name}: check static cost on this compiler")
        if not vs and changed and (test["roots"] >= base["roots"] or test["dots"] >= base["dots"]):
            raise ValueError(f"{name}: shared material work not eliminated")
        controls[entry], active[entry] = (base, old), (test, new)
        layouts[entry] = layout
        print(name, *(f"{k} {base[k]}->{test[k]}" for k in ("ops", "branches", "dots", "roots")), flush=True)
    verify_pairs(layouts)
    for mode, flags in MODES.items():
        target = dest / mode
        target.mkdir(parents=True)
        modules = {}
        for entry in stages:
            use_default = flags[0 if entry.endswith(".vert") else 1]
            row, binary = (active if use_default else controls)[entry]
            modules[entry + ".spv"] = row
            (target / (entry + ".spv")).write_bytes(binary)
        report["variants"][mode] = {"flags": flags, "modules": modules}
    (dest / "manifest.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    shutil.copytree(dest, args.variants_dir)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine-root", type=Path, default=ROOT)
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--variants-dir", type=Path, help="Fresh output directory for validated shader sets")
    parser.add_argument("--reference-manifest", type=Path, help="Compare control hashes with the shaders dictionary")
    parser.add_argument("--spirv-only", action="store_true", help="Run the shader validation separately")
    args = parser.parse_args()
    if (args.spirv_only or args.reference_manifest) and not args.variants_dir:
        parser.error("Use --variants-dir for SPIR-V checks")
    if args.variants_dir and args.variants_dir.exists():
        parser.error("Use a new --variants-dir")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        shaders = work / "shaders"
        stages, sources = stage(args.engine_root.resolve(), shaders)
        if not args.spirv_only:
            cpu(work, shaders, args.compiler)
        if args.variants_dir:
            overlays(args, work, shaders, stages, sources)


if __name__ == "__main__":
    main()
