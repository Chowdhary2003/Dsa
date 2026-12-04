# Interview answer templates and quick revision

> **Priority:** P0 — final review  
> **Target outcome:** Turn detailed knowledge into clear 30–60 second answers and refresh the highest-yield distinctions quickly.

## How to study this module

Read once for understanding. Then close the file and answer the retrieval checks below. Return only to the paragraphs you could not reconstruct. For SQL-heavy sections, write the query from a blank editor before revealing or reviewing the example.

## Retrieval checks

- [ ] Answer a conceptual question using definition → why → example → trade-off.
- [ ] Recall the normal forms, SQL distinctions, ACID and concurrency terms.
- [ ] Explain common traps without overgeneralizing database-specific behavior.

---

# 9. Interview answer templates

Use the four-part formula from the beginning: **definition → why it matters → example → trade-off/caveat.** These concise answers are starting points; adapt them to the question and the DBMS named by the interviewer.

### Q: What is normalization and why do we use it?

**Answer:** Normalization organizes relational tables to reduce redundant storage and prevent insert, update, and delete anomalies. It decomposes data into related tables connected by keys. The common progression is 1NF for atomic values, 2NF for full dependency on candidate keys, 3NF for removing problematic transitive dependencies, and BCNF for requiring every determinant to be a super key.

### Q: What is the difference between 3NF and BCNF?

**Answer:** Both are based on functional dependencies. In 3NF, for every non-trivial FD `X → A`, either `X` is a super key or `A` is prime. In BCNF, `X` must be a super key for every non-trivial FD. Therefore BCNF is stricter, and a BCNF decomposition may not preserve every dependency.

### Q: Explain ACID with an example.

**Answer:** Consider transferring money between two accounts. Atomicity means the debit and credit both happen or neither does. Consistency means constraints remain valid. Isolation controls interference between concurrent transfers. Durability means a committed transfer survives failures covered by the database's durability guarantee.

### Q: What is an index and what is its trade-off?

**Answer:** An index is an auxiliary data structure that helps the database find rows without scanning the whole table. It can speed up selective filters, joins, and range queries. The trade-off is extra storage and slower writes because the index must be maintained. I would choose indexes based on actual query patterns and verify them with an execution plan.

### Q: Does 2PL prevent deadlocks?

**Answer:** No. Two-phase locking guarantees conflict serializability, but two transactions can still hold locks that the other needs. Deadlocks need separate handling, such as detection, timeouts, or prevention policies.

### Q: When would you denormalize?

**Answer:** After measuring that joins or repeated calculations are a read bottleneck, I might store a summary or duplicate a frequently accessed value to make reads cheaper. I would also define how writes keep that data consistent, because denormalization increases update complexity.

### Q: What is the difference between `DELETE`, `TRUNCATE`, and `DROP`?

**Answer:** `DELETE` removes rows and can filter with `WHERE`; `TRUNCATE` removes all rows while keeping the table definition; `DROP` removes the table object itself. Rollback, identity-reset, locking, and logging details depend on the database engine. In MySQL, `TRUNCATE` is DDL-like and causes an implicit commit.

### Q: What is a phantom read?

**Answer:** A phantom read occurs when the same predicate or range query is run twice in one transaction and returns a different set of rows because another transaction inserted or deleted rows that match the predicate. Exact prevention depends on the database's isolation implementation.

### Q: What is the difference between MySQL and NoSQL?

**Answer:** MySQL is a relational database product; NoSQL refers to several non-relational data-model families, such as document, key-value, wide-column, and graph databases. The choice depends on relationships, query patterns, consistency, transaction needs, and scaling requirements—not on a blanket rule that one is faster.

---

---

# 10. Quick revision sheet

Use this as the final 5–10 minute refresh. For deeper explanations, jump to the referenced section.

## Database design

- **Schema:** Database structure; **instance:** data at a particular moment.
- **External / conceptual / internal:** user view / logical design / physical storage.
- **Super key:** uniquely identifies, may contain extra columns.
- **Candidate key:** minimal super key.
- **Primary key:** selected candidate key; unique and `NOT NULL`.
- **Alternate key:** candidate key not selected as primary.
- **Foreign key:** references a candidate key in another or the same table; nullable unless prohibited.
- **M:N relationship:** model with a junction table.

## Normal forms

