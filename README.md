# Post-Silicon Bring-Up & Validation Framework

Scalable C++17 validation framework for post-silicon bring-up of a custom SoC prototype. Supports automated register access, interrupt-driven test flows, and memory subsystem verification. Python orchestration and Bash regression tooling included.

## Features

- **Register abstraction** — Databook register maps with masked read/modify/write and timing checks
- **Bus models** — I2C, SPI, JTAG adapters with contention and timing violation detection
- **Subsystems** — PCIe Gen3 link training constraints, DDR4 timing parameters, memory march tests
- **Design patterns** — Factory (device/bus creation), Observer (interrupt and test events)
- **Automation** — Python test orchestration, log analysis, nightly Bash regression suite

## Build

```bash
mkdir build && cd build
cmake ..
cmake --build .
ctest
./bringup_demo
```

## Python & regression

```bash
pip install -r python/requirements.txt
python python/orchestrate_tests.py --suite smoke
python python/analyze_logs.py --input logs/
bash scripts/nightly_regression.sh
```

## Layout

```
include/          Public headers (core, buses, subsystems, factories)
src/              C++ implementations
python/           Test orchestration and log analysis
scripts/          Nightly regression (Bash)
config/           Register maps and timing JSON (databook-derived)
tests/            Unit tests
```

## Tools context

Designed for environments using JTAG debug, logic analyzers, and Linux-hosted bring-up stations. Bus backends can be swapped from simulation stubs to hardware drivers without changing test logic.
