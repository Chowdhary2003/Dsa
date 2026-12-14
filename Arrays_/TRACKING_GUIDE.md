# Arrays collection — tracking guide

## Quick start

1. Open `ARRAYS_TRACKER.xlsx`.
2. Start on the **Dashboard** sheet for your overall progress and topic counts.
3. Use **Problem Tracker** as the one master list. Filter the `Topic` or `Status` columns to narrow the view.
4. Update `Status` as you work:
   - `Not Started`
   - `In Progress`
   - `Solved`
   - `Needs Review`
   - `Mastered`
5. Add `Last Practiced`, `Next Review`, `Confidence (1–5)`, and `My Notes` as useful.

## Scaling the list

The tracker is preconfigured for status, difficulty, and confidence dropdowns through row 5000, and the dashboard formulas read through the same range. Add new problems as rows in the `Problem Tracker` table. For a brand-new topic, add the topic to the summary list on the Dashboard as well.

## Imported-note information

The collection currently contains 145 problem notes in 11 topics. All notes in the archive had `review_status: unassessed`, so the workbook initializes the editable `Status` field to `Not Started` as a neutral starting point. This does **not** assert that you have never attempted those problems.

The original `content_status` metadata is preserved in the `Note Content` column:
- 113 notes: `problem-context-present`
- 32 notes: `solution-only`

Difficulty and pattern tags were not consistently present in the source notes, so those tracker columns are intentionally left blank for you to fill in.
