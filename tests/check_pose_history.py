"""Replay the pose-history fragment using real engine projections on the CPU."""
import argparse
import csv
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--track", type=Path, action="append", default=[],
                        help="Optional rig CSV with eye, hand, gun and muzzle positions")
    args = parser.parse_args()
    tests = Path(__file__).resolve().parent
    root = tests.parent
    compiler = shutil.which("clang++")
    if not compiler:
        raise RuntimeError("clang++ required for ext_vector_type")
    vectors = (tests / "fixtures/world_history_runtime.cpp").read_text()
    shader = (root / "shaders/vulkan/postprocessing/history/pose_history.frag").read_text()
    shader = shader[shader.index("float poseBucket("):].replace("void main()", "void shade()")
    shader = re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?)(?![\w.])", r"\1f", shader)
    shader = shader.replace("discard;", "{discarded=true;return;}")
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        (work / "pose_vectors.inc").write_text(vectors[vectors.index("namespace {"):vectors.index("struct Camera {")] + "}\n")
        (work / "pose_shader.inc").write_text(shader)
        exe = work / ("pose.exe" if os.name == "nt" else "pose")
        subprocess.run([compiler, "-std=c++23", "-O1", "-ffp-contract=off", "-fsanitize=address,undefined",
                        "-fno-sanitize-recover=all", "-DNOVACORE_HAS_VULKAN=0", "-DNOVACORE_HAS_SDL3=0",
                        "-I" + str(work), "-I" + str(root / "engine/include"), "-I" + str(root / "engine/src"),
                        str(tests / "fixtures/pose_history.cpp"), "-o", str(exe)], cwd=work, check=True)
        subprocess.run([exe], cwd=work, check=True)
        for track in args.track:
            with track.open(encoding="utf-8-sig", newline="") as stream:
                rows = list(csv.DictReader(stream))
            for part in ("sight", "L", "muzzle"):
                path = work / "track.txt"
                path.write_text("".join(" ".join(row[k + axis] for k in ("eye", part) for axis in "xyz") +
                                        "\n" for row in rows))
                print(track.name, part, len(rows), flush=True)
                subprocess.run([exe, path], cwd=work, check=True)


if __name__ == "__main__":
    main()
