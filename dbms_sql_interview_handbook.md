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
