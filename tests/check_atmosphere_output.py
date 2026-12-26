"""Run production fog and display expressions on CPU and optionally validate their Vulkan stages."""

import argparse
from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SHADERS = ROOT / "shaders/vulkan"


def extract(path, start, end=None):
    source = path.read_text(encoding="utf-8")
    begin = source.index(start)
    section = source[begin:source.index(end, begin) if end else None]
    # Unsuffixed GLSL floating literals are single precision.
    return re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?|\d+[Ee][+-]?\d+)(?![\w.])", r"\1f", section)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--variants-dir", type=Path, help="Also compile and validate affected Vulkan modules here")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as folder:
        work = Path(folder)
        (work / "height.inc").write_text(extract(SHADERS / "height_fog.glsl", "vec4 heightFog(", "// Legacy world"))
        frag = SHADERS / "postprocessing/hdr/hdr_resolve.frag"
        (work / "output.inc").write_text(extract(frag, "vec3 upscaleWorld("))
        binary = work / "run.exe"
        subprocess.run([args.compiler, "-std=c++23", "-O2", "-I", str(work), "-I", str(SHADERS),
                        "-I", str(ROOT), str(ROOT / "tests/fixtures/atmosphere_output.cpp"), "-o", str(binary)],
                       check=True)
        subprocess.run([str(binary)], check=True)

    if args.variants_dir:
        args.variants_dir.mkdir(parents=True, exist_ok=True)
        stages = sorted(SHADERS.glob("world_mesh*.frag")) + sorted(SHADERS.glob("world_box*.frag"))
        stages += [frag, SHADERS / "postprocessing/bloom/bloom.frag"]
        for stage in stages:
            output = args.variants_dir / (stage.name + ".spv")
            subprocess.run(["glslc", "-O", str(stage), "-o", str(output)], check=True)
            subprocess.run(["spirv-val", str(output)], check=True)
        print(f"Validated {len(stages)} Vulkan fragment stages")


if __name__ == "__main__":
    main()
