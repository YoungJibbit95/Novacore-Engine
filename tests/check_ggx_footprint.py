"""Exercise the production material expressions and optionally emit Vulkan A/B overlays."""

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
VK = ROOT / "shaders/vulkan"
FLAG = "NOVACORE_GGX_FOOTPRINT"


def cpu(work, compiler):
    def extract(src, start, dst):
        text = (VK / src).read_text(encoding="utf-8")
        text = text[text.index(start):].replace("out float mapVariance", "float& mapVariance")
        text = re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?|\d+[Ee][+-]?\d+)(?![\w.])", r"\1f", text)
        (work / dst).write_text(text, encoding="utf-8")

    extract("material_textures.glsl", f"#ifndef {FLAG}", "normal.inc")
    extract("material_direct_light.glsl", "vec3 materialSafeDirection(", "direct.inc")
    extract("material_environment.glsl", "vec4 environmentReflectance(", "sky.inc")
    exe = work / "ggx_footprint.exe"
    subprocess.run([compiler, "-std=c++23", "-O2", "-ffp-contract=off", "-I", work, "-I", VK,
                    ROOT / "tests/fixtures/ggx_footprint.cpp", "-o", exe], cwd=work, check=True)
    subprocess.run([exe], cwd=work, check=True)


def signature(path, asm):
    data = json.loads(subprocess.check_output(["spirv-cross", path, "--reflect"]))
    types = data.get("types", {})

    def shape(record):
        fields = {k: v for k, v in record.items() if k not in ("name", "type")}
        kind = record.get("type")
        fields["type"] = [shape(m) for m in types[kind]["members"]] if kind in types else kind
        return fields

    result = {k: sorted((shape(item) for item in data.get(k, [])), key=str)
              for k in ("inputs", "outputs", "ubos", "ssbos", "textures", "images", "push_constants")}
    locations = dict(re.findall(r"OpDecorate\s+(%\S+)\s+Location\s+(\d+)", asm))
    result["flat"] = sorted(locations[k] for k in re.findall(r"OpDecorate\s+(%\S+)\s+Flat\b", asm) if k in locations)
    result["caps"] = sorted(re.findall(r"OpCapability (\w+)", asm))
    result["spec"] = sorted(re.findall(r"OpDecorate %\S+ SpecId (\d+)", asm))
    return hashlib.sha256(json.dumps(result, sort_keys=True).encode()).hexdigest()


def compile_one(entry, options, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(["glslc", "-O", *options, entry, "-o", path], check=True)
    subprocess.run(["spirv-val", "--target-env", "vulkan1.0", path], check=True)
    asm = subprocess.check_output(["spirv-dis", path], text=True)
    count = Counter(re.findall(r"\bOp\w+", asm))
    return dict(sha256=hashlib.sha256(path.read_bytes()).hexdigest(), ops=sum(count.values()),
                layout=signature(path, asm), images={k: v for k, v in count.items() if k.startswith("OpImage")},
                dx=count["OpDPdx"], dy=count["OpDPdy"], branches=count["OpBranchConditional"])


def overlays(work, dest, reference):
    pin = json.loads(reference.read_text(encoding="utf-8-sig"))["shaders"] if reference else None
    directory = work / "variants"
    report = {"compiler": subprocess.check_output(["glslc", "--version"], text=True).strip(),
              "defines": [FLAG], "variants": {}}
    stages = sorted(VK.glob("world_mesh*.frag"))
    if len(stages) != 6 or sum("textured" in s.name for s in stages) != 4:
        raise ValueError("Check coverage of the world mesh stages")
    for mode, value in (("control", 0), ("filtered", 1), ("default", None)):
        options = [f"-D{FLAG}={value}"] if value is not None else []
        rows = {}
        for stage in stages:
            name = stage.name + ".spv"
            row = compile_one(stage, options, directory / mode / name)
            rows[name] = row
            if mode == "control":
                if pin and pin[name] != row["sha256"]:
                    raise ValueError(f"{name}: control drift")
                continue
            base = report["variants"]["control"]["modules"][name]
            mapped = "textured" in name
            if (row["sha256"] != base["sha256"]) != mapped:
                raise ValueError(f"{name}: wrong stage affected")
            if any(row[k] != base[k] for k in ("layout", "images", "branches")):
                raise ValueError(f"{name}: layout, sample sites or branch count changed")
            if any(row[k] != base[k] + int(mapped) for k in ("dx", "dy")):
                raise ValueError(f"{name}: derivative budget changed")
            if row["ops"] > base["ops"] + 30:
                raise ValueError(f"{name}: footprint exceeds static budget")
            if mode == "default":
                if row != report["variants"]["filtered"]["modules"][name]:
                    raise ValueError(f"{name}: default is not the filtered response")
                print(name, "ops", base["ops"], "->", row["ops"], "images", row["images"])
        report["variants"][mode] = {"flags": [value] if value is not None else None, "modules": rows}
    (directory / "manifest.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    shutil.copytree(directory, dest)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--variants-dir", type=Path)
    parser.add_argument("--reference-manifest", type=Path)
    args = parser.parse_args()
    if args.reference_manifest and not args.variants_dir:
        parser.error("--reference-manifest needs --variants-dir")
    if args.variants_dir and args.variants_dir.exists():
        parser.error("Use a new --variants-dir")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        cpu(work, args.compiler)
        if args.variants_dir:
            overlays(work, args.variants_dir, args.reference_manifest)


if __name__ == "__main__":
    main()
