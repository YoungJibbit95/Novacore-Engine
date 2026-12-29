"""Replay production HDR GLSL on CPU with deterministic linear-clamp sampling."""
from pathlib import Path
import argparse
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
HDR = ROOT / "shaders/vulkan/postprocessing/hdr"


def extract(work):
    def section(name, start, end=None):
        code = (HDR / name).read_text(encoding="utf-8")
        i = code.index(start)
        code = code[i:code.index(end, i) if end else None]
        return re.sub(r"(?<![\w.])(\d+\.\d+)(?![\w.])", r"\1F", code)

    code = section("photometry.glsl", "vec3 extractedLight")
    code += "\nnamespace down {\n" + section("hdr_reduce.frag", "vec4 reduceSample") + "\n}\n"
    code += "namespace meter {\n" + section("hdr_exposure.frag", "void main") + "\n}\n"
    code += section("hdr_resolve.frag", "vec3 broadBloom", "#endif")
    code += section("hdr_resolve.frag", "vec3 upscaleWorld")
    (work / "stages.inc").write_text(code, encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        extract(work)
        binary = work / "hdr.exe"
        subprocess.run([args.compiler, "-std=c++23", "-O2", "-I", work, "-I", ROOT,
                        ROOT / "tests/fixtures/adaptive_hdr.cpp", "-o", binary], cwd=work, check=True)
        subprocess.run([binary], check=True)
