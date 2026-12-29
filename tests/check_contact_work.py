"""Replay contact_work.glsl on the CPU, optionally using a camera CSV and world boxes."""

import argparse
import csv
import json
import math
from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
HISTORY = ROOT / "shaders/vulkan/postprocessing/history"


def scene(args):
    # Default scene has ground, a wall and a post. The optional replay keeps
    # real camera transforms and axis-aligned boxes outside the test sources.
    if not args.cameras:
        boxes = [([0, -0.5, 0], [100, 0.5, 100]), ([6, 2, 8], [5, 2, 0.1]),
                 ([0, 1, 3], [0.2, 1, 0.2])]
        shots = [(i, i * 0.3 - 3, 1.7, -1, i - 10, -5, 74) for i in range(20)]
    else:
        objects = json.loads(args.world.read_text(encoding="utf-8-sig"))["objects"]
        boxes = [(o["position"], o["halfExtents"]) for o in objects if o["kind"] == "box"]
        with args.cameras.open(encoding="utf-8-sig", newline="") as src:
            shots = [tuple(float(row[k]) for k in ("frame", "x", "y", "z", "yaw", "pitch", "fov"))
                     for row in csv.DictReader(src) if row["route"] == args.route][::args.stride]
    if not boxes or not shots:
        raise ValueError("Need at least one camera and one box")
    rows = [(len(boxes), len(shots), int(args.low_sun)), *[(*p, *r) for p, r in boxes], *shots]
    if not all(math.isfinite(x) for row in rows for x in row):
        raise ValueError("Non-finite camera or box")
    return "".join(" ".join(map(str, row)) + "\n" for row in rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--cameras", type=Path)
    parser.add_argument("--route")
    parser.add_argument("--world", type=Path)
    parser.add_argument("--stride", type=int, default=16)
    parser.add_argument("--low-sun", action="store_true")
    args = parser.parse_args()
    options = (args.cameras, args.route, args.world)
    if args.stride < 1 or (any(options) and not all(options)):
        parser.error("Use --cameras, --route and --world together, with a positive stride")
    shader = (HISTORY / "world_history.comp").read_text(encoding="utf-8")
    projection = shader[shader.index("vec3 viewPosition("):shader.index("vec3 normalFromDepth(")]
    logic = (HISTORY / "contact_work.glsl").read_text(encoding="utf-8")
    code = re.sub(r"(?<![\w.])(\d+\.\d+)(?![\w.])", r"\1f", projection + logic)
    with tempfile.TemporaryDirectory(dir=args.build_dir) as folder:
        work = Path(folder).resolve()
        (work / "contact_work.inc").write_text(code, encoding="utf-8")
        exe = work / "contact_work.exe"
        subprocess.run([args.compiler, "-O2", "-ffp-contract=off", "-std=c++23", "-I", work,
                        "-I", ROOT / "engine/src", "-I", ROOT / "engine/include",
                        ROOT / "tests/fixtures/contact_work.cpp", "-o", exe], cwd=work, check=True)
        subprocess.run([exe], cwd=work, input=scene(args), text=True, check=True)


if __name__ == "__main__":
    main()