- **1NF:** Atomic values; no repeating groups.
- **2NF:** 1NF + every non-prime attribute fully depends on every candidate key; no partial dependency.
- **3NF:** For every non-trivial `X → A`, `X` is a super key or `A` is prime.
- **BCNF:** Every determinant of a non-trivial FD is a super key.
- **4NF:** Every determinant of a non-trivial multivalued dependency is a super key.
- **Denormalization:** Intentional redundancy to improve selected read workloads; increases write/consistency complexity.

## SQL

- **DDL:** Define objects (`CREATE`, `ALTER`, `DROP`; commonly `TRUNCATE`).
- **DML:** Change rows (`INSERT`, `UPDATE`, `DELETE`).
- **DQL:** Read rows (`SELECT`).
- **DCL:** Permissions (`GRANT`, `REVOKE`).
- **TCL:** Transactions (`COMMIT`, `ROLLBACK`, `SAVEPOINT`).
- **`WHERE`:** filters rows before grouping; **`HAVING`:** filters groups after aggregation.
- **`DISTINCT`:** removes duplicate selected rows; **`GROUP BY`:** forms groups for aggregation.
- **`INNER JOIN`:** matching rows; **`LEFT JOIN`:** all left rows plus matches; **`RIGHT JOIN`:** all right rows plus matches.
- **`UNION`:** combines and removes duplicate rows; **`UNION ALL`:** preserves duplicates.
- **CTE:** named query component defined with `WITH`.
- **Window function:** calculates across related rows without collapsing them.
- **`ROW_NUMBER`:** unique sequential numbers; **`RANK`:** ties share rank with gaps; **`DENSE_RANK`:** ties share rank without gaps.
- **View:** named query / virtual table; **trigger:** code automatically invoked by defined events.
- **`DELETE`:** remove selected rows; **`TRUNCATE`:** empty table; **`DROP`:** remove table object.

## ACID and concurrency

- **A — Atomicity:** all or nothing.
- **C — Consistency:** preserve defined constraints and invariants.
- **I — Isolation:** control interference between concurrent transactions.
- **D — Durability:** acknowledged commits survive covered failures.
- **Dirty read:** read uncommitted data.
- **Non-repeatable read:** same row, changed value.
- **Phantom read:** same predicate, changed set of rows.
- **Lost update:** one concurrent write overwrites another.
- **2PL:** acquire locks in growing phase, release in shrinking phase; guarantees conflict serializability, not deadlock-freedom.
- **Conflict serializability:** precedence graph is acyclic.
- **MVCC:** versions/snapshots allow readers to access a consistent view while writes are coordinated.
- **WAL:** log changes before corresponding data pages are written.

## Indexes and scale

- **Index:** faster suitable lookups; extra storage and write-maintenance cost.
- **B+ tree:** balanced ordered index; leaf entries support range scans.
- **Clustered:** defines row organization in engines that support it; typically at most one.
- **Secondary / non-clustered:** separate lookup structure; multiple can exist.
- **Composite index:** column order matters; leftmost-prefix is a useful starting intuition.
- **`EXPLAIN`:** inspect the optimizer's execution plan.
- **Sharding:** split data across nodes; **replication:** copy data across nodes.
- **CAP:** consistency/availability trade-off during a network partition.
- **BASE:** Basically Available, Soft state, Eventually consistent.

## Common interview traps

1. A candidate key is a **minimal** super key.
2. 2NF concerns full dependency on candidate keys; partial dependency is relevant for composite candidate keys.
3. BCNF is stricter than 3NF; do not define it only as “no transitive dependency.”
4. Normalization does not guarantee faster queries; it may add joins.
5. More indexes are not always better; they consume space and slow writes.
6. 2PL guarantees conflict serializability, not deadlock-freedom.
7. Isolation-level behavior and clustered-index behavior vary by DBMS.
8. Do not assume `TRUNCATE` always can—or always cannot—be rolled back.
9. Do not assume all NoSQL databases lack ACID transactions.
10. A foreign key can be `NULL` unless constrained otherwise.
11. `UNIQUE`-constraint `NULL` behavior varies by database.
12. A right-table predicate in `WHERE` can remove unmatched rows from a `LEFT JOIN`.
13. Clarify whether “Nth highest” means Nth row or Nth distinct value.
14. Clarify whether duplicates mean duplicate values or duplicate full records.

---
