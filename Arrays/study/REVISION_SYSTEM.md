# Revision system

The goal is durable recall: solve the problem again without reading the stored implementation, then explain why the approach works.

## Status values

Use these values in `REVISION_TRACKER.csv`:

- `unassessed` — not yet attempted under this system.
- `learning` — still building the first correct understanding.
- `review` — solved once; scheduled for recall practice.
- `mastered` — solved independently on multiple spaced reviews and explained correctly.

## Confidence score

| Score | Meaning | Suggested next review |
|---:|---|---|
| 0 | Could not start or needed the solution | 1 day |
| 1 | Partial solution; major hints or correction needed | 1–2 days |
| 2 | Correct with a small hint or slow recall | 3–7 days |
| 3 | Independent, correct, and explainable | 14 days, then 30 days |

After a fully independent review, increase the interval. After a failed or heavily hinted review, reduce confidence and bring the next date forward.

## Suggested intervals

`Day 0 → Day 1 → Day 3 → Day 7 → Day 14 → Day 30`

This is a practical default, not a scientifically calibrated guarantee. Adjust it to your retention and available study time.

## What counts as a successful review?

A review is successful only when you can:

1. Restate the input, output, constraints, and edge cases.
2. Identify the pattern and explain why it applies.
3. Rebuild the implementation without looking at the saved code.
4. Explain the key invariant or correctness argument.
5. State time and auxiliary-space complexity accurately.
6. Pass normal and boundary tests.

Reading the solution or recognizing it after opening the note does **not** count as a successful review.

## Update the CSV

- `status`: one of the values above.
- `confidence`: integer `0` to `3`.
- `last_reviewed`: ISO date, `YYYY-MM-DD`.
- `next_review`: ISO date, `YYYY-MM-DD`.
- `attempts`: increment each closed-book attempt.
- `pattern`: write the main pattern(s) in your own words.
- `last_error`: record the exact misconception or bug; leave blank when there was none.

At the start of each session, filter for due rows where `next_review` is today or earlier. Prioritize low-confidence problems over new problems.
