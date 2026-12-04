# Smoke Tests

This small standalone test covers only the repository examples that were normalised during the upgrade:

- Pair swapping with a stack-allocated dummy node.
- Insertion at the head.
- Insertion at the tail with and without a maintained tail pointer.
- Insertion after a known node.

Run with a C++17 compiler:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tests/smoke_test.cpp -o /tmp/linked-list-smoke
/tmp/linked-list-smoke
```

These are targeted smoke tests, not a full test suite for all 42 judge-specific problem notes. The remaining snippets must be run against their exact platform signatures and constraints.
