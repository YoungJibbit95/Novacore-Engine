"""Blender contract for unit conversion, engine ingestion and failed-cook preservation."""

import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).parent))
sys.dont_write_bytecode = True
from cook_fbx import cook


if __name__ == "__main__":
    fbx_reader, glb_reader = sys.argv[sys.argv.index("--") + 1:]
    source = Path(__file__).with_name("centimetre_triangle.fbx")
    with TemporaryDirectory() as temp:
        destination = Path(temp) / "candidate.glb"
        cook(source, destination, fbx_reader, glb_reader)
        previous = destination.read_bytes()
        length = int.from_bytes(previous[12:16], "little")
        document = json.loads(previous[20:20 + length])
        prim = document["meshes"][0]["primitives"][0]
        if document["accessors"][prim["indices"]]["count"] != 3:
            raise AssertionError("Expected one triangle")
        # A malformed source must fail before replacing the successful candidate.
        bad = Path(temp) / "invalid.fbx"
        bad.write_bytes(b"invalid")
        try:
            cook(bad, destination, fbx_reader, glb_reader)
        except subprocess.CalledProcessError:
            pass
        else:
            raise AssertionError("Expected FBX rejection")
        if destination.read_bytes() != previous:
            raise AssertionError("Failed import replaced a successful candidate")
