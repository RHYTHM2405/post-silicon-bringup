#!/usr/bin/env python3
"""
Test orchestration for post-silicon bring-up regression suites.
Invokes C++ bringup binary and collects structured results.
"""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
from dataclasses import asdict, dataclass
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD_DIR = ROOT / "build"
LOG_DIR = ROOT / "logs"

SUITES = {
    "smoke": ["pcie_link_training", "ddr4_init", "jtag_idcode"],
    "buses": ["i2c_sensor_probe", "spi_flash_id"],
    "memory": ["memory_march"],
    "full": None,
}


@dataclass
class RunSummary:
    suite: str
    timestamp: str
    exit_code: int
    duration_s: float
    tests: list[dict]


def find_binary() -> Path:
    candidates = [
        BUILD_DIR / "bringup_demo",
        BUILD_DIR / "bringup_demo.exe",
        BUILD_DIR / "Debug" / "bringup_demo.exe",
        BUILD_DIR / "Release" / "bringup_demo.exe",
    ]
    for path in candidates:
        if path.is_file():
            return path
    raise FileNotFoundError(
        "bringup_demo not found. Build with: mkdir build && cd build && cmake .. && cmake --build ."
    )


def parse_demo_output(stdout: str) -> list[dict]:
    tests = []
    for line in stdout.splitlines():
        line = line.strip()
        if not line.startswith("[") or "]" not in line:
            continue
        status_end = line.index("]")
        status = line[1:status_end]
        rest = line[status_end + 1 :].strip()
        name = rest.split("—")[0].split("(")[0].strip()
        tests.append({"name": name, "status": status})
    return tests


def run_suite(suite: str, build_first: bool) -> RunSummary:
    LOG_DIR.mkdir(parents=True, exist_ok=True)

    if build_first:
        BUILD_DIR.mkdir(exist_ok=True)
        subprocess.run(
            ["cmake", ".."],
            cwd=BUILD_DIR,
            check=False,
        )
        subprocess.run(
            ["cmake", "--build", "."],
            cwd=BUILD_DIR,
            check=True,
        )

    binary = find_binary()
    start = datetime.now(timezone.utc)

    proc = subprocess.run(
        [str(binary)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    end = datetime.now(timezone.utc)
    tests = parse_demo_output(proc.stdout)

    allowed = SUITES.get(suite)
    if allowed is not None:
        tests = [t for t in tests if t["name"] in allowed]

    summary = RunSummary(
        suite=suite,
        timestamp=start.isoformat(),
        exit_code=proc.returncode,
        duration_s=(end - start).total_seconds(),
        tests=tests,
    )

    out_path = LOG_DIR / f"run_{suite}_{start.strftime('%Y%m%d_%H%M%S')}.json"
    out_path.write_text(json.dumps(asdict(summary), indent=2), encoding="utf-8")
    print(f"Wrote {out_path}")
    print(proc.stdout)
    if proc.stderr:
        print(proc.stderr, file=sys.stderr)

    return summary


def main() -> int:
    parser = argparse.ArgumentParser(description="Orchestrate SoC bring-up tests")
    parser.add_argument(
        "--suite",
        choices=list(SUITES.keys()),
        default="full",
        help="Test suite to run",
    )
    parser.add_argument("--build", action="store_true", help="CMake build before run")
    args = parser.parse_args()

    try:
        summary = run_suite(args.suite, args.build)
    except FileNotFoundError as exc:
        print(exc, file=sys.stderr)
        return 2

    failed = sum(1 for t in summary.tests if t["status"] != "PASS")
    return summary.exit_code if failed == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
