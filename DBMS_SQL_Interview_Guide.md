# DBMS & SQL Interview Guide for Software Engineers

> **Purpose:** A compact, interview-oriented reference for learning DBMS fundamentals, explaining concepts clearly, solving SQL questions, and revising quickly before an SDE/backend interview.
>
> **How to use this guide**
> 1. **Learn:** Read Sections 1–8 in order. Focus on the examples and the reason behind each concept.
> 2. **Practice:** Explain each bold question aloud in 30–60 seconds. Write the SQL examples without looking.
> 3. **Revise:** Use the quick-revision sheet and flashcards at the end.
>
> **Important:** SQL behavior can vary across database engines and versions. Where behavior differs, this guide calls it out rather than presenting a vendor-specific rule as universal. MySQL examples generally assume MySQL 8.x and InnoDB unless noted.

---

## Contents

1. [DBMS fundamentals](#1-dbms-fundamentals)
2. [Relational model, keys, and ER diagrams](#2-relational-model-keys-and-er-diagrams)
3. [Functional dependencies and normalization](#3-functional-dependencies-and-normalization)
4. [Transactions, ACID, and recovery](#4-transactions-acid-and-recovery)
5. [Concurrency control and isolation](#5-concurrency-control-and-isolation)
6. [Indexes and query performance](#6-indexes-and-query-performance)
7. [SQL essentials and common comparisons](#7-sql-essentials-and-common-comparisons)
8. [Backend and distributed-database concepts](#8-backend-and-distributed-database-concepts)
9. [Interview answer patterns](#9-interview-answer-patterns)
10. [Quick revision sheet](#10-quick-revision-sheet)
11. [Rapid-fire question bank](#11-rapid-fire-question-bank)
12. [Practice checklist](#12-practice-checklist)

---

# 1. DBMS fundamentals

## 1.1 What is a DBMS?

A **Database Management System (DBMS)** is software that stores, retrieves, updates, and manages data. It provides facilities such as:

- **Querying:** Retrieve data without manually processing files.
- **Integrity:** Enforce constraints so invalid data is rejected.
- **Concurrency control:** Coordinate multiple users or requests accessing the same data.
- **Transactions:** Group operations into a logical unit of work.
- **Recovery:** Restore a consistent database state after failures.
- **Security:** Control who can access or modify data.

**Why use a DBMS instead of plain files?** With files, the application must implement querying, concurrency, validation, recovery, and relationship management itself. A DBMS centralizes these responsibilities and reduces inconsistent or duplicated data.

## 1.2 DBMS vs RDBMS

| DBMS | RDBMS |
|---|---|
| Broad term for software that manages databases. | A DBMS based on the relational model. |
| May use different data models. | Organizes data into relations (tables) with rows and columns. |
| Capabilities depend on the system. | Typically supports keys, constraints, relationships, and SQL. |

An **RDBMS is a type of DBMS**, not a competing category. MySQL, PostgreSQL, SQL Server, and Oracle Database are examples of relational database systems.

## 1.3 Schema, instance, and data independence

- **Schema:** The database's structure or blueprint—tables, columns, data types, relationships, and constraints.
- **Instance:** The actual data stored at a particular moment.
- **Data independence:** The ability to change one schema level without requiring changes at the next higher level.
  - **Physical data independence:** Change storage details (for example, an index or file organization) without changing the logical schema.
  - **Logical data independence:** Change the logical schema while minimizing changes to user views or applications.

## 1.4 Three-schema architecture

| Level | What it describes | Example |
|---|---|---|
| External / view | What a particular user or application sees. | A support dashboard sees customer name and ticket status. |
| Conceptual / logical | The overall logical structure and relationships. | Customer, Order, and Product tables. |
| Internal / physical | How data is stored and accessed. | Pages, files, indexes, and access paths. |

---

# 2. Relational model, keys, and ER diagrams

## 2.1 Keys: the one-line definitions

A **key** is an attribute or set of attributes used to identify rows or establish relationships.

| Key | Meaning | Example |
|---|---|---|
| **Super key** | Any set of columns that uniquely identifies a row; it may contain unnecessary columns. | `{student_id, name}` if `student_id` is unique. |
| **Candidate key** | A *minimal* super key: removing any attribute would break uniqueness. | `{student_id}`. |
| **Primary key** | The candidate key selected as the table's main identifier. It is unique and NOT NULL. | `student_id`. |
| **Alternate key** | A candidate key not selected as the primary key. | `email`, if it is also unique. |
| **Composite key** | A key made of two or more attributes. | `{order_id, product_id}`. |
| **Foreign key** | Attribute(s) referencing a candidate key—commonly a primary or unique key—in another or the same table. | `Employee.dept_id` references `Department.dept_id`. |
| **Surrogate key** | An artificial identifier with no business meaning. | Auto-generated `id`. |
| **Natural key** | A key based on meaningful business data. | A globally unique tax or registration number, where appropriate. |

**Remember:** Every candidate key is a super key, but not every super key is a candidate key. A table has one primary-key constraint, though that key can contain multiple columns. It can have multiple candidate keys and multiple unique constraints.

**Can a foreign key be NULL?** Yes, unless the column is also declared `NOT NULL`. A NULL foreign key usually means that the optional relationship is currently absent.

**Primary key vs UNIQUE constraint**

| Aspect | Primary key | UNIQUE constraint |
|---|---|---|
| Purpose | Main row identifier. | Enforce uniqueness on another column or column set. |
| NULL | Not allowed. | NULL handling depends on the database engine. |
| Count | One primary-key constraint per table. | Multiple UNIQUE constraints can exist. |
| Index | Commonly backed by an index. | Commonly backed by a unique index. |

Do not claim that every database handles NULLs in a UNIQUE constraint identically. For example, MySQL permits multiple NULL values in a UNIQUE index; other engines may differ.

## 2.2 Entity-Relationship (ER) model

The **ER model** describes the data and relationships before tables are implemented.

- **Entity:** A thing about which data is stored, such as `Student`, `Course`, or `Order`.
- **Attribute:** A property of an entity, such as `student_id` or `date_of_birth`.
- **Relationship:** An association, such as a student enrolling in a course.
- **Cardinality:** One-to-one (1:1), one-to-many (1:N), or many-to-many (M:N).
- **Weak entity:** An entity that cannot be uniquely identified without its owner entity. An `OrderLine` may be identified by `{order_id, line_number}`.

Attribute types often discussed in interviews:

- **Simple:** Cannot usefully be divided further for the model, such as `age`.
- **Composite:** Has meaningful parts, such as `address` split into street, city, and postal code.
- **Derived:** Computed from another value, such as age from date of birth.
- **Multivalued:** Can have multiple values, such as a person's phone numbers.

## 2.3 Mapping an ER model to relational tables

| ER concept | Relational mapping |
|---|---|
| Strong entity | Create a table; map attributes to columns and the entity key to its primary key. |
| 1:N relationship | Put a foreign key on the **many** side. |
| M:N relationship | Create a junction table with foreign keys to both entities. The pair is often a composite primary key. |
| Weak entity | Create a table containing the owner's foreign key and the weak entity's partial key; together they often form the primary key. |
| Multivalued attribute | Create a separate table with one row per value and a foreign key to the owner. |
| Composite attribute | Store its meaningful components as separate columns when they need to be queried independently. |

Example: `Student` and `Course` have an M:N relationship. Create `Enrollment(student_id, course_id, enrolled_at)` rather than placing a list of course IDs in the `Student` row.

---

# 3. Functional dependencies and normalization

## 3.1 Functional dependency (FD)

A **functional dependency** `X → Y` means that, in every valid state of the relation, a given value of `X` determines exactly one value of `Y`.

Example: `student_id → student_name` means one student ID cannot be associated with two different student names in a valid database state.

- `X` is the **determinant**.
- `Y` is the **dependent** attribute set.
- A **trivial FD** has `Y ⊆ X`, such as `{A, B} → A`.
- A **non-trivial FD** has at least one attribute in `Y` that is not in `X`.

FDs describe rules of the data model; they are not merely patterns noticed in a small sample of rows.

## 3.2 Armstrong's axioms

These three inference rules are sound and complete for functional dependencies:

1. **Reflexivity:** If `Y ⊆ X`, then `X → Y`.
2. **Augmentation:** If `X → Y`, then `XZ → YZ`.
3. **Transitivity:** If `X → Y` and `Y → Z`, then `X → Z`.

Useful derived rules include **union** (`X → Y` and `X → Z` imply `X → YZ`) and **decomposition** (`X → YZ` implies `X → Y` and `X → Z`).

## 3.3 Attribute closure and candidate keys

The **closure** `X⁺` is the set of all attributes functionally determined by `X` under the given FDs.

To compute it:

1. Start with `X⁺ = X`.
2. For each FD `A → B`, if `A ⊆ X⁺`, add `B` to `X⁺`.
3. Repeat until no more attributes can be added.
4. If `X⁺` contains every attribute in the relation, `X` is a **super key**. If it is also minimal, it is a **candidate key**.

This is a standard way to identify keys and reason about normal forms.

## 3.4 Why normalization exists: anomalies

A poorly designed wide table often repeats the same facts. This causes three classic anomalies:

| Anomaly | What goes wrong | Example |
|---|---|---|
| **Insert anomaly** | A fact cannot be inserted without an unrelated fact. | Cannot add a course until a student enrolls. |
| **Update anomaly** | The same fact must be changed in many rows; some copies may be missed. | A department name is updated in only some employee rows. |
| **Delete anomaly** | Removing one fact accidentally removes another fact. | Deleting the final enrollment also deletes the only stored details about the course. |

**Normalization** decomposes relations to reduce redundancy and prevent these anomalies while preserving the information and relationships required by the design.

## 3.5 Normal forms: the ladder

<details>
<summary><strong>1NF — First Normal Form</strong></summary>

Each cell contains a single value from its attribute domain; there are no repeating groups or list-like values in a column.

**Violation:** `phone_numbers = '111, 222, 333'` in one cell.

**Fix:** Store phone numbers in separate rows in a related table, such as `StudentPhone(student_id, phone_number)`.

</details>

<details>
<summary><strong>2NF — Second Normal Form</strong></summary>

A relation is in 1NF and every non-prime attribute is fully functionally dependent on **every candidate key**. In simpler interview language: no non-key attribute depends on only part of a composite candidate key.

**Example:** `Enrollment(order_id, product_id, product_name, quantity)` with key `{order_id, product_id}`. If `product_id → product_name`, then `product_name` depends on only part of the key. Move product details to `Product(product_id, product_name)`.

**Remember:** Partial dependency is relevant when a candidate key has multiple attributes. It is not a problem for a relation whose candidate keys are all single-attribute keys.

</details>

<details>
<summary><strong>3NF — Third Normal Form</strong></summary>

A relation is in 2NF and, for every non-trivial FD `X → A`, at least one of these is true:

- `X` is a super key, or
- `A` is a **prime attribute** (an attribute that belongs to some candidate key).

**Interview shorthand:** 3NF removes problematic transitive dependencies of non-key attributes on keys.

**Example:** `Student(student_id, dept_id, dept_name)` with `student_id → dept_id` and `dept_id → dept_name`. The department name depends on the department ID, not directly on the student. Move department details to `Department(dept_id, dept_name)`.

</details>

<details>
<summary><strong>BCNF — Boyce–Codd Normal Form</strong></summary>

A relation is in **BCNF** if, for every non-trivial FD `X → Y`, `X` is a super key.

BCNF is stricter than 3NF: it does not have 3NF's prime-attribute exception. Thus, every BCNF relation is in 3NF, but a 3NF relation may not be in BCNF.

A BCNF violation can occur in less obvious designs involving overlapping candidate keys. Do not define BCNF merely as “no transitive dependency”; use the determinant rule.

</details>

<details>
<summary><strong>4NF — Fourth Normal Form</strong></summary>

A relation is in 4NF if, for every non-trivial multivalued dependency `X ↠ Y`, `X` is a super key.

**Example:** A person can independently have several skills and several spoken languages. Storing both sets in one table creates every skill-language combination. Split into `PersonSkill(person_id, skill)` and `PersonLanguage(person_id, language)`.

</details>

### Normalization at a glance

| Form | Main issue addressed | Memory cue |
|---|---|---|
| 1NF | Repeating groups / non-atomic values | One value per cell. |
| 2NF | Partial dependency on part of a candidate key | Depends on the whole key. |
| 3NF | Certain transitive dependencies | Non-key facts depend on keys, not other non-key facts. |
| BCNF | Determinant that is not a super key | Every determinant is a super key. |
| 4NF | Independent multivalued facts | Separate independent multi-value sets. |

### 3NF vs BCNF

| 3NF | BCNF |
|---|---|
| For each non-trivial `X → A`, `X` is a super key **or** `A` is prime. | For each non-trivial `X → Y`, `X` must be a super key. |
| Less restrictive. | More restrictive. |
| A decomposition can be lossless and dependency-preserving. | A lossless BCNF decomposition may fail to preserve every FD. |

**Important design trade-off:** A standard 3NF synthesis can produce a lossless, dependency-preserving decomposition. A BCNF decomposition can be lossless but may not preserve all dependencies. In practice, keeping a dependency enforceable without a join can sometimes be more valuable than removing the last BCNF anomaly.

## 3.6 Denormalization

**Denormalization** deliberately adds controlled redundancy to improve read performance or simplify queries.

Examples include storing a precomputed order total or copying a frequently used customer display name into a read model.

- **Benefit:** Fewer joins or less work at read time.
- **Cost:** More storage and more complicated writes; duplicated values can become inconsistent.
- **When to use:** After measuring a read bottleneck and choosing a clear consistency strategy—not as a default substitute for good schema design.

Consistency can be maintained through application logic, database triggers, asynchronous events, or periodic rebuilds, depending on the freshness requirements.

---

# 4. Transactions, ACID, and recovery

## 4.1 What is a transaction?

A **transaction** is a sequence of database operations treated as one logical unit of work. Either the transaction commits, or its effects are rolled back according to the database's transaction and recovery rules.

Example: transferring ₹100 from account A to account B requires a debit and a credit. Committing only one side would corrupt the business operation.

Typical SQL control statements:

```sql
START TRANSACTION;

UPDATE Account
SET balance = balance - 100
WHERE account_id = 1;

UPDATE Account
SET balance = balance + 100
WHERE account_id = 2;

COMMIT;
-- Use ROLLBACK instead of COMMIT if validation or an operation fails.
```

A real implementation should also validate that the source account exists and has sufficient funds, and should handle concurrent updates safely.

## 4.2 ACID properties

| Property | Guarantee | Bank-transfer example |
|---|---|---|
| **Atomicity** | All operations happen, or none of the transaction's effects are committed. | If the credit fails, the debit is rolled back. |
| **Consistency** | A committed transaction preserves defined database constraints and invariants. | The transaction does not violate balance or account constraints. |
| **Isolation** | Concurrent transactions are controlled so their outcome meets the selected isolation guarantees. | Concurrent transfers do not produce an invalid lost-update result. |
| **Durability** | Once commit is acknowledged, committed changes survive failures covered by the database's durability guarantees. | A crash after commit does not erase the committed transfer. |

**Precision point:** “Consistency” does not automatically mean that every business rule is known to the DBMS. Constraints and application logic must encode the rules. “Isolation” also depends on the selected isolation level; it does not mean every database transaction always runs completely alone.

## 4.3 Transaction states

A common textbook state model is:

- **Active:** The transaction is executing.
- **Partially committed:** Its final statement has executed, but commit processing is not yet fully complete.
- **Committed:** The transaction has successfully committed.
- **Failed:** It can no longer proceed normally because of an error or failure.
- **Aborted:** Its effects have been rolled back; it may be restarted or ended.

Not every DBMS exposes these states directly to application code; this is a conceptual model.

## 4.4 Write-ahead logging (WAL) and checkpoints

**Write-ahead logging** records changes in a log before the corresponding data pages need to be written to their final database locations. The log supports recovery after a crash.

A **checkpoint** records a recovery position or state so the DBMS does not need to process the entire log from the beginning. Exact recovery procedures vary by engine.

WAL is a key implementation technique behind transaction recovery and durability, but the full durability guarantee also depends on commit configuration, storage behavior, and the database's documented guarantees.

---

# 5. Concurrency control and isolation

## 5.1 Why concurrency control is needed

Many transactions may execute at the same time. Without coordination, their operations can interfere and produce results that cannot be explained by a correct serial order.

A **schedule** is the order in which operations from concurrent transactions execute.

- **Serial schedule:** One transaction completes before the next starts.
- **Concurrent schedule:** Operations from transactions are interleaved.
- **Serializable schedule:** Its effect is equivalent to some serial order.

Serializability is a correctness target; it does not require the database to run every transaction one at a time.

## 5.2 Common read anomalies

| Anomaly | Meaning | Simple example |
|---|---|---|
| **Dirty read** | A transaction reads another transaction's uncommitted change. | T2 reads a new balance written by T1; T1 later rolls back. |
| **Non-repeatable read** | The same row is read twice and a committed update by another transaction changes its value between reads. | T1 reads a salary; T2 updates and commits it; T1 reads the new salary. |
| **Phantom read** | Repeating a predicate or range query returns a different set of rows because another transaction inserted or deleted matching rows. | T1 queries employees with salary above X; T2 inserts a matching employee; T1 repeats the query. |
| **Lost update** | Concurrent writes overwrite each other's changes. | Two requests read the same balance and each writes a value derived from the stale read. |

## 5.3 Isolation levels: the conceptual ANSI grid

The following is the classic textbook summary of the four SQL isolation levels:

| Isolation level | Dirty read | Non-repeatable read | Phantom read |
|---|---:|---:|---:|
| **Read Uncommitted** | Possible | Possible | Possible |
| **Read Committed** | Prevented | Possible | Possible |
| **Repeatable Read** | Prevented | Prevented | Possible under the classic ANSI model |
| **Serializable** | Prevented | Prevented | Prevented |

**Do not overgeneralize this table:** Real behavior depends on the database engine and its implementation (locks, MVCC, predicate or range locking, and snapshot semantics). For example, PostgreSQL's Repeatable Read uses snapshot isolation and prevents the classic phantom-read behavior, while MySQL InnoDB's Repeatable Read uses MVCC and locking behavior that also affects observed results. Always check the engine's documentation when an interviewer asks about a specific DBMS.

A safe interview summary is: higher isolation generally provides stronger guarantees but can reduce concurrency or increase retries/locking. Choose the weakest level that still preserves the application's correctness requirements.

## 5.4 Locks: shared vs exclusive

- **Shared lock (S):** Used for reading. Multiple transactions can usually hold shared locks on the same item simultaneously.
- **Exclusive lock (X):** Used for writing. It conflicts with both shared and exclusive locks on the same item.

| Existing lock | Request S | Request X |
|---|---:|---:|
| S | Compatible | Not compatible |
| X | Not compatible | Not compatible |

A transaction may **upgrade** a shared lock to an exclusive lock if the DBMS permits it and no conflicting lock prevents the upgrade.

## 5.5 Two-phase locking (2PL)

**Two-phase locking** has two phases:

1. **Growing phase:** The transaction acquires locks and does not release any.
2. **Shrinking phase:** The transaction releases locks and does not acquire new ones.

2PL guarantees conflict serializability, but **does not prevent deadlocks**. Two transactions can each hold a lock the other needs.

Variants:

- **Strict 2PL:** Holds exclusive locks until commit or abort; helps prevent cascading aborts and supports recoverable execution.
- **Rigorous 2PL:** Holds both shared and exclusive locks until commit or abort.

## 5.6 Serializability: precedence graph

To test **conflict serializability**:

1. Create one node for each transaction.
2. Add an edge `Ti → Tj` when an operation of `Ti` conflicts with and occurs before an operation of `Tj` on the same data item.
3. A conflict exists for read-write, write-read, and write-write pairs from different transactions; read-read is not a conflict.
4. If the graph is **acyclic**, the schedule is conflict-serializable. A topological ordering gives an equivalent serial order.
5. If the graph has a cycle, it is not conflict-serializable.

**Conflict vs view serializability:** View serializability is more general and includes some schedules that are not conflict-serializable. Testing view serializability is computationally difficult (NP-complete in the general case), so precedence graphs are the common practical interview test.

## 5.7 Deadlocks

A **deadlock** occurs when transactions wait indefinitely for one another's locks in a cycle.

Common strategies:

- **Detection:** Build or inspect a wait-for graph; a cycle indicates deadlock.
- **Timeout:** Abort a transaction that has waited too long.
- **Prevention/avoidance policies:** Use timestamp-based schemes such as Wait-Die or Wound-Wait.

| Scheme | Rule of thumb |
|---|---|
| **Wait-Die** | Older transaction may wait; younger transaction requesting a lock held by an older one aborts (“dies”). |
| **Wound-Wait** | Older transaction preempts/aborts a younger holder; younger transaction waits for an older holder. |

---

# 6. Indexes and query performance

## 6.1 What is an index?

An **index** is an auxiliary data structure that helps the database locate rows without scanning the entire table. It is commonly implemented using a B-tree or B+ tree variant, though hash and other index types also exist.

Example:

```sql
CREATE INDEX idx_employee_department
ON Employee(dept_id);
```

This may help queries that filter or join on `dept_id`:

```sql
SELECT employee_id, name
FROM Employee
WHERE dept_id = 10;
```

### Benefits and costs

- **Benefits:** Faster selective lookups, joins, and often sorting or range queries.
- **Costs:** Extra storage and additional work on inserts, deletes, and updates to indexed columns.
- **Rule:** Index columns based on actual query patterns and execution plans—not every column by default.

An optimizer may still choose a table scan when it estimates that scanning is cheaper, for example when a predicate returns a large fraction of the table.

## 6.2 B-tree vs B+ tree

- **B-tree:** Keys and associated records or pointers may appear in internal and leaf nodes.
- **B+ tree:** Internal nodes guide the search; data entries are stored at the leaves, which are commonly linked for efficient ordered traversal.

B+ trees are well suited to database indexes because they support balanced lookups and efficient range scans. Implementations vary, so avoid claiming every DBMS uses exactly the same index structure.

## 6.3 Clustered vs non-clustered indexes

| Clustered index | Non-clustered index |
|---|---|
| Defines the organization/order of the table's rows by the index key in engines that support clustered storage. | A separate index structure stores keys and row locators (or primary-key values). |
| Usually at most one per table because the table can have only one clustered row organization. | Multiple secondary/non-clustered indexes can exist. |
| Can be efficient for range access on the clustering key. | May require an additional lookup to retrieve the full row. |

**Engine-specific caveat:** Do not state that every database physically stores rows in clustered-index order. InnoDB stores table rows in the clustered index (the primary key is normally selected, or InnoDB creates one). SQL Server supports clustered indexes. PostgreSQL indexes do not continuously maintain physical row order; its `CLUSTER` command is a one-time physical reorganization rather than an always-maintained clustered index.

## 6.4 Index types and design points

- **Single-column index:** Indexes one column.
- **Composite index:** Indexes multiple columns, for example `(dept_id, hire_date)`.
- **Unique index:** Enforces uniqueness as well as supporting lookups.
- **Covering index:** Contains all columns needed by a query, allowing the engine to answer it from the index in suitable cases.
- **Hash index:** Can be effective for equality lookups in engines that support it; generally not suited to ordered range scans.

### Composite index and leftmost-prefix intuition

For an index on `(dept_id, hire_date)`, queries filtering by `dept_id` or by `dept_id` plus `hire_date` can often use the index efficiently. A query filtering only by `hire_date` may not be able to use the same index as effectively. Exact optimizer behavior depends on the engine.

### Practical index checklist

1. Index columns frequently used in selective `WHERE` predicates and joins.
2. Consider column order in composite indexes based on query patterns and selectivity.
3. Avoid redundant or rarely used indexes.
4. Check the execution plan with `EXPLAIN` (or the engine's equivalent).
5. Remember that functions or implicit type conversions on indexed columns can make predicates harder to optimize; write **sargable** predicates where possible.

---

# 7. SQL essentials and common comparisons

## 7.1 SQL command categories

| Category | Purpose | Common commands |
|---|---|---|
| **DDL** — Data Definition Language | Define or change database objects. | `CREATE`, `ALTER`, `DROP`, often `TRUNCATE`. |
| **DML** — Data Manipulation Language | Insert, change, or remove rows. | `INSERT`, `UPDATE`, `DELETE`, `MERGE` (where supported). |
| **DQL** — Data Query Language | Retrieve data. | `SELECT`. |
| **DCL** — Data Control Language | Manage permissions. | `GRANT`, `REVOKE`. |
| **TCL** — Transaction Control Language | Control transactions. | `COMMIT`, `ROLLBACK`, `SAVEPOINT`. |

The classification of some commands—especially `SELECT` and `TRUNCATE`—is presented differently in some references and products. In interviews, state the common classification and mention the database-specific behavior when relevant.

## 7.2 DELETE vs TRUNCATE vs DROP

| Aspect | `DELETE` | `TRUNCATE` | `DROP` |
|---|---|---|---|
| Effect | Removes selected rows, or all rows if no `WHERE` is supplied. | Removes all rows from a table. | Removes the table object itself. |
| `WHERE` | Supported. | Not supported. | Not applicable. |
| Table structure | Remains. | Remains. | Removed. |
| Logging/performance | Row changes are generally logged; cost depends on rows and engine. | Often faster for clearing a whole table; implementation varies. | Removes the object and associated definition. |
| Classification | DML. | Commonly treated as DDL. | DDL. |
| Rollback | Usually transactional when used in a transaction on a transactional table. | Database-dependent. | Database-dependent. |
| Identity/auto-increment | Usually does not reset it automatically. | Often resets it, but behavior varies. | Object and its identity definition are removed. |

**Key distinction:** `DELETE` can target rows; `TRUNCATE` empties the table; `DROP` removes the table.

**MySQL/InnoDB note:** `TRUNCATE TABLE` is treated as DDL, causes an implicit commit, and is not rolled back like a normal transactional `DELETE`. PostgreSQL, by contrast, supports rolling back `TRUNCATE` inside a transaction. Always answer rollback and identity-reset questions for the named database engine.

## 7.3 WHERE vs HAVING

- **`WHERE`:** Filters individual rows before grouping and aggregation.
- **`HAVING`:** Filters groups after `GROUP BY` and aggregation.

```sql
SELECT dept_id, COUNT(*) AS employee_count
FROM Employee
WHERE status = 'ACTIVE'       -- filters rows first
GROUP BY dept_id
HAVING COUNT(*) >= 5;         -- filters groups
```

Use `WHERE` for row-level predicates whenever possible; use `HAVING` for aggregate/group-level conditions.

## 7.4 JOINs

A **JOIN** combines rows from tables based on a related column or join condition.

Assume `Employee(dept_id)` references `Department(dept_id)`.

| Join | Result |
|---|---|
| **INNER JOIN** | Only rows with a match on both sides. |
| **LEFT JOIN** | Every row from the left table, plus matching right-side values; unmatched right-side columns are NULL. |
| **RIGHT JOIN** | Every row from the right table, plus matching left-side values; unmatched left-side columns are NULL. |
| **FULL OUTER JOIN** | All matched rows and all unmatched rows from both sides, with NULLs for the missing side. Not directly supported by MySQL. |
| **CROSS JOIN** | Cartesian product: every left row paired with every right row. |
| **SELF JOIN** | A table joined to itself, usually using aliases. |

```sql
-- Only employees whose department exists
SELECT e.name, d.department_name
FROM Employee AS e
INNER JOIN Department AS d
  ON d.dept_id = e.dept_id;

-- All employees, including those without a department
SELECT e.name, d.department_name
FROM Employee AS e
LEFT JOIN Department AS d
  ON d.dept_id = e.dept_id;
```

**Common trap:** A condition on the right-side table in the `WHERE` clause can remove NULL-extended rows and make a `LEFT JOIN` behave like an inner join for that condition. Put the condition in the `ON` clause when unmatched left rows must remain.

## 7.5 GROUP BY and aggregate functions

Common aggregate functions: `COUNT`, `SUM`, `AVG`, `MIN`, and `MAX`.

```sql
SELECT dept_id,
       COUNT(*) AS employee_count,
       AVG(salary) AS avg_salary
FROM Employee
WHERE status = 'ACTIVE'
GROUP BY dept_id
HAVING AVG(salary) > 50000
ORDER BY avg_salary DESC;
```

In portable SQL, every selected expression that is not aggregated should normally appear in the `GROUP BY` list. Some engines permit additional behavior, but it can be non-portable or depend on SQL mode.

## 7.6 Views

A **view** is a named query presented like a virtual table. It usually stores the query definition, not a separate copy of the result data.

```sql
CREATE VIEW ActiveEmployees AS
SELECT employee_id, name, dept_id
FROM Employee
WHERE status = 'ACTIVE';
```

**Why use views?**

- Simplify complex queries and provide a reusable abstraction.
- Restrict the columns or rows exposed to a user or application.
- Help separate application-facing structure from underlying tables.

A view is not automatically a performance optimization. Some views are updatable; others are not, depending on their definition and the database engine. **Materialized views** store query results and need refresh/maintenance; support and syntax vary by DBMS.

## 7.7 Triggers

A **trigger** is database logic that runs automatically in response to a defined event, commonly an `INSERT`, `UPDATE`, or `DELETE` on a table.

Typical timing:

- **BEFORE trigger:** Runs before the triggering row operation.
- **AFTER trigger:** Runs after the triggering operation.

Possible uses include audit records, enforcing rules that cannot be expressed as constraints, or maintaining derived data. Triggers should be used carefully: they can hide side effects, complicate debugging, and add work to writes. Prefer declarative constraints for simple integrity rules. Trigger capabilities and row/statement-level behavior vary by database; MySQL triggers are row-level.

## 7.8 MySQL vs NoSQL

This comparison is slightly misleading: **MySQL is a specific relational DBMS, while NoSQL is a broad category of non-relational database systems.** They are not two products of the same type.

| MySQL (relational) | NoSQL systems (category) |
|---|---|
| Data is primarily modeled in tables with defined columns and relationships. | Data models include document, key-value, wide-column, and graph. |
| SQL is the primary query language. | Query APIs and languages vary by product. |
| Strong fit for relational data, joins, constraints, and transactional workloads. | Often selected for particular access patterns, flexible data models, or distributed scale requirements. |
| Schema is generally defined and managed explicitly, though JSON columns are supported. | Some products allow flexible or evolving schemas; this is not universal. |
| Transaction and isolation behavior is well established, with engine-specific details. | Transaction support and consistency guarantees vary widely; many NoSQL systems support ACID transactions. |

**How to choose:** Start from the access patterns, consistency requirements, relationships, query needs, operational constraints, and scale. Do not choose NoSQL merely because a system is “large,” and do not assume NoSQL means “no transactions” or “eventual consistency.”

---

# 8. Backend and distributed-database concepts

These concepts are useful for backend/SDE interviews after the core DBMS topics are clear.

## 8.1 CAP theorem

During a network partition, a distributed system must make a trade-off between:

- **Consistency (C):** Every read receives the most recent write or an error, under the formal CAP definition.
- **Availability (A):** Every request to a non-failing node receives a response, though it may not contain the latest data.
- **Partition tolerance (P):** The system continues operating despite messages being lost or delayed between groups of nodes.

The popular shorthand says “choose two of three,” but that can mislead. In a real distributed system, partitions are a failure condition the design must handle; CAP describes the trade-off between consistency and availability **when a partition occurs**.

## 8.2 ACID vs BASE

- **ACID:** Atomicity, Consistency, Isolation, Durability; emphasizes transaction guarantees.
- **BASE:** Basically Available, Soft state, Eventually consistent; a shorthand for systems that prioritize availability and tolerate temporary inconsistency.

This is not a strict SQL-vs-NoSQL split. Products differ, and a distributed or NoSQL database may provide ACID transactions for some operations.

## 8.3 Sharding vs replication

| Sharding | Replication |
|---|---|
| Splits a dataset across nodes. | Copies the same data to multiple nodes. |
| Often used to distribute storage and write/query load. | Often used for redundancy, availability, and read scaling. |
| Requires a shard key and routing strategy. | Requires replication and consistency/failover policies. |

A system can use both sharding and replication.

## 8.4 MVCC

**Multi-Version Concurrency Control (MVCC)** keeps multiple versions of rows so readers can often access a consistent snapshot without blocking writers. Writers still need conflict handling, and exact behavior depends on the engine and isolation level.

MVCC is commonly used in modern relational databases, including PostgreSQL and MySQL InnoDB. It is not simply “optimistic concurrency” in every implementation; describe the version/snapshot idea rather than over-labeling it.

## 8.5 Query execution and EXPLAIN

The database optimizer chooses an execution plan using information such as available indexes, table statistics, and estimated row counts.

Use `EXPLAIN` (or the database's equivalent) to inspect whether a query uses an index, scans a table, joins in an unexpected order, or processes far more rows than expected. A good index is only useful when the optimizer can apply it to the query and estimates that doing so is beneficial.

---

# 9. Interview answer patterns

Use this structure for conceptual questions:

1. **Definition:** One precise sentence.
2. **Why it matters:** The problem the concept solves.
3. **Example:** One small practical example.
4. **Trade-off or caveat:** Mention only the most relevant one.

The following are concise answers you can adapt.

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

### Q: What is the difference between DELETE, TRUNCATE, and DROP?

**Answer:** `DELETE` removes rows and can filter with `WHERE`; `TRUNCATE` removes all rows while keeping the table definition; `DROP` removes the table object itself. Rollback, identity-reset, locking, and logging details depend on the database engine. In MySQL, `TRUNCATE` is DDL-like and causes an implicit commit.

### Q: What is a phantom read?

**Answer:** A phantom read occurs when the same predicate or range query is run twice in one transaction and returns a different set of rows because another transaction inserted or deleted rows that match the predicate. Exact prevention depends on the database's isolation implementation.

### Q: What is the difference between MySQL and NoSQL?

**Answer:** MySQL is a relational database product; NoSQL refers to several non-relational data-model families, such as document, key-value, wide-column, and graph databases. The choice depends on relationships, query patterns, consistency, transaction needs, and scaling requirements—not on a blanket rule that one is faster.

---

# 10. Quick revision sheet

## Normal forms

- **1NF:** Atomic values; no repeating groups.
- **2NF:** 1NF + no partial dependency of a non-prime attribute on part of a candidate key.
- **3NF:** For every non-trivial `X → A`, `X` is a super key or `A` is prime.
- **BCNF:** Every determinant of a non-trivial FD is a super key.
- **4NF:** Every determinant of a non-trivial multivalued dependency is a super key.

## ACID

- **A — Atomicity:** All or nothing.
- **C — Consistency:** Preserve defined constraints and invariants.
- **I — Isolation:** Control interference between concurrent transactions.
- **D — Durability:** Acknowledged commits survive covered failures.

## Isolation: classic ANSI summary

- **Read Uncommitted:** Dirty + non-repeatable + phantom reads possible.
- **Read Committed:** Dirty reads prevented; non-repeatable + phantom reads possible.
- **Repeatable Read:** Dirty + non-repeatable reads prevented; phantoms possible in the classic ANSI model.
- **Serializable:** Prevents all three classic anomalies.

*Check the DBMS-specific implementation before relying on this grid.*

## Keys

- **Super:** Uniquely identifies; may contain extra columns.
- **Candidate:** Minimal super key.
- **Primary:** Selected candidate key; unique and NOT NULL.
- **Alternate:** Candidate key not selected as primary.
- **Foreign:** References a candidate key in a related table.
- **Composite:** Contains multiple columns.

## Concurrency

- **2PL:** Grow by acquiring locks, then shrink by releasing locks.
- **2PL does not prevent deadlocks.**
- **Conflict serializability:** Precedence graph is acyclic.
- **Dirty read:** Read uncommitted data.
- **Non-repeatable read:** Same row, changed value.
- **Phantom read:** Same predicate, changed set of rows.

## Indexing

- **Index:** Faster row lookup; extra storage and write-maintenance cost.
- **B+ tree:** Balanced ordered index; linked leaves support range scans.
- **Clustered:** Defines row organization in engines that support it; usually at most one.
- **Non-clustered/secondary:** Separate index; multiple can exist.
- **Composite index:** Column order matters; leftmost-prefix behavior is a useful starting rule.

## SQL comparisons

- **WHERE:** Filters rows before grouping.
- **HAVING:** Filters groups after aggregation.
- **INNER JOIN:** Matching rows only.
- **LEFT JOIN:** All left rows plus matches.
- **RIGHT JOIN:** All right rows plus matches.
- **DELETE:** Remove selected rows.
- **TRUNCATE:** Empty table, keep definition.
- **DROP:** Remove table definition and object.
- **View:** Named query / virtual table.
- **Trigger:** Automatic database code in response to a defined event.

## Common interview traps

1. 2NF is about full dependency on candidate keys; partial dependency is relevant for composite candidate keys.
2. BCNF is stricter than 3NF; do not define it only as “no transitive dependency.”
3. Normalization does not guarantee faster queries; it may add joins.
4. More indexes are not always better; they slow writes and consume storage.
5. 2PL guarantees conflict serializability, not deadlock-freedom.
6. Do not assume every DBMS has the same clustered-index behavior.
7. Do not assume `TRUNCATE` always can—or always cannot—be rolled back.
8. Do not assume all NoSQL databases lack ACID transactions.
9. A foreign key can be NULL unless constrained otherwise.
10. UNIQUE-constraint NULL behavior varies by database.

---

# 11. Rapid-fire question bank

Try to answer each in one or two sentences before reading the answer.

| # | Question | Recall answer |
|---:|---|---|
| 1 | What is a DBMS? | Software for storing, querying, securing, and managing data, including integrity, concurrency, and recovery. |
| 2 | DBMS vs RDBMS? | RDBMS is a DBMS based on related tables, keys, and the relational model. |
| 3 | What is a schema? | The database structure: tables, columns, types, relationships, and constraints. |
| 4 | Schema vs instance? | Schema is the design; instance is the data at a particular time. |
| 5 | Three-schema architecture? | External/view, conceptual/logical, and internal/physical levels. |
| 6 | Data independence? | Change one schema level while minimizing changes to the level above it. |
| 7 | Super key vs candidate key? | A candidate key is a minimal super key. |
| 8 | Primary vs alternate key? | Primary is the selected candidate key; alternate is another candidate key. |
| 9 | Can a foreign key be NULL? | Yes, unless declared NOT NULL. |
| 10 | What is a composite key? | A key made from multiple columns. |
| 11 | What is an ER model? | A conceptual model of entities, attributes, and relationships. |
| 12 | How map M:N to tables? | Create a junction table with foreign keys to both entities. |
| 13 | What is a functional dependency? | `X → Y` means X determines Y. |
| 14 | Armstrong's axioms? | Reflexivity, augmentation, and transitivity. |
| 15 | Attribute closure? | All attributes derivable from a set under the given FDs. |
| 16 | Why normalize? | Reduce redundancy and insert, update, and delete anomalies. |
| 17 | Define 1NF. | Each cell contains a single atomic value; no repeating groups. |
| 18 | Define 2NF. | 1NF plus no partial dependency of non-prime attributes on a candidate key. |
| 19 | Define 3NF. | For every non-trivial `X → A`, X is a super key or A is prime. |
| 20 | Define BCNF. | Every determinant of a non-trivial FD is a super key. |
| 21 | Define 4NF. | Non-trivial multivalued dependencies have a super-key determinant. |
| 22 | Partial vs transitive dependency? | Partial is dependence on part of a composite candidate key; transitive is an indirect dependency through another attribute set. |
| 23 | What is denormalization? | Deliberately adding controlled redundancy to improve reads, at the cost of write complexity. |
| 24 | What is a transaction? | A logical unit of database work that commits or is rolled back. |
| 25 | Expand ACID. | Atomicity, Consistency, Isolation, Durability. |
| 26 | Transaction states? | Active, partially committed, committed, failed, and aborted (textbook model). |
| 27 | What is a schedule? | The order of operations from concurrent transactions. |
| 28 | What is serializability? | A concurrent schedule has the same effect as some serial order. |
| 29 | How test conflict serializability? | Build a precedence graph; acyclic means conflict-serializable. |
| 30 | Conflict vs view serializability? | View serializability is more general; conflict serializability is easier to test. |
| 31 | What is 2PL? | A growing lock-acquisition phase followed by a shrinking lock-release phase. |
| 32 | Does 2PL prevent deadlocks? | No. It ensures conflict serializability, not deadlock-freedom. |
| 33 | Strict vs rigorous 2PL? | Strict holds exclusive locks until commit/abort; rigorous holds all locks. |
| 34 | Shared vs exclusive lock? | Shared is compatible with other shared locks; exclusive conflicts with both modes. |
| 35 | What is a dirty read? | Reading another transaction's uncommitted data. |
| 36 | Non-repeatable vs phantom read? | A changed value for the same row vs a changed set of rows matching a predicate. |
| 37 | What is MVCC? | Managing row versions so transactions can read snapshots while writes are coordinated. |
| 38 | What is WAL? | Logging changes before corresponding data pages are written, supporting recovery. |
| 39 | What is an index? | An auxiliary structure that helps locate rows without a full table scan. |
| 40 | Why not index every column? | Indexes consume space and add work to inserts, updates, and deletes. |
| 41 | B-tree vs B+ tree? | B+ tree stores data entries at leaves and links leaves for ordered traversal; details vary by implementation. |
| 42 | Clustered vs non-clustered? | Clustered defines row organization in supporting engines; secondary indexes are separate structures. |
| 43 | DDL vs DML? | DDL defines objects; DML changes table data. |
| 44 | WHERE vs HAVING? | WHERE filters rows; HAVING filters groups. |
| 45 | INNER vs LEFT JOIN? | INNER returns matches; LEFT preserves every row from the left side. |
| 46 | What is a view? | A named query exposed like a virtual table. |
| 47 | What is a trigger? | Database code automatically run in response to a defined event. |
| 48 | DELETE vs TRUNCATE vs DROP? | Delete rows; empty the table; remove the table object. |
| 49 | MySQL vs NoSQL? | MySQL is relational; NoSQL is a category of non-relational data stores. |
| 50 | Sharding vs replication? | Sharding partitions data; replication copies data. |
| 51 | What is CAP about? | Consistency/availability trade-offs during network partitions in distributed systems. |
| 52 | What does EXPLAIN do? | Shows the optimizer's planned query execution strategy. |

---

# 12. Practice checklist

Use this as a self-assessment. Mark each item only when you can do it without notes.

## Explain

- [ ] Explain DBMS vs RDBMS and why applications use a DBMS.
- [ ] Define super, candidate, primary, alternate, foreign, and composite keys.
- [ ] Explain 1NF, 2NF, 3NF, BCNF, and 4NF with a small example.
- [ ] Explain ACID using a money-transfer transaction.
- [ ] Distinguish dirty, non-repeatable, and phantom reads.
- [ ] Explain 2PL, serializability, and why 2PL does not eliminate deadlocks.
- [ ] Explain what an index improves and what it costs.
- [ ] Compare MySQL with the NoSQL category without overgeneralizing.

## Write SQL

- [ ] Write an `INNER JOIN` and a `LEFT JOIN`.
- [ ] Write a query with `WHERE`, `GROUP BY`, and `HAVING`.
- [ ] Explain what happens when a right-table filter is placed in the `WHERE` clause of a `LEFT JOIN`.
- [ ] Create a primary key, foreign key, UNIQUE constraint, and index.
- [ ] Use a transaction with `COMMIT` and `ROLLBACK`.
- [ ] Read a basic `EXPLAIN` plan and identify a table scan versus an index access.

## Reason about design

- [ ] Identify insert, update, and delete anomalies in a denormalized table.
- [ ] Find candidate keys using attribute closure.
- [ ] Spot partial, transitive, and multivalued dependencies.
- [ ] Choose a composite index based on a query's filter and sort pattern.
- [ ] Explain when denormalization is justified and how duplicated data stays consistent.

---

## Suggested final revision sequence

**30 minutes before the interview:**

1. Spend 8 minutes on keys, FDs, and normal forms.
2. Spend 7 minutes on ACID, isolation anomalies, and 2PL.
3. Spend 7 minutes on indexes, clustered vs secondary indexes, and query plans.
4. Spend 5 minutes writing JOIN + GROUP BY + HAVING queries.
5. Spend 3 minutes reviewing the common traps.

**Interview rule:** Give the definition first, then a concrete example, then one trade-off or database-specific caveat. That is usually clearer and more convincing than reciting a long textbook paragraph.

















# DBMS & SQL Interview Handbook

> **Audience:** Software engineers and backend developers  
> **Focus:** Core DBMS concepts, practical SQL, query-writing patterns, and interview revision  
> **SQL style:** Mostly standard SQL. Some syntax and behavior vary by database engine (PostgreSQL, MySQL, SQL Server, Oracle, etc.); engine-specific notes are called out where important.

---

## How to use these notes

1. **Understand:** Read the concept and its example. Be able to explain *why* the query works.
2. **Practice:** Cover the answer, write the query yourself, then compare it.
3. **Revise:** Use the quick-revision sheet and checklist at the end. Revisit weak topics using spaced repetition (for example, after 1 day, 3 days, and 7 days).

### Contents

- [1. SQL foundations](#1-sql-foundations)
- [2. Keys and constraints](#2-keys-and-constraints)
- [3. Filtering, grouping, and aggregation](#3-filtering-grouping-and-aggregation)
- [4. Joins](#4-joins)
- [5. Normalization and denormalization](#5-normalization-and-denormalization)
- [6. Subqueries and CTEs](#6-subqueries-and-ctes)
- [7. Window functions and ranking](#7-window-functions-and-ranking)
- [8. Indexes and query performance](#8-indexes-and-query-performance)
- [9. Transactions and ACID](#9-transactions-and-acid)
- [10. Data modification, duplicates, and triggers](#10-data-modification-duplicates-and-triggers)
- [11. Common interview query patterns](#11-common-interview-query-patterns)
- [12. Quick revision sheet](#12-quick-revision-sheet)
- [13. Self-test checklist](#13-self-test-checklist)

---

# 1. SQL foundations

## 1.1 What are the main categories of SQL commands?

| Category | Purpose | Common commands |
|---|---|---|
| **DDL** — Data Definition Language | Define or change database objects | `CREATE`, `ALTER`, `DROP`, `TRUNCATE`* |
| **DML** — Data Manipulation Language | Insert, change, or remove rows | `INSERT`, `UPDATE`, `DELETE` |
| **DQL** — Data Query Language | Read data | `SELECT` |
| **DCL** — Data Control Language | Manage permissions | `GRANT`, `REVOKE` |
| **TCL** — Transaction Control Language | Manage transactions | `COMMIT`, `ROLLBACK`, `SAVEPOINT` |

\*Some learning materials classify `TRUNCATE` differently. It is commonly grouped with DDL because of its table-level behavior, but exact classification and behavior can vary by DBMS.

## 1.2 What is the difference between `DELETE`, `TRUNCATE`, and `DROP`?

| Command | What it removes | `WHERE` supported? | Table definition remains? | Important notes |
|---|---|---:|---:|---|
| `DELETE` | Selected rows, or all rows if no filter is supplied | Yes | Yes | Row-level operation; can usually be used inside a transaction; delete triggers generally fire where supported. |
| `TRUNCATE` | All rows | No | Yes | Usually faster for clearing a table; identity/sequence behavior, trigger behavior, foreign-key restrictions, and rollback support are DBMS-specific. |
| `DROP` | The table object itself, including its data and definition | No | No | The table must generally be recreated before it can be used again. |

**Interview-safe explanation:** `DELETE` removes rows, `TRUNCATE` empties a table, and `DROP` removes the table. Avoid saying that `TRUNCATE` can *never* be rolled back: for example, PostgreSQL and SQL Server can roll it back inside a transaction, while MySQL commonly treats it as DDL with an implicit commit.

## 1.3 What is the difference between `UNION` and `UNION ALL`?

- `UNION` combines result sets and removes duplicate rows.
- `UNION ALL` combines result sets without removing duplicates, so it is usually less expensive.
- Each query must return the same number of columns, in compatible data types and corresponding positions.

```sql
SELECT city FROM customers
UNION
SELECT city FROM suppliers;
```

Use `UNION ALL` when duplicates are meaningful or do not need to be removed.

---

# 2. Keys and constraints

## 2.1 What is a primary key?

A **primary key (PK)** uniquely identifies each row in a table. Its values must be unique and cannot be `NULL`. A table has one primary-key constraint, which may consist of one column or multiple columns (a **composite primary key**).

```sql
CREATE TABLE employees (
    employee_id   INT PRIMARY KEY,
    employee_name VARCHAR(100),
    department_id INT
);
```

A primary key is a logical integrity constraint. Whether it is also the table's physical clustered index depends on the DBMS.

## 2.2 What is a foreign key?

A **foreign key (FK)** is a column or set of columns whose values reference a candidate key—commonly a primary key—in another table. It enforces referential integrity: a non-`NULL` foreign-key value must match a referenced key, subject to the constraint definition.

```sql
CREATE TABLE departments (
    department_id   INT PRIMARY KEY,
    department_name VARCHAR(100) NOT NULL
);

CREATE TABLE employees (
    employee_id   INT PRIMARY KEY,
    employee_name VARCHAR(100) NOT NULL,
    department_id INT,
    FOREIGN KEY (department_id)
        REFERENCES departments(department_id)
);
```

In this example, an employee may have no department because `department_id` is nullable. Add `NOT NULL` if every employee must belong to a department.

## 2.3 Primary key vs. foreign key

| Primary key | Foreign key |
|---|---|
| Identifies a row in its own table | References a key in another or the same table |
| Must be unique and non-`NULL` | Values may repeat; `NULL` is allowed unless prohibited |
| One primary-key constraint per table | A table can have multiple foreign-key constraints |
| Enforces entity integrity | Enforces referential integrity |

## 2.4 What are constraints?

Constraints protect data quality by enforcing rules in the database.

| Constraint | Purpose |
|---|---|
| `NOT NULL` | Requires a value |
| `UNIQUE` | Prevents duplicate values for the constrained column set (NULL handling varies by DBMS) |
| `PRIMARY KEY` | Unique, non-`NULL` row identifier |
| `FOREIGN KEY` | Enforces a valid reference to another key |
| `CHECK` | Requires a Boolean condition to be satisfied |
| `DEFAULT` | Supplies a value when an insert omits the column or uses `DEFAULT` |

**Default constraint example**

```sql
CREATE TABLE products (
    product_id INT PRIMARY KEY,
    product_name VARCHAR(100) NOT NULL,
    price DECIMAL(10, 2) DEFAULT 0.00
);
```

A default does not normally override an explicitly supplied `NULL`; use `NOT NULL` as well when `NULL` must be rejected.

## 2.5 What is cascading in foreign keys?

Referential actions define what happens to child rows when a referenced parent key is updated or deleted.

- `ON DELETE CASCADE`: deleting the parent also deletes matching child rows.
- `ON UPDATE CASCADE`: changing the referenced key updates matching child foreign keys.
- `ON DELETE SET NULL`: sets the child foreign-key value to `NULL` (the column must allow `NULL`).
- `RESTRICT` / `NO ACTION`: prevents the parent change when dependent rows exist; exact timing and behavior can differ by DBMS.

```sql
CREATE TABLE orders (
    order_id INT PRIMARY KEY,
    customer_id INT,
    FOREIGN KEY (customer_id)
        REFERENCES customers(customer_id)
        ON DELETE CASCADE
);
```

Use cascading rules deliberately. A cascade can remove or change many dependent rows.

---

# 3. Filtering, grouping, and aggregation

## 3.1 What is the difference between `WHERE` and `HAVING`?

- `WHERE` filters individual rows **before** grouping and aggregation.
- `HAVING` filters groups **after** `GROUP BY` and aggregate calculations.

```sql
SELECT department_id, COUNT(*) AS employee_count
FROM employees
WHERE department_id IS NOT NULL
GROUP BY department_id
HAVING COUNT(*) > 5;
```

Here, `WHERE` removes employees without a department. `HAVING` keeps only departments with more than five employees.

## 3.2 What does `GROUP BY` do?

`GROUP BY` puts rows with the same grouping value(s) into groups so aggregate functions can calculate one result per group.

```sql
SELECT department_id,
       AVG(salary) AS average_salary,
       COUNT(*) AS employee_count
FROM employees
GROUP BY department_id;
```

Common aggregate functions:

| Function | Meaning |
|---|---|
| `COUNT(*)` | Counts rows |
| `COUNT(column)` | Counts non-`NULL` values in that column |
| `COUNT(DISTINCT column)` | Counts distinct non-`NULL` values |
| `SUM(column)` | Adds non-`NULL` values |
| `AVG(column)` | Calculates the average of non-`NULL` values |
| `MIN(column)` / `MAX(column)` | Finds the minimum / maximum non-`NULL` value |

## 3.3 `GROUP BY` vs. `DISTINCT`

- `DISTINCT` removes duplicate rows from the selected result.
- `GROUP BY` forms groups, commonly so aggregates can be calculated for each group.

```sql
-- Unique department IDs
SELECT DISTINCT department_id
FROM employees;

-- Number of employees in each department
SELECT department_id, COUNT(*) AS employee_count
FROM employees
GROUP BY department_id;
```

A `GROUP BY` without aggregates can often produce the same unique values as `DISTINCT`, but the intent is different.

## 3.4 How do you fetch unique records?

Use `DISTINCT` on the selected columns. Uniqueness applies to the **combination of all selected columns**, not just one column.

```sql
SELECT DISTINCT department_id
FROM employees;
```

## 3.5 What is `LIKE` used for?

`LIKE` performs pattern matching, commonly in a `WHERE` clause.

| Pattern | Meaning |
|---|---|
| `'A%'` | Starts with `A` |
| `'%son'` | Ends with `son` |
| `'%ann%'` | Contains `ann` |
| `'A_'` | Exactly two characters, starting with `A` |

```sql
SELECT employee_id, employee_name
FROM employees
WHERE employee_name LIKE 'A%';
```

`%` matches zero or more characters; `_` matches one character. Case sensitivity depends on the DBMS and collation.

---

# 4. Joins

A **join** combines rows from tables using a related column or join condition.

Assume these tables:

```text
employees(employee_id, employee_name, department_id, manager_id)
departments(department_id, department_name)
```

## 4.1 Main join types

| Join | Result |
|---|---|
| `INNER JOIN` | Only rows with a match on both sides |
| `LEFT JOIN` / `LEFT OUTER JOIN` | Every left-table row, plus matching right-table values; unmatched right-side columns are `NULL` |
| `RIGHT JOIN` / `RIGHT OUTER JOIN` | Every right-table row, plus matching left-table values; unmatched left-side columns are `NULL` |
| `FULL OUTER JOIN` | Every row from both sides; unmatched columns on the other side are `NULL` |
| `CROSS JOIN` | Cartesian product: every left row paired with every right row |
| Self join | A table joined to itself; this is a pattern, not a separate SQL join keyword |

**DBMS note:** PostgreSQL, SQL Server, and Oracle support `FULL OUTER JOIN`. MySQL does not support it directly; it can be emulated with `LEFT JOIN` plus `RIGHT JOIN` (or another equivalent pattern) combined with `UNION`/`UNION ALL` carefully.

## 4.2 `INNER JOIN` example

Find employees who have a matching department:

```sql
SELECT e.employee_name,
       d.department_name
FROM employees AS e
INNER JOIN departments AS d
    ON d.department_id = e.department_id;
```

## 4.3 `LEFT JOIN` example

Return every employee, including employees who have no department:

```sql
SELECT e.employee_name,
       d.department_name
FROM employees AS e
LEFT JOIN departments AS d
    ON d.department_id = e.department_id;
```

For an employee without a matching department, `department_name` is `NULL`.

## 4.4 `RIGHT JOIN` example

Return every department, including departments with no employees:

```sql
SELECT d.department_name,
       e.employee_name
FROM employees AS e
RIGHT JOIN departments AS d
    ON d.department_id = e.department_id;
```

This can also be written as a `LEFT JOIN` by swapping the table order. Many teams prefer `LEFT JOIN` for readability and consistency.

## 4.5 Self join: employee and manager

A self join matches rows in a table to other rows in the same table. Here, `manager_id` references another employee's `employee_id`.

```sql
SELECT e.employee_name AS employee,
       m.employee_name AS manager
FROM employees AS e
LEFT JOIN employees AS m
    ON m.employee_id = e.manager_id;
```

A `LEFT JOIN` keeps employees who do not have a manager (for example, the CEO).

## 4.6 A common join pitfall: filtering after a `LEFT JOIN`

A condition on the right table in the `WHERE` clause can remove the `NULL`-extended rows and make the result behave like an inner join.

```sql
-- Keeps all employees; only matches departments named 'Engineering'
SELECT e.employee_name, d.department_name
FROM employees AS e
LEFT JOIN departments AS d
    ON d.department_id = e.department_id
   AND d.department_name = 'Engineering';
```

Move the condition to `WHERE` only when you intend to exclude employees without a matching Engineering department.

---

# 5. Normalization and denormalization

## 5.1 What is normalization?

**Normalization** is the process of structuring relational tables to reduce unnecessary duplication and avoid data anomalies. It usually decomposes a large table into related tables and connects them with keys.

The common goals are to reduce:

- **Update anomalies:** the same fact must be changed in multiple rows.
- **Insert anomalies:** a fact cannot be inserted without an unrelated fact.
- **Delete anomalies:** deleting one fact accidentally removes another fact.

## 5.2 First Normal Form (1NF)

A table is in **1NF** when each cell contains a single value from its attribute's domain, there are no repeating groups or multi-value columns, and rows can be uniquely identified.

**Not ideal:**

| student_id | student_name | courses |
|---|---|---|
| 1 | Asha | DBMS, Java |

**A 1NF-style representation:**

| student_id | student_name | course |
|---|---|---|
| 1 | Asha | DBMS |
| 1 | Asha | Java |

In a real design, a separate student table and enrollment table would usually avoid repeating the student's name.

## 5.3 Second Normal Form (2NF)

A table is in **2NF** when it is in 1NF and every non-key attribute depends on the **whole** candidate key—not just part of a composite candidate key.

Partial dependencies are relevant when a candidate key contains multiple columns. If every candidate key is a single column, the table is already free of partial-key dependencies.

**Example:** Suppose `enrollments(student_id, course_id, student_name, course_name, grade)` has composite key `(student_id, course_id)`.

- `student_name` depends only on `student_id`.
- `course_name` depends only on `course_id`.
- `grade` depends on the combination `(student_id, course_id)`.

Move student and course details into their own tables; keep the relationship and grade in the enrollment table.

## 5.4 Third Normal Form (3NF)

A table is in **3NF** when it is in 2NF and has no problematic transitive dependency of non-key attributes on a candidate key. In practical interview language: non-key attributes should depend on the key, the whole key, and nothing but the key.

**Example:** In `employees(employee_id, department_id, department_name)`, if `employee_id` determines `department_id`, and `department_id` determines `department_name`, then department name is transitively dependent on employee ID. Store department details in a separate `departments` table.

## 5.5 BCNF (Boyce–Codd Normal Form)

BCNF is stricter than 3NF. For every non-trivial functional dependency `X → Y`, `X` must be a superkey. It addresses certain dependency anomalies that can remain in 3NF.

For most entry- and mid-level interviews, be ready to explain 1NF, 2NF, 3NF, and the core idea of BCNF.

## 5.6 What is denormalization?

**Denormalization** deliberately introduces controlled redundancy—for example, by storing a frequently needed summary or copying a value—to reduce joins or speed up read-heavy workloads.

**Trade-off:** reads may become simpler or faster, but writes become more complex, storage use increases, and duplicated values must be kept consistent. Denormalize based on measured workload, not by default.

---

# 6. Subqueries and CTEs

## 6.1 What is a subquery?

A **subquery** is a query nested inside another SQL statement. It may return a scalar value, a list of values, or a table-like result, depending on where it is used.

Example: employees earning more than the company average salary.

```sql
SELECT employee_name, salary
FROM employees
WHERE salary > (
    SELECT AVG(salary)
    FROM employees
);
```

The inner query calculates the average salary; the outer query filters employees against that value.

## 6.2 Subquery vs. join

| Subquery | Join |
|---|---|
| Embeds one query inside another | Combines rows from two or more table sources |
| Often useful for scalar calculations, existence checks, or filtering | Often useful when columns from multiple tables are required |
| May be correlated or non-correlated | Uses a join condition (except `CROSS JOIN`) |

Do not claim that a subquery always runs first or that a join is always faster. Modern optimizers can transform many equivalent query forms. Choose the clearest correct expression, then inspect the execution plan if performance matters.

## 6.3 What is a Common Table Expression (CTE)?

A **CTE** is a named result set defined with `WITH` and available to the statement that follows it. It can make complex SQL easier to read and can support recursive queries.

```sql
WITH engineering_employees AS (
    SELECT employee_id, employee_name, salary
    FROM employees
    WHERE department_id = 10
)
SELECT employee_name, salary
FROM engineering_employees
WHERE salary > 80000;
```

A CTE is not necessarily a physically stored or materialized temporary table. Whether it is inlined or materialized depends on the DBMS and query plan.

## 6.4 CTE vs. subquery

- Use a **CTE** to name and organize a query component, especially when the statement has multiple logical steps or recursion.
- Use a **subquery** when the nested logic is short and easy to understand in place.
- Neither form is inherently faster in every database; inspect the plan for performance-sensitive queries.

---

# 7. Window functions and ranking

## 7.1 What are window functions?

Window functions calculate a value across a set of related rows while preserving the individual rows in the result. Unlike `GROUP BY`, they do not collapse each group into one output row.

General form:

```sql
function_name(...) OVER (
    PARTITION BY ...
    ORDER BY ...
)
```

- `PARTITION BY` divides rows into independent windows.
- `ORDER BY` defines ordering within each window.
- A frame clause can further define which rows contribute to some window calculations.

## 7.2 `ROW_NUMBER`, `RANK`, and `DENSE_RANK`

| Function | Tie behavior | Example ranks for scores `100, 100, 90` |
|---|---|---|
| `ROW_NUMBER()` | Always assigns a distinct sequential number | `1, 2, 3` (order between tied rows may be nondeterministic unless more sort columns are supplied) |
| `RANK()` | Ties share rank; leaves gaps | `1, 1, 3` |
| `DENSE_RANK()` | Ties share rank; no gaps | `1, 1, 2` |

Example: assign a row number by salary, highest first.

```sql
SELECT employee_name,
       salary,
       ROW_NUMBER() OVER (
           ORDER BY salary DESC, employee_id
       ) AS row_num
FROM employees;
```

The `employee_id` tie-breaker makes the ordering deterministic when salaries are equal.

## 7.3 How do you find the Nth highest salary?

First clarify what the interviewer means:

- **Nth row:** use `ROW_NUMBER()`; ties occupy separate positions.
- **Nth distinct salary:** use `DENSE_RANK()`; equal salaries share a rank.

Example: third-highest **distinct** salary.

```sql
WITH salary_ranks AS (
    SELECT salary,
           DENSE_RANK() OVER (ORDER BY salary DESC) AS salary_rank
    FROM employees
    WHERE salary IS NOT NULL
)
SELECT DISTINCT salary
FROM salary_ranks
WHERE salary_rank = 3;
```

Replace `3` with `N`. If fewer than `N` distinct salaries exist, the query returns no row. Use `RANK()` only when gaps after ties are desired.

---

# 8. Indexes and query performance

## 8.1 What is an index?

An **index** is a data structure maintained by the database to help locate rows without scanning the entire table. It can improve reads for suitable filters, joins, sorting, and grouping operations.

```sql
CREATE INDEX idx_customers_name
ON customers(customer_name);
```

An index is not automatically useful for every query. The optimizer chooses whether to use it.

## 8.2 When should you create an index?

Consider an index when a column is frequently used in:

- Selective `WHERE` filters.
- Join conditions, especially foreign-key lookup paths.
- `ORDER BY` or `GROUP BY` operations where the index ordering can help.
- Workloads where the read benefit outweighs the write and storage cost.

## 8.3 When might an index not help?

- The table is very small and a table scan is cheaper.
- The column has low selectivity (for example, a boolean column), depending on the query and data distribution.
- The query returns a large percentage of the table.
- The index is rarely used but adds write and storage overhead.
- The query expression prevents the optimizer from using the index efficiently.

Indexes add maintenance work to `INSERT`, `UPDATE`, and `DELETE`, and consume storage.

## 8.4 Common index types

| Type | Typical use |
|---|---|
| B-tree / B+ tree | General-purpose equality and range lookups; common default |
| Hash | Equality lookups in DBMSs that support it; generally not for range ordering |
| Full-text | Token-based search in large text fields |
| Spatial | Queries involving geographic or geometric data |

Available index types and their exact behavior are DBMS-specific.

## 8.5 Clustered vs. non-clustered index

| Clustered index | Non-clustered index |
|---|---|
| Defines or is closely tied to the physical/logical organization of table rows | Separate index structure that points to the corresponding table row or row locator |
| Often efficient for range scans following the clustering key | Can support many alternative lookup paths |
| A table generally has at most one clustered organization | A table can generally have multiple non-clustered indexes |

**Important DBMS note:** The implementation differs. SQL Server explicitly distinguishes clustered and non-clustered indexes. In InnoDB, the primary key is the clustered index. Other engines use different storage and terminology. Do not present one engine's implementation as universal.

## 8.6 Composite indexes

A composite index covers multiple columns:

```sql
CREATE INDEX idx_orders_customer_date
ON orders(customer_id, order_date);
```

Column order matters. In B-tree indexes, a composite index commonly supports predicates using the leading column(s), so `(customer_id, order_date)` is not generally interchangeable with `(order_date, customer_id)`. Design the order around real query patterns and verify with an execution plan.

## 8.7 How do you investigate a slow query?

1. **Measure first:** identify the slow statement and its frequency, latency, and row counts.
2. **Inspect the execution plan:** use `EXPLAIN` or the DBMS's equivalent (and analyze/actual-plan options where appropriate).
3. **Check access paths:** look for expensive scans, poor join strategies, inaccurate estimates, and missing or unused indexes.
4. **Reduce unnecessary work:** select only needed columns; filter early where logically valid; avoid fetching excess rows.
5. **Keep predicates index-friendly:** avoid wrapping indexed columns in functions when a range predicate can express the same condition.
6. **Review data and schema:** check skew, statistics, join keys, data types, and indexes.
7. **Retest:** compare plans and timings using representative data.

Do not blindly rewrite every subquery as a join or add indexes to every filtered column. Confirm the actual bottleneck.

---

# 9. Transactions and ACID

## 9.1 What is a transaction?

A **transaction** is a logical unit of work containing one or more database operations. It should either complete according to the transaction's rules or be rolled back when it cannot complete safely.

```sql
BEGIN TRANSACTION;

UPDATE accounts
SET balance = balance - 500
WHERE account_id = 1;

UPDATE accounts
SET balance = balance + 500
WHERE account_id = 2;

COMMIT;
```

Transaction-start syntax varies (`BEGIN`, `START TRANSACTION`, etc.) by DBMS. In production, also validate that the intended rows were updated and handle failures with rollback.

## 9.2 Explain ACID properties

| Property | Meaning | Example intuition |
|---|---|---|
| **Atomicity** | The transaction's operations succeed as a unit or are rolled back as a unit | A transfer must not debit one account without crediting the other |
| **Consistency** | A committed transaction preserves declared rules and database invariants | Constraints continue to hold after the transfer |
| **Isolation** | Concurrent transactions behave according to the configured isolation level | Concurrent operations should not produce disallowed interference or anomalies |
| **Durability** | Once committed, changes survive failures covered by the DBMS's durability guarantees | A committed payment is not lost after a restart |

Isolation is not simply “uncommitted changes are never visible.” Visibility and anomalies depend on the isolation level (for example, Read Uncommitted, Read Committed, Repeatable Read, or Serializable) and the DBMS implementation.

---

# 10. Data modification, duplicates, and triggers

## 10.1 Find duplicate values

Question: Find email addresses used by more than one row.

```sql
SELECT email,
       COUNT(*) AS occurrences
FROM employees
GROUP BY email
HAVING COUNT(*) > 1;
```

This returns duplicated email values and their counts. If `email` can be `NULL`, remember that `GROUP BY` groups `NULL` values together; decide whether `NULL` should count as a duplicate for the business rule.

## 10.2 Delete duplicates while keeping one row

A safe workflow is:

1. Define what makes a row a duplicate (here, same `email`).
2. Decide which row to keep (here, the smallest `id`).
3. Preview the rows that would be deleted.
4. Delete inside a transaction where supported, verify the result, and commit.
5. Add a `UNIQUE` constraint or unique index if duplicates must not return.

**Preview query using `ROW_NUMBER()`:**

```sql
WITH ranked_employees AS (
    SELECT id,
           email,
           ROW_NUMBER() OVER (
               PARTITION BY email
               ORDER BY id
           ) AS rn
    FROM employees
)
SELECT id, email
FROM ranked_employees
WHERE rn > 1;
```

The preview marks every row after the first in each email group as a duplicate. To delete those rows, use the syntax for your database engine.

**PostgreSQL:**

```sql
WITH ranked_employees AS (
    SELECT id,
           ROW_NUMBER() OVER (
               PARTITION BY email
               ORDER BY id
           ) AS rn
    FROM employees
)
DELETE FROM employees AS e
USING ranked_employees AS r
WHERE e.id = r.id
  AND r.rn > 1;
```

**MySQL 8+:**

```sql
DELETE e
FROM employees AS e
JOIN (
    SELECT id
    FROM (
        SELECT id,
               ROW_NUMBER() OVER (
                   PARTITION BY email
                   ORDER BY id
               ) AS rn
        FROM employees
    ) AS ranked
    WHERE rn > 1
) AS duplicates
    ON duplicates.id = e.id;
```

These examples keep the row with the smallest `id` in each email group. SQL Server and other DBMSs have their own supported forms; check the engine's `DELETE` syntax. Also ensure `id` is a stable, non-`NULL` key. If `NULL` emails should not be grouped as duplicates, filter them out in the ranking query. Run the preview first and use a transaction where supported so the change can be checked before committing.

**Prevention:**

```sql
ALTER TABLE employees
ADD CONSTRAINT uq_employees_email UNIQUE (email);
```

Use this only if the business rule truly requires email uniqueness. `NULL` handling in unique constraints differs by DBMS.

## 10.3 What is a trigger?

A **trigger** is database logic that automatically runs when a configured event occurs, commonly `INSERT`, `UPDATE`, or `DELETE` on a table or view. Triggers can support auditing, derived data, or specialized integrity rules.

Types and timing vary by DBMS; common distinctions include `BEFORE` and `AFTER`, and row-level and statement-level triggers.

**Trade-offs:** triggers can centralize rules close to the data, but hidden side effects can make debugging and testing harder. Use them intentionally and document their behavior.

---

# 11. Common interview query patterns

The examples below assume conventional table and column names. Adapt them to the schema given in an interview. Use explicit column lists rather than `SELECT *` in production-facing queries.

## 11.1 Employees who joined after a date, with department names

```sql
SELECT e.employee_name,
       d.department_name
FROM employees AS e
INNER JOIN departments AS d
    ON d.department_id = e.department_id
WHERE e.joining_date > DATE '2022-01-01';
```

This returns employees who joined after the date **and** have a matching department. The date-literal syntax may vary; in some DBMSs use `'2022-01-01'` or a typed date parameter.

## 11.2 Customers who placed more than five orders

```sql
SELECT c.customer_id,
       c.customer_name,
       COUNT(o.order_id) AS order_count
FROM customers AS c
INNER JOIN orders AS o
    ON o.customer_id = c.customer_id
GROUP BY c.customer_id, c.customer_name
HAVING COUNT(o.order_id) > 5;
```

The inner join excludes customers with no orders. Use a `LEFT JOIN` if the report must include customers with zero orders (and retain `COUNT(o.order_id)`, not `COUNT(*)`, to count matched orders).

## 11.3 Revenue and order count by product category

```sql
SELECT product_category,
       SUM(revenue) AS total_revenue,
       AVG(revenue) AS average_revenue,
       COUNT(order_id) AS order_count
FROM sales
GROUP BY product_category;
```

This assumes one row per order/category contribution. If an order can appear on multiple line items, clarify whether “order count” means line-item count or distinct orders; use `COUNT(DISTINCT order_id)` when appropriate.

## 11.4 Employees earning more than the company average

```sql
SELECT employee_name,
       salary
FROM employees
WHERE salary > (
    SELECT AVG(salary)
    FROM employees
);
```

`AVG` ignores `NULL` salary values. Employees with `NULL` salaries will not satisfy the comparison.

## 11.5 Employees with their managers

```sql
SELECT e.employee_name AS employee,
       m.employee_name AS manager
FROM employees AS e
LEFT JOIN employees AS m
    ON m.employee_id = e.manager_id;
```

This is a self join. The `LEFT JOIN` keeps employees whose `manager_id` is `NULL` or has no matching row.

## 11.6 Combine employee names and customers who have placed orders

```sql
SELECT employee_name AS name
FROM employees

UNION

SELECT c.customer_name AS name
FROM customers AS c
WHERE EXISTS (
    SELECT 1
    FROM orders AS o
    WHERE o.customer_id = c.customer_id
);
```

`UNION` removes duplicate names across the combined result. Use `UNION ALL` if repeated names should remain distinct; in a real system, consider selecting an entity type and ID as well as the display name.

## 11.7 Categorize employees by salary with `CASE`

```sql
SELECT employee_name,
       CASE
           WHEN salary IS NULL THEN 'Unknown'
           WHEN salary > 100000 THEN 'High'
           WHEN salary >= 50000 THEN 'Medium'
           ELSE 'Low'
       END AS salary_category
FROM employees;
```

The order of `WHEN` conditions matters: the first matching condition wins. The thresholds are illustrative and should match the business requirement.

## 11.8 Assign a row number to employees by salary

```sql
SELECT employee_name,
       salary,
       ROW_NUMBER() OVER (
           ORDER BY salary DESC, employee_id
       ) AS row_num
FROM employees;
```

The additional `employee_id` sort key makes ties deterministic.

## 11.9 Find employees who have worked in multiple departments

Assume `employee_department(employee_id, department_id)` stores department assignments.

```sql
SELECT employee_id,
       COUNT(DISTINCT department_id) AS department_count
FROM employee_department
GROUP BY employee_id
HAVING COUNT(DISTINCT department_id) > 1;
```

`COUNT(DISTINCT ...)` avoids counting the same department more than once for an employee.

---

# 12. Quick revision sheet

Use this section for a fast refresh immediately before an interview.

| Topic | Remember this |
|---|---|
| Primary key | Unique row identifier; no `NULL`; can be composite |
| Foreign key | Enforces a valid reference to a key in another or the same table |
| `WHERE` | Filters rows before grouping |
| `HAVING` | Filters groups after aggregation |
| `GROUP BY` | One output group per distinct grouping-key combination |
| `DISTINCT` | Removes duplicate selected rows |
| `INNER JOIN` | Matching rows only |
| `LEFT JOIN` | All left rows, matching right rows where present |
| `FULL OUTER JOIN` | All rows from both sides, where supported |
| 1NF | Atomic values; no repeating groups |
| 2NF | 1NF + no partial dependency on part of a composite candidate key |
| 3NF | 2NF + no problematic transitive dependency of non-key attributes |
| Denormalization | Intentional redundancy to improve selected read workloads |
| Index | Speeds up suitable reads; costs storage and write maintenance |
| Composite index | Column order matters; leading columns are important |
| Transaction | A logical unit of work |
| ACID | Atomicity, Consistency, Isolation, Durability |
| `ROW_NUMBER` | Unique sequential row numbers |
| `RANK` | Ties share rank; gaps follow |
| `DENSE_RANK` | Ties share rank; no gaps |
| CTE | Named query result defined with `WITH`; can be recursive |
| Trigger | Database code automatically invoked by configured events |
| `UNION` | Combines and removes duplicate result rows |
| `UNION ALL` | Combines and preserves duplicates |
| `DELETE` | Removes rows; can filter with `WHERE` |
| `TRUNCATE` | Empties a table; transactional behavior varies by DBMS |
| `DROP` | Removes the table object |

## Five interview habits that improve answers

1. **Clarify the requirement:** “Nth row” and “Nth distinct value” are different questions.
2. **State assumptions:** identify the primary key, duplicate definition, nullable columns, and expected handling of unmatched rows.
3. **Explain edge cases:** ties, `NULL`, zero matching rows, and duplicate join keys often change the answer.
4. **Know your database engine:** transaction behavior, index implementation, date syntax, and supported joins can vary.
5. **Discuss trade-offs:** explain read/write cost, correctness, and maintainability—not only query syntax.

---

# 13. Self-test checklist

Mark a topic only when you can explain it without looking at the notes and write a working example.

- [ ] Classify common SQL commands (DDL, DML, DQL, DCL, TCL).
- [ ] Explain primary keys, foreign keys, unique constraints, and cascading actions.
- [ ] Explain `DELETE` vs. `TRUNCATE` vs. `DROP` with DBMS-specific caveats.
- [ ] Explain `WHERE` vs. `HAVING`, and `GROUP BY` vs. `DISTINCT`.
- [ ] Write `INNER`, `LEFT`, `RIGHT`, and (where supported) `FULL OUTER` joins.
- [ ] Write a self join for employee-manager relationships.
- [ ] Explain 1NF, 2NF, 3NF, BCNF, and denormalization.
- [ ] Compare subqueries, joins, and CTEs without making unsupported performance claims.
- [ ] Explain `ROW_NUMBER`, `RANK`, and `DENSE_RANK` and solve the Nth-highest-salary problem.
- [ ] Explain when indexes help, when they hurt, and how composite-index order matters.
- [ ] Explain clustered vs. non-clustered indexes for the DBMS you use.
- [ ] Explain transactions, ACID, and isolation levels at a high level.
- [ ] Find and safely remove duplicate rows; explain how to prevent them returning.
- [ ] Explain triggers and their trade-offs.
- [ ] Analyze a slow query using an execution plan.

---

## Final reminder

For interviews, knowing the definition is only the first step. Be ready to **write the query, explain each clause, describe edge cases, and discuss the trade-offs**. When asked about behavior that differs by database engine, name the engine rather than giving a universal claim.

