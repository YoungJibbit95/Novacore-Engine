"""Offline Blender 5.1.0 entry point for converting trusted authoring FBX to NovaCore GLB."""

import argparse
import json
import math
from pathlib import Path
import struct
import subprocess
import sys
from tempfile import TemporaryDirectory

import bpy


def verify_weights(doc, binary, index):
    accessor = doc["accessors"][index]
    component = accessor["componentType"]
    fmt, divisor = {5121: ("B", 255), 5123: ("H", 65535), 5126: ("f", 1)}[component]
    if accessor["type"] != "VEC4" or (component != 5126 and not accessor.get("normalized")):
        raise ValueError("Invalid skin weight encoding")
    view = doc["bufferViews"][accessor["bufferView"]]
    decoder = struct.Struct("<4" + fmt)
    start = view.get("byteOffset", 0) + accessor.get("byteOffset", 0)
    stride = view.get("byteStride", decoder.size)
    for i in range(accessor["count"]):
        weights = decoder.unpack_from(binary, start + i * stride)
        if (any(not math.isfinite(w) or w < 0 for w in weights) or
                abs(sum(weights) / divisor - 1) > max(0.0001, 1 / divisor if divisor > 1 else 0)):
            raise ValueError("GLB skin weights must be finite, nonnegative and normalized")


def cook(source, destination, fbx_inspector, glb_inspector):
    if not bpy.app.background or bpy.app.version != (5, 1, 0):
        raise ValueError("Run this cook in background Blender 5.1.0")
    if source.resolve() == destination.resolve():
        raise ValueError("Source and destination must differ")
    report = json.loads(subprocess.check_output([fbx_inspector, source]))
    unsupported = [key for key in ("external_textures", "procedural_textures", "morphs",
                                   "caches", "constraints", "cameras", "lights") if report[key]]
    if unsupported:
        raise ValueError(f"Unsupported FBX features: {', '.join(unsupported)}")
    if not report["triangles_instanced"]:
        raise ValueError("FBX contains no renderable triangles")
    if report["animation_stacks"] > 1 or (report["animation_stacks"] and not report["skin_clusters"]):
        raise ValueError("This recipe supports one baked take on a skinned character")
    bpy.ops.wm.read_factory_settings(use_empty=True)
    result = bpy.ops.wm.fbx_import(filepath=str(source.resolve()), validate_meshes=True)
    if "FINISHED" not in result:
        raise ValueError("Blender's native FBX importer could not read this source")
    for obj in bpy.context.scene.objects:
        if obj.type not in {"MESH", "ARMATURE", "EMPTY"}:
            raise ValueError(f"Unsupported FBX object: {obj.type}")
        if obj.type == "MESH" and obj.find_armature():
            bones = obj.find_armature().data.bones
            groups = {g.index for g in obj.vertex_groups if g.name in bones}
            for vertex in obj.data.vertices:
                weights = [g.weight for g in vertex.groups if g.group in groups]
                if (any(not math.isfinite(w) or w < 0 for w in weights) or
                        not 1 <= sum(w > 0 for w in weights) <= 4):
                    raise ValueError("NovaCore requires one to four bone influences on skinned vertices")
    with TemporaryDirectory(dir=destination.parent) as stage:
        candidate = Path(stage) / "scene.glb"
        result = bpy.ops.export_scene.gltf(
            filepath=str(candidate), export_format="GLB", export_yup=True, export_animations=True,
            export_animation_mode="ACTIONS", export_skins=True, export_extras=True)
        if "FINISHED" not in result:
            raise ValueError("GLB export failed")
        with candidate.open("rb") as stream:
            stream.seek(12)
            length, kind = struct.unpack("<I4s", stream.read(8))
            if kind != b"JSON":
                raise ValueError("Missing GLB scene document")
            doc = json.loads(stream.read(length))
            length, kind = struct.unpack("<I4s", stream.read(8))
            if kind != b"BIN\0":
                raise ValueError("Missing embedded mesh data")
            binary = stream.read(length)
        triangles = skinned_triangles = 0
        verified_weights = set()
        for node in doc["nodes"]:
            if "mesh" not in node:
                continue
            for prim in doc["meshes"][node["mesh"]]["primitives"]:
                count = doc["accessors"][prim["indices"]]["count"] // 3
                triangles += count
                if "skin" in node:
                    skinned_triangles += count
                    if not {"JOINTS_0", "WEIGHTS_0"} <= prim["attributes"].keys():
                        raise ValueError("Skinned GLB primitive lost its weights")
                    weight_index = prim["attributes"]["WEIGHTS_0"]
                    if weight_index not in verified_weights:
                        verify_weights(doc, binary, weight_index)
                        verified_weights.add(weight_index)
        if triangles != report["triangles_instanced"]:
            raise ValueError("FBX and GLB instanced triangle counts differ")
        if skinned_triangles != report["skinned_triangles_instanced"]:
            raise ValueError("Skinned triangle count changed across FBX and GLB")
        clips = doc.get("animations", [])
        if len(clips) != report["animation_stacks"] or any(not clip["channels"] for clip in clips):
            raise ValueError("Expected one nonempty GLB clip per FBX take")
        if len(doc.get("images", [])) < report["texture_files"]:
            raise ValueError("Embedded FBX images did not survive GLB export")
        if len(doc.get("materials", [])) < report["materials"]:
            raise ValueError("FBX material slots did not survive GLB export")
        subprocess.run([glb_inspector, candidate], check=True)
        candidate.replace(destination)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--fbx-inspector", required=True)
    parser.add_argument("--glb-inspector", required=True)
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    cook(args.source, args.destination, args.fbx_inspector, args.glb_inspector)
