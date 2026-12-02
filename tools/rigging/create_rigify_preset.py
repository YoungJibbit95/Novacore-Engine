"""Build an editable Rigify control rig and a separate deform-only export armature."""

import argparse
import sys
from pathlib import Path

import bpy


ARM_PREFIXES = ("shoulder.", "upper_arm.", "forearm.", "hand.", "palm.", "thumb.", "f_")


def build_export_rig(control, preset):
    source = control.data.bones
    selected = {
        bone.name for bone in source if bone.name.startswith("DEF-") and bone.use_deform
        and (preset == "humanoid" or bone.name[4:].startswith(ARM_PREFIXES))
    }
    data = bpy.data.armatures.new("ExportSkeleton")
    rig = bpy.data.objects.new("ExportSkeleton", data)
    bpy.context.collection.objects.link(rig)
    rig.matrix_world = control.matrix_world.copy()
    bpy.ops.object.select_all(action="DESELECT")
    rig.select_set(True)
    bpy.context.view_layer.objects.active = rig
    bpy.ops.object.mode_set(mode="EDIT")
    for bone in source:
        if bone.name in selected:
            out = data.edit_bones.new(bone.name[4:])
            out.head = bone.head_local
            out.tail = bone.tail_local
            out.matrix = bone.matrix_local
            out.length = bone.length
    for name in sorted(selected):
        parent = source[name].parent
        while parent and parent.name not in selected:
            parent = parent.parent
        if parent:
            data.edit_bones[name[4:]].parent = data.edit_bones[parent.name[4:]]
    for side in ("L", "R"):
        hand = data.edit_bones[f"hand.{side}"]
        socket = data.edit_bones.new(f"socket_hand_{side.lower()}")
        socket.parent = hand
        socket.head = hand.head
        socket.tail = hand.tail
        socket.roll = hand.roll
    bpy.ops.object.mode_set(mode="OBJECT")
    for name in sorted(selected):
        constraint = rig.pose.bones[name[4:]].constraints.new("COPY_TRANSFORMS")
        constraint.target = control
        constraint.subtarget = name
        constraint.owner_space = constraint.target_space = "POSE"
    rig.show_in_front = True
    return rig


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--preset", choices=("humanoid", "fp-arms"), required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    if args.output.exists() or args.output.suffix.lower() != ".blend":
        parser.error("Choose a new .blend output path")
    if not bpy.app.background:
        parser.error("Run preset creation in a background Blender process")
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.preferences.addon_enable(module="rigify")
    from rigify.metarigs import human

    meta = bpy.data.objects.new("Metarig", bpy.data.armatures.new("Metarig"))
    bpy.context.collection.objects.link(meta)
    meta.select_set(True)
    bpy.context.view_layer.objects.active = meta
    human.create(meta)
    bpy.ops.object.mode_set(mode="OBJECT")
    if "FINISHED" not in bpy.ops.pose.rigify_generate():
        raise RuntimeError("Rigify generation failed")
    control = meta.data.rigify_target_rig
    export = build_export_rig(control, args.preset)
    # Check that a posed IK control moves the corresponding hand and socket,
    # including the selective FP skeleton where the original parent is absent.
    hand = control.pose.bones["hand_ik.L"]
    rest = export.pose.bones["hand.L"].matrix.translation.copy()
    hand.location.x += 0.1
    bpy.context.view_layer.update()
    world = export.pose.bones["socket_hand_l"].matrix.translation.copy()
    expected = control.pose.bones["DEF-hand.L"].matrix.translation
    if (world - rest).length < 0.02 or (world - expected).length > 0.0001:
        raise RuntimeError("Left hand IK did not propagate to the export socket")
    hand.location.x -= 0.1
    bpy.context.view_layer.update()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    bpy.ops.wm.save_as_mainfile(filepath=str(args.output.resolve()), compress=True)
    print(f"preset={args.preset} control={len(control.data.bones)} export={len(export.data.bones)} "
          f"left_socket_pose_displacement_m={(world-rest).length:.6f}")


if __name__ == "__main__":
    main()
