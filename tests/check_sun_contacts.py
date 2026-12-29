"""Exercise directional shadow contact and optionally emit paired fragment overlays."""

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
STAGES = ("world_box_shadowed.frag", "world_mesh_shadowed.frag", "world_mesh_textured_shadowed.frag",
          "world_mesh_textured_shadowed_environment.frag")
LIGHTING = {"world_mesh_frag.glsl", "lighting/diffuse_ambient.glsl", "material_direct_light.glsl"}
MODES = {"default": None, "control": (0, 0), "receiver": (1, 0), "local": (0, 1), "both": (1, 1)}
OPTIONS = ("NOVACORE_SHADOW_RECEIVER_CONTACT", "NOVACORE_SHADOW_LOCAL_PENUMBRA")


def digest(data):
    return hashlib.sha256(data).hexdigest()


def cpu(args, work, *, cascades=False):
    # The GPU sampler is replaced by a texel-addressed gather in the fixture.
    # Preserve GLSL's single precision in the extracted scalar expressions.
    source = (ROOT / VK / "shadow_sampling.glsl").read_text(encoding="utf-8")
    source = source[source.index("vec4 blockerGap("):]
    source = source.replace("out float skyCover", "float& skyCover")
    source = re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?)(?![\w.])", r"\1f", source)
    (work / "shadow.inc").write_text(source, encoding="utf-8")
    frame = (args.engine_root / VK / "material_frame.glsl").read_text(encoding="utf-8")
    first = frame.index("vec3 materialWorldPosition(")
    position = frame[first:frame.index("\n}", first) + 2]
    (work / "position.inc").write_text(position.replace("2.0 *", "2.0f *") + "\n", encoding="utf-8")
    engine = args.engine_root / "engine"
    out = work / "sun_contacts.exe"
    flags = ["-DTEST_CASCADE_SAMPLING=1"] if cascades else []
    subprocess.run([args.compiler, "-std=c++23", "-O2", "-ffp-contract=off", *flags, "-I", work,
                    "-I", engine / "src", "-I", engine / "include",
                    ROOT / "tests/fixtures/sun_contacts.cpp", "-o", out], cwd=work, check=True)
    subprocess.run([out], cwd=work, check=True)


def stage(args, dest):
    sources = {}
    root = args.engine_root / VK
    targets = {p.name for p in root.glob("*.frag") if '#include "shadow_sampling.glsl"' in p.read_text(encoding="utf-8")}
    # Three mesh entry points include the shared world_mesh_frag.glsl body.
    if targets != {"world_box_shadowed.frag"}:
        raise ValueError(f"Check directional receiver entry points: {targets}")
    mesh = {p.name for p in root.glob("world_mesh*.frag")
            if "#define DIRECTIONAL_SHADOW_RECEIVER" in p.read_text(encoding="utf-8")}
    if targets | mesh != set(STAGES):
        raise ValueError("Check shadowed mesh variant coverage")

    def copy(rel):
        key = rel.as_posix()
        if key in sources:
            return
        if rel.is_absolute() or ".." in rel.parts:
            raise ValueError(f"Unexpected shader path {key}")
        source = root / rel
        if key in ("shadow_sampling.glsl", "shadow_data.glsl"):
            source = ROOT / VK / rel
        elif args.lighting_root and key in LIGHTING:
            source = args.lighting_root / VK / rel
        data = source.read_bytes()
        sources[key] = digest(data)
        target = dest / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)
        for child in re.findall(r'^\s*#include\s+"([^"]+)"', data.decode("utf-8"), re.MULTILINE):
            copy(rel.parent / child)

    for name in STAGES:
        copy(Path(name))
    if not (LIGHTING | {"shadow_sampling.glsl", "shadow_data.glsl"}) <= sources.keys():
        raise ValueError("An expected receiver dependency is missing")
    return sources


def interface(module):
    reflection = json.loads(subprocess.check_output(["spirv-cross", module, "--reflect"]))
    types = reflection.get("types", {})

    def shape(item):
        record = {k: item[k] for k in ("set", "binding", "offset", "location", "component", "array",
                                       "array_stride", "block_size", "matrix_stride", "row_major",
                                       "id", "default_value") if k in item}
        kind = item.get("type")
        record["type"] = [shape(m) for m in types[kind]["members"]] if kind in types else kind
        return record

    return {key: sorted((shape(item) for item in reflection.get(key, [])), key=lambda o: json.dumps(o, sort_keys=True))
            for key in ("inputs", "outputs", "ubos", "ssbos", "textures", "images", "separate_images",
                        "separate_samplers", "push_constants", "specialization_constants")}


