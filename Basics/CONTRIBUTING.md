# Contributing and maintenance rules

This is a personal learning repository. Keep it predictable, lightweight, and easy to revise.

## Add a problem

1. Choose the existing topic folder that best matches the main pattern. Create a new folder only when a real group of problems justifies it.
2. Copy [`templates/PROBLEM_TEMPLATE.md`](templates/PROBLEM_TEMPLATE.md).
3. Use a lowercase kebab-case filename and a clear problem title.
4. State the input contract and any constraints before presenting code.
5. Include one canonical C++17 solution, not several near-duplicates. Keep alternatives only when they teach a meaningful trade-off.
6. Add a normal example and boundary examples. Include invalid/empty/overflow behavior where relevant.
7. State time complexity and **auxiliary** space separately; mention output storage and recursion stack explicitly.
8. Add two or three active-recall questions. Do not place answers immediately below the questions.
9. Link the note from `INDEX.md`, `ROADMAP.md`, and `PROGRESS.md`.
10. Run `make check` before committing.

## C++ style

- Target C++17; do not introduce C++20-only headers or features.
- Include the standard headers the snippet actually needs.
- Prefer `std::` qualification over `using namespace std;`.
- Prefer integer arithmetic for integer properties; avoid floating-point tricks when an exact loop or comparison is clearer.
- Check overflow before a multiplication/addition when input limits can exceed the type.
- Make preconditions explicit. Reject unsupported inputs rather than silently relying on them.
- Keep solutions as functions so they can be adapted to an online judge or a test harness.
- Avoid duplicate implementations unless the note explicitly compares approaches.

## Note quality checklist

- [ ] Problem statement is unambiguous.
- [ ] Core idea explains the reusable pattern.
- [ ] Code compiles as C++17.
- [ ] Complexity matches the implementation and parameterized inputs.
- [ ] Empty, boundary, and invalid inputs are considered.
- [ ] Numeric limits and return-order contracts are explicit.
- [ ] Examples are consistent with the code.
- [ ] Revision prompts test understanding, not memorization.
