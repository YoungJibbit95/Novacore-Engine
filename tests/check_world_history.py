"""Replay the production resolve and lighting math and validate the Vulkan variants without a device."""

import argparse
import collections
import itertools
import json
from pathlib import Path
import re
import subprocess as sp
import tempfile

ROOT = Path(__file__).resolve().parents[1]
HISTORY = ROOT / "shaders/vulkan/postprocessing/history"


def cpp(text):
    text = re.sub(r"ivec2\[4\]\(([^\n]+)\);", r"{\1};", text)
    return re.sub(r"(?<![\w.])(\d+\.\d+(?:[Ee][+-]?\d+)?|\d+[Ee][+-]?\d+)(?![\w.])", r"\1f", text)


def replay(work, compiler):
    shader = (HISTORY / "world_history.comp").read_text()
    resolve = (HISTORY / "reprojection.glsl").read_text()
    functions = shader[shader.index("float viewDepth("):shader.index("vec2 sceneUv(")]
    body = shader[shader.index("ivec2 extent = textureSize("):]
    (work / "resolve.inc").write_text(cpp(functions + resolve + "\nvoid run(ivec2 pixel) {\n" + body))
    mist = (HISTORY / "local_mist.glsl").read_text()
    (work / "mist.inc").write_text(cpp(mist[mist.index("float bankDensity("):]))
    for name in ("world_history_runtime", "local_mist"):
        binary = work / (name + ".exe")
        sp.run([compiler, "-std=c++23", "-O2", "-ffp-contract=off", "-I", work,
                "-I", ROOT / "engine/src", "-I", ROOT / "engine/include",
                ROOT / "tests/fixtures" / (name + ".cpp"), "-o", binary], cwd=work, check=True)
        sp.run([binary], cwd=work, check=True)


def validate(work, debug, mist, flags):
    target = work / "history.spv"
    options = list(flags)
    if debug:
        options.append("-DNOVACORE_HISTORY_DEBUG=1")
    if mist:
        options.append("-DNOVACORE_LOCAL_MIST=1")
    sp.run(["glslc", "-O", *options, HISTORY / "world_history.comp", "-o", target], check=True)
    sp.run(["spirv-val", "--target-env", "vulkan1.0", target], check=True)
    info = json.loads(sp.check_output(["spirv-cross", target, "--reflect"]))
    entries = [(p["mode"], p["workgroup_size"]) for p in info["entryPoints"]]
    if entries != [("comp", [8, 8, 1])]:
        raise ValueError(entries)
    wanted = [(0, i, "sampler2D") for i in range(3)] + [(0, 3, "rgba16f")]
    if debug:
        wanted.append((0, 4, "rgba16f"))
    if mist:
        wanted += [(1, 0, "ubo"), (1, 1, "sampler2D"), (1, 2, "sampler2D")]
        block, = info["ubos"]
        if block["block_size"] != 176 or [m["offset"] for m in info["types"][block["type"]]["members"]] != [0,64,80,96,112,128,144,160]:
            raise ValueError("Shadow receiver ABI")
    got = [(x["set"], x["binding"], "ubo" if g == "ubos" else x.get("format", x["type"]))
           for g in ("textures", "images", "ubos", "ssbos") for x in info.get(g, ())]
    if sorted(got) != wanted or not all(i.get("writeonly") for i in info["images"]):
        raise ValueError(got)
    constants = [c["id"] for c in info.get("specialization_constants", ())]
    if constants != ([0] if debug else []):
        raise ValueError(constants)
    push, = info["push_constants"]
    fields = info["types"][push["type"]]["members"]
    if [(m["offset"], m["type"]) for m in fields] != [(0, "mat4")] + [
            (v, "vec4") for v in range(64, 128 if mist else 112, 16)]:
        raise ValueError(fields)
    counts = collections.Counter(re.findall(r"\bOp\w+", sp.check_output(["spirv-dis", target], text=True)))
    if counts["OpControlBarrier"] != int(mist) or counts["OpImageWrite"] != 1 + int(debug):
        raise ValueError("Check workgroup participation and write destinations")
    print("debug", debug, "mist", mist, "ops", sum(counts.values()), "gathers", counts["OpImageGather"], *flags)
    return {k: v for k, v in counts.items() if k.startswith("OpImage") and k != "OpImageWrite"}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temp:
        work = Path(temp).resolve()
        modes = [[]]
        # Include locally enabled shader experiments if the entry exposes them.
        defines = re.findall(r"^#ifndef (NOVACORE_HISTORY_\w+)", (HISTORY / "world_history.comp").read_text(), re.M)
        if defines:
            modes += [[f"-D{key}={flag}" for key, flag in zip(defines, bits)]
                      for bits in itertools.product((0, 1), repeat=len(defines))]
        for flags in modes:
            for mist in (False, True):
                normal = validate(work, False, mist, flags)
                if validate(work, True, mist, flags) != normal:
                    raise ValueError("Debug view must not sample additional resources")
        replay(work, args.compiler)


if __name__ == "__main__":
    main()
