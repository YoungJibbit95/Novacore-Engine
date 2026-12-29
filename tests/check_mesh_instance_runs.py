"""Replay mesh compaction in isolation. Device work requires explicit --vulkan."""

import argparse
from collections import Counter
import csv
import hashlib
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SHADERS = ROOT / "shaders/vulkan"
RENDER = Path("engine/src/render")
MESH = RENDER / "vulkan/passes/mesh"
MODULE = "mesh_cull.comp"
HIZ = "NOVACORE_MESH_HIZ_REFINE"
RUNS = "NOVACORE_MESH_INSTANCE_RUNS"
MODES = {(0, 0): "control", (0, 1): "instances",
         (1, 0): "refined", (1, 1): "refined_instances"}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def producer_contract(root):
    # These are review tripwires for the implication used by meshInstanceLink.
    # Resource equality is proven by the producer, not inferred from slot IDs.
    mesh = root / MESH
    shadows = mesh.parent / "shadows"

    def contains(path, *tokens):
        body = re.sub(r"\s+", "", path.read_text(encoding="utf-8"))
        for token in tokens:
            require(re.sub(r"\s+", "", token) in body, f"Recheck instancing contract in {path}: {token}")

    contains(mesh / "GpuMeshDraws.cpp",
             "if (!features.drawIndirectFirstInstance) return 0;",
             "meshCullCandidate(clip, range.bounds, range.indices, firstInstance, allowHiZ)",
             "meshDrawSlice(first, span.count, maxDrawCount_, compactionActive())",
             "if (drawCount_) { markMeshRun(runStarts_, first); drawCount_(")
    contains(mesh / "MeshPass.cpp",
             "const bool batchWorld = world && resources.indirect && resources.instances;",
             "const bool canBatchAsset = batchWorld && worldVariant.instanced;",
             "const bool instanceAvailable = canBatchAsset && resources.instances->hasSpace();",
             "instanceAvailable ? resources.instances->nextIndex() : dynamicInstance",
             "const bool instanced = indirect && instanceAvailable;",
             "const MeshBatchState state{pipeline, vertexBuffer.buffer, indices.buffer,",
             "textured ? materials.get() : nullptr, textured ? primitive.materialIndex : -1,",
             "bool operator==(const MeshBatchState&) const = default;",
             "if (instanced) resources.instances->write(constants, dynamicInstance);",
             "if (!instanced || !pending.extend(state, indirect))",
             "resources.indirect->draw(commandBuffer, indirect);")
    contains(shadows / "DirectionalShadowPass.cpp",
             "const bool batchMeshes = indirect && instances && directionalShadowMap.supportsMeshInstances();",
             "const bool instanceAvailable = batchMeshes && instances->hasSpace();",
             "instanceAvailable ? instances->nextIndex() : 0U",
             "if (batch && instanceAvailable)", "instances->writeShadow(lightFromLocal);",
             "const std::pair state{vertices.buffer, indices.buffer};", "if (!pending.extend(state, batch))",
             "indirect->draw(command, batch);")
    contains(mesh / "MeshInstanceStream.hpp", "used_ < kMeshCommandCapacity", "nextIndex() const { return used_; }")
    contains(mesh / "MeshInstanceStream.cpp", "sizeof(row) * used_++;", "sizeof(MeshInstanceData) * used_++;")
    contains(mesh.parents[1] / "pipelines/MeshPipelines.cpp",
             "{1, sizeof(MeshInstanceData), VK_VERTEX_INPUT_RATE_INSTANCE}")
    contains(shadows / "VulkanDirectionalShadowMap.cpp",
             "{1, sizeof(detail::MeshInstanceData), VK_VERTEX_INPUT_RATE_INSTANCE}",
             "const VkBuffer buffers[]{vertices, instances};")
    shaders = root / "shaders/vulkan"
    for path in [*shaders.glob("world_mesh*"), shaders / "shadow_mesh_instanced.vert"]:
        require(not re.search(r"\bgl_(DrawID|BaseInstance|BaseVertex|PrimitiveID)", path.read_text(encoding="utf-8")),
                f"Recheck command-dependent shader input in {path}")


