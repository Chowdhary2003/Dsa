# DBMS & SQL Interview Study System

A portable, modular study pack for software engineers, backend developers and SDE candidates. It is designed for **understanding, query-writing, active recall and spaced revision** rather than passive rereading.

## Start here

1. Read the priority map below and follow the module order.
2. Study one module, then close it and complete its retrieval checks.
3. Practice SQL in `08_SQL_Practice_Lab.md` before opening the solutions.
4. Import `09_Anki_Flashcards.csv` into Anki for short daily recall sessions.
5. Track confidence and next review dates in `10_Revision_Tracker.csv`.
6. Use `07_Interview_Answers_and_Quick_Revision.md` for the final refresh and `11_Interview_Readiness_Checklist.md` for a closed-book readiness test.

## Folder map

| File | Purpose |
|---|---|
| `01_DBMS_Foundations_and_Modeling.md` | DBMS, schema, keys, constraints, ER modeling |
| `02_Functional_Dependencies_and_Normalization.md` | FDs, closure, candidate keys, 1NF–4NF, denormalization |
| `03_SQL_Fundamentals.md` | SQL categories, joins, grouping, CTEs, windows, views and triggers |
| `04_SQL_Interview_Patterns.md` | Common interview query patterns and edge cases |
| `05_Transactions_and_Concurrency.md` | ACID, anomalies, isolation, locks, serializability, deadlocks, WAL |
| `06_Performance_and_Distributed_Databases.md` | Indexes, EXPLAIN, CAP, MVCC, sharding and replication |
| `07_Interview_Answers_and_Quick_Revision.md` | Answer framework and compact high-yield revision sheet |
| `08_SQL_Practice_Lab.md` | Practice-first SQL workbook with collapsible solutions |
| `09_Anki_Flashcards.csv` | 62 cards, import-ready for Anki |
| `10_Revision_Tracker.csv` | Blank progress/confidence tracker |
| `11_Interview_Readiness_Checklist.md` | Closed-book topic and practical skills checklist |

## Suggested priority for backend/SDE interviews

This is a study-order recommendation, not a claim that every company asks the same questions.

### P0 — Be fluent

- Keys, constraints, ER relationships and normalization basics.
- `INNER`/`LEFT`/self joins; `WHERE`, `GROUP BY`, `HAVING`; aggregate semantics.
- Subqueries, CTEs, window functions and ranking.
- ACID, transaction boundaries and common concurrency anomalies.
- Index fundamentals, composite-index order and reading a basic `EXPLAIN` plan.
- Common SQL patterns: grouping, joins, duplicates and Nth-highest values.

### P1 — Explain with confidence

- Attribute closure, candidate-key derivation, BCNF and 4NF.
- Isolation-level implementation differences, 2PL, precedence graphs and deadlocks.
- WAL, checkpoints and MVCC.
- CAP, sharding, replication and choosing a data model from access patterns.

### P2 — Know the caveats

- Engine-specific `TRUNCATE`, `UNIQUE`/`NULL`, clustered-index and `FULL OUTER JOIN` behavior.
- View/trigger limitations and execution-plan details.
- View serializability and advanced dependency theory.

## The learning loop

### A single 30–40 minute session

1. **Recall (5 min):** Write what you already know from memory before reading.
2. **Learn (10–15 min):** Read one section; focus on the mental model and one example.
3. **Reconstruct (5 min):** Close the notes and explain the topic aloud or on paper.
4. **Apply (10–15 min):** Write a query, draw a dependency, map a schema or reason through a transaction schedule.
5. **Log (1 min):** Record confidence and the next review date.

### Spaced revision cadence

| When | What to do |
|---|---|
| Day 0 | Learn the topic; answer the retrieval checks and complete one example. |
| Day 1 | Re-answer missed flashcards; rewrite one query or explanation from memory. |
| Day 3 | Explain the topic aloud and solve a changed example. |
| Day 7 | Run a closed-book mini-test; revisit only weak areas. |
| Day 14 | Do a mixed-topic mock and review persistent misses. |

Move a card/topic forward only when recall is accurate without hints. If you miss it, review the explanation and bring it back sooner.

## How to answer in an interview

Use this sequence for conceptual questions:

**Definition → why it matters → small example → trade-off or caveat.**

Aim for a clear 30–60 second first answer. Then add implementation detail only when asked. Name the DBMS when behavior is engine-specific; do not present MySQL, PostgreSQL, SQL Server and Oracle behavior as interchangeable.

## SQL practice protocol

For every SQL prompt:

1. Clarify the output grain and assumptions.
2. Identify the driving table and required join semantics.
3. Write a correct first version.
4. Test `NULL`, ties, duplicates, unmatched rows and empty/no-match cases.
5. Explain the query clause by clause.
6. For performance questions, inspect the plan before changing indexes or rewriting the query.

## Storage recommendations

- **Git / local folder:** Keep this directory as a versioned study vault. Commit your own corrections and interview notes.
- **Obsidian:** Open the extracted folder as a vault; Markdown files are already separated by topic.
- **Notion:** Import the Markdown files individually. Import the CSV tracker as a database/table.
- **Anki:** Import `09_Anki_Flashcards.csv`, map `Front`, `Back`, and `Tags`, and use comma as the field separator. Allow HTML if you later add formatting to cards.

## Source and scope

This pack reorganizes the supplied `DBMS_SQL_Interview_Playbook.md`. The technical topics, examples and DBMS caveats are retained from that source; the priority map, session format and tracker are organizational recommendations to make study and revision more efficient. The SQL baseline remains mostly standard SQL, with MySQL 8+ where a dialect-specific form is needed.
