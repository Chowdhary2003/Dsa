# Contributing

Keep additions small, consistent, and easy to revise.

## Add a problem

1. Add one C++17 header under `solutions/` with a problem-specific namespace.
2. Include all standard headers the implementation uses; qualify standard-library names with `std::`.
3. Add a note under the appropriate `problems/` learning group using `templates/PROBLEM-TEMPLATE.md`.
4. State the exact input guarantees, integer width, indexing convention, and any platform assumptions.
5. Add representative and boundary tests to `tests/smoke_tests.cpp`.
6. Add the note to the root problem index and learning roadmap if required.
7. Run the consistency checker and CMake tests.

## Code conventions

- Target C++17.
- Prefer small, reusable functions and problem-specific namespaces.
- Avoid `using namespace std;` in shared headers.
- Prefer fixed-width unsigned types for explicit bit manipulation.
- Explain non-obvious invariants; avoid comments that merely repeat the code.
- State both time and auxiliary-space complexity accurately.
- Do not add a license unless the repository owner has chosen one.