def make_driver(args, work, vulkan):
    producer = (args.engine_root / MESH / "MeshPass.cpp").read_text(encoding="utf-8")
    start = producer.index("struct MeshBatchState {")
    state = producer[start:producer.index("\n};", start) + 3]
    (work / "mesh_batch_state.inc").write_text(state, encoding="utf-8")
    source = (SHADERS / MODULE).read_text(encoding="utf-8")
    body = source[source.index("uint throughBit("):]
    require(body.count("barrier();") == 2 and body.count("void main()") == 1, "unexpected shader rendezvous")
    for old, new in (("void main()", "Lane dispatch(uint invocation)"),
                     ("gl_GlobalInvocationID.x", "invocation"),
                     ("gl_LocalInvocationID.x", "(invocation & 63u)"),
                     ("gl_WorkGroupID.x", "(invocation >> 6u)"),
                     ("shared ", ""),
                     ("barrier();", "co_await std::suspend_always{};"),
                     ("return;", "co_return;")):
        body = body.replace(old, new)
    (work / "mesh_runs.inc").write_text(body, encoding="utf-8")
    program = work / ("mesh_device.exe" if vulkan else "mesh_cpu.exe")
    compile_flags = [args.compiler, "-std=c++23", "-O1", "-I", work, "-I", SHADERS,
                     "-I", args.engine_root / MESH, "-I", args.engine_root / "engine/include",
                     "-I", args.engine_root / RENDER]
    libraries = []
    if vulkan:
        compile_flags.append("-DMESH_TEST_VULKAN=1")
        if os.name == "nt":
            sdk = Path(os.environ["VULKAN_SDK"])
            compile_flags.extend(["-I", sdk / "Include"])
            libraries.append(sdk / "Lib/vulkan-1.lib")
        else:
            libraries.append("-lvulkan")
    subprocess.run([*compile_flags, ROOT / "tests/fixtures/mesh_instance_runs.cpp",
                    *libraries, "-o", program], check=True, cwd=work)
    return program


def variants(args, work):
    # A shallow CI checkout can dispatch with just glslc and the Vulkan SDK.
    # Archiving overlays always requires the original and a full ABI check.
    if args.reference_dir:
        sys.dont_write_bytecode = True
        sys.path.insert(0, str(args.engine_root / "tests"))
        from check_mesh_hiz import layout
    else:
        print("Device-only check without historical binary or reflection")

    layouts = []
    modules = {}
    for refine in (0, 1):
        hiz = [f"-D{HIZ}=1"] if refine else []
        blobs = {}
        for name, folder, extra in (("original", args.reference_dir, []), ("default", SHADERS, []),
                                    ("off", SHADERS, [f"-D{RUNS}=0"]), ("on", SHADERS, [f"-D{RUNS}=1"])):
            if folder is None:
                continue
            path = work / f"{refine}_{name}.spv"
            includes = [] if name == "original" else ["-I", args.engine_root / "shaders/vulkan"]
            subprocess.run(["glslc", "-O", *hiz, *extra, *includes, folder / MODULE, "-o", path],
                           check=True, cwd=work)
            if args.reference_dir:
                subprocess.run(["spirv-val", "--target-env", "vulkan1.0", path], check=True, cwd=work)
                layouts.append(layout(path))
                assembly = subprocess.check_output(["spirv-dis", path], text=True)
                require(assembly.count("OpControlBarrier") == 2, f"changed barriers in {path}")
            blobs[name] = path.read_bytes()
            print("hiz", refine, name, hashlib.sha256(blobs[name]).hexdigest(), len(blobs[name]))
            if name in ("off", "on"):
                modules[refine, int(name == "on")] = path
        require(blobs["default"] == blobs["off"], "run coalescing active by default")
        if args.reference_dir:
            require(blobs["original"] == blobs["default"], "changed default SPIR-V")
        require(blobs["on"] != blobs["off"], "missing run coalescing")
    if layouts:
        require(all(item == layouts[0] for item in layouts), "changed mesh descriptor layout")
    require(len({module.read_bytes() for module in modules.values()}) == 4, "missing shader permutation")
    return modules


