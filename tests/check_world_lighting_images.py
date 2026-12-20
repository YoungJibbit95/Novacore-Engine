"""Compare already captured world-lighting QA PPMs. No game, renderer or capture is launched."""

import argparse
import csv
import hashlib
import json
import os
from pathlib import Path

for variable in ("OMP_NUM_THREADS", "OPENBLAS_NUM_THREADS", "MKL_NUM_THREADS"):
    os.environ[variable] = "1"

import numpy as np
from PIL import Image


IDENTITY = ("exe_sha256", "map_sha256", "catalog_sha256", "route_sha256", "render_config_sha256",
            "expected_samples", "width", "height", "image_budget_mib", "reflections", "sky",
            "shadow_resolution", "anisotropy", "bloom", "disable_gtao", "capture_layer", "fxaa", "selection")


def check_route(folder, info, frames):
    # Aurelia's screenshot layer counts the loading image as frame zero.
    # WARMUP is the last warmup image. The first route image follows it.
    route = json.loads((folder / "route.json").read_text(encoding="utf-8-sig"))
    if hashlib.sha256((folder / "route-generated.hpp").read_bytes()).hexdigest() != info["route_sha256"]:
        raise ValueError(f"{folder}: route header differs from the captured executable's manifest")
    count, warmup = route["frames"], route["warmup_frames"]
    if count != info["expected_samples"] or min(frames) < warmup or max(frames) > warmup + count:
        raise ValueError(f"{folder}: PPM outside the expected route")
    if not info["capture_layer"] or info["disable_gtao"]:
        raise ValueError(f"{folder}: expected a full lighting capture with GTAO")
    required = dict(taa=1, hdr=1, gi=1, ssr=1, budget_rejects=0, material_fallback_draws=0,
                    width=info["width"], height=info["height"])
    seen = 0
    with (folder / "frames.csv").open(newline="", encoding="utf-8-sig") as stream:
        for i, row in enumerate(csv.DictReader(stream)):
            if i == count:  # Skip trailing readback frames.
                break
            if int(row["route_frame"]) != i or int(row["submitted"]) != warmup + 2 + i:
                raise ValueError(f"{folder}: unexpected route or submission number at {i}")
            if any(int(row[key]) != value for key, value in required.items()):
                raise ValueError(f"{folder}: quality or streaming exception at {i}")
            if warmup + 1 + i in frames and (int(row["history"]) != 1 or int(row["ibl_draws"]) < 1):
                raise ValueError(f"{folder}: temporal history or sky IBL missing at {i}")
            seen += 1
    if seen != count:
        raise ValueError(f"{folder}: incomplete route")
    return warmup


def load_capture(folder, overlay, mode):
    info = json.loads((folder / "manifest.json").read_text(encoding="utf-8-sig"))
    record = overlay["variants"][mode]
    modules = record["modules"]
    shaders = info["shaders"]
    if len(modules) != 14:
        raise ValueError(f"{mode}: expected a complete world-mesh set")
    for name, module in modules.items():
        if shaders.get(name) != module["sha256"]:
            raise ValueError(f"{folder}: {name} does not match {mode}")
    if "reference_box" in overlay and shaders.get("world_box_shadowed.frag.spv") != overlay["reference_box"]:
        raise ValueError(f"{folder}: wrong companion shadowed-box module")
    frames = {}
    for path in folder.glob("*.ppm"):
        index = int(path.stem)
        if index in frames:
            raise ValueError(f"{folder}: duplicate PPM number {index}")
        frames[index] = path
    if not frames:
        raise ValueError(f"{folder}: no numbered PPM captures")
    info["warmup"] = check_route(folder, info, frames)
    return info, {k: v for k, v in shaders.items() if k not in modules}, frames, record["flags"] or (0, 0, 0)


def pixels(path, size):
    with Image.open(path) as image:
        if image.format != "PPM" or image.mode != "RGB" or image.size != size:
            raise ValueError(f"{path}: expected RGB PPM at {size}")
        return np.asarray(image, dtype=np.int16)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("overlays", type=Path, help="manifest.json from check_world_lighting.py")
    parser.add_argument("left", type=Path, help="First capture directory")
    parser.add_argument("right", type=Path, help="Second capture directory")
    parser.add_argument("--left-mode", default="control")
    parser.add_argument("--right-mode", required=True)
    parser.add_argument("--motion", action="store_true", help="Require a run of eight consecutive captures")
    args = parser.parse_args()
    if args.left.resolve() == args.right.resolve():
        parser.error("Use two distinct captures, including for repeatability checks")
    overlay = json.loads(args.overlays.read_text(encoding="utf-8"))
    a, other_a, left, flags_a = load_capture(args.left, overlay, args.left_mode)
    b, other_b, right, flags_b = load_capture(args.right, overlay, args.right_mode)
    for key in (*IDENTITY, "warmup"):
        if a[key] != b[key]:
            raise ValueError(f"Different capture conditions: {key}")
    for key in ("taa", "hdr", "gi", "ssr"):
        if (key in a or key in b) and (key not in a or key not in b or a[key] != b[key]):
            raise ValueError(f"Different capture conditions: {key}")
    if other_a != other_b or left.keys() != right.keys():
        raise ValueError("Check non-mesh shaders and numbered captures before comparing")
    parity = flags_a[2] == flags_b[2]
    print("Display RGB in 8-bit codes.", "Parity gate." if parity else "Intentional sky change: inspect these frames.")
    print("ppm route_frame mae p99.99 max pixels_gt1 worst_x worst_y temporal_max")
    previous, previous_index = None, None
    failed, changed, run, longest = [], 0, 0, 0
    size = a["width"], a["height"]
    for index in sorted(left):
        delta = pixels(right[index], size) - pixels(left[index], size)
        error = np.abs(delta)
        peak = error.max(axis=2)
        y, x = np.unravel_index(peak.argmax(), peak.shape)
        mae, maximum = float(error.mean()), int(peak[y, x])
        count = int(np.count_nonzero(peak > 1))
        histogram = np.bincount(peak.ravel(), minlength=256).cumsum()
        tail = int(np.searchsorted(histogram, .9999 * peak.size))
        temporal = None
        route_index = index - a["warmup"] - 1
        if route_index > 0 and previous_index is not None and index == previous_index + 1:
            temporal = int(np.abs(delta - previous).max())
            run += 1
        else:
            run = int(route_index >= 0)
        print(index, route_index, f"{mae:.7f}", tail, maximum, count, x, y, temporal)
        if parity and (mae > .01 or tail > 1 or maximum > 2 or (temporal is not None and temporal > 3)):
            failed.append(index)
        longest = max(longest, run)
        changed += maximum > 0
        previous, previous_index = delta, index
    if args.motion and longest < 8:
        raise ValueError("Need at least eight consecutive matched capture numbers for a motion comparison")
    print(f"{changed}/{len(left)} frames changed, longest consecutive sequence {longest}")
    if failed:
        raise SystemExit(f"Display parity outside tolerance at {failed}")
    if not parity and not changed:
        print("No visible sky response in this sample. Verify coverage before judging the option.")


if __name__ == "__main__":
    main()
