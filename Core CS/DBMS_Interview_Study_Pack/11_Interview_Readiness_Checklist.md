# Interview readiness checklist

> Mark an item only when you can explain it without notes and, where relevant, write a working example.

# 12. Practice checklist and revision plan

Mark an item only when you can explain it **without notes** and, where relevant, write a working example.

## Explain concepts

- [ ] Explain DBMS vs. RDBMS and why applications use a DBMS.
- [ ] Explain schema vs. instance and the three-schema architecture.
- [ ] Define super, candidate, primary, alternate, foreign, and composite keys.
- [ ] Explain ER cardinalities and map 1:N and M:N relationships to tables.
- [ ] Explain functional dependencies, Armstrong's axioms, and attribute closure.
- [ ] Explain 1NF, 2NF, 3NF, BCNF, and 4NF with small examples.
- [ ] Explain insert, update, and delete anomalies.
- [ ] Explain ACID using a money-transfer transaction.
- [ ] Distinguish dirty, non-repeatable, phantom reads, and lost updates.
- [ ] Explain isolation levels and why engine-specific behavior matters.
- [ ] Explain 2PL, serializability, and why 2PL does not eliminate deadlocks.
- [ ] Explain WAL, checkpoints, and MVCC at a high level.
- [ ] Compare MySQL with the NoSQL category without overgeneralizing.
- [ ] Explain CAP, sharding, and replication.

## Write SQL

- [ ] Create a table with primary key, foreign key, `UNIQUE`, `CHECK`, `DEFAULT`, and `NOT NULL` constraints.
- [ ] Write `INNER JOIN`, `LEFT JOIN`, `RIGHT JOIN`, and a self join.
- [ ] Explain the `LEFT JOIN` filter pitfall (`ON` vs. `WHERE`).
- [ ] Write a query with `WHERE`, `GROUP BY`, `HAVING`, and `ORDER BY`.
- [ ] Use `COUNT(*)`, `COUNT(column)`, and `COUNT(DISTINCT column)` correctly.
- [ ] Write a `UNION` and explain when `UNION ALL` is preferable.
- [ ] Write a scalar subquery and a CTE.
- [ ] Use `ROW_NUMBER`, `RANK`, and `DENSE_RANK`; solve the Nth-highest-salary problem.
- [ ] Find duplicate values and preview rows before deleting duplicates.
- [ ] Use a transaction with `COMMIT` and `ROLLBACK`.

## Reason about performance and design

- [ ] Choose a useful index based on a query's filter and join pattern.
- [ ] Explain composite-index order and leftmost-prefix intuition.
- [ ] Explain clustered vs. secondary indexes for the DBMS you use.
- [ ] Read a basic `EXPLAIN` plan and identify a table scan vs. index access.
- [ ] Identify insert, update, and delete anomalies in a denormalized table.
- [ ] Find candidate keys using attribute closure.
- [ ] Spot partial, transitive, and multivalued dependencies.
- [ ] Explain when denormalization is justified and how duplicated data stays consistent.
- [ ] Explain the trade-offs of sharding and replication.

## Suggested 30-minute final revision

| Time | Focus |
|---:|---|
| 8 min | Keys, functional dependencies, and normal forms. |
| 7 min | ACID, isolation anomalies, 2PL, and deadlocks. |
| 7 min | Indexes, clustered vs. secondary indexes, and query plans. |
| 5 min | Write `JOIN` + `GROUP BY` + `HAVING` queries. |
| 3 min | Review the common interview traps. |

## Spaced-repetition loop

- **Day 0:** Learn a topic and write one example without looking.
- **Day 1:** Re-answer the flashcards and rewrite the query from memory.
- **Day 3:** Explain the topic aloud and solve a slightly changed example.
- **Day 7:** Take the checklist as a closed-book test; revisit only failed items.

**Interview rule:** Give the definition first, then a concrete example, then one trade-off or database-specific caveat. Be ready to write the query, explain each clause, and discuss edge cases—not just recite a definition.