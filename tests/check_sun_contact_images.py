"""Compare captured directional-shadow overlays and optional tracked receiver profiles.

Profiles CSV: track,route_frame,foot_x,foot_y,shade_x,shade_y,sun_x,sun_y.
Use pixel centers, top-left origin. Pick a line from the object foot to an
uninterrupted dark plateau and one sunlit anchor on the same material.
This is a display-space diagnostic. It does not estimate world distances.
"""

import argparse
from collections import defaultdict
import csv
import hashlib
import json
import math
import os
from pathlib import Path
import statistics

for var in ("OMP_NUM_THREADS", "OPENBLAS_NUM_THREADS", "MKL_NUM_THREADS"):
    os.environ[var] = "1"

import numpy as np
from PIL import Image


IDENTITY = ("exe_sha256", "map_sha256", "catalog_sha256", "route_sha256", "render_config_sha256",
            "expected_samples", "width", "height", "selection", "fxaa", "sky", "shadow_resolution",
            "anisotropy", "bloom", "reflections", "image_budget_mib", "capture_layer", "disable_gtao")


def capture(path, variant):
    meta = json.loads((path / "manifest.json").read_text(encoding="utf-8-sig"))
    route = json.loads((path / "route.json").read_text(encoding="utf-8-sig"))
    if (hashlib.sha256((path / "route-generated.hpp").read_bytes()).hexdigest() != meta["route_sha256"]
            or not meta["capture_layer"] or meta["disable_gtao"] or route["frames"] != meta["expected_samples"]):
        raise ValueError(f"{path}: wrong route or lighting capture")
    shaders = dict(meta["shaders"])
    if len(variant["modules"]) != 4:
        raise ValueError("Expected the box and three mesh receivers")
    for name, row in variant["modules"].items():
        if shaders.pop(name) != row["sha256"]:
            raise ValueError(f"{path}: unexpected {name}")
    frames = {}
    warmup = route["warmup_frames"]
    for ppm in path.glob("*.ppm"):
        index = int(ppm.stem) - warmup - 1  # The initial loading frame is screenshot zero.
        if index in frames or not -1 <= index < route["frames"]:
            raise ValueError(f"{path}: duplicate frame or unexpected screenshot index")
        frames[index] = ppm
    if not any(i >= 0 for i in frames):
        raise ValueError(f"{path}: no route frames")
    quality = dict(hdr=1, taa=1, gi=1, ssr=1, budget_rejects=0, material_fallback_draws=0,
                   width=meta["width"], height=meta["height"])
    samples = 0
    with (path / "frames.csv").open(newline="", encoding="utf-8-sig") as src:
        for i, row in enumerate(csv.DictReader(src)):
            if i == route["frames"]:
                break
            if (int(row["route_frame"]) != i or int(row["submitted"]) != warmup + 2 + i
                    or any(int(row[key]) != value for key, value in quality.items())):
                raise ValueError(f"{path}: frame alignment, quality or streaming exception at {i}")
            if i in frames and (not int(row["history"]) or not int(row["shadow_draws"])):
                raise ValueError(f"{path}: missing temporal history or casters at {i}")
            samples += 1
    if samples != route["frames"]:
        raise ValueError(f"{path}: incomplete capture")
    return ({key: meta[key] for key in IDENTITY}, warmup, shaders), frames


def pixels(path, size):
    with Image.open(path) as image:
        if image.format != "PPM" or image.mode != "RGB" or image.size != size:
            raise ValueError(f"Expected RGB PPM at {size}: {path}")
        return np.asarray(image, dtype=np.int16)


def luma(rgb):
    return rgb[..., 0] * .2126 + rgb[..., 1] * .7152 + rgb[..., 2] * .0722


