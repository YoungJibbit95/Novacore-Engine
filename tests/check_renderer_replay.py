"""Compare stabilized RGB frames from matched NovaCore BGRA captures."""
import argparse
import hashlib
from pathlib import Path

WIDTH, HEIGHT = 640, 360
FRAME_BYTES = WIDTH * HEIGHT * 4


def compare(baseline, candidate, count, indices):
    a, b = baseline.read_bytes(), candidate.read_bytes()
    if len(a) != count * FRAME_BYTES or len(b) != count * FRAME_BYTES:
        raise ValueError("Unexpected capture length; refusing partial comparison")
    failed = False
    for index in indices:
        first = index * FRAME_BYTES
        x, y = a[first:first + FRAME_BYTES], b[first:first + FRAME_BYTES]
        # Compare displayed RGB (BGRA alpha is not part of the colour contract).
        rgb_x = bytearray(WIDTH * HEIGHT * 3)
        rgb_y = bytearray(WIDTH * HEIGHT * 3)
        rgb_x[0::3], rgb_x[1::3], rgb_x[2::3] = x[2::4], x[1::4], x[0::4]
        rgb_y[0::3], rgb_y[1::3], rgb_y[2::3] = y[2::4], y[1::4], y[0::4]
        changed = sum(rgb_x[i:i+3] != rgb_y[i:i+3] for i in range(0, len(rgb_x), 3))
        maximum = max((abs(l-r) for l,r in zip(rgb_x,rgb_y)), default=0)
        print(f"{baseline.stem} frame={index} changed_pixels={changed} max_rgb_delta={maximum} "
              f"baseline={hashlib.sha256(rgb_x).hexdigest()} candidate={hashlib.sha256(rgb_y).hexdigest()}")
        failed |= changed != 0
    return failed


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidate", type=Path)
    parser.add_argument("--frames", type=int, required=True)
    parser.add_argument("--indices", type=int, nargs="+", required=True)
    args = parser.parse_args()
    if not all(0 <= i < args.frames for i in args.indices):
        parser.error("Frame index outside capture")
    raise SystemExit(int(compare(args.baseline, args.candidate, args.frames, args.indices)))