def inspect_capture(folder, report, *, verbose=True):
    """Audit the CPU resource labels independently of the unlabelled GLSL stream."""
    stamp, n, compact, calls = map(int, (folder / "finished.txt").read_text().split())
    require(int(folder.name) == stamp and 0 < n <= 16384 and compact in (0, 1) and 0 < calls <= n,
            f"invalid receipt in {folder}")
    data, diag, depth = [(folder / f"binding{i}.bin").read_bytes() for i in (0, 2, 3)]
    require(len(data) == 2064 + n * 112 and len(diag) == n * 8, "wrong binding sizes")
    require(struct.unpack_from("<4I", data) == ((n + 63) // 64, 1, 1, n), "wrong header")
    require(depth == bytes(4) or (len(depth) == 16 + 10923 * 4 and struct.unpack_from("<I", depth)[0] == 1),
            "wrong Hi-Z packet")
    if len(depth) > 4:
        width, height, contributors = struct.unpack_from("<3I", depth, 4)
        require(width and height and 1 <= contributors <= 128, "invalid active Hi-Z packet")
    mask = int.from_bytes(data[16:2064], "little")
    if compact:
        require(mask.bit_count() == calls and not (mask >> n) and
                all(mask & (1 << i) for i in range(0, n, 64)), "invalid run starts")
    else:
        require(not mask, "unexpected mask in non-Count capture")
    with (folder / "resources.tsv").open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream, delimiter="\t", quoting=csv.QUOTE_NONE))
    require(len(rows) == n, "missing labels")
    previous = None
    linked = Counter()
    visible = indices = index_bytes = rejected_indices = occluded = 0
    for i, row in enumerate(rows):
        first, count, instance, flags = struct.unpack_from("<4I", data, 2064 + 112 * i + 96)
        rejected, hiz = struct.unpack_from("<2I", diag, 8 * i)
        label = f"{stamp}/{i}"
        require(int(row["slot"]) == i and count and first + count <= int(row["chosen"]) and
                flags in (0, 1, 3) and instance < 16384 and row["pass"] in ("world", "shadow", "view") and
                row["bits"] in ("16", "32"), f"unexpected draw {label}")
        require(rejected in (0, count) and hiz <= 1 and (not rejected or flags & 1) and
                (not hiz or (rejected and flags == 3 and len(depth) > 4)), f"invalid decision {label}")
        if not compact or mask & (1 << i) or rejected:
            previous = None
        if rejected:
            rejected_indices += rejected
            occluded += hiz
            continue
        visible += 1
        indices += count
        index_bytes += count * int(row["bits"]) // 8
        resource = tuple(row[k] for k in ("pass", "key", "asset", "primitive", "material",
                                           "tier", "bits", "full", "chosen"))
        if previous and previous[:3] == (first, count, instance):
            require(previous[3] == resource and row["pass"] != "view",
                    f"unsafe candidate {label}: {previous[3]} versus {resource}")
            linked[row["pass"]] += 1
        previous = first, count, instance + 1, resource
    saved = sum(linked.values())
    before = visible if compact else n
    report.append(dict(submitted=stamp, compact=compact, calls=calls, candidates=n, visible=visible,
                       rejected=n - visible, occluded=occluded, rejected_indices=rejected_indices,
                       records_before=before, records_after=before - saved,
                       saved_world=linked["world"], saved_shadow=linked["shadow"],
                       visible_indices=indices, logical_index_bytes=index_bytes))
    if verbose:
        print("links", stamp, "world", linked["world"], "shadow", linked["shadow"])
    return stamp, (calls, visible, before - saved, saved, indices)


def counterexamples(work):
    """Prove that a malformed producer cannot get a clean resource audit."""
    folder = work / "1"
    folder.mkdir()
    n = 66
    data = bytearray(2064 + n * 112)
    struct.pack_into("<4I", data, 0, 2, 1, 1, n)
    data[16] = data[24] = 1
    for i in range(n):
        # cull=0, no Hi-Z packet. Every command survives.
        struct.pack_into("<4I", data, 2064 + 112 * i + 96, 0, 9, i, 0)
    (folder / "finished.txt").write_text("1 66 1 2\n", encoding="ascii")
    (folder / "binding0.bin").write_bytes(data)
    (folder / "binding2.bin").write_bytes(bytes(8 * n))
    (folder / "binding3.bin").write_bytes(bytes(4))
    header = "slot pass key asset primitive material requested tier bits full chosen".split()
    rows = [[str(i), "world", "12", "tree", "0", "7", "1", "1", "16", "21", "9"] for i in range(n)]

    def labels():
        with (folder / "resources.tsv").open("w", encoding="utf-8", newline="") as stream:
            csv.writer(stream, delimiter="\t").writerows([header, *rows])

    def reject(reason):
        try:
            inspect_capture(folder, [], verbose=False)
        except ValueError as exc:
            require(reason in str(exc), f"wrong reason for rejection: {exc}")
        else:
            raise AssertionError(f"unnoticed mutation: {reason}")

    for name, value in (("pass", "shadow"), ("key", "13"), ("asset", "rock"),
                        ("primitive", "1"), ("material", "8"), ("tier", "0"), ("bits", "32")):
        column = header.index(name)
        old = rows[32][column]
        rows[32][column] = value
        labels()
        reject("unsafe candidate 1/32")
        rows[32][column] = old
    labels()
    data[24] = 2  # same number of starts, missing the 64-lane boundary
    (folder / "binding0.bin").write_bytes(data)
    reject("invalid run starts")
    data[24] = 1
    (folder / "binding0.bin").write_bytes(data)
    (folder / "binding2.bin").write_bytes(struct.pack("<2I", 9, 1) + bytes(8 * (n - 1)))
    reject("invalid decision")
    (folder / "binding2.bin").write_bytes(bytes(8 * n))
    result = inspect_capture(folder, [], verbose=False)
    require(result == (1, (2, n, 2, 64, 9 * n)), "counterexample control")
    return {folder: result}


def folders(root):
    root = root.resolve()
    paths = [root] if (root / "finished.txt").is_file() else sorted(p for p in root.iterdir() if p.is_dir())
    require(paths, "no retired captures")
    return {p.name: p for p in paths}


