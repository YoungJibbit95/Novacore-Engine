"""Cook a 2D color or data PNG to a validated, mipmapped Basis UASTC KTX2."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory


def cook(tool, source, destination, color):
    if source.resolve() == destination.resolve():
        raise ValueError("Source and destination must differ")
    version = subprocess.check_output([tool, "--version"], text=True).strip()
    if version != "ktx version: v4.4.2":
        raise ValueError(f"Expected KTX Software 4.4.2, found {version}")
    fmt, transfer = ("R8G8B8A8_SRGB", "srgb") if color else ("R8G8B8A8_UNORM", "linear")
    with TemporaryDirectory(dir=destination.parent) as stage:
        candidate = Path(stage) / "texture.ktx2"
        subprocess.run([tool, "create", "--format", fmt, "--assign-tf", transfer,
                        "--generate-mipmap", "--encode", "uastc", "--threads", "1",
                        source, candidate], check=True)
        subprocess.run([tool, "validate", candidate], check=True)
        candidate.replace(destination)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--ktx", default="ktx")
    parser.add_argument("--semantic", choices=["color", "data"], required=True)
    args = parser.parse_args()
    cook(args.ktx, args.source, args.destination, args.semantic == "color")
