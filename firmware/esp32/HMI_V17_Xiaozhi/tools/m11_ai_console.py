#!/usr/bin/env python3
"""Forwarding wrapper to canonical tools/capture/esp32_hmi_console.py inside control_motor."""
from pathlib import Path
import runpy
import sys

TARGET = Path(__file__).resolve().parents[4] / "tools" / "capture" / "esp32_hmi_console.py"
if __name__ == "__main__":
    sys.path.insert(0, str(TARGET.parent))
    runpy.run_path(str(TARGET), run_name="__main__")
