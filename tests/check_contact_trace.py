"""Replay contact_trace.glsl against analytic surfaces with real camera jitter."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from check_world_history import HISTORY, ROOT, cpp


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path)
    args = parser.parse_args()
    fixtures = ROOT / "tests/fixtures"
    compiler = shutil.which("clang++")
    if not compiler:
        raise RuntimeError("clang++ required for ext_vector_type")
    vectors = (fixtures / "world_history_runtime.cpp").read_text()
    shader = (HISTORY / "world_history.comp").read_text()
    projection = shader[shader.index("float viewDepth("):shader.index("vec3 normalFromDepth(")]
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        (work / "vectors.inc").write_text(vectors[vectors.index("namespace {"):vectors.index("struct Camera {")])
        (work / "projection.inc").write_text(cpp(projection))
        # Also drive the live receiver path, including the HDR half-float
        # material contract and the shadow-camera ray basis.
        pose = (fixtures / "pose_history.cpp").read_text()
        vectors = pose[pose.index("uint packHalf2x16"):pose.index("uint flags;")]
        code = (HISTORY.parent.parent / "lighting/contact_solar.glsl").read_text()
        for component in ("work", "trace", "stability"):
            code += "\n" + (HISTORY / ("contact_" + component + ".glsl")).read_text()
        # Replay the actual material writes, including the direct box UBO,
        # the instance receiver and both mesh flags, before the compute pass.
        mesh = (HISTORY.parent.parent / "world_mesh_frag.glsl").read_text()
        box = (HISTORY.parent.parent / "world_box_shadowed.frag").read_text()
        m = mesh.index("if ((v_dynamic &")
        b = box.index("float hint = linearHdr")
        (work / "mesh_tag.inc").write_text(cpp(mesh[m:mesh.index("out_color =", m)]).rstrip()+"\n")
        (work / "box_tag.inc").write_text(cpp(box[b:box.index("out_color =", b)]).rstrip()+"\n")
        body = shader[shader.index("#ifdef NOVACORE_HISTORY_CONTACT",shader.index("vec3 result = source.rgb")):shader.index("if (reusable && z < 65.0")]
        entry = ("\n#define NOVACORE_HISTORY_CONTACT 1\n"
                 "vec3 shade(ivec2 pixel, ivec2 extent, vec4 source, float raw, int contactLevel) {\n"
                 "vec3 result = source.rgb; float z = viewDepth(raw); vec2 uv = (vec2(pixel)+.5f)/vec2(extent);\n"
                 "float historyClass, contactShare, contactAttenuation;\n" + body + "return result;\n}\n")
        (work / "contact.inc").write_text(vectors + cpp(code + entry))
        exe = work / ("trace.exe" if os.name == "nt" else "trace")
        subprocess.run([compiler, "-std=c++23", "-O2", "-ffp-contract=off",
                        "-I", work, "-I", ROOT / "engine/src", "-I", ROOT / "engine/include",
                        fixtures / "contact_trace.cpp", "-o", exe], cwd=work, check=True)
        subprocess.run([exe], cwd=work, check=True)


if __name__ == "__main__":
    main()
