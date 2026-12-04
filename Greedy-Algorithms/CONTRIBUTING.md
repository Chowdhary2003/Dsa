# Contributing to This Repository

## Add a problem

1. Confirm the problem belongs to an existing pattern folder. Create a new folder only when multiple related notes justify it.
2. Preserve the exact source problem statement. Label missing or inferred context explicitly.
3. Use `templates/PROBLEM_NOTE_TEMPLATE.md`.
4. Include a copy-ready C++17 implementation with headers and explicit assumptions.
5. Explain the greedy choice and provide an exchange argument or invariant.
6. State time and auxiliary-space complexity separately; say whether sorting and output storage are included.
7. Add original judge examples and at least three edge cases.
8. Add an active-recall prompt.
9. Update `PROBLEM_INDEX.md` and `STUDY_ROADMAP.md`.
10. Run `python3 tools/check_repository.py --compile`.

## Code conventions

- Prefer `std::` qualification over `using namespace std;`.
- Include the headers used by the snippet.
- Make input mutation explicit.
- State boundary conventions such as `<` versus `<=`.
- Do not claim that a snippet is fully tested when only syntax-checked.
- Keep a problem in `90-Related-Not-Greedy/` when it is useful adjacent knowledge but does not use a greedy strategy.
