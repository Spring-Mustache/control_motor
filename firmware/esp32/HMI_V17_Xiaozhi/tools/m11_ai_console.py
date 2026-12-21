#!/usr/bin/env python3
"""Auto-reconnecting USB CDC console & log capture for HMI V1.7-alpha."""
import argparse
import getpass
import queue
import sys
import threading
import time
import serial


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
    ap = argparse.ArgumentParser(description="HMI V1.7 USB CDC console (auto-reconnect)")
    ap.add_argument("--port", default="COM3", help="Serial port (default: COM3)")
    ap.add_argument("--baud", type=int, default=115200, help="Baud rate (default: 115200)")
    ap.add_argument("--log", default="", help="Optional log file path")
    args = ap.parse_args()

    cmd_q: "queue.Queue[str]" = queue.Queue()
    stop_evt = threading.Event()

    def stdin_worker() -> None:
        print(
            "Lenh nhanh: diag | vol <0..100> | talk | stop | cancel | ai | home | "
            "live | usb | wifi | quit"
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

    log_f = open(args.log, "a", encoding="utf-8") if args.log else None
    if log_f:
        log_f.write(f"\n=== START {time.strftime('%Y-%m-%d %H:%M:%S')} {args.port} ===\n")
        log_f.flush()

    ser = None
    try:
        while not stop_evt.is_set():
            if ser is None:
                try:
                    ser = open_port(args.port, args.baud)
                    print(f"[Connected {args.port}]", flush=True)
                except serial.SerialException:
                    time.sleep(0.5)
                    continue
            try:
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
