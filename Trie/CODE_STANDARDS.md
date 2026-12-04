# Code Standards

## Language and portability

- Target C++17.
- Each solution is a self-contained header with its own standard-library includes.
- Place each solution in a descriptive namespace to avoid collisions.
- Compile with `-Wall -Wextra -Wpedantic`.

## Correctness

- State input assumptions explicitly (alphabet, sign, indexing, and query shape).
- Handle empty and minimal inputs deliberately.
- Preserve original query indices when sorting offline queries.
- Keep word termination separate from prefix existence.
- Use unsigned integers for masks and bitwise prefix construction.

## Memory

- Prefer `std::unique_ptr`, `std::vector`, or value-based storage.
- Avoid raw owning pointers unless ownership is explicit and safely managed.
- Do not retain references or pointers into a `std::vector` across operations that may reallocate it.

## Documentation

Every problem note should state:
- problem behavior and input assumptions;
- core idea and invariant;
- algorithm steps;
- time and space complexity, including output space where relevant;
- edge cases and common errors;
- at least one dry run and active-recall prompts.

## Naming

- Files: lowercase kebab-case for Markdown; snake_case for C++ headers.
- Types: `PascalCase`.
- Functions and variables: `lowerCamelCase` or `snake_case`, consistently within a file.
