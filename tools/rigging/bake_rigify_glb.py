"""Bake the selected scene interval of a weighted Rigify export skeleton to GLB."""

import argparse
import json
import struct
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

import bpy


def validate_bake(path, bones, mesh_count, duration):
    with path.open("rb") as stream:
        magic, version, total = struct.unpack("<4sII", stream.read(12))
        size, kind = struct.unpack("<I4s", stream.read(8))
        if (magic, version, kind) != (b"glTF", 2, b"JSON") or total != path.stat().st_size:
            raise ValueError("Invalid baked GLB container")
        doc = json.loads(stream.read(size))
    nodes = doc.get("nodes", [])
    skins = doc.get("skins", [])
    if len(skins) != 1 or {nodes[i]["name"] for i in skins[0]["joints"]} != bones:
        raise ValueError("Baked GLB skin joint names differ from the export rig")
    instances = [node for node in nodes if "mesh" in node]
    if len(instances) != mesh_count:
        raise ValueError("One or more selected mesh instances did not survive the bake")
    for node in instances:
        if node.get("skin") != 0:
            raise ValueError("Baked mesh instance lost its skin")
        primitives = doc["meshes"][node["mesh"]]["primitives"]
        if not primitives:
            raise ValueError("Baked mesh has no primitives")
        for primitive in primitives:
            if (primitive.get("mode", 4) != 4 or "indices" not in primitive or
                    not {"JOINTS_0", "WEIGHTS_0"} <= primitive["attributes"].keys()):
                raise ValueError("Expected indexed, skinned triangles in the baked mesh")
            count = doc["accessors"][primitive["indices"]]["count"]
            if count < 3 or count % 3:
                raise ValueError("Incomplete baked triangles")
    clips = doc.get("animations", [])
    if len(clips) != 1 or not clips[0]["channels"]:
        raise ValueError("Baked scene interval produced no usable animation")
    inputs = [doc["accessors"][s["input"]] for s in clips[0]["samplers"]]
    seconds = max(i["max"][0] for i in inputs) - min(i["min"][0] for i in inputs)
    if abs(seconds - duration) > max(0.0001, duration * 1e-5):
        raise ValueError("Baked clip duration differs from the selected scene interval")


def bake(destination, rig_name, mesh_names):
    if not bpy.app.background:
        raise ValueError("Run baking in a background Blender process")
    rig = bpy.data.objects.get(rig_name)
    if rig is None or rig.type != "ARMATURE":
        raise ValueError(f"Unknown export armature: {rig_name}")
    if not {"socket_hand_l", "socket_hand_r"} <= set(rig.data.bones.keys()):
        raise ValueError("Both export hand sockets are required")
    if any(b.name.startswith(("DEF-", "ORG-", "MCH-")) for b in rig.data.bones):
        raise ValueError("Select the deform-only export armature")
    bpy.ops.object.select_all(action="DESELECT")
    for name in mesh_names:
        mesh = bpy.data.objects.get(name)
        if mesh is None or mesh.type != "MESH":
            raise ValueError(f"Unknown mesh: {name}")
        targets = [m.object for m in mesh.modifiers if m.type == "ARMATURE" and m.show_viewport]
        if targets != [rig]:
            raise ValueError(f"{name} must use one active armature modifier bound to {rig_name}")
        sockets = {g.index for g in mesh.vertex_groups if g.name.startswith("socket_") and g.name in rig.data.bones}
        groups = {g.index for g in mesh.vertex_groups if g.name in rig.data.bones
                  and not g.name.startswith("socket_")}
        for vertex in mesh.data.vertices:
            if any(g.group in sockets and g.weight > 0 for g in vertex.groups):
                raise ValueError(f"{name} vertex {vertex.index} has a socket influence")
            weights = [g.weight for g in vertex.groups if g.group in groups and g.weight > 0]
            if not 1 <= len(weights) <= 4 or abs(sum(weights) - 1) > 0.001:
                raise ValueError(f"{name} vertex {vertex.index} needs 1–4 normalized deform influences")
        mesh.select_set(True)
    rig.select_set(True)
    bpy.context.view_layer.objects.active = rig
    destination.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=destination.parent) as stage:
        candidate = Path(stage) / "bake.glb"
        status = bpy.ops.export_scene.gltf(
            filepath=str(candidate), export_format="GLB", use_selection=True,
            export_animations=True, export_animation_mode="SCENE", export_force_sampling=True,
            export_bake_animation=True, export_frame_range=True, export_frame_step=1,
            export_skins=True, export_influence_nb=4, export_all_influences=False,
            export_yup=True, export_cameras=False, export_lights=False)
        if "FINISHED" not in status or not candidate.is_file():
            raise RuntimeError("GLB export failed")
        scene = bpy.context.scene
        duration = (scene.frame_end - scene.frame_start) * scene.render.fps_base / scene.render.fps
        validate_bake(candidate, set(rig.data.bones.keys()), len(mesh_names), duration)
        candidate.replace(destination)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rig", default="ExportSkeleton")
    parser.add_argument("--mesh", action="append", required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    if args.output.suffix.lower() != ".glb":
        parser.error("Choose a .glb destination")
    bake(args.output.resolve(), args.rig, args.mesh)
