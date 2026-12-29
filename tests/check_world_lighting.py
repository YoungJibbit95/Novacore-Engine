"""Check the world-mesh lighting kernels and optionally emit matched Vulkan overlays."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SHADERS = Path("shaders/vulkan")
OVERLAY = {"world_mesh_vert.glsl", "world_mesh_frag.glsl", "material_direct_light.glsl",
           "lighting/diffuse_ambient.glsl"}
DEFINES = ("NOVACORE_MESH_VERTEX_LIGHTING", "NOVACORE_MESH_SHARED_GGX", "NOVACORE_MESH_ROUGH_DIFFUSE")
# A can be built with or without explicit flags. Each experiment changes
# only the indicated stage. All overlays contain all fourteen mesh modules.
MODES = {"default": None, "control": (0, 0, 0), "vertex": (1, 0, 0), "direct": (0, 1, 0),
         "cost": (1, 1, 0), "rough": (0, 0, 1), "vertex_rough": (1, 0, 1),
         "direct_rough": (0, 1, 1), "both": (1, 1, 1)}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def stage_sources(engine, dest):
    """Preserve relative GLSL includes even when testing a four-file candidate."""
    root = engine / SHADERS
    entries = sorted([*root.glob("world_mesh*.vert"), *root.glob("world_mesh*.frag")])
    if sum(p.suffix == ".vert" for p in entries) != 8 or len(entries) != 14:
        raise RuntimeError("Review mesh stage coverage before changing the entry list")
    hashes = {}

    def copy(relative):
        key = relative.as_posix()
        if key in hashes:
            return
        if relative.is_absolute() or ".." in relative.parts:
            raise RuntimeError(f"Unexpected shader path {key}")
        source = (ROOT / SHADERS if key in OVERLAY else root) / relative
        data = source.read_bytes()
        hashes[key] = digest(data)
        target = dest / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)
        for child in re.findall(r'^\s*#include\s+"([^"]+)"', data.decode("utf-8"), re.MULTILINE):
            copy(relative.parent / child)

    for entry in entries:
        copy(Path(entry.name))
    if not OVERLAY <= hashes.keys():
        raise RuntimeError("A candidate include is no longer reachable from the mesh entries")
    return [p.name for p in entries], hashes


def cpu(args, work, shaders):
    # GLSL decimal literals are float unless explicitly marked otherwise.
    # C++ would promote scalar GGX expressions to double before assignment.
    def as_float(source):
        return re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?)(?![\w.])", r"\1f", source)

    def extract(file, name, begin, end):
        source = (shaders / file).read_text(encoding="utf-8")
        start = source.index(begin)
        stop = source.index(end, start) if end else len(source)
        (work / name).write_text(as_float(source[start:stop]) + "\n", encoding="utf-8")

    for path in ("material_direct_light.glsl", "lighting/diffuse_ambient.glsl"):
        target = work / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(as_float((shaders / path).read_text(encoding="utf-8")), encoding="utf-8")
    extract("world_mesh_vert.glsl", "vertex.inc", "vec3 unpackDirection(", "void main()")
    extract("world_mesh_frag.glsl", "direct.inc", "vec3 materialSceneDirect(", "\n#elif NOVACORE_MESH_LIGHT_REUSE")
    extract("world_mesh_frag.glsl", "lighting.inc", "vec3 view = materialSafeDirection(",
            "vec3 indirect = materialDiffuseAmbient(")
    extract("world_mesh_frag.glsl", "ambient.inc", "vec3 indirect = materialDiffuseAmbient(",
            "\n#else\n    float keyDiffuse")
    # Compare surface hints before optional contact packing (check_contact_trace).
    extract("world_mesh_frag.glsl", "hint.inc", "float hint = roughness;", "#ifdef DIRECTIONAL_SHADOW_RECEIVER")
    extract("material_environment.glsl", "environment.inc", "vec4 environmentReflectance(", None)
    engine = args.engine_root / "engine"
    out = work / "world_lighting.exe"
    subprocess.run([args.compiler, "-std=c++23", "-O2", "-ffp-contract=off",
                    "-I", str(work), "-I", str(shaders), "-I", str(engine / "include"),
                    "-I", str(engine / "src"), str(ROOT / "tests/fixtures/world_lighting.cpp"),
                    str(engine / "src/render/environment/SkyEnvironment.cpp"), "-o", str(out)], cwd=work, check=True)
    subprocess.run([str(out)], cwd=work, check=True)


def signature(module, disassembly):
    info = json.loads(subprocess.check_output(["spirv-cross", module, "--reflect"]))
    # Numeric ids change when instructions are added. Compare actual types,
    # member order/offsets, layouts, stage locations and interpolators.
    def describe(item):
        result = {k: item[k] for k in ("set", "binding", "location", "component", "offset", "block_size",
                                       "array", "array_stride", "matrix_stride", "row_major", "id", "default_value")
                  if k in item}
        kind = item.get("type")
        if kind in info.get("types", {}):
            result["members"] = [describe(m) for m in info["types"][kind]["members"]]
        else:
            result["type"] = kind
        return result

    def ordered(section):
        return sorted((describe(t) for t in info.get(section, [])), key=lambda t: json.dumps(t, sort_keys=True))

    layout = {key: ordered(key) for key in ("inputs", "outputs", "ubos", "ssbos", "textures", "images",
                                            "separate_images", "separate_samplers", "push_constants",
                                            "specialization_constants")}
    locations = dict(re.findall(r"OpDecorate\s+(%\S+)\s+Location\s+(\d+)", disassembly))
    storage = dict(re.findall(r"(%\S+)\s+=\s+OpVariable\s+%\S+\s+(Input|Output)\b", disassembly))
    interpolation = re.findall(r"OpDecorate\s+(%\S+)\s+(Flat|NoPerspective|Centroid|Sample)\b", disassembly)
    layout["interpolation"] = sorted((storage[v], int(locations[v]), mode)
                                      for v, mode in interpolation if v in locations)
    return layout


def compile_one(work, shaders, entry, flags):
    module = work / "mesh.spv"
    subprocess.run(["glslc", "-O", *flags, shaders / entry, "-o", module], check=True)
    subprocess.run(["spirv-val", "--target-env", "vulkan1.0", module], check=True)
    asm = subprocess.check_output(["spirv-dis", module], text=True)
    data = module.read_bytes()
    layout = signature(module, asm)
    metrics = {"sha256": digest(data), "bytes": len(data), "ops": len(re.findall(r"\bOp\w+", asm)),
               "layout_sha256": digest(json.dumps(layout, sort_keys=True).encode())}
    for op in ("OpDot", "OpFDiv", "OpBranchConditional", "OpImageGather", "OpImageFetch",
               "OpImageSampleImplicitLod", "OpImageSampleExplicitLod", "Cross", "Normalize", "Sqrt", "InverseSqrt"):
        metrics[op] = len(re.findall(r"\b" + op + r"\b", asm))
    return data, layout, metrics


def check_pairs(layouts):
    for fragment, fs in layouts.items():
        if not fragment.endswith(".frag"):
            continue
        base = fragment.removesuffix(".frag").removesuffix("_environment")
        for tail in (".vert", "_instanced.vert"):
            vs = layouts[base + tail]
            outputs = {item["location"]: item["type"] for item in vs["outputs"]}
            for item in fs["inputs"]:
                location = item["location"]
                if outputs.get(location) != item["type"]:
                    raise RuntimeError(f"Mismatch on {fragment} input {location} against {base + tail}")
                def modes(stage, storage):
                    return {mode for io, loc, mode in stage["interpolation"] if io == storage and loc == location}
                if modes(fs, "Input") != modes(vs, "Output"):
                    raise RuntimeError(f"Interpolation changed on {fragment} input {location}")


def overlays(args, work, shaders, entries, sources):
    reference = None
    if args.reference_manifest:
        reference = json.loads(args.reference_manifest.read_text(encoding="utf-8-sig"))["shaders"]
    report = {"sources": sources, "compiler": subprocess.check_output(["glslc", "--version"], text=True).strip(),
              "defines": list(DEFINES), "variants": {}}
    if reference is not None:
        # A mesh-only overlay must not silently revert the companion
        # shadowed-box shader of the supplied lighting reference.
        report["reference_box"] = reference["world_box_shadowed.frag.spv"]
    compiled, base = {}, {}
    for mode, flags in MODES.items():
        rows, layouts = {}, {}
        for entry in entries:
            # Compile unique stage/define combinations once, including a real
            # no-define build and an explicit all-zero control.
            indices = (0,) if entry.endswith(".vert") else (1, 2)
            options = tuple(f"-D{DEFINES[i]}={flags[i]}" for i in indices) if flags is not None else ()
            key = entry, options
            if key not in compiled:
                compiled[key] = compile_one(work, shaders, entry, options)
            data, layout, metrics = compiled[key]
            name = entry + ".spv"
            if mode == "default":
                base[entry] = compiled[key]
                if reference is not None and metrics["sha256"] != reference[name]:
                    raise RuntimeError(f"Shipping module differs from reference manifest: {name}")
            old, interface, previous = base[entry]
            if layout != interface:
                raise RuntimeError(f"{mode}: mesh interface changed: {entry}")
            if any(metrics[k] != previous[k] for k in metrics if k.startswith("OpImage")):
                raise RuntimeError(f"{mode}: texture instruction sites changed: {entry}")
            active = flags is not None and (flags[0] if entry.endswith(".vert")
                                            else "textured" in entry and any(flags[1:]))
            if (data != old) != bool(active):
                raise RuntimeError(f"{mode}: unexpected module change or inactive experiment: {entry}")
            layouts[entry], rows[name] = layout, metrics
            target = work / "overlays" / mode / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
        check_pairs(layouts)
        report["variants"][mode] = {"flags": flags, "modules": rows}
        for entry in ("world_mesh_textured_shadowed_instanced.vert", "world_mesh_textured_shadowed_environment.frag"):
            row = rows[entry + ".spv"]
            print(mode, entry, "ops", row["ops"], "dots", row["OpDot"], "roots", row["Sqrt"],
                  "branches", row["OpBranchConditional"], "sha256", row["sha256"])
    for entry in entries:
        hashes = {variant["modules"][entry + ".spv"]["sha256"] for variant in report["variants"].values()}
        expected = 2 if entry.endswith(".vert") else (4 if "textured" in entry else 1)
        if len(hashes) != expected:
            raise RuntimeError(f"{entry}: expected {expected} independent stage configurations, got {len(hashes)}")
    (work / "overlays/manifest.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    # Publish only complete, validated sets into a fresh output directory.
    shutil.copytree(work / "overlays", args.variants_dir)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine-root", type=Path, default=ROOT, help="Checkout providing the unchanged engine files")
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path, help="Existing parent for temporary files")
    parser.add_argument("--variants-dir", type=Path, help="New directory for all Vulkan overlays after CPU checks")
    parser.add_argument("--reference-manifest", type=Path, help="Pin no-define modules to a prior QA shaders dictionary")
    args = parser.parse_args()
    args.engine_root = args.engine_root.resolve()
    if args.reference_manifest and not args.variants_dir:
        parser.error("--reference-manifest requires --variants-dir")
    if args.variants_dir and args.variants_dir.exists():
        parser.error("--variants-dir must be a new directory")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        shaders = work / "shaders"
        entries, sources = stage_sources(args.engine_root, shaders)
        cpu(args, work, shaders)
        if args.variants_dir:
            overlays(args, work, shaders, entries, sources)


if __name__ == "__main__":
    main()