def compare_capture(left, right):
    # Binding 1 changes by design. The other three bindings and the resource
    # order must be identical for a command-only experiment at fixed Hi-Z.
    require(left != right, "comparing a capture with itself")
    for item in ("finished.txt", "resources.tsv", "binding0.bin", "binding2.bin", "binding3.bin"):
        a = (left / item).read_bytes()
        b = (right / item).read_bytes()
        if a != b:
            offset = next((i for i, pair in enumerate(zip(a, b)) if pair[0] != pair[1]), min(len(a), len(b)))
            raise ValueError(f"{left.name}/{item}: first difference at byte {offset}")


def replay(command, work, captures):
    result = subprocess.run([*command, *captures], cwd=work, stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT, text=True)
    out = result.stdout
    print(out, end="")
    result.check_returncode()
    require(not re.search(r"Validation Error|ERROR / SPEC|VUID-", out, re.I), "Vulkan validation failed")
    got = {}
    for line in out.splitlines():
        if line.startswith("frame "):
            stamp, *stats = map(int, line.split()[1::2])
            require(stamp not in got, "duplicate replay frame")
            got[stamp] = tuple(stats)
    require(got == dict(captures.values()), "resource audit disagrees with command replay")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine-root", type=Path, default=ROOT, help="Checkout with unchanged private headers")
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--build-dir", type=Path, help="Existing parent for temporary output")
    parser.add_argument("--reference-dir", type=Path, help="Independent original mesh_cull.comp and mesh_hiz.glsl")
    parser.add_argument("--variants-dir", type=Path, help="New folder for four validated shader overlays")
    parser.add_argument("--replay", type=Path, help="Retired submissions directory, or one numbered subdirectory")
    parser.add_argument("--compare-replay", type=Path, help="Matching captures with only instancing switched")
    parser.add_argument("--report-csv", type=Path, help="New per-submission command and index work report")
    parser.add_argument("--capture-hiz", type=int, choices=(0, 1), help="Hi-Z mode that generated captured decisions")
    parser.add_argument("--vulkan", action="store_true", help="Also dispatch the validated SPIR-V modules")
    args = parser.parse_args()
    args.engine_root = args.engine_root.resolve()
    if args.variants_dir and not args.reference_dir:
        parser.error("--variants-dir requires --reference-dir")
    if (args.compare_replay or args.report_csv) and not args.replay:
        parser.error("--compare-replay and --report-csv require --replay")
    if args.report_csv and args.report_csv.exists():
        parser.error("choose a new --report-csv")
    if args.vulkan and args.replay and args.capture_hiz is None:
        parser.error("device replay requires --capture-hiz")
    if args.reference_dir:
        args.reference_dir = args.reference_dir.resolve()
        if (args.reference_dir == SHADERS or not (args.reference_dir / "mesh_hiz.glsl").is_file() or
                (args.reference_dir / MODULE).read_bytes() == (SHADERS / MODULE).read_bytes()):
            parser.error("supply the independent, pre-change shader pair")
    if args.variants_dir and args.variants_dir.exists():
        parser.error("choose a new --variants-dir")
    producer_contract(args.engine_root)
    captures = {}
    report = []
    if args.replay:
        paths = folders(args.replay)
        captures = {p: inspect_capture(p, report) for p in paths.values()}
        require(len({item[0] for item in captures.values()}) == len(paths), "duplicate submission")
        if args.compare_replay:
            other = folders(args.compare_replay)
            require(other.keys() == paths.keys(), "different retired submissions")
            for name in paths:
                compare_capture(paths[name], other[name])
    with tempfile.TemporaryDirectory(dir=args.build_dir) as temporary:
        work = Path(temporary).resolve()
        driver = make_driver(args, work, False)
        replay([driver], work, counterexamples(work))
        if captures:
            replay([driver], work, captures)
        modules = variants(args, work) if args.reference_dir or args.vulkan else {}
        if args.vulkan:
            driver = make_driver(args, work, True)
            for (refine, combine), path in modules.items():
                print("dispatch", MODES[refine, combine])
                replay([driver, path, str(combine)], work, captures if refine == args.capture_hiz else {})
        if args.variants_dir:
            args.variants_dir.mkdir(parents=True, exist_ok=False)
            for mode, path in modules.items():
                dest = args.variants_dir / MODES[mode] / (MODULE + ".spv")
                dest.parent.mkdir()
                dest.write_bytes(path.read_bytes())
    if args.report_csv:
        with args.report_csv.open("x", encoding="utf-8", newline="") as stream:
            writer = csv.DictWriter(stream, fieldnames=list(report[0]))
            writer.writeheader()
            writer.writerows(sorted(report, key=lambda row: row["submitted"]))


if __name__ == "__main__":
    main()
