"""Reorder opaque indexed GLB triangles for the vertex cache, preserving vertex streams."""

import argparse
import ctypes
import json
from pathlib import Path
import struct
from tempfile import NamedTemporaryFile


def chunks(data):
    if len(data) < 12 or struct.unpack_from("<4sII", data) != (b"glTF", 2, len(data)):
        raise ValueError("Expected a complete GLB 2.0 container")
    offset = 12
    result = []
    while offset < len(data):
        size, kind = struct.unpack_from("<I4s", data, offset)
        offset += 8
        if size % 4 or size > len(data) - offset:
            raise ValueError("Invalid GLB chunk length")
        result.append((kind, data[offset:offset + size]))
        offset += size
    if [kind for kind, _ in result] != [b"JSON", b"BIN\0"]:
        raise ValueError("This cook requires one JSON and one BIN chunk")
    return result[0][1], result[1][1]


def cook(source, destination, library):
    if source.resolve() == destination.resolve():
        raise ValueError("Source and destination must differ")
    dll = ctypes.CDLL(str(library.resolve()))
    optimize = dll.meshopt_optimizeVertexCache
    ptr = ctypes.POINTER(ctypes.c_uint32)
    optimize.argtypes = [ptr, ptr, ctypes.c_size_t, ctypes.c_size_t]
    optimize.restype = None
    source_json, source_bin = chunks(source.read_bytes())
    doc = json.loads(source_json)
    buffers, views, accessors = doc["buffers"], doc["bufferViews"], doc["accessors"]
    # Resolve input references only against the source tables. New output-only
    # accessors and views must never make malformed forward references valid.
    input_views, input_accessors = tuple(views), tuple(accessors)
    def resolve(table, index):
        if type(index) is not int or not 0 <= index < len(table):
            raise ValueError(f"Invalid source table index: {index!r}")
        return table[index]

    if (len(buffers) != 1 or "uri" in buffers[0] or
            not 0 <= len(source_bin) - buffers[0]["byteLength"] <= 3):
        raise ValueError("Expected one embedded buffer")
    if any(v.get("extensions") for v in views) or any(
        p.get("extensions") for mesh in doc["meshes"] for p in mesh["primitives"]
    ):
        raise ValueError("Compressed or extended mesh data requires a dedicated cook")
    binary = bytearray(source_bin[:buffers[0]["byteLength"]])
    changed = 0
    for mesh in doc["meshes"]:
        for primitive in mesh["primitives"]:
            material = (resolve(doc["materials"], primitive["material"]) if "material" in primitive else {})
            if (primitive.get("mode", 4) != 4 or "indices" not in primitive or
                    material.get("alphaMode", "OPAQUE") == "BLEND" or material.get("extensions")):
                continue
            original = resolve(input_accessors, primitive["indices"])
            view = resolve(input_views, original["bufferView"])
            fmt = {5121: "B", 5123: "H", 5125: "I"}.get(original["componentType"])
            if (not fmt or original["type"] != "SCALAR" or "sparse" in original or
                    view.get("buffer", 0) != 0 or "byteStride" in view or original.get("normalized")):
                raise ValueError("Expected contiguous unsigned triangle indices")
            count = original["count"]
            pos = resolve(input_accessors, primitive["attributes"]["POSITION"])
            vert_count = pos["count"]
            size = struct.calcsize("<" + fmt)
            begin = original.get("byteOffset", 0)
            view_start = view.get("byteOffset", 0)
            if (count < 3 or count % 3 or begin < 0 or view_start < 0 or
                    begin + count * size > view["byteLength"] or
                    view_start + view["byteLength"] > buffers[0]["byteLength"]):
                raise ValueError("Indices exceed source data or form incomplete triangles")
            values = struct.unpack_from(f"<{count}{fmt}", source_bin, view_start + begin)
            if not 0 < vert_count <= 0xffffffff or max(values) >= vert_count:
                raise ValueError("Invalid indexed vertex")
            # meshoptimizer allocates scratch space per vertex. Validate the referenced
            # position stream before trusting its declared vertex count.
            if (pos["type"] != "VEC3" or pos.get("sparse") or pos["componentType"] != 5126):
                raise ValueError("Expected dense float positions")
            pv = resolve(input_views, pos["bufferView"])
            stride = pv.get("byteStride", 12)
            po = pos.get("byteOffset", 0)
            vs = pv.get("byteOffset", 0)
            if (pv.get("buffer", 0) != 0 or vs < 0 or po < 0 or stride < 12 or
                    po + (vert_count - 1) * stride + 12 > pv["byteLength"] or
                    vs + pv["byteLength"] > buffers[0]["byteLength"]):
                raise ValueError("Position accessor exceeds source data")
            source_indices = (ctypes.c_uint32 * count)(*values)
            output = (ctypes.c_uint32 * count)()
            optimize(output, source_indices, count, vert_count)
            if list(output) == list(values):
                continue
            binary.extend(bytes(-len(binary) % 4))
            new_view = len(views)
            views.append({"buffer": 0, "byteOffset": len(binary), "byteLength": size * count,
                          "target": 34963})
            binary.extend(struct.pack(f"<{count}{fmt}", *output))
            primitive["indices"] = len(accessors)
            accessors.append(dict(original, bufferView=new_view, byteOffset=0))
            changed += 1
    buffers[0]["byteLength"] = len(binary)
    document = json.dumps(doc, separators=(",", ":"), ensure_ascii=False).encode("utf-8")
    document += b" " * (-len(document) % 4)
    binary.extend(bytes(-len(binary) % 4))
    with NamedTemporaryFile(dir=destination.parent, delete=False) as handle:
        temp = Path(handle.name)
    try:
        with temp.open("wb") as stream:
            stream.write(struct.pack("<4sII", b"glTF", 2, 28 + len(document) + len(binary)))
            for kind, payload in ((b"JSON", document), (b"BIN\0", binary)):
                stream.write(struct.pack("<I4s", len(payload), kind))
                stream.write(payload)
        temp.replace(destination)
    finally:
        temp.unlink(missing_ok=True)
    return changed


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--meshoptimizer", type=Path, required=True)
    args = parser.parse_args()
    print(f"Reordered primitives: {cook(args.source, args.destination, args.meshoptimizer)}")
