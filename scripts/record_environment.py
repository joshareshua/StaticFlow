#!/usr/bin/env python3
import json
import os
import platform
import subprocess
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "results" / "environment" / "environment.json"


def sysctl(name: str):
    try:
        return subprocess.check_output(["sysctl", "-n", name], text=True).strip()
    except Exception:
        return None


def cmd(args):
    try:
        return subprocess.check_output(args, text=True).strip()
    except Exception:
        return None


def main():
    env = {
        "recorded_at_utc": datetime.now(timezone.utc).isoformat(),
        "os": platform.platform(),
        "macos": cmd(["sw_vers"]),
        "machine": platform.machine(),
        "processor": sysctl("machdep.cpu.brand_string"),
        "ncpu": sysctl("hw.ncpu"),
        "physicalcpu": sysctl("hw.physicalcpu"),
        "cachelinesize": sysctl("hw.cachelinesize"),
        "l1dcachesize": sysctl("hw.l1dcachesize"),
        "l1icachesize": sysctl("hw.l1icachesize"),
        "l2cachesize": sysctl("hw.l2cachesize"),
        "l3cachesize": sysctl("hw.l3cachesize"),
        "perflevel0_name": sysctl("hw.perflevel0.name"),
        "perflevel0_physicalcpu": sysctl("hw.perflevel0.physicalcpu"),
        "perflevel0_l1dcachesize": sysctl("hw.perflevel0.l1dcachesize"),
        "perflevel0_l2cachesize": sysctl("hw.perflevel0.l2cachesize"),
        "perflevel1_name": sysctl("hw.perflevel1.name"),
        "perflevel1_physicalcpu": sysctl("hw.perflevel1.physicalcpu"),
        "perflevel1_l1dcachesize": sysctl("hw.perflevel1.l1dcachesize"),
        "perflevel1_l2cachesize": sysctl("hw.perflevel1.l2cachesize"),
        "memsize": sysctl("hw.memsize"),
        "pagesize": sysctl("hw.pagesize"),
        "compiler": cmd(["c++", "--version"]),
        "cmake": cmd(["cmake", "--version"]),
        "cxx_flags": "-O3 -std=c++20 -DNDEBUG",
        "thread_placement": (
            "macOS THREAD_AFFINITY_POLICY hint plus USER_INTERACTIVE QoS; "
            "hard CPU pinning is unavailable"
        ),
        "cpu_frequency": "hw.cpufrequency is unavailable on this Apple Silicon machine",
        "thermal": cmd(["pmset", "-g", "therm"]),
        "hardware_counters": (
            "cycles, instructions, cache misses, and coherence PMU counters "
            "were not collected; userspace access is unavailable"
        ),
        "native_x86_64": False,
        "notes": [
            "Measurements are native ARM64 on Apple M1.",
            "Cross-compiled x86-64 assembly was not used as a substitute for native x86-64 hardware.",
            "Sanitizer builds were kept separate from performance measurements.",
        ],
    }
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(json.dumps(env, indent=2) + "\n")
    print(OUT)


if __name__ == "__main__":
    main()
