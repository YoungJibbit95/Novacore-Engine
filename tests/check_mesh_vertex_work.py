"""CPU mesh shader contracts and optional matched Vulkan A/B overlays. No graphics device."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from check_mesh_light_reuse import compile_one, verify_pairs


ROOT = Path(__file__).resolve().parents[1]
VK = Path("shaders/vulkan")
FLAGS = ("NOVACORE_MESH_UPRIGHT_NORMAL", "NOVACORE_MESH_FRAGMENT_UNIT_LIGHT",
         "NOVACORE_DIRECTIONAL_AFFINE", "NOVACORE_MESH_FRAME_CHECKS")
MODES = {
    "control": (0, 0, 0, 0),
    "upright": (1, 0, 0, 0),
    "directions": (0, 1, 0, 0),
    "vertex": (1, 1, 0, 0),
    "shadow": (0, 0, 1, 0),
    "materials": (0, 0, 0, 1),
    "conservative": (1, 0, 1, 1),
    "all": (1, 1, 1, 1),
}


def require(condition, label):
    if not condition:
        raise ValueError(label)


def cpu(work, compiler):
    # Extract the actual shader code. Only adapt GLSL syntax and storage
    # qualifiers; use the engine's own TRS, packed lighting and sun camera.
    shaders = ROOT / VK
    vert = (shaders / "world_mesh_vert.glsl").read_text(encoding="utf-8")
    frag = (shaders / "world_mesh_frag.glsl").read_text(encoding="utf-8")
    direct = (shaders / "material_direct_light.glsl").read_text(encoding="utf-8")
    material = (shaders / "material_textures.glsl").read_text(encoding="utf-8")

    def between(s, start, end):
        a = s.index(start)
        return s[a:s.index(end, a)]

    def emit(name, code):
        code = re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?|\d+[Ee][+-]?\d+)(?![\w.])", r"\1f", code)
        (work / name).write_text(code, encoding="utf-8")

    for name in ("v_light_direction_ambient", "v_fill_direction_intensity"):
        require(f"normalize({name}.xyz)" in frag and frag.count(name+".xyz") == 1,
                f"Every consumer of {name} must normalize the interpolated direction")
        require(vert.count(name+" = vec4(unpackDirection(MESH_FIELD(") == 1, "per-instance light")

    transforms = between(vert, "vec3 unpackDirection(", "void main()")
    normal = between(vert, "vec3 scaled_normal =", "    v_uv = in_texcoord;")
    normal = normal.replace("MESH_FIELD(inverse_scale)", "inverse_scale").replace(
        "MESH_FIELD(normal_rotation)", "normal_rotation").replace("v_normal =", "return")
    safe = between(direct, "vec3 materialSafeDirection(", "\n}") + "\n}\n"
    maps = material[material.index("#ifndef NOVACORE_GGX_FOOTPRINT"):].replace(
        "out float mapVariance", "float& mapVariance")
    emit("mesh_work.inc", transforms +
         "vec3 transform(vec3 in_normal, vec3 inverse_scale, vec4 normal_rotation) {\n" +
         normal + "}\n" + safe + maps)
    emit("mesh_work_brdf.inc", direct)

    for name, argument in (("shadow_mesh", "pc.light_world"), ("shadow_mesh_instanced", "instance_light_from_local")):
        text = (shaders / (name + ".vert")).read_text(encoding="utf-8")
        body = between(text, "void main() {", "\n}")
        body = body.replace(argument, "matrix").replace("gl_Position =", "return")
        emit(name + ".inc", body.replace("void main()", f"vec4 {name}(const Mat4& matrix, vec3 in_position)") + "\n}\n")

    binary = work / "mesh_vertex_work.exe"
    subprocess.run([compiler, "-std=c++23", "-O2", "-ffp-contract=off", "-I", work,
                    "-I", ROOT / "engine/src", "-I", ROOT / "engine/include", "-I", shaders,
                    ROOT / "tests/fixtures/mesh_vertex_work.cpp", "-o", binary], cwd=work, check=True)
    subprocess.run([binary], cwd=work, check=True)


def validate_stage(name, base, test, flags, asm, control):
    require(base["images"] == test["images"], f"texture instructions changed: {name}")
    require(base["layout"] == test["layout"], f"shader interface changed: {name}")
    if name.startswith("shadow_mesh"):
        width = 3 if flags[2] else 4
        require(re.findall(r"OpMatrixTimesVector %v(\d)float", asm) == [str(width)], name + " projection")
    elif name.endswith(".vert"):
        require(test["normalizations"] == 3 - flags[1]*2, name + " normalizations")
        require(asm.count(" Cross ") == 2, name + " tilted fallback")
        require("OpMatrixTimesVector %v4float" in asm, name + " perspective")
        require(test["branches"] <= base["branches"] + flags[0], name + " extra branches")
    elif "textured" in name:
        for op in ("OpDPdx", "OpDPdy", "OpIsInf", "OpIsNan"):
            require(asm.count(op) == control.count(op), name + " " + op)
        if flags[3]:
            require(test["branches"] < base["branches"] and test["ops"] < base["ops"], name + " finite guards")
    else:
        require(base["sha256"] == test["sha256"], name + " unrelated fragment changed")


def overlays(args, work):
    shaders = ROOT / VK
    stages = sorted(p.name for p in shaders.glob("world_mesh*") if p.suffix in (".vert", ".frag"))
    require(len(stages) == 14, "check world mesh stage coverage")
    stages += ["shadow_mesh.vert", "shadow_mesh_instanced.vert"]
    pin = json.loads(args.reference_manifest.read_text(encoding="utf-8-sig"))["shaders"] if args.reference_manifest else {}
    output = work / "sets"
    docs = {key: {"flags": flags, "modules": {}} for key, flags in MODES.items()}
    layouts = {}
    for entry in stages:
        name = entry + ".spv"
        axes = (2,) if entry.startswith("shadow_mesh") else (0, 1) if entry.endswith(".vert") else (3,)
        cache = {}
        for mode, flags in MODES.items():
            key = tuple(flags[i] for i in axes)
            if key not in cache:
                opts = [f"-D{FLAGS[i]}={flags[i]}" for i in axes]
                path = work / name
                row, layout, binary = compile_one(shaders / entry, path, opts)
                asm = subprocess.check_output(["spirv-dis", path], text=True)
                if mode == "control":
                    if args.reference_manifest:
                        require(pin[name] == row["sha256"], name + " differs from pinned control")
                    if args.control_root:
                        reference = work / ("reference-" + name)
                        subprocess.run(["glslc", "-O", args.control_root / VK / entry,
                                        "-o", reference], check=True)
                        require(reference.read_bytes() == binary, name + " does not restore original binary")
                    base, control = row, asm
                    if not entry.startswith("shadow_mesh"):
                        layouts[entry] = layout
                validate_stage(entry, base, row, flags, asm, control)
                cache[key] = (row, binary)
            row, binary = cache[key]
            folder = output / mode
            folder.mkdir(exist_ok=True, parents=True)
            (folder / name).write_bytes(binary)
            docs[mode]["modules"][name] = row
        default = work / ("default-" + name)
        subprocess.run(["glslc", "-O", shaders / entry, "-o", default], check=True)
        require(hashlib.sha256(default.read_bytes()).hexdigest() == docs["control"]["modules"][name]["sha256"],
                name + " default flags")
        print(name, *(f"{k} {base[k]}->{row[k]}" for k in ("ops", "branches", "normalizations")), flush=True)

    verify_pairs(layouts)
    report = {"compiler": subprocess.check_output(["glslc", "--version"], text=True).strip(),
              "defines": FLAGS, "variants": docs}
    (output / "manifest.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    shutil.copytree(output, args.variants_dir)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--control-root", type=Path, help="Compare disabled builds with the previous shader tree")
    parser.add_argument("--reference-manifest", type=Path, help="Pin the disabled builds to a shaders dictionary")
    parser.add_argument("--variants-dir", type=Path)
    parser.add_argument("--spirv-only", action="store_true")
    args = parser.parse_args()
    if args.variants_dir and args.variants_dir.exists():
        parser.error("Use a fresh variants directory")
    if (args.spirv_only or args.reference_manifest or args.control_root) and not args.variants_dir:
        parser.error("Use --variants-dir for binary checks")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        if not args.spirv_only:
            cpu(work, args.compiler)
        if args.variants_dir:
            overlays(args, work)


if __name__ == "__main__":
    main()
