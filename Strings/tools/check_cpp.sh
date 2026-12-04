#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CXX="${CXX:-g++}"
mapfile -t FILES < <(find "$ROOT/solutions" -type f -name '*.cpp' | sort)

if [[ ${#FILES[@]} -eq 0 ]]; then
  echo "No C++ solution files found." >&2
  exit 1
fi

for file in "${FILES[@]}"; do
  "$CXX" -std=c++17 -Wall -Wextra -Wpedantic -fsyntax-only "$file"
done

echo "C++17 syntax check passed for ${#FILES[@]} solution files."
