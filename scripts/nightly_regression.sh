#!/usr/bin/env bash
# Nightly post-silicon regression — build, run suites, analyze logs, archive report.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="${ROOT}/build"
LOG_DIR="${ROOT}/logs"
REPORT_DIR="${ROOT}/reports"
STAMP="$(date -u +%Y%m%d_%H%M%S)"

mkdir -p "${BUILD}" "${LOG_DIR}" "${REPORT_DIR}"

echo "[nightly] Building C++ framework..."
cmake -S "${ROOT}" -B "${BUILD}"
cmake --build "${BUILD}" --parallel

echo "[nightly] Running test suites..."
for suite in smoke buses memory full; do
  python3 "${ROOT}/python/orchestrate_tests.py" --suite "${suite}" || true
done

echo "[nightly] Analyzing logs..."
python3 "${ROOT}/python/analyze_logs.py" \
  --input "${LOG_DIR}" \
  --report "${REPORT_DIR}/summary_${STAMP}.json"

echo "[nightly] Running unit tests..."
ctest --test-dir "${BUILD}" --output-on-failure

echo "[nightly] Done. Report: ${REPORT_DIR}/summary_${STAMP}.json"
