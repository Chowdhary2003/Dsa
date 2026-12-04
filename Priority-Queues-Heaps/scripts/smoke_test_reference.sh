#!/usr/bin/env sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
CXX=${CXX:-g++}
TMP_DIR=$(mktemp -d)
trap 'rm -rf "$TMP_DIR"' EXIT

"$CXX" -std=c++17 -Wall -Wextra -Wpedantic -DRUN_EXAMPLE \
  "$ROOT/reference/quickselect.cpp" -o "$TMP_DIR/quickselect"
"$TMP_DIR/quickselect"

"$CXX" -std=c++17 -Wall -Wextra -Wpedantic -DRUN_EXAMPLE \
  "$ROOT/reference/task-scheduler.cpp" -o "$TMP_DIR/task-scheduler"
"$TMP_DIR/task-scheduler"

printf '%s\n' "Reference smoke tests passed."
