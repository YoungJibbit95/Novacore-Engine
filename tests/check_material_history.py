"""Exercise the opaque HDR material hint on the CPU using the production GLSL."""

import argparse
from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SHADERS = ROOT / "shaders/vulkan"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    args = parser.parse_args()
    shader = (SHADERS / "world_mesh_frag.glsl").read_text(encoding="utf-8")
    # Inputs are the sampled linear emission and resolved surface coverage.
    # Keep GLSL's single precision in the extracted scalar expressions.
    start = shader.index("float hint = roughness;")
    end = shader.index("out_color = vec4(clamp(mix(fog.rgb", start)
    code = shader[start:end]
    with tempfile.TemporaryDirectory(dir=args.build_dir) as folder:
        work = Path(folder).resolve()
        (work / "mesh_hint.inc").write_text(
            re.sub(r"(?<![\w.])(\d+\.\d+)(?![\w.])", r"\1F", code), encoding="utf-8")
        exe = work / "material_history.exe"
        subprocess.run([args.compiler, "-std=c++23", "-O2", "-Wall", "-Wextra", "-Wpedantic",
                        "-I", ROOT / "engine/include", "-I", ROOT / "engine/src", "-I", SHADERS,
                        "-I", work, ROOT / "tests/fixtures/material_history.cpp", "-o", exe],
                       cwd=work, check=True)
        subprocess.run([exe], cwd=work, check=True)


if __name__ == "__main__":
    main()
