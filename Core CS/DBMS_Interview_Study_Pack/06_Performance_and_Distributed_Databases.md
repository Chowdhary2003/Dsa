# Indexes, query performance and distributed databases

> **Priority:** P0 indexing; P1 distributed systems  
> **Target outcome:** Choose indexes from workload patterns, inspect query plans and explain data-distribution trade-offs.

## How to study this module

Read once for understanding. Then close the file and answer the retrieval checks below. Return only to the paragraphs you could not reconstruct. For SQL-heavy sections, write the query from a blank editor before revealing or reviewing the example.

## Retrieval checks

- [ ] Explain index benefits and write/storage costs.
- [ ] Reason about composite-index order and leftmost-prefix behavior.
- [ ] Describe a practical slow-query investigation using EXPLAIN.
- [ ] Distinguish sharding from replication and describe CAP during a partition.

---

# 7. Indexes and query performance

## 7.1 What is an index?

An **index** is an auxiliary data structure that helps the database locate rows without scanning the entire table. It is commonly implemented using a B-tree or B+ tree variant, though hash and other index types also exist.

```sql
CREATE INDEX idx_employee_department
ON employees(department_id);
```

This may help queries that filter or join on `department_id`:

```sql
SELECT employee_id, employee_name
FROM employees
WHERE department_id = 10;
```

### Benefits and costs

- **Benefits:** Faster selective lookups, joins, and often sorting or range queries.
- **Costs:** Extra storage and additional work on inserts, deletes, and updates to indexed columns.
- **Rule:** Index based on actual query patterns and execution plans—not every column by default.

The optimizer may still choose a table scan when it estimates that scanning is cheaper, for example when a predicate returns a large fraction of the table.

## 7.2 B-tree vs. B+ tree

- **B-tree:** Keys and associated records or pointers may appear in internal and leaf nodes.
- **B+ tree:** Internal nodes guide the search; data entries are stored at the leaves, which are commonly linked for efficient ordered traversal.

B+ trees are well suited to database indexes because they support balanced lookups and efficient range scans. Implementations vary, so avoid claiming every DBMS uses exactly the same structure.

## 7.3 Clustered vs. non-clustered indexes

| Clustered index | Non-clustered / secondary index |
|---|---|
| Defines the organization/order of table rows in engines that support clustered storage. | A separate index structure stores keys and row locators (or primary-key values). |
| Usually at most one per table because the table has one clustered row organization. | Multiple secondary indexes can exist. |
| Can be efficient for range access on the clustering key. | May require an additional lookup to retrieve the full row. |

**Engine-specific caveat:** Do not state that every database physically stores rows in clustered-index order. InnoDB stores table rows in the clustered index (normally the primary key, or an internally created one). SQL Server supports clustered indexes. PostgreSQL indexes do not continuously maintain physical row order; its `CLUSTER` command is a one-time physical reorganization rather than an always-maintained clustered index.

## 7.4 Common index types

| Type | Typical use |
|---|---|
| Single-column index | Indexes one column. |
| Composite index | Indexes multiple columns, for example `(department_id, hire_date)`. |
| Unique index | Enforces uniqueness as well as supporting lookups. |
| Covering index | Contains all columns needed by a query, allowing the engine to answer it from the index in suitable cases. |
| Hash index | Can be effective for equality lookups in engines that support it; generally not suited to ordered range scans. |
| Full-text index | Supports token-based search in large text fields where available. |
| Spatial index | Supports geographic or geometric queries where available. |

Available index types and exact behavior are DBMS-specific.

## 7.5 Composite indexes and leftmost-prefix intuition

For an index on `(department_id, hire_date)`, queries filtering by `department_id` or by `department_id` plus `hire_date` can often use the index efficiently. A query filtering only by `hire_date` may not use the same index as effectively.

Column order matters. Design it around the workload's filter and sort patterns, then verify the optimizer's choice. Exact behavior depends on the engine.

## 7.6 When an index may not help

- The table is very small and a table scan is cheaper.
- The predicate returns a large percentage of the table.
- The column has low selectivity (for example, a boolean column), depending on the query and data distribution.
- The index is rarely used but adds write and storage overhead.
- A function or implicit type conversion on the indexed column makes the predicate harder to optimize.

Write **sargable** predicates where possible: express filters in a form that allows the optimizer to use an index.

