"""Compile the native-resolution CACAO Q2 stages using the upstream descriptor layout."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("source", type=Path, help="FidelityFX-CACAO locked checkout")
parser.add_argument("output", type=Path)
parser.add_argument("--dxc", default="dxc")
parser.add_argument("--spirv-val", default="spirv-val")
args = parser.parse_args()
revision = subprocess.check_output(["git", "-C", args.source, "rev-parse", "HEAD"], text=True).strip()
if revision != "0ddca95e6714727a252ead345591ca8f2598f261":
    parser.error("CACAO checkout differs from DEPENDENCY_LOCK.json")
shader = args.source / "ffx-cacao/src/ffx_cacao.hlsl"
if args.output.exists():
    parser.error('choose a new output directory for this cook')
args.output.parent.mkdir(parents=True, exist_ok=True)
bindings = ["-fvk-s-shift", "0", "0", "-fvk-b-shift", "10", "0",
            "-fvk-t-shift", "20", "0", "-fvk-u-shift", "30", "0"]
with TemporaryDirectory(dir=args.output.parent) as tmp:
    stage_dir = Path(tmp) / 'validated'
    stage_dir.mkdir()
    for stage in ("PrepareNativeDepthsAndMips", "PrepareNativeNormals", "GenerateQ2", "EdgeSensitiveBlur1", "Apply"):
        entry = "FFX_CACAO_" + stage
        output = stage_dir / (entry + ".spv")
        subprocess.run([args.dxc, "-Wno-conversion", "-spirv", "-T", "cs_6_2",
                        "-fspv-target-env=vulkan1.1", *bindings, "-E", entry,
                        "-Fo", output, shader], check=True)
        subprocess.run([args.spirv_val, "--target-env", "vulkan1.1", output], check=True)
        print(entry, output.stat().st_size, "bytes")
    stage_dir.rename(args.output)
