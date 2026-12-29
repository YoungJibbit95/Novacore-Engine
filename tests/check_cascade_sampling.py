"""Run the production shadow receivers with two CPU maps and validate Vulkan variants."""

import argparse
from pathlib import Path
import tempfile

import check_sun_contacts as contacts


def shaders(args, work):
    contacts.stage(args, work / "source")
    count = 0
    for entry in contacts.STAGES:
        variants = [()]
        if "textured" in entry:
            variants.extend([("-DNOVACORE_MESH_SKY_CONTACT=0",),
                             ("-DNOVACORE_MESH_SHARED_GGX=1",),
                             ("-DNOVACORE_REFERENCE_LOOK=0",)])
        for config in variants:
            control = None
            for name, mode in contacts.MODES.items():
                flags = config
                if mode is not None:
                    flags += tuple(f"-D{key}={value}" for key, value in zip(contacts.OPTIONS, mode))
                _, stats = contacts.compile_stage(work, entry, flags)
                if name == "default":
                    control = stats
                    print(entry, *config, stats["sha256"], flush=True)
                if name == "control" and stats["sha256"] != control["sha256"]:
                    raise ValueError(f"{entry} {config} changed receiver defaults")
                if any(stats[k] != control[k] for k in ("layout", "image_ops")):
                    raise ValueError(f"{entry} {flags} changed sampler layout or texture work")
                count += 1
    print(f"{count} Vulkan receivers compiled, validated and reflected")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--cpu-only", action="store_true")
    parser.add_argument("--build-dir", type=Path)
    args = parser.parse_args()
    args.engine_root = contacts.ROOT
    args.lighting_root = None
    with tempfile.TemporaryDirectory(dir=args.build_dir) as directory:
        work = Path(directory).resolve()
        contacts.cpu(args, work, cascades=True)
        if not args.cpu_only:
            shaders(args, work)


if __name__ == "__main__":
    main()
