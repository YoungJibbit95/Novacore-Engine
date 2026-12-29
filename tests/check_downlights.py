"""Evaluate the production lamp profile and reflected position on CPU."""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
src = root / "shaders/vulkan"
if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        stage = (src / "planar_capture.frag").read_text(encoding="utf-8")
        glass = stage[stage.index("    vec3 point = v_world_position;"):stage.index("    vec2 uv =")]
        if stage.index("glassEmission = lanternGlass(") > stage.index(" discard;"):
            raise AssertionError("mirror clip must follow pane gradients")
        loop = glass + stage[stage.index("    for (int i = 0;"):stage.index("    float metal =")]
        for name, code in (("mirror.inc", loop),
                           ("downlight.inc", (src / "lighting/downlight.glsl").read_text(encoding="utf-8"))):
            code = re.sub(r"(?<![\w.])(\d+\.\d+|\d+e-\d+)(?![\w.])", r"\1F", code)
            (work / name).write_text(code, encoding="utf-8")
        exe = work / "downlights.exe"
        subprocess.run(["clang++", "-std=c++23", "-O2", "-I", src, "-I", work,
                        root / "tests/fixtures/downlights.cpp", "-o", exe], cwd=work, check=True)
        subprocess.run([exe], check=True)