def compile_stage(work, entry, flags):
    path = work / "receiver.spv"
    subprocess.run(["glslc", "-O", *flags, work / "source" / entry, "-o", path], check=True)
    subprocess.run(["spirv-val", "--target-env", "vulkan1.0", path], check=True)
    asm = subprocess.check_output(["spirv-dis", path], text=True)
    layout = interface(path)
    locations = dict(re.findall(r"OpDecorate\s+(%\S+)\s+Location\s+(\d+)", asm))
    layout["flat"] = sorted(locations[v] for v in re.findall(r"OpDecorate\s+(%\S+)\s+Flat\b", asm) if v in locations)
    block = [u for u in layout["ubos"] if u["set"] == 0 and u["binding"] == 0]
    if (len(block) != 1 or block[0]["block_size"] != 176 or
            [member["offset"] for member in block[0]["type"]] != [0, 64, 80, 96, 112, 128, 144, 160]):
        raise ValueError(f"{entry}: unexpected directional uniform layout")
    maps = sorted(item["binding"] for item in layout["textures"] if item["set"] == 0 and item["type"] == "sampler2D")
    if maps != [1, 2]:
        raise ValueError(f"{entry}: expected both directional shadow maps, got {maps}")
    image_ops = dict(Counter(re.findall(r"\bOpImage\w+\b", asm)))
    if image_ops.get("OpImageGather", 0) < 8:
        raise ValueError(f"{entry}: missing shadow samples")
    binary = path.read_bytes()
    info = {"sha256": digest(binary), "bytes": len(binary), "ops": len(re.findall(r"\bOp\w+", asm)),
            "image_ops": image_ops, "branches": asm.count("OpBranchConditional"),
            "layout": digest(json.dumps(layout, sort_keys=True).encode())}
    return binary, info


def build(args, work):
    sources = stage(args, work / "source")
    pin = json.loads(args.reference_manifest.read_text(encoding="utf-8-sig"))["shaders"]
    lights = {"": ((), pin)}
    if args.lighting_manifest:
        lighting = json.loads(args.lighting_manifest.read_text(encoding="utf-8-sig"))
        for key in LIGHTING:
            if sources[key] != lighting["sources"][key]:
                raise ValueError(f"Lighting source drift: {key}")
        for preset in ("direct", "rough", "both"):
            row = lighting["variants"][preset]
            flags = tuple(f"-D{key}={value}" for key, value in zip(lighting["defines"][1:], row["flags"][1:]))
            expected = dict(pin)
            expected.update({name: data["sha256"] for name, data in row["modules"].items()})
            lights[preset] = flags, expected

    report = {"compiler": subprocess.check_output(["glslc", "--version"], text=True).strip(),
              "sources": sources, "options": OPTIONS, "variants": {}}
    cache = {}
    for preset, (options, expected) in lights.items():
        ref = {}
        for name, pair in MODES.items():
            label = f"lighting_{preset}/{name}" if preset else name
            target = work / "variants" / label
            target.mkdir(parents=True)
            rows = {}
            for entry in STAGES:
                key = entry + ".spv"
                flags = options if "textured" in entry else ()
                if pair is not None:
                    flags += tuple(f"-D{flag}={value}" for flag, value in zip(OPTIONS, pair))
                if (entry, flags) not in cache:
                    cache[entry, flags] = compile_stage(work, entry, flags)
                binary, metrics = cache[entry, flags]
                if name == "default":
                    if metrics["sha256"] != expected[key]:
                        raise ValueError(f"{label}: no-define reference differs for {key}")
                    ref[key] = metrics
                for field in ("layout", "image_ops"):
                    if metrics[field] != ref[key][field]:
                        raise ValueError(f"{entry} {label}: {field} changed")
                if (metrics["sha256"] == ref[key]["sha256"]) != (name in ("default", "control")):
                    raise ValueError(f"{entry} {label}: inactive experiment or reference drift")
                (target / key).write_bytes(binary)
                rows[key] = metrics
            report["variants"][label] = {"flags": pair, "lighting": preset, "modules": rows}
            heavy = rows[STAGES[-1] + ".spv"]
            print(label, "ops", heavy["ops"], "branches", heavy["branches"], "gathers",
                  heavy["image_ops"]["OpImageGather"], "sha256", heavy["sha256"])
        for entry in STAGES:
            keys = [f"lighting_{preset}/{name}" if preset else name for name in MODES]
            if len({report["variants"][key]["modules"][entry + ".spv"]["sha256"] for key in keys}) != 4:
                raise ValueError(f"{entry}: receiver and local filter must be independently selectable")
    (work / "variants/manifest.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    shutil.copytree(work / "variants", args.variants_dir)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine-root", type=Path, default=ROOT)
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--variants-dir", type=Path, help="New directory for validated shader overlays")
    parser.add_argument("--reference-manifest", type=Path, help="QA manifest with the unmodified shader hashes")
    parser.add_argument("--lighting-root", type=Path, help="Optional companion source root for world mesh lighting")
    parser.add_argument("--lighting-manifest", type=Path, help="Optional companion check_world_lighting.py manifest")
    args = parser.parse_args()
    args.engine_root = args.engine_root.resolve()
    if bool(args.variants_dir) != bool(args.reference_manifest):
        parser.error("Use --variants-dir and --reference-manifest together")
    if args.variants_dir and args.variants_dir.exists():
        parser.error("Use a new --variants-dir")
    if (args.lighting_root or args.lighting_manifest) and not args.variants_dir:
        parser.error("Companion shaders require --variants-dir")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as folder:
        work = Path(folder).resolve()
        cpu(args, work)
        if args.variants_dir:
            build(args, work)


if __name__ == "__main__":
    main()
