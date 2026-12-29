"""Run world-history fixtures and optionally produce four isolated compute overlays."""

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
HISTORY = Path("shaders/vulkan/postprocessing/history")
ENTRY = "world_history.comp"
FLAGS = ("NOVACORE_HISTORY_LAYER_SUPPORT", "NOVACORE_HISTORY_LIGHT_BOUNDS")
MODES = {"default": None, "control": (0, 0), "layer": (1, 0), "light": (0, 1), "both": (1, 1)}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def stage(engine, work):
    hashes = {}
    for filename in (ENTRY, "reprojection.glsl", "reflections.glsl", "indirect.glsl"):
        origin = ROOT if filename in (ENTRY, "reprojection.glsl") else engine
        data = (origin / HISTORY / filename).read_bytes()
        (work / filename).write_bytes(data)
        hashes[filename] = digest(data)
    return hashes


def cpu(args, work):
    shader = (work / ENTRY).read_text(encoding="utf-8")
    helpers = shader[shader.index("float viewDepth("):shader.index("vec2 sceneUv(")]
    body = shader[shader.index("ivec2 extent = textureSize("):]
    resolve = (work / "reprojection.glsl").read_text(encoding="utf-8")
    # Keep GLSL precision and array syntax compatible with Clang's vector types.
    resolve, count = re.subn(r"ivec2\[4\]\(([^\n]+)\);", r"{\1};", resolve)
    if count != 2:
        raise ValueError("Check both cross neighborhoods before updating the CPU fixture")
    source = helpers + resolve + "\nvoid shade(ivec2 pixel) {\n" + body
    source = re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?)(?![\w.])", r"\1f", source)
    (work / "resolve.inc").write_text(source, encoding="utf-8")
    cases = json.loads((ROOT / "tests/fixtures/history_cases.json").read_text(encoding="utf-8"))
    rows = []
    for name, z, fx, fy, mask, *values in cases["cases"]:
        if len(values) != 5 or not 0 <= mask <= 15:
            raise ValueError(name)
        fields = [json.dumps(name), *(str(float(x)) + "f" for x in (z, fx, fy)), str(mask)]
        rows.append("{" + ", ".join(fields + [str(float(x)) + "f" for x in values]) + "},")
    (work / "cases.inc").write_text("\n".join(rows) + "\n", encoding="utf-8")
    exe = work / "history_support.exe"
    engine = args.engine_root / "engine"
    subprocess.run([args.compiler, "-O2", "-ffp-contract=off", "-std=c++23", "-I", work,
                    "-I", engine / "src", "-I", engine / "include",
                    ROOT / "tests/fixtures/history_support.cpp", "-o", exe], cwd=work, check=True)
    subprocess.run([exe], cwd=work, check=True)


def signature(path):
    info = json.loads(subprocess.check_output(["spirv-cross", path, "--reflect"]))
    entries = [(p["name"], p["mode"], p["workgroup_size"]) for p in info["entryPoints"]]
    if entries != [("main", "comp", [8, 8, 1])]:
        raise ValueError(f"Unexpected workgroups {entries}")
    slots = sorted((s["set"], s["binding"], s["type"], s.get("format"), s.get("writeonly"))
                   for group in ("textures", "images", "ssbos", "ubos") for s in info.get(group, []))
    if [v[:2] for v in slots] != [(0, i) for i in range(4)] or slots[3][3] != "rgba16f":
        raise ValueError(f"Unexpected world-history resources {slots}")
    block, = info["push_constants"]
    members = info["types"][block["type"]]["members"]
    layout = [(v["type"], v["offset"], v.get("matrix_stride"), v.get("row_major")) for v in members]
    if [v[:2] for v in layout] != [("mat4", 0), ("vec4", 64), ("vec4", 80), ("vec4", 96)]:
        raise ValueError(f"Unexpected 112-byte push block {layout}")
    return {"entries": entries, "slots": slots, "push": layout}


def overlays(args, work, hashes):
    pin = json.loads(args.reference_manifest.read_text(encoding="utf-8-sig"))["shaders"][ENTRY + ".spv"]
    report = {"compiler": subprocess.check_output(["glslc", "--version"], text=True).strip(),
              "sources": hashes, "defines": FLAGS, "variants": {}}
    for mode, flags in MODES.items():
        path = work / "variants" / mode / (ENTRY + ".spv")
        path.parent.mkdir(parents=True)
        options = [f"-D{key}={value}" for key, value in zip(FLAGS, flags)] if flags else []
        subprocess.run(["glslc", "-O", *options, work / ENTRY, "-o", path], check=True)
        subprocess.run(["spirv-val", "--target-env", "vulkan1.0", path], check=True)
        binary = path.read_bytes()
        asm = subprocess.check_output(["spirv-dis", path], text=True)
        ops = Counter(re.findall(r"\bOp\w+", asm))
        images = {k: v for k, v in ops.items() if k.startswith("OpImage")}
        row = dict(flags=flags, bytes=len(binary), sha256=digest(binary), ops=sum(ops.values()),
                   branches=ops["OpBranchConditional"], images=images, layout=signature(path))
        if mode == "default":
            baseline = row
        if row["layout"] != baseline["layout"] or row["images"] != baseline["images"]:
            raise ValueError(f"{mode}: interface or static image operations changed")
        if (row["sha256"] == pin) != (mode in ("default", "control")):
            raise ValueError(f"{mode}: reference drift or inactive experiment")
        report["variants"][mode] = row
        print(mode, row["sha256"], row["ops"], row["branches"], images)
    if len({v["sha256"] for v in report["variants"].values()}) != 4:
        raise ValueError("Expected independent layer support and light bounds")
    (work / "variants/manifest.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    shutil.copytree(work / "variants", args.variants_dir)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine-root", type=Path, default=ROOT)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--variants-dir", type=Path)
    parser.add_argument("--reference-manifest", type=Path)
    args = parser.parse_args()
    args.engine_root = args.engine_root.resolve()
    if bool(args.variants_dir) != bool(args.reference_manifest):
        parser.error("Use --variants-dir together with a QA --reference-manifest")
    if args.variants_dir and args.variants_dir.exists():
        parser.error("Choose a fresh variants directory")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as folder:
        work = Path(folder).resolve()
        source_hashes = stage(args.engine_root, work)
        cpu(args, work)
        if args.variants_dir:
            overlays(args, work, source_hashes)


if __name__ == "__main__":
    main()
