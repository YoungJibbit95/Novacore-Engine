"""Compare both GTAO variants on projected CPU fixtures. Optionally emit Vulkan A/B overlays."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SHADER = ROOT / "shaders/vulkan/postprocessing/occlusion/gtao.frag"
SWITCH = "NOVACORE_GTAO_EDGE_CONTACTS"


def kernel(path):
    source = path.read_text(encoding="utf-8")
    # As in check_gtao.py, the fixture supplies the fragment interface.
    body = source[source.index("const float radius"):]
    body = re.sub(r"float\[3\]\(([^)]+)\)", r"{\1}", body)
    return body.replace("void main()", "void shade()")


def run_cpu(args, work):
    fixture = args.engine_root / "tests/fixtures/gtao_reference.cpp"
    original = fixture.read_text(encoding="utf-8")
    # Reuse the existing projection, contact, jitter, corner and arc tests
    # unchanged. The unrelated material/sun fixture begins at this include.
    geometry = original[:original.index('#include "material_filter.glsl"')]
    (work / "gtao_regression.inc").write_text(geometry + "} // namespace\n", encoding="utf-8")
    (work / "gtao_kernel.inc").write_text(kernel(SHADER), encoding="utf-8")
    flags = []
    if args.reference:
        (work / "gtao_original.inc").write_text(kernel(args.reference), encoding="utf-8")
        flags.append("-DGTAO_HAS_REFERENCE=1")
    binary = work / "gtao_edges.exe"
    subprocess.run([args.compiler, "-std=c++17", "-O1", *flags, "-I", str(work),
                    str(ROOT / "tests/fixtures/gtao_edges.cpp"), "-o", str(binary)], cwd=work, check=True)
    subprocess.run([str(binary)], cwd=work, check=True)


def interface(module):
    info = json.loads(subprocess.check_output(["spirv-cross", module, "--reflect"]))
    push, = info["push_constants"]
    members = info["types"][push["type"]]["members"]
    return {
        "inputs": sorted((v["location"], v["type"]) for v in info["inputs"]),
        "outputs": sorted((v["location"], v["type"]) for v in info["outputs"]),
        "textures": sorted((v["set"], v["binding"], v["type"]) for v in info["textures"]),
        "push": [(v["offset"], v["type"]) for v in members],
    }


def build_variants(args, work):
    expected = {"inputs": [(0, "vec2")], "outputs": [(0, "vec4")], "textures": [(0, 0, "sampler2D")],
                "push": [(0, "vec2"), (8, "float"), (12, "float"), (16, "float"), (20, "float")]}
    variants = [("default", SHADER, []), ("control", SHADER, [f"-D{SWITCH}=0"]), ("edges", SHADER, [f"-D{SWITCH}=1"])]
    if args.reference:
        variants.append(("original", args.reference, []))
    binaries = {}
    for name, source, flags in variants:
        module = work / (name + ".spv")
        subprocess.run(["glslc", "-O", *flags, source, "-o", module], check=True)
        subprocess.run(["spirv-val", "--target-env", "vulkan1.0", module], check=True)
        layout = interface(module)
        if layout != expected:
            raise RuntimeError(f"{name}: GTAO interface changed: {layout!r}")
        assembly = subprocess.check_output(["spirv-dis", module], text=True)
        binaries[name] = module.read_bytes()
        operations = len(re.findall(r"\bOp\w+", assembly))
        print(name, "sha256", hashlib.sha256(binaries[name]).hexdigest(), "static ops", operations,
              "gather sites", assembly.count("OpImageGather"), "fetch sites", assembly.count("OpImageFetch"))
    if binaries['default'] != binaries['control']:
        raise RuntimeError('Shipping GTAO default differs from the control module')
    if binaries["control"] == binaries["edges"]:
        raise RuntimeError("The A/B switch produced identical modules")
    if args.reference:
        print("control byte-identical to reference:", binaries["original"] == binaries["control"])
    for name, contents in binaries.items():
        target = args.variants_dir / name / "gtao.frag.spv"
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(contents)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine-root", type=Path, default=ROOT, help="Checkout containing gtao_reference.cpp")
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path, help="Parent for temporary compiler files")
    parser.add_argument("--reference", type=Path, help="Also compare the unchanged gtao.frag against control")
    parser.add_argument("--variants-dir", type=Path, help="Emit isolated SPIR-V overlays after the CPU checks")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        run_cpu(args, work)
        if args.variants_dir:
            build_variants(args, work)


if __name__ == "__main__":
    main()
