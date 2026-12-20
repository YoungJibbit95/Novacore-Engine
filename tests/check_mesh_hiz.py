"""Replay both production Hi-Z queries on the CPU and optionally build isolated Vulkan overlays."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SHADERS = ROOT / "shaders/vulkan"
MESH = Path("engine/src/render/vulkan/passes/mesh")
SWITCH = "NOVACORE_MESH_HIZ_REFINE"
MODULE = "mesh_cull.comp"


def run_cpu(args, work):
    source = (SHADERS / "mesh_hiz.glsl").read_text(encoding="utf-8")
    # Replace just the std430 block with the fixture's checked packet reader.
    # Match GLSL float literals, including the depth bias, in C++ arithmetic.
    body = source[source.index("};", source.index("buffer MeshHiZDepth")) + 2:]
    body = re.sub(r"\b(\d+\.\d+)\b", r"\1f", body)
    (work / "mesh_hiz_query.inc").write_text(body, encoding="utf-8")
    program = work / "mesh_hiz_query.exe"
    # The second mesh include directory also resolves sibling private headers
    # when the candidate consists only of the touched source files.
    subprocess.run([args.compiler, "-std=c++23", "-O1", "-ffp-contract=off",
                    "-I", work, "-I", ROOT / MESH, "-I", args.engine_root / MESH,
                    "-I", args.engine_root / "engine/include", "-I", args.engine_root / "engine/src/render",
                    ROOT / "tests/fixtures/mesh_hiz_refinement.cpp", ROOT / MESH / "MeshHiZ.cpp",
                    "-o", program], check=True, cwd=work)
    subprocess.run([program], check=True, cwd=work)


def layout(module):
    info = json.loads(subprocess.check_output(["spirv-cross", module, "--reflect"]))
    entry, = info["entryPoints"]
    if (entry["name"], entry["mode"], entry["workgroup_size"]) != ("main", "comp", [64, 1, 1]):
        raise RuntimeError(f"Unexpected compute entry point in {module}")

    def members(type_id):
        if type_id not in info["types"]:
            return type_id
        return tuple((m["offset"], members(m["type"]), tuple(m.get("array", [])),
                      m.get("array_stride"), m.get("matrix_stride"), m.get("row_major", False))
                     for m in info["types"][type_id]["members"])

    push, = info["push_constants"]
    bindings = {(b["set"], b["binding"]): members(b["type"]) for b in info["ssbos"]}
    if len(info["ssbos"]) != 4 or bindings.keys() != {(0, i) for i in range(4)}:
        raise RuntimeError(f"Unexpected storage bindings in {module}")
    if members(push["type"]) != ((0, "uint", (), None, None, False),):
        raise RuntimeError(f"Unexpected push constants in {module}")
    if bindings[0, 3] != ((0, "uvec4", (), None, None, False), (16, "float", (0,), 4, None, False)):
        raise RuntimeError(f"Unexpected Hi-Z header or depth layout in {module}")
    return bindings


def build_variants(args, work):
    binaries = {}
    layouts = {}
    for name, folder, flags in (
        ("original", args.reference_dir, []),
        ("default", SHADERS, []),
        ("control", SHADERS, [f"-D{SWITCH}=0"]),
        ("refined", SHADERS, [f"-D{SWITCH}=1"]),
    ):
        module = work / f"{name}.spv"
        subprocess.run(["glslc", "-O", *flags, folder / MODULE, "-o", module], check=True, cwd=work)
        subprocess.run(["spirv-val", "--target-env", "vulkan1.0", module], check=True, cwd=work)
        layouts[name] = layout(module)
        binaries[name] = module.read_bytes()
        print(name, "sha256", hashlib.sha256(binaries[name]).hexdigest(), "bytes", len(binaries[name]))
    if not binaries["original"] == binaries["default"] == binaries["control"]:
        raise RuntimeError("The shipping module differs from the original or explicit control")
    if binaries["refined"] == binaries["control"]:
        raise RuntimeError("Missing refinement in the trial module")
    if any(value != layouts["original"] for value in layouts.values()):
        raise RuntimeError("The mesh culling descriptor layout changed")
    # Do not replace an installed shader or leave a stale A/B pair on failure.
    args.variants_dir.mkdir(parents=True, exist_ok=False)
    for name in ("control", "refined"):
        destination = args.variants_dir / name / (MODULE + ".spv")
        destination.parent.mkdir()
        destination.write_bytes(binaries[name])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--engine-root", type=Path, default=ROOT, help="Checkout supplying unchanged headers")
    parser.add_argument("--build-dir", type=Path, help="Existing parent for temporary compiler files")
    parser.add_argument("--reference-dir", type=Path, help="Original directory containing both unmodified shaders")
    parser.add_argument("--variants-dir", type=Path, help="New directory for validated control and refined modules")
    args = parser.parse_args()
    if bool(args.variants_dir) != bool(args.reference_dir):
        parser.error("--variants-dir and --reference-dir must be used together")
    args.engine_root = args.engine_root.resolve()
    if args.reference_dir:
        args.reference_dir = args.reference_dir.resolve()
        if args.reference_dir == SHADERS or not (args.reference_dir / "mesh_hiz.glsl").is_file():
            parser.error("--reference-dir must supply an independent original shader pair")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        run_cpu(args, work)
        if args.variants_dir:
            build_variants(args, work)


if __name__ == "__main__":
    main()
