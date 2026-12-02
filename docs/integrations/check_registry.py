"""Verify acquisition pins and normalized license bytes against a studio workspace."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys

LOCK = Path(__file__).with_name("DEPENDENCY_LOCK.json")
STATES = {"DISCOVERED", "DOWNLOADED", "VERIFIED", "CONFIGURED", "BUILT", "ADAPTER_READY",
          "INTEGRATED", "TESTED", "GPU_VALIDATED", "PRODUCTION_READY", "BLOCKED", "REFERENCE_ONLY"}


def validate(records):
    seen = set()
    for item in records:
        for field in ("technology", "category", "priority", "source_repository", "pinned_revision",
                      "license", "local_path", "integration_status", "owning_team",
                      "integration_contract", "build_status", "runtime_status", "test_status"):
            if not isinstance(item.get(field), str) or not item[field].strip():
                raise ValueError(f"missing or invalid field: {field}")
        for field in ("blocking_issues", "next_actions"):
            if not isinstance(item.get(field), list) or not all(isinstance(s, str) and s.strip() for s in item[field]):
                raise ValueError(f"invalid action list: {field}")
        name = item["technology"]
        if name in seen:
            raise ValueError(f"duplicate technology: {name}")
        seen.add(name)
        if not re.fullmatch(r"[a-f0-9]{40}", item["pinned_revision"]):
            raise ValueError(f"{name}: expected a full upstream revision")
        if (item["integration_status"] not in STATES or not isinstance(item.get("license_files"), dict)
                or not item["license_files"]):
            raise ValueError(f"{name}: missing status or license evidence")
        contract = (LOCK.parent / item["integration_contract"]).resolve()
        if not contract.is_relative_to(LOCK.parent.resolve()) or not contract.is_file():
            raise ValueError(f"{name}: missing handoff")
        anchor, separator, relative = item["local_path"].partition(":")
        if (not separator or anchor not in {"workspace", "external", "vcpkg"} or not relative
                or Path(relative).is_absolute() or ".." in Path(relative).parts):
            raise ValueError(f"{name}: invalid source location")
        for path, digest in item["license_files"].items():
            if Path(path).is_absolute() or ".." in Path(path).parts or not re.fullmatch(r"[a-f0-9]{64}", digest):
                raise ValueError(f"{name}: invalid license record {path}")


def verify(item, roots):
    anchor, relative = item["local_path"].split(":", 1)
    directory = (roots[anchor] / relative).resolve()
    if not directory.is_relative_to(roots[anchor]) or not directory.is_dir():
        raise ValueError(f"missing source directory: {directory}")
    if (directory / ".git").exists():
        revision = subprocess.check_output(["git", "-C", directory, "rev-parse", "HEAD"], text=True).strip()
        if revision != item["pinned_revision"]:
            raise ValueError(f"revision differs: {revision}")
        evidence = "Git revision and notices"
    else:
        evidence = "extracted tree notices (source acquisition identity is recorded separately)"
    for path, expected in item["license_files"].items():
        normalized = (directory / path).read_bytes().replace(b"\r\n", b"\n")
        if hashlib.sha256(normalized).hexdigest() != expected:
            raise ValueError(f"notice changed: {path}")
    return evidence


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--workspace", type=Path, help="check the resolved local sources as well")
    parser.add_argument("--external", type=Path, help="default: WORKSPACE/ExternalTechnology")
    parser.add_argument("--vcpkg", type=Path, help="default: WORKSPACE/../vcpkg")
    args = parser.parse_args()
    records = json.loads(LOCK.read_text(encoding="utf-8"))["technologies"]
    validate(records)
    if args.workspace:
        workspace = args.workspace.resolve()
        roots = {"workspace": workspace, "external": (args.external or workspace / "ExternalTechnology").resolve(),
                 "vcpkg": (args.vcpkg or workspace.parent / "vcpkg").resolve()}
        failed = False
        for item in records:
            try:
                print(item["technology"], verify(item, roots))
            except (OSError, ValueError, subprocess.SubprocessError) as error:
                print(item["technology"], str(error), file=sys.stderr)
                failed = True
        if failed:
            return 1
    print(f"Verified {len(records)} integration records")
    return 0


if __name__ == "__main__":
    sys.exit(main())
