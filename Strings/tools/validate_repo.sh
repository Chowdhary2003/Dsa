#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
bash "$ROOT/tools/check_cpp.sh"
python3 "$ROOT/tools/check_metadata.py"
python3 "$ROOT/tools/check_links.py"
python3 "$ROOT/tests/run_smoke_tests.py"
