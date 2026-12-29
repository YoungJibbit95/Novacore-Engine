"""Replay contact lighting with both WorldHistory resolves on the CPU."""

import argparse
from pathlib import Path
import subprocess
import tempfile

from check_world_history import HISTORY, ROOT, cpp


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    args = parser.parse_args()
    fixtures = ROOT / "tests/fixtures"
    runtime = (fixtures / "world_history_runtime.cpp").read_text(encoding="utf-8")
    shader = (HISTORY / "world_history.comp").read_text(encoding="utf-8")
    view = shader[shader.index("float viewDepth("):shader.index("vec2 sceneUv(")]
    resolve = (HISTORY / "reprojection.glsl").read_text(encoding="utf-8")
    contact = (HISTORY / "contact_stability.glsl").read_text(encoding="utf-8")
    state = shader[shader.index("float contactAttenuation"):shader.index('#include "reprojection.glsl"')]
    with tempfile.TemporaryDirectory(dir=args.build_dir) as folder:
        work = Path(folder).resolve()
        # Reuse the same simulated texture fetches and vector operations.
        preamble = runtime[:runtime.index("namespace normal {")]
        # Drive both production call sites with a controlled ray result.
        programs = (view + contact + "\nnamespace control {\n" + resolve +
                    "\n}\n#define NOVACORE_HISTORY_CONTACT 1\nnamespace candidate {\n" +
                    "#ifdef NOVACORE_HISTORY_CONTACT\n" + state + resolve + "\n}\n}\n")
        (work / "contact.inc").write_text(preamble + cpp(programs), encoding="utf-8")
        binary = work / "contact_stability.exe"
        subprocess.run([args.compiler, "-std=c++23", "-O1", "-ffp-contract=off", "-I", work,
                        "-I", ROOT / "engine/src", "-I", ROOT / "engine/include",
                        fixtures / "contact_stability.cpp", "-o", binary], cwd=work, check=True)
        subprocess.run([binary], cwd=work, check=True)


if __name__ == "__main__":
    main()
