#!/usr/bin/env python3
"""
Automated analysis of hardware bring-up logs (JSON runs + raw UART/JTAG traces).
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from collections import Counter
from pathlib import Path

TIMING_RE = re.compile(
    r"(?P<subsystem>\w+).*?(?P<signal>\w+).*?"
    r"measured[=:]?\s*(?P<measured>[\d.]+)\s*ns.*?limit[=:]?\s*(?P<limit>[\d.]+)\s*ns",
    re.IGNORECASE,
)
VIOLATION_RE = re.compile(r"(?P<bus>I2C|SPI).*?(contention|arb|timing)", re.IGNORECASE)


def load_json_runs(log_dir: Path) -> list[dict]:
    runs = []
    for path in sorted(log_dir.glob("run_*.json")):
        runs.append(json.loads(path.read_text(encoding="utf-8")))
    return runs


def analyze_json_runs(runs: list[dict]) -> dict:
    if not runs:
        return {"run_count": 0, "pass_rate": 0.0, "failures_by_test": {}}

    total_tests = 0
    passed = 0
    failures = Counter()

    for run in runs:
        for test in run.get("tests", []):
            total_tests += 1
            if test.get("status") == "PASS":
                passed += 1
            else:
                failures[test.get("name", "unknown")] += 1

    return {
        "run_count": len(runs),
        "pass_rate": round(passed / total_tests, 4) if total_tests else 0.0,
        "failures_by_test": dict(failures),
        "avg_duration_s": round(
            sum(r.get("duration_s", 0) for r in runs) / len(runs), 3
        ),
    }


def analyze_text_log(text: str) -> dict:
    timing_hits = list(TIMING_RE.finditer(text))
    violation_hits = list(VIOLATION_RE.finditer(text))
    return {
        "timing_violations": len(timing_hits),
        "bus_issues": len(violation_hits),
        "samples": [
            {
                "subsystem": m.group("subsystem"),
                "signal": m.group("signal"),
                "measured_ns": float(m.group("measured")),
                "limit_ns": float(m.group("limit")),
            }
            for m in timing_hits[:10]
        ],
    }


def main() -> int:
    parser = argparse.ArgumentParser(description="Analyze bring-up logs")
    parser.add_argument(
        "--input",
        type=Path,
        default=Path(__file__).resolve().parents[1] / "logs",
        help="Directory with run_*.json and/or .log files",
    )
    parser.add_argument("--report", type=Path, help="Write summary JSON here")
    args = parser.parse_args()

    if not args.input.exists():
        print(f"No log directory: {args.input}", file=sys.stderr)
        return 1

    runs = load_json_runs(args.input)
    summary = {"json_runs": analyze_json_runs(runs), "text_logs": []}

    for log_path in sorted(args.input.glob("*.log")):
        text = log_path.read_text(encoding="utf-8", errors="replace")
        entry = {"file": log_path.name}
        entry.update(analyze_text_log(text))
        summary["text_logs"].append(entry)

    print(json.dumps(summary, indent=2))

    if args.report:
        args.report.write_text(json.dumps(summary, indent=2), encoding="utf-8")

    return 0


if __name__ == "__main__":
    sys.exit(main())
