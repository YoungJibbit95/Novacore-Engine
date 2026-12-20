"""Exercise production environment lighting, shadow filtering and fog on one CPU."""

import argparse
from pathlib import Path
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SHADERS = ROOT / "shaders/vulkan"


def extract(work, name, shader, start, end=None):
    source = (SHADERS / shader).read_text(encoding="utf-8")
    first = source.index(start)
    last = source.index(end, first) if end else len(source)
    (work / name).write_text(source[first:last], encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path, help="Parent for temporary compiler files")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        # Substitute the GPU's texture operations and run the actual fragment expressions.
        extract(work, "environment.inc", "material_environment.glsl", "vec4 environmentReflectance")
        extract(work, "indirect.inc", "world_mesh_frag.glsl", "vec3 indirect = materialDiffuseAmbient",
                "lit += indirect * ambientVisibility;")
        extract(work, "shadows.inc", "shadow_sampling.glsl", "vec4 blockerGap", "float directionalVisibility")
        extract(work, "sun.inc", "world_mesh_frag.glsl", "vec3 lit = vec3(0.0);",
                "lit += materialDirectLight(normal, view, fillDir")
        extract(work, "fog.inc", "environment/atmosphere/solar_fog.glsl",
                "float ratio = fogSampleWeightRatio(", "}\n#endif")
        binary = work / "environment_test.exe"
        subprocess.run([args.compiler, "-std=c++23", "-O2", "-I", str(work), "-I", str(SHADERS),
                        "-I", str(ROOT / "engine/include"), str(ROOT / "tests/fixtures/environment_lighting.cpp"),
                        str(ROOT / "engine/src/render/environment/SkyEnvironment.cpp"), "-o", str(binary)],
                       cwd=work, check=True)
        subprocess.run([str(binary)], cwd=work, check=True)


if __name__ == "__main__":
    main()
