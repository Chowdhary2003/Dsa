# Revision Workflow

The goal is **retrieval practice**, not rereading. Attempt to reconstruct the idea before opening the note.

## Spaced schedule

Use this default cadence after first learning a problem:

| Review | What to do | Pass condition |
|---|---|---|
| Day 0 | Solve once, then explain the invariant aloud or in writing. | Correct approach and complexity are clear. |
| Day 1 | Rebuild from memory without viewing the code. | No major hints needed. |
| Day 3 | Solve a changed input and explain edge cases. | Correct on duplicates, empty/boundary cases, and ordinary input. |
| Day 7 | Re-implement under a time limit appropriate to the problem. | Code is correct without copying. |
| Day 14 | Compare with a related pattern and explain the difference. | Can choose the right pattern without being prompted. |
| Day 30 | Do a cold recall or mixed-topic set. | Can solve and justify independently. |

If a review fails, record the exact failure and repeat the next review sooner (for example, the following day). Do not mark a problem complete just because the solution looks familiar.

## 20-minute review session

1. **Recall (2 min):** write the pattern, invariant, and expected complexity from memory.
2. **Plan (3 min):** describe the algorithm and the reason each state update is safe.
3. **Implement (10 min):** code without looking at the note.
4. **Verify (3 min):** test ordinary, empty, singleton, duplicate/tie, and boundary inputs as applicable.
5. **Log (2 min):** record the mistake or the insight that made the solution work.

## Completion standard

Mark a problem as mastered only when you can do all four:

- [ ] Explain the invariant in plain language.
- [ ] Implement it from memory.
- [ ] State time and space complexity accurately.
- [ ] Explain at least two edge cases and one common failure mode.

Use [PROGRESS.md](PROGRESS.md) for status and [templates/REVISION_LOG_TEMPLATE.md](templates/REVISION_LOG_TEMPLATE.md) for mistake logs.
