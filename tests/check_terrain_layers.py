"""Replay the world-space ground shader on CPU using Clang vector swizzles."""

import argparse
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
VK = ROOT / "shaders/vulkan"


def extract(target):
    files = ("material_filter", "materials/weather_response", "materials/outdoor", "materials/terrain_layers")
    code = "\n".join((VK / (name + ".glsl")).read_text(encoding="utf-8") for name in files)
    code = re.sub(r"(?<![\w.])(\d+\.\d+)(?![\w.])", r"\1F", code)
    code = re.sub(r"inout (float|vec3) ", r"\1& ", code)
    (target / "ground.inc").write_text(code, encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=args.build_dir) as tmp:
        work = Path(tmp).resolve()
        extract(work)
        exe = work / "terrain.exe"
        subprocess.run([args.compiler, "-std=c++23", "-O2", "-Wall", "-Wextra", "-I", work,
                        ROOT / "tests/fixtures/terrain_layers.cpp", "-o", exe], cwd=work, check=True)
        subprocess.run([exe], cwd=work, check=True)