def profile(image, row):
    def point(name):
        p = np.array([float(row[name + axis]) for axis in ("_x", "_y")])
        if not (1 <= p[0] < image.shape[1] - 2 and 1 <= p[1] < image.shape[0] - 2):
            raise ValueError(f"Invalid anchor: {row}")
        return p

    def anchor(p):
        x, y = np.rint(p).astype(int)
        return float(np.median(luma(image[y-1:y+2, x-1:x+2])))

    foot, shade, sun = map(point, ("foot", "shade", "sun"))
    span = math.dist(foot, shade)
    dark, bright = anchor(shade), anchor(sun)
    if span < 3 or bright - dark < 16:
        raise ValueError(f"Need a longer profile or more contrast: {row}")
    steps = math.ceil(span * 4)
    x, y = np.linspace(foot, shade, steps + 1).T
    i, j = x.astype(int), y.astype(int)
    a, b = x - i, y - j
    top = luma(image[j, i]) * (1 - a) + luma(image[j, i+1]) * a
    bottom = luma(image[j+1, i]) * (1 - a) + luma(image[j+1, i+1]) * a
    value = np.clip((top * (1 - b) + bottom * b - dark) / (bright - dark), 0., 1.)
    # Integrated apparent lit width and largest return toward light after
    # a darker point. A genuine interior bright seam raises the latter.
    width = float(np.sum((value[:-1] + value[1:]) * .5)) * span / steps
    rise = float(np.max(value - np.minimum.accumulate(value)))
    return width, rise, dark, bright


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path, help="Shader manifest from check_sun_contacts.py")
    parser.add_argument("left", type=Path)
    parser.add_argument("right", type=Path)
    parser.add_argument("--left-mode", default="control")
    parser.add_argument("--right-mode", default="both")
    parser.add_argument("--profiles", type=Path)
    parser.add_argument("--motion", action="store_true", help="Require eight consecutive frames per track")
    args = parser.parse_args()
    if args.left.resolve() == args.right.resolve():
        parser.error("Use two independent captures")
    variants = json.loads(args.manifest.read_text(encoding="utf-8"))["variants"]
    a, b = variants[args.left_mode], variants[args.right_mode]
    left, first = capture(args.left, a)
    right, second = capture(args.right, b)
    if a["lighting"] != b["lighting"] or left != right or first.keys() != second.keys():
        raise ValueError("Lighting preset, capture settings, other shaders or frame numbers differ")
    parity = (a["flags"] or [0, 0]) == (b["flags"] or [0, 0])
    size = left[0]["width"], left[0]["height"]
    probes, curves = defaultdict(dict), defaultdict(list)
    if args.profiles:
        with args.profiles.open(newline="", encoding="utf-8-sig") as stream:
            for row in csv.DictReader(stream):
                index, track = int(row["route_frame"]), row["track"]
                if index < 0 or index not in first or not track or track in probes[index]:
                    raise ValueError(f"Unmatched or duplicate receiver profile: {row}")
                probes[index][track] = row
        if not probes:
            raise ValueError("Empty profile file")

    print("route_frame RGB_MAE darker_gt2 brighter_gt2 peak_RGB worst_x worst_y")
    for index in sorted(first):
        rgb_a, rgb_b = pixels(first[index], size), pixels(second[index], size)
        delta = rgb_b - rgb_a
        lum = luma(delta)
        error = np.abs(delta)
        y, x, _ = np.unravel_index(error.argmax(), error.shape)
        mae, peak = float(error.mean()), int(error.max())
        print(index, f"{mae:.7f}", int((lum < -2).sum()), int((lum > 2).sum()), peak, x, y)
        if parity and (mae > .01 or peak > 2):
            raise ValueError(f"A/A display noise too large at {index}")
        for track, row in probes.get(index, {}).items():
            wa, ra, da, ba = profile(rgb_a, row)
            wb, rb, db, bb = profile(rgb_b, row)
            if max(abs(da-db), abs(ba-bb)) > 3:
                raise ValueError(f"{track} at {index}: anchor drift, inspect exposure or material")
            curves[track].append((index, wa, wb, ra, rb))

    def consecutive(ids):
        prev, count, longest = None, 0, 0
        for n in ids:
            count = count + 1 if prev is not None and n == prev + 1 else 1
            prev, longest = n, max(count, longest)
        return longest

    if args.motion and consecutive(sorted(i for i in first if i >= 0)) < 8:
        raise ValueError("Need at least eight consecutive matched route captures")
    for name, rows in curves.items():
        if args.motion and consecutive(r[0] for r in rows) < 8:
            raise ValueError(f"{name}: insufficient consecutive profiles")
        print(name, "frame lit_width_px_A lit_width_px_B relight_A relight_B")
        for i, *values in rows:
            print(i, *(round(x, 5) for x in values))
        print(name, "median change px", round(statistics.median(r[2] - r[1] for r in rows), 5))
        for col in (1, 2):
            differences = [abs(v[col] - u[col]) for u, v in zip(rows, rows[1:]) if v[0] == u[0]+1]
            if differences:
                print(name, ("A" if col == 1 else "B"), "max consecutive change px", round(max(differences), 5))
    if not parity:
        print("Inspect contact shape, acne, leakage and motion. No automatic visual approval.")


if __name__ == "__main__":
    main()
