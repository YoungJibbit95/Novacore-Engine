"""Check SDK P6 images, or the 32-frame BGRA capture from novacore_surface_inspection_probe --pbr."""
import argparse
from collections import Counter
import hashlib
from pathlib import Path


def read_frame(path):
    with path.open("rb") as stream:
        if stream.readline().strip() != b"P6":
            raise ValueError(f"{path} requires an RGB P6 capture")
        header = []
        while len(header) < 3:
            line = stream.readline()
            if not line:
                raise ValueError(f"{path} has an incomplete header")
            header.extend(line.partition(b"#")[0].split())
        if header != [b"640", b"360", b"255"]:
            raise ValueError(f"{path} has unexpected dimensions or channel depth")
        pixels = stream.read()
    if len(pixels) != 640 * 360 * 3:
        raise ValueError(f"{path} is incomplete")
    return pixels


def check(directory):
    frames = {i: read_frame(directory / f"{i}.ppm") for i in (7, 11, 15, 19, 23, 27, 31)}
    if frames[7] != frames[19] or frames[7] != frames[31]:
        raise ValueError("Restoring Lit changed the static frame")
    if frames[11] != frames[27]:
        raise ValueError("Textured/shadowed and fallback world normals differ")
    expected = {11: [(188, 188, 0), (188, 255, 188)], 15: [(231, 129, 56), (64, 128, 224)],
                23: [(231, 129, 56), (255, 255, 255)]}
    for index, pixels in frames.items():
        counts = Counter(zip(pixels[0::3], pixels[1::3], pixels[2::3]))
        if counts[(255, 0, 255)] != 32 * 16:
            raise ValueError(f"HUD colour/coverage changed at {index}")
        for target in expected.get(index, []):
            # Eight-bit conversion can differ by one between implementations.
            count = sum(n for rgb, n in counts.items() if max(abs(a - b) for a, b in zip(rgb, target)) <= 1)
            if count < 8000:
                raise ValueError(f"Missing {target} surface in frame {index}: {count} pixels")
        print(index, hashlib.sha256(pixels).hexdigest())


def check_pbr(path):
    stride = 640 * 360 * 4
    data = path.read_bytes()
    if len(data) != 32 * stride:
        raise ValueError("Expected 32 BGRA frames at 640x360")

    def frame(index):
        return data[index * stride:(index + 1) * stride]

    def gray(linear):
        return round(255 * (1.055 * linear ** (1 / 2.4) - 0.055)) if linear else 0

    # Identify both surfaces once. When occlusion is unavailable both must be white.
    rough = gray(0.5 * 128 / 255)
    first = frame(7)
    for surface, expected in (
        ("triangle", (rough, gray(0.75 * 224 / 255), gray(0.5 + 0.5 * 64 / 255), gray(0.5), gray(0.75), 255)),
        ("box", (255, 0, 255, 255, 0, 255)),
    ):
        offsets = [i for i in range(0, stride, 4)
                   if all(abs(c - expected[0]) <= 1 for c in first[i:i + 3])]
        if len(offsets) < 8000:
            raise ValueError(f"Missing {surface} in roughness view")
        for index, value in zip((7, 11, 15, 23, 27, 31), expected):
            pixels = frame(index)
            if any(abs(c - value) > 1 for i in offsets for c in pixels[i:i + 3]):
                raise ValueError(f"Expected {surface} gray {value} in frame {index}")
        print(surface, len(offsets), "pixels verified with and without maps")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("path", type=Path)
    parser.add_argument("--pbr", action="store_true")
    args = parser.parse_args()
    (check_pbr if args.pbr else check)(args.path)
