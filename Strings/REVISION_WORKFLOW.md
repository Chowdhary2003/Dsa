# Revision Workflow

Use active recall and spaced repetition. The date schedule is a default; bring a problem forward sooner if recall is weak.

## Schedule

| Review | When | What to do |
|---|---|---|
| R0 | Day 0 — first solve | Understand the statement, solve once, write the invariant and complexity. |
| R1 | Day 1 | Rebuild the approach from memory; do not read the solution first. |
| R2 | Day 3 | Re-solve in a blank editor and explain one edge case. |
| R3 | Day 7 | Solve again under a time limit; compare against the previous attempt. |
| R4 | Day 14 | Solve a variant or explain why a tempting alternative is less suitable. |
| R5 | Day 30 | Final recall check; mark as stable only if you can solve and explain unaided. |

## A 10–20 minute revision session

1. **Recall (2 minutes):** write the pattern name, trigger, and invariant from memory.
2. **Reconstruct (5–10 minutes):** write the core loop or data structure without opening the saved code.
3. **Stress (2–5 minutes):** test empty input, a boundary, duplicates, and one adversarial case.
4. **Explain (1–3 minutes):** state time complexity, auxiliary space, and the assumption that makes the solution valid.
5. **Log (1 minute):** record confidence and the next review date in `PROGRESS.csv`.

## Confidence scale

- **0 — Unseen:** have not solved it.
- **1 — Recognize:** can name the pattern but cannot implement.
- **2 — Guided:** can complete with hints or by looking up a key step.
- **3 — Independent:** can implement and explain without notes.
- **4 — Retained:** can still solve after the Day 14/30 gap and handle variants.

A reread is not a successful revision. Move a problem to confidence 3 only after an unaided solve.

## When a review fails

- Forgot the pattern: return to the pattern cue and solve one simpler related problem.
- Knew the pattern but failed implementation: practise the invariant and loop boundaries.
- Passed examples but failed edge cases: add the failing case to the note and test suite.
- Could code it but not explain complexity: derive what each pointer/state variable does and how often it changes.

## Weekly mixed review

At the end of each week, select 4–6 previously studied problems from different categories. Solve them in mixed order so that you practise choosing the pattern, not merely following a topic sequence.
