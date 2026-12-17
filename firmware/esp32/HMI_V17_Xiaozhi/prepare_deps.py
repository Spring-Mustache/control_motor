"""Fetch only the pinned display dependencies; never flash hardware."""
from pathlib import Path
import subprocess
root = Path(__file__).resolve().parent / "deps"
root.mkdir(exist_ok=True)
for name, repo, tag in (
    ("GFX", "Adafruit-GFX-Library", "1.12.6"),
    ("ILI9341", "Adafruit_ILI9341", "1.6.2"),
    ("BusIO", "Adafruit_BusIO", "1.16.2"),
):
    dst = root / name
    if not dst.exists():
        subprocess.run(["git", "clone", "--depth", "1", "--branch", tag,
                        f"https://github.com/adafruit/{repo}.git", str(dst)], check=True)
    def git(*args):
        return subprocess.check_output(["git", "-C", str(dst), *args], text=True).strip()
    if git("status", "--porcelain") or git("rev-parse", "HEAD") != git("rev-parse", f"refs/tags/{tag}^{{commit}}"):
        raise SystemExit(f"Dependency {name} differs from clean tag {tag}; not overwriting")
    print(name, tag, git("rev-parse", "HEAD"))