## 7.7 Practical index checklist

1. Index columns frequently used in selective `WHERE` predicates and joins.
2. Choose composite-index column order based on query patterns and selectivity.
3. Avoid redundant or rarely used indexes.
4. Check the execution plan with `EXPLAIN` (or the engine's equivalent).
5. Remember that functions or implicit type conversions on indexed columns can make predicates harder to optimize.

## 7.8 How to investigate a slow query

1. **Measure first:** Identify the slow statement and its frequency, latency, and row counts.
2. **Inspect the plan:** Use `EXPLAIN` or the DBMS's equivalent (and analyze/actual-plan options where appropriate).
3. **Check access paths:** Look for expensive scans, poor join strategies, inaccurate estimates, and missing or unused indexes.
4. **Reduce unnecessary work:** Select only needed columns; filter early where logically valid; avoid fetching excess rows.
5. **Keep predicates index-friendly:** Avoid wrapping indexed columns in functions when a range predicate can express the same condition.
6. **Review data and schema:** Check skew, statistics, join keys, data types, and indexes.
7. **Retest:** Compare plans and timings using representative data.

The optimizer chooses a plan using information such as available indexes, table statistics, and estimated row counts. Do not blindly rewrite every subquery as a join or add indexes to every filtered column. Confirm the actual bottleneck.

---

---

# 8. Backend and distributed-database concepts

These concepts are useful for backend/SDE interviews after the core relational and SQL topics are clear.

## 8.1 CAP theorem

During a network partition, a distributed system must make a trade-off between:

- **Consistency (C):** Every read receives the most recent write or an error, under the formal CAP definition.
- **Availability (A):** Every request to a non-failing node receives a response, though it may not contain the latest data.
- **Partition tolerance (P):** The system continues operating despite messages being lost or delayed between groups of nodes.

The popular shorthand says “choose two of three,” but that can mislead. In a real distributed system, partitions are a failure condition the design must handle; CAP describes the trade-off between consistency and availability **when a partition occurs**.

## 8.2 ACID vs. BASE

- **ACID:** Atomicity, Consistency, Isolation, Durability; emphasizes transaction guarantees.
- **BASE:** Basically Available, Soft state, Eventually consistent; a shorthand for systems that prioritize availability and tolerate temporary inconsistency.

This is not a strict SQL-vs-NoSQL split. Products differ, and a distributed or NoSQL database may provide ACID transactions for some operations.

## 8.3 Sharding vs. replication

| Sharding | Replication |
|---|---|
| Splits a dataset across nodes. | Copies the same data to multiple nodes. |
| Often used to distribute storage and write/query load. | Often used for redundancy, availability, and read scaling. |
| Requires a shard key and routing strategy. | Requires replication and consistency/failover policies. |

A system can use both sharding and replication.

## 8.4 MVCC

**Multi-Version Concurrency Control (MVCC)** keeps multiple versions of rows so readers can often access a consistent snapshot without blocking writers. Writers still need conflict handling, and exact behavior depends on the engine and isolation level.

MVCC is commonly used in modern relational databases, including PostgreSQL and MySQL InnoDB. It is not simply “optimistic concurrency” in every implementation; describe the version/snapshot idea rather than over-labeling it.

## 8.5 MySQL vs. NoSQL

This comparison is slightly misleading: **MySQL is a specific relational DBMS, while NoSQL is a broad category of non-relational database systems.** They are not two products of the same type.

| MySQL (relational) | NoSQL systems (category) |
|---|---|
| Data is primarily modeled in tables with defined columns and relationships. | Data models include document, key-value, wide-column, and graph. |
| SQL is the primary query language. | Query APIs and languages vary by product. |
| Strong fit for relational data, joins, constraints, and transactional workloads. | Often selected for particular access patterns, flexible data models, or distributed scale requirements. |
| Schema is generally defined and managed explicitly, though JSON columns are supported. | Some products allow flexible or evolving schemas; this is not universal. |
| Transaction and isolation behavior is well established, with engine-specific details. | Transaction support and consistency guarantees vary widely; many NoSQL systems support ACID transactions. |

**How to choose:** Start from access patterns, consistency requirements, relationships, query needs, operational constraints, and scale. Do not choose NoSQL merely because a system is “large,” and do not assume NoSQL means “no transactions” or “eventual consistency.”

---
