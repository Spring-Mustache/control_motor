#!/usr/bin/env python3
"""Auto-reconnecting USB CDC console & log capture for ESP32 HMI (inside control_motor)."""
from __future__ import annotations

import argparse
import getpass
from pathlib import Path
import queue
import sys
import threading
import time
import serial

REPO_ROOT = Path(__file__).resolve().parents[2]


def default_log_path(milestone: str = "m11") -> Path:
    stamp = time.strftime("%Y%m%d")
    log_dir = REPO_ROOT / "logs" / milestone
    log_dir.mkdir(parents=True, exist_ok=True)
    return log_dir / f"esp32_hmi_{stamp}.log"


def open_port(port: str, baud: int) -> serial.Serial:
    ser = serial.Serial()
    ser.port = port
    ser.baudrate = baud
    ser.timeout = 0.2
    ser.dtr = True
    ser.rts = False
    ser.open()
    return ser


def main() -> int:
    ap = argparse.ArgumentParser(
        description="ESP32 HMI USB CDC console (auto-reconnect, logs inside control_motor/logs/)"
    )
    ap.add_argument("--port", default="COM3", help="Serial port (default: COM3)")
    ap.add_argument("--baud", type=int, default=115200, help="Baud rate (default: 115200)")
    ap.add_argument(
        "--log",
        default="",
        help="Optional log file path (default: logs/m11/esp32_hmi_YYYYMMDD.log inside control_motor)",
    )
    ap.add_argument("--no-log", action="store_true", help="Disable file logging")
    ap.add_argument(
        "--auto-diag",
        action="store_true",
        help="Automatically send DIAG once connected so board reports fw=<sha> and live status",
    )
    args = ap.parse_args()

    cmd_q: "queue.Queue[str]" = queue.Queue()
    stop_evt = threading.Event()

    def stdin_worker() -> None:
        print(
            "[CONSOLE MODE] Da nap xong (hoac dang ket noi). Cua so nay giu mo de xem log & go lenh.\n"
            "Lenh nhanh: diag | vol <0..100> | talk | stop | cancel | ai | home | live | usb | wifi\n"
            "Go 'quit' (hoac nhan Ctrl+C) de thoat ve PowerShell."
        )
        while not stop_evt.is_set():
            try:
                line = input()
            except EOFError:
                stop_evt.set()
                break
            s = line.strip()
            if not s:
                continue
            low = s.lower()
            if low in ("quit", "exit", "q"):
                stop_evt.set()
                break
            if low == "wifi":
                ssid = input("Wi-Fi 2.4GHz SSID: ").strip()
                if not ssid:
                    continue
                pw = getpass.getpass("Wi-Fi password (khong hien): ")
                cmd_q.put(f"WIFI {ssid}|{pw}")
                continue
            cmd_q.put(s.upper() if not s.startswith(("WIFI ", "H1,")) else s)

    t = threading.Thread(target=stdin_worker, daemon=True)
    t.start()

    log_path: Path | None = None
    if not args.no_log:
        log_path = Path(args.log) if args.log else default_log_path("m11")
        log_path.parent.mkdir(parents=True, exist_ok=True)
        print(f"[Log file: {log_path}]", flush=True)

    log_f = open(log_path, "a", encoding="utf-8") if log_path else None
    if log_f:
        log_f.write(f"\n=== START {time.strftime('%Y-%m-%d %H:%M:%S')} {args.port} ===\n")
        log_f.flush()

    ser = None
    sent_auto_diag = False
    connected_at = 0.0
    try:
        while not stop_evt.is_set():
            if ser is None:
                try:
                    ser = open_port(args.port, args.baud)
                    connected_at = time.monotonic()
                    print(f"[Connected {args.port}]", flush=True)
                except serial.SerialException:
                    time.sleep(0.5)
                    continue
            try:
                if args.auto_diag and not sent_auto_diag and (time.monotonic() - connected_at) >= 1.5:
                    cmd_q.put("DIAG")
                    sent_auto_diag = True
                while not cmd_q.empty():
                    cmd = cmd_q.get_nowait()
                    ser.write((cmd + "\n").encode("utf-8"))
                    ser.flush()
                    if not cmd.startswith("WIFI "):
                        print(f">>> {cmd}", flush=True)
                    else:
                        print(">>> WIFI <redacted>", flush=True)
                data = ser.read(4096)
                if data:
                    text = data.decode("utf-8", errors="replace")
                    sys.stdout.write(text)
                    sys.stdout.flush()
                    if log_f:
                        log_f.write(text)
                        log_f.flush()
            except serial.SerialException as e:
                print(f"\n[Port hiccup: {e}; reconnecting...]", flush=True)
                try:
                    ser.close()
                except Exception:
                    pass
                ser = None
                time.sleep(0.5)
    except KeyboardInterrupt:
        pass
    finally:
        stop_evt.set()
        if ser is not None:
            try:
                ser.close()
            except Exception:
                pass
        if log_f:
            log_f.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
