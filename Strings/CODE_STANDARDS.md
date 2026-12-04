# C++ Code Standards

- Target **C++17**.
- Keep one problem per `.cpp` file; snippets may expose a function or a platform-style `Solution` class.
- Include only headers that the source actually uses.
- Avoid relying on `bits/stdc++.h` in maintained files.
- Use `const string&` for read-only parameters unless a copy is required.
- Prefer size-aware types (`size_t`) for string/vector indexing and explicit casts when returning platform `int` indices.
- Use `unsigned char` for byte-table indexing and `<cctype>` calls.
- Check empty input before indexing `front()`, `back()`, or `lps.back()`.
- Check bounds before creating a fixed-size window or accumulating parsed values.
- Document whether auxiliary-space complexity excludes the returned output.
