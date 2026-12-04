# Tests

## Repository checks

From the repository root:

```bash
bash tools/check_cpp.sh
python3 tools/check_metadata.py
python3 tools/check_links.py
python3 tests/run_smoke_tests.py
```

Or run everything with `bash tools/validate_repo.sh`.

## What is tested

- `check_cpp.sh` compiles every maintained solution as C++17 with `-Wall -Wextra -Wpedantic` in syntax-only mode.
- `check_metadata.py` verifies that the 40 indexed IDs each have one problem note and one solution source.
- `check_links.py` checks local Markdown links and note-to-source links.
- `run_smoke_tests.py` compiles and runs 16 focused regression groups for boundary-prone algorithms.

The runtime suite is deliberately targeted, not an exhaustive property-based test suite. When adding a fix, add a regression case to `run_smoke_tests.py`.
