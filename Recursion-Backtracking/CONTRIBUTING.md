# Contributing to the notebook

## Add one focused note per problem

- Save it under the most relevant `problems/` topic folder.
- Use a short, lowercase, hyphen-separated filename (`problem-name.md`). Avoid spaces and special characters in paths.
- Start from [`templates/PROBLEM_TEMPLATE.md`](templates/PROBLEM_TEMPLATE.md).
- Add accurate front matter: `title`, `topic`, `tags`, `language`, `review_status`, and `code_status`.
- Do not invent platform constraints, difficulty, or complexity. Mark unknown information explicitly or leave it out.

## Code quality

- Label code fences with the language (for example, `cpp`).
- State whether the code is a complete program, a class-based online-judge submission, or a function snippet.
- Include required headers and note platform-specific assumptions.
- Include at least one normal case and meaningful edge cases.
- Explain time complexity, auxiliary space, and output space separately where they differ.
- Mark a snippet `compiled` only after compiling it; mark it `tested` only after running relevant tests.

## Learning quality

- State the recursive function contract and parameter meanings.
- Explain the base case, choices, state changes, and backtracking undo.
- Include a small dry run or recursion tree when it teaches something the code alone does not.
- Record common mistakes and related patterns rather than copying a solution with no explanation.
- Use the revision tracker only after attempting recall; do not tick it after rereading.

## Before committing

Run:

```bash
python3 scripts/check_repo.py
```

The checker catches repository-structure errors. It does not validate the algorithm; the author is responsible for compiling and testing code when applicable.
