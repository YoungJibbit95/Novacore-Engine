"""Run the GTAO kernel and textured sun gate on a CPU using Clang vector types."""

import argparse
from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SHADERS = ROOT / "shaders/vulkan"


def kernel():
    source = (SHADERS / "postprocessing/occlusion/gtao.frag").read_text(encoding="utf-8")
    # Supply the fragment interface and texture operations in the CPU fixture.
    # The array initializer is the only GLSL-specific syntax in the body.
    body = source[source.index("const float radius"):]
    body = re.sub(r"float\[3\]\(([^)]+)\)", r"{\1}", body)
    return body.replace("void main()", "void shade()")


def sun_gate():
    source = (SHADERS / "world_mesh_frag.glsl").read_text(encoding="utf-8")
    start = source.index("vec3 lit = vec3(0.0);", source.index("vec3 view = materialSafeDirection"))
    end = source.index("lit += materialDirectLight(normal, view, fillDir", start)
    return source[start:end]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path, help="Parent for temporary compiler files")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        (work / "gtao_kernel.inc").write_text(kernel(), encoding="utf-8")
        (work / "sun_gate.inc").write_text(sun_gate(), encoding="utf-8")
        binary = work / "gtao_test.exe"
        subprocess.run([args.compiler, "-std=c++17", "-O1", "-I", str(work), "-I", str(SHADERS),
                        str(ROOT / "tests/fixtures/gtao_reference.cpp"), "-o", str(binary)],
                       cwd=work, check=True)
        subprocess.run([str(binary)], cwd=work, check=True)


if __name__ == "__main__":
    main()
