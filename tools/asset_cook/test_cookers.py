"""Offline contract coverage with generated fixtures; no game data is required."""

from collections import Counter
import json
from pathlib import Path
import random
import struct
import subprocess
import sys
from tempfile import TemporaryDirectory
import unittest
from zipfile import ZipFile
import zlib

import cook_material
import cook_mesh
import cook_texture


def write_mesh(path):
    # Two instances of the same index accessor stress shared data. Blend order
    # on the second primitive must survive cache reordering of the first.
    triangles = [(y * 9 + x, y * 9 + x + 1, (y + 1) * 9 + x)
                 for y in range(8) for x in range(8)]
    random.Random(487).shuffle(triangles)
    positions = b"".join(struct.pack("<3f", x, y, 0) for y in range(9) for x in range(9))
    indices = b"".join(struct.pack("<3H", *triangle) for triangle in triangles)
    binary = positions + indices
    document = {
        "asset": {"version": "2.0"}, "buffers": [{"byteLength": len(binary)}],
        "bufferViews": [{"buffer": 0, "byteLength": len(positions)},
                        {"buffer": 0, "byteOffset": len(positions), "byteLength": len(indices)}],
        "accessors": [{"type": "VEC3", "componentType": 5126, "bufferView": 0, "count": 81},
                      {"type": "SCALAR", "componentType": 5123, "bufferView": 1, "count": 192}],
        "materials": [{}, {"alphaMode": "BLEND"}],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0}, "indices": 1, "material": idx}
                                   for idx in range(2)]}],
    }
    doc = json.dumps(document).encode()
    doc += b" " * (-len(doc) % 4)
    path.write_bytes(struct.pack("<4sIII4s", b"glTF", 2, 28 + len(doc) + len(binary),
                                 len(doc), b"JSON") + doc +
                     struct.pack("<I4s", len(binary), b"BIN\0") + binary)
    return binary, triangles


def write_png(path):
    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))
    path.write_bytes(b"\x89PNG\r\n\x1a\n" +
                     chunk(b"IHDR", struct.pack(">IIBBBBB", 4, 4, 8, 6, 0, 0, 0)) +
                     chunk(b"IDAT", zlib.compress((b"\x00" + bytes(range(16))) * 4)) +
                     chunk(b"IEND", b""))


class CookContracts(unittest.TestCase):
    def test_mesh(self):
        with TemporaryDirectory() as temp:
            src, dst = Path(temp) / "in.glb", Path(temp) / "out.glb"
            original, triangles = write_mesh(src)
            self.assertEqual(cook_mesh.cook(src, dst, meshopt), 1)
            doc_bytes, binary = cook_mesh.chunks(dst.read_bytes())
            doc = json.loads(doc_bytes)
            self.assertEqual(binary[:len(original)], original)
            a, b = doc["meshes"][0]["primitives"]
            self.assertEqual(b["indices"], 1)
            new_view = doc["bufferViews"][doc["accessors"][a["indices"]]["bufferView"]]
            start = new_view["byteOffset"]
            new_triangles = struct.iter_unpack("<3H", binary[start:start + new_view["byteLength"]])
            self.assertEqual(Counter(new_triangles), Counter(triangles))
            before = dst.read_bytes()
            source_json, source_bin = cook_mesh.chunks(src.read_bytes())
            for invalid in [-1, True, 2]:
                damaged = json.loads(source_json)
                second = damaged["meshes"][0]["primitives"][1]
                second["material"] = 0
                second["indices"] = invalid
                payload = json.dumps(damaged).encode()
                payload += b" " * (-len(payload) % 4)
                src.write_bytes(struct.pack("<4sIII4s", b"glTF", 2, 28 + len(payload) + len(source_bin),
                                            len(payload), b"JSON") + payload +
                                struct.pack("<I4s", len(source_bin), b"BIN\0") + source_bin)
                with self.assertRaises(ValueError):
                    cook_mesh.cook(src, dst, meshopt)
                self.assertEqual(dst.read_bytes(), before)
            src.write_bytes(b"invalid")
            with self.assertRaises(ValueError):
                cook_mesh.cook(src, dst, meshopt)
            self.assertEqual(dst.read_bytes(), before)

    def test_material(self):
        with TemporaryDirectory() as temp:
            src = Path(__file__).with_name("brushed_metal.mtlx")
            dst = Path(temp) / "material.zip"
            cook_material.cook(src, "metal", dst, glslc)
            with ZipFile(dst) as archive:
                for stage in ["vert", "frag"]:
                    self.assertGreater(len(archive.read("material." + stage)), 100)
                    self.assertEqual(archive.read("material." + stage + ".spv")[:4], b"\x03\x02\x23\x07")
            before = dst.read_bytes()
            with self.assertRaises(ValueError):
                cook_material.cook(src, "unknown", dst, glslc)
            self.assertEqual(dst.read_bytes(), before)

    def test_texture(self):
        with TemporaryDirectory() as temp:
            src, dst = Path(temp) / "in.png", Path(temp) / "out.ktx2"
            decoded = Path(temp) / "decoded.ktx2"
            write_png(src)
            for color in [True, False]:
                cook_texture.cook(ktx, src, dst, color)
                subprocess.run([ktx, "transcode", "--target", "rgba8", dst, decoded], check=True)
                report = json.loads(subprocess.check_output([ktx, "info", "--format", "json", decoded]))
                self.assertTrue(report["valid"])
                self.assertEqual(report["header"]["levelCount"], 3)
                self.assertEqual(report["header"]["vkFormat"],
                                 "VK_FORMAT_R8G8B8A8_" + ("SRGB" if color else "UNORM"))
            before = dst.read_bytes()
            src.write_bytes(b"invalid")
            with self.assertRaises(subprocess.CalledProcessError):
                cook_texture.cook(ktx, src, dst, False)
            self.assertEqual(dst.read_bytes(), before)


if __name__ == "__main__":
    meshopt, ktx, glslc = map(Path, sys.argv[1:])
    unittest.main(argv=[sys.argv[0]])
