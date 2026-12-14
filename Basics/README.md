# Basics — problem library

## At-a-glance view

Open **[dashboard.html](dashboard.html)** in a browser for one searchable view of every problem. It includes:

- Total counts for problems, topics, and patterns
- Topic filters with per-topic counts
- Search across problem titles, topics, and patterns
- Sorting by topic, problem name, pattern, or difficulty
- Optional short problem summaries

The complete Markdown list is also available in [INDEX.md](INDEX.md).

## Keep the overview up to date

After adding, removing, or editing problem notes, run:

```bash
python generate_dashboard.py
```

The script scans the topic folders and refreshes both `dashboard.html` and `INDEX.md` from each note's front matter and problem heading. Existing problem notes are left unchanged.

Each problem note should include front matter like:

```yaml
---
topic: Fundamentals
pattern: Comparisons
difficulty: beginner
language: C++17
---
```
