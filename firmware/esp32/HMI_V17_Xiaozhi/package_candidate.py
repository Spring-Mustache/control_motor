"""Collect exactly the IDF flash manifest's images without modifying offsets.
CI only; produces a review package, never flashes a device.
"""
import hashlib
import json
from pathlib import Path
import re
import shutil
import sys

def package(build: Path, output: Path, sha: str):
    build = build.resolve()
    if not re.fullmatch(r"[0-9a-f]{40}", sha):
        raise ValueError("expected a full commit SHA")
    manifest = json.loads((build / "flasher_args.json").read_text(encoding="utf-8"))
    entries = manifest["flash_files"]
    if not isinstance(entries, dict) or not entries:
        raise ValueError("missing flash files")
    if manifest.get("extra_esptool_args", {}).get("chip") != "esp32s3":
        raise ValueError("unexpected chip")
    offsets = set()
    images = []
    for address, filename in entries.items():
        offset = int(address, 0)
        rel = Path(filename)
        source = (build / rel).resolve()
        if rel.is_absolute() or ".." in rel.parts or not source.is_relative_to(build):
            raise ValueError("unsafe image path")
        if offset < 0 or offset in offsets or not source.is_file() or not source.stat().st_size:
            raise ValueError("invalid flash image")
        if offset + source.stat().st_size > 16 * 1024 * 1024:
            raise ValueError("image exceeds flash capacity")
        offsets.add(offset)
        images.append((offset, source, rel))
    if offsets != {0x0, 0x8000, 0xe000, 0x10000}:
        raise ValueError(f"unexpected flash layout: {offsets}")
    for (offset, source, _), (following, _, _) in zip(sorted(images), sorted(images)[1:]):
        if offset + source.stat().st_size > following:
            raise ValueError("overlapping images")
    output.mkdir(parents=True, exist_ok=True)
    lines = []
    for offset, source, rel in sorted(images):
        target = output / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, target)
        digest = hashlib.sha256(target.read_bytes()).hexdigest()
        lines.append(f"{digest}  {rel.as_posix()}\n")
        print(hex(offset), rel.as_posix(), target.stat().st_size, digest)
    shutil.copyfile(build / "flasher_args.json", output / "flasher_args.json")
    (output / "SOURCE_SHA.txt").write_text(sha + "\n", encoding="ascii")
    (output / "SHA256SUMS.txt").write_text("".join(lines), encoding="ascii")

if __name__ == "__main__":
    package(Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3])
