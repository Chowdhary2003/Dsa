# DBMS & SQL Interview Playbook

> **Audience:** Software engineers, backend developers, and SDE candidates
> **Purpose:** Learn DBMS fundamentals, design relational schemas, write interview-ready SQL, reason about transactions, and revise efficiently.
> **SQL baseline:** Mostly standard SQL. Examples use MySQL 8+ where a dialect-specific form is needed; behavior may differ across MySQL/InnoDB, PostgreSQL, SQL Server, and Oracle.

## How to use this playbook

Use the guide in four passes rather than trying to memorize every paragraph at once.

1. **Build the mental model:** Read Sections 1–3 in order. Be able to explain what a DBMS does, how tables relate, and why normalization matters.
2. **Write SQL:** Work through Sections 4–5. Cover each query, write it from memory, and test the edge cases (`NULL`, ties, duplicates, and unmatched rows).
3. **Reason like an engineer:** Study Sections 6–8. Connect transaction guarantees, query plans, indexes, and distributed-system trade-offs to real backend behavior.
4. **Retrieve, don't reread:** Use the quick sheet, flashcards, and checklist at the end. Revisit weak topics after **1 day, 3 days, and 7 days**.

### Interview answer formula

For a conceptual question, use this order:

**Definition → Why it matters → Small example → Trade-off or caveat.**

Aim for a clear 30–60 second answer first. Add depth only when the interviewer asks for it.

## Contents

- [1. DBMS foundations](#1-dbms-foundations)
- [2. Relational modeling, keys, and constraints](#2-relational-modeling-keys-and-constraints)
- [3. Functional dependencies and normalization](#3-functional-dependencies-and-normalization)
- [4. SQL foundations and query building](#4-sql-foundations-and-query-building)
- [5. SQL patterns for interviews](#5-sql-patterns-for-interviews)
- [6. Transactions and concurrency control](#6-transactions-and-concurrency-control)
- [7. Indexes and query performance](#7-indexes-and-query-performance)
- [8. Backend and distributed-database concepts](#8-backend-and-distributed-database-concepts)
- [9. Interview answer templates](#9-interview-answer-templates)
- [10. Quick revision sheet](#10-quick-revision-sheet)
- [11. Rapid-fire flashcards](#11-rapid-fire-flashcards)
- [12. Practice checklist and revision plan](#12-practice-checklist-and-revision-plan)

---

# 1. DBMS foundations

## 1.1 What is a DBMS?

A **Database Management System (DBMS)** is software that stores, retrieves, updates, and manages data. It provides capabilities that an application would otherwise have to implement itself:

| Capability | What it provides |
|---|---|
| Querying | Retrieve data without manually processing files. |
| Integrity | Enforce constraints so invalid data is rejected. |
| Concurrency control | Coordinate concurrent requests accessing the same data. |
| Transactions | Group related operations into a logical unit of work. |
| Recovery | Restore a consistent state after failures. |
| Security | Control who can read or modify data. |

**Why use a DBMS instead of plain files?** With files, the application must build querying, validation, concurrency, recovery, and relationship management itself. A DBMS centralizes these responsibilities and helps reduce inconsistent or duplicated data.

## 1.2 DBMS vs. RDBMS

| DBMS | RDBMS |
|---|---|
| Broad term for software that manages databases. | A DBMS based on the relational model. |
| May use different data models. | Organizes data into relations (tables) with rows and columns. |
| Capabilities depend on the system. | Typically supports keys, constraints, relationships, and SQL. |

An **RDBMS is a type of DBMS**, not a competing category. MySQL, PostgreSQL, SQL Server, and Oracle Database are relational database systems.

## 1.3 Schema, instance, and data independence

- **Schema:** The database structure or blueprint—tables, columns, data types, relationships, and constraints.
- **Instance:** The actual data stored at a particular moment.
- **Data independence:** The ability to change one schema level without requiring changes at the next higher level.
  - **Physical data independence:** Change storage details (for example, an index or file organization) without changing the logical schema.
  - **Logical data independence:** Change the logical schema while minimizing changes to user views or applications.

### Three-schema architecture

| Level | What it describes | Example |
|---|---|---|
| External / view | What a particular user or application sees. | A support dashboard sees customer name and ticket status. |
| Conceptual / logical | The overall logical structure and relationships. | `Customer`, `Order`, and `Product` entities. |
| Internal / physical | How data is stored and accessed. | Pages, files, indexes, and access paths. |

**Recall cue:** External = user view; conceptual = logical design; internal = physical storage.

---

# 2. Relational modeling, keys, and constraints

## 2.1 Keys: precise definitions

A **key** is an attribute or set of attributes used to identify rows or establish relationships.

| Key | Meaning | Example |
|---|---|---|
| **Super key** | Any set of columns that uniquely identifies a row; it may contain unnecessary columns. | `{student_id, name}` if `student_id` is already unique. |
| **Candidate key** | A *minimal* super key: removing any attribute breaks uniqueness. | `{student_id}`. |
| **Primary key (PK)** | The candidate key selected as the table's main identifier. It is unique and `NOT NULL`. | `student_id`. |
| **Alternate key** | A candidate key not selected as the primary key. | `email`, if it is also unique. |
| **Composite key** | A key made of two or more attributes. | `{order_id, product_id}`. |
| **Foreign key (FK)** | Attribute(s) referencing a candidate key—commonly a primary or unique key—in another or the same table. | `employees.dept_id` references `departments.dept_id`. |
| **Surrogate key** | An artificial identifier with no business meaning. | Auto-generated `id`. |
| **Natural key** | A key based on meaningful business data. | A globally unique registration number, where appropriate. |

**Key relationships to remember:**

- Every candidate key is a super key, but not every super key is a candidate key.
- A table has one primary-key constraint, but that key can contain multiple columns.
- A table can have multiple candidate keys, alternate keys, unique constraints, and foreign-key constraints.
- A foreign key can be `NULL` unless the column is also declared `NOT NULL`; a nullable FK usually represents an optional relationship.

## 2.2 Primary key vs. UNIQUE constraint

| Aspect | Primary key | `UNIQUE` constraint |
|---|---|---|
| Purpose | Main row identifier. | Enforces uniqueness on another column or column set. |
| `NULL` | Not allowed. | Handling depends on the database engine. |
| Count | One primary-key constraint per table. | Multiple unique constraints can exist. |
| Index | Commonly backed by an index. | Commonly backed by a unique index. |

Do not claim that every database handles `NULL` in a unique constraint identically. For example, MySQL permits multiple `NULL` values in a unique index; other engines may differ.

## 2.3 Constraints and referential integrity

Constraints protect data quality by enforcing rules in the database.

| Constraint | Purpose |
|---|---|
| `NOT NULL` | Requires a value. |
| `UNIQUE` | Prevents duplicate values for the constrained column set; `NULL` handling varies by DBMS. |
| `PRIMARY KEY` | Unique, non-`NULL` row identifier. |
| `FOREIGN KEY` | Enforces a valid reference to another key. |
| `CHECK` | Requires a Boolean condition to be satisfied. |
| `DEFAULT` | Supplies a value when an insert omits the column or uses `DEFAULT`. |

Example:

```sql
CREATE TABLE departments (
    department_id   INT PRIMARY KEY,
    department_name VARCHAR(100) NOT NULL
);

CREATE TABLE employees (
    employee_id   INT PRIMARY KEY,
    employee_name VARCHAR(100) NOT NULL,
    department_id INT,
    salary        DECIMAL(10, 2) CHECK (salary >= 0),
    status        VARCHAR(20) DEFAULT 'ACTIVE',
    FOREIGN KEY (department_id)
        REFERENCES departments(department_id)
);
```

In this example, `department_id` is nullable, so an employee may have no department. Add `NOT NULL` if every employee must belong to one. A default does not normally override an explicitly supplied `NULL`; use `NOT NULL` as well when `NULL` must be rejected.

### Foreign-key actions (cascading)

Referential actions define what happens to child rows when a referenced parent key is updated or deleted.

- `ON DELETE CASCADE`: deleting the parent also deletes matching child rows.
- `ON UPDATE CASCADE`: changing the referenced key updates matching child foreign keys.
- `ON DELETE SET NULL`: sets the child FK to `NULL`; the column must allow `NULL`.
- `RESTRICT` / `NO ACTION`: prevents the parent change when dependent rows exist; exact timing and behavior can differ by DBMS.

Use cascading rules deliberately. A cascade can remove or change many dependent rows.

## 2.4 Entity-Relationship (ER) model

The **ER model** describes data and relationships before tables are implemented.

- **Entity:** A thing about which data is stored, such as `Student`, `Course`, or `Order`.
- **Attribute:** A property of an entity, such as `student_id` or `date_of_birth`.
- **Relationship:** An association, such as a student enrolling in a course.
- **Cardinality:** One-to-one (1:1), one-to-many (1:N), or many-to-many (M:N).
- **Weak entity:** An entity that cannot be uniquely identified without its owner entity. An `OrderLine` may be identified by `{order_id, line_number}`.

Common attribute types:

- **Simple:** Cannot usefully be divided further for the model, such as `age`.
- **Composite:** Has meaningful parts, such as an address split into street, city, and postal code.
- **Derived:** Computed from another value, such as age from date of birth.
- **Multivalued:** Can have multiple values, such as a person's phone numbers.

## 2.5 Mapping an ER model to relational tables

| ER concept | Relational mapping |
|---|---|
| Strong entity | Create a table; map attributes to columns and the entity key to its primary key. |
| 1:N relationship | Put a foreign key on the **many** side. |
| M:N relationship | Create a junction table with FKs to both entities; the pair often forms a composite primary key. |
| Weak entity | Include the owner's FK and the weak entity's partial key; together they often form the primary key. |
| Multivalued attribute | Create a separate table with one row per value and an FK to the owner. |
| Composite attribute | Store meaningful components as separate columns when they need to be queried independently. |

**Example — Student and Course:** A student can enroll in many courses, and a course can have many students. Represent the M:N relationship with `enrollments(student_id, course_id, enrolled_at)` rather than storing a list of course IDs in the student row.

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

Useful derived rules:

- **Union:** If `X → Y` and `X → Z`, then `X → YZ`.
- **Decomposition:** If `X → YZ`, then `X → Y` and `X → Z`.

## 3.3 Attribute closure and candidate keys

The **closure** `X⁺` is the set of all attributes functionally determined by `X` under the given FDs.

To compute a closure:

1. Start with `X⁺ = X`.
2. For each FD `A → B`, if `A ⊆ X⁺`, add `B` to `X⁺`.
3. Repeat until no more attributes can be added.
4. If `X⁺` contains every attribute in the relation, `X` is a **super key**. If it is also minimal, it is a **candidate key**.

This is a standard way to identify keys and reason about normal forms.

## 3.4 Why normalization exists: anomalies

A poorly designed wide table often repeats the same facts. That can cause three classic anomalies:

| Anomaly | What goes wrong | Example |
|---|---|---|
| **Insert anomaly** | A fact cannot be inserted without an unrelated fact. | Cannot add a course until a student enrolls. |
| **Update anomaly** | The same fact must be changed in many rows; some copies may be missed. | A department name is updated in only some employee rows. |
| **Delete anomaly** | Removing one fact accidentally removes another fact. | Deleting the final enrollment also deletes the only stored details about the course. |

**Normalization** decomposes relations to reduce redundancy and prevent these anomalies while preserving the information and relationships required by the design.

## 3.5 Normal forms: the progression

### 1NF — First Normal Form

Each cell contains a single value from its attribute domain; there are no repeating groups or list-like values in a column.

**Violation:** `phone_numbers = '111, 222, 333'` in one cell.

**Fix:** Store phone numbers in separate rows in a related table, such as `student_phones(student_id, phone_number)`.

### 2NF — Second Normal Form

A relation is in 1NF and every non-prime attribute is fully functionally dependent on **every candidate key**. In simpler interview language: no non-key attribute depends on only part of a composite candidate key.

**Example:** `enrollments(order_id, product_id, product_name, quantity)` with candidate key `{order_id, product_id}`. If `product_id → product_name`, then `product_name` depends on only part of the key. Move product details to `products(product_id, product_name)`.

**Important:** Partial dependency is relevant when a candidate key has multiple attributes. If all candidate keys are single-attribute keys, there can be no partial dependency on part of a candidate key.

### 3NF — Third Normal Form

A relation is in 3NF if, for every non-trivial FD `X → A`, at least one of these is true:

- `X` is a super key, or
- `A` is a **prime attribute** (an attribute that belongs to some candidate key).

**Interview shorthand:** 3NF removes problematic transitive dependencies of non-key attributes on keys.

**Example:** `employees(employee_id, dept_id, dept_name)` with `employee_id → dept_id` and `dept_id → dept_name`. Department name depends on department ID, not directly on each employee. Move department details to `departments(dept_id, dept_name)`.

### BCNF — Boyce–Codd Normal Form

A relation is in **BCNF** if, for every non-trivial FD `X → Y`, `X` is a super key.

BCNF is stricter than 3NF: it does not have 3NF's prime-attribute exception. Every BCNF relation is in 3NF, but a 3NF relation may not be in BCNF.

Do not define BCNF merely as “no transitive dependency”; use the determinant rule.

### 4NF — Fourth Normal Form

A relation is in 4NF if, for every non-trivial multivalued dependency `X ↠ Y`, `X` is a super key.

**Example:** A person can independently have several skills and several spoken languages. Storing both sets in one table creates every skill-language combination. Split into `person_skills(person_id, skill)` and `person_languages(person_id, language)`.

### Normal forms at a glance

| Form | Main issue addressed | Memory cue |
|---|---|---|
| 1NF | Repeating groups / non-atomic values | One value per cell. |
| 2NF | Partial dependency on part of a candidate key | Depends on the whole key. |
| 3NF | Certain transitive dependencies | Non-key facts depend on keys, not other non-key facts. |
| BCNF | Determinant that is not a super key | Every determinant is a super key. |
| 4NF | Independent multivalued facts | Separate independent multi-value sets. |

## 3.6 3NF vs. BCNF

| 3NF | BCNF |
|---|---|
| For each non-trivial `X → A`, `X` is a super key **or** `A` is prime. | For each non-trivial `X → Y`, `X` must be a super key. |
| Less restrictive. | More restrictive. |
| A standard 3NF synthesis can be lossless and dependency-preserving. | A lossless BCNF decomposition may fail to preserve every FD. |

**Design trade-off:** A dependency that remains enforceable without a join can sometimes be more valuable than removing the last BCNF anomaly. Choose based on correctness and enforcement requirements.

## 3.7 Denormalization

**Denormalization** deliberately adds controlled redundancy to improve read performance or simplify queries.

Examples include storing a precomputed order total or copying a frequently used customer display name into a read model.

- **Benefit:** Fewer joins or less work at read time.
- **Cost:** More storage and more complicated writes; duplicated values can become inconsistent.
- **When to use:** After measuring a read bottleneck and choosing a clear consistency strategy—not as a default substitute for good schema design.

Consistency can be maintained through application logic, database triggers, asynchronous events, or periodic rebuilds, depending on freshness requirements.

---

# 4. SQL foundations and query building

Examples below use a small conceptual schema:

```text
employees(employee_id, employee_name, department_id, manager_id,
          salary, joining_date, status, email)
departments(department_id, department_name)
customers(customer_id, customer_name)
orders(order_id, customer_id, order_date)
```

Use explicit column lists rather than `SELECT *` in production-facing queries.

## 4.1 SQL command categories

| Category | Purpose | Common commands |
|---|---|---|
| **DDL** — Data Definition Language | Define or change database objects. | `CREATE`, `ALTER`, `DROP`, commonly `TRUNCATE`. |
| **DML** — Data Manipulation Language | Insert, change, or remove rows. | `INSERT`, `UPDATE`, `DELETE`, `MERGE` where supported. |
| **DQL** — Data Query Language | Retrieve data. | `SELECT`. |
| **DCL** — Data Control Language | Manage permissions. | `GRANT`, `REVOKE`. |
| **TCL** — Transaction Control Language | Control transactions. | `COMMIT`, `ROLLBACK`, `SAVEPOINT`. |

The classification of some commands—especially `SELECT` and `TRUNCATE`—is presented differently in some references and products. State the common classification and mention the database-specific behavior when relevant.

## 4.2 `DELETE` vs. `TRUNCATE` vs. `DROP`

| Aspect | `DELETE` | `TRUNCATE` | `DROP` |
|---|---|---|---|
| Effect | Removes selected rows, or all rows without a `WHERE`. | Removes all rows from a table. | Removes the table object itself. |
| `WHERE` | Supported. | Not supported. | Not applicable. |
| Table structure | Remains. | Remains. | Removed. |
| Performance / logging | Row changes are generally logged; cost depends on rows and engine. | Often faster for clearing a whole table; implementation varies. | Removes the object and its definition. |
| Classification | DML. | Commonly treated as DDL. | DDL. |
| Rollback | Usually transactional on a transactional table. | Database-dependent. | Database-dependent. |
| Identity / auto-increment | Usually does not reset it automatically. | Often resets it, but behavior varies. | Object and identity definition are removed. |

**Interview-safe summary:** `DELETE` can target rows; `TRUNCATE` empties the table; `DROP` removes the table.

**Engine caveat:** MySQL/InnoDB treats `TRUNCATE TABLE` as DDL, causes an implicit commit, and does not roll it back like a normal transactional `DELETE`. PostgreSQL and SQL Server support rolling back `TRUNCATE` inside a transaction. Identity reset, triggers, logging, and FK restrictions are also DBMS-specific.

## 4.3 Filtering: `WHERE`, `LIKE`, and `DISTINCT`

### `WHERE` vs. `HAVING`

- **`WHERE`:** Filters individual rows before grouping and aggregation.
- **`HAVING`:** Filters groups after `GROUP BY` and aggregation.

```sql
SELECT department_id, COUNT(*) AS employee_count
FROM employees
WHERE status = 'ACTIVE'       -- filters rows first
GROUP BY department_id
HAVING COUNT(*) >= 5;         -- filters groups
```

Use `WHERE` for row-level predicates whenever possible; use `HAVING` for aggregate/group-level conditions.

### `LIKE` pattern matching

| Pattern | Meaning |
|---|---|
| `'A%'` | Starts with `A`. |
| `'%son'` | Ends with `son`. |
| `'%ann%'` | Contains `ann`. |
| `'A_'` | Exactly two characters, starting with `A`. |

```sql
SELECT employee_id, employee_name
FROM employees
WHERE employee_name LIKE 'A%';
```

`%` matches zero or more characters; `_` matches one character. Case sensitivity depends on the DBMS and collation.

### `DISTINCT` vs. `GROUP BY`

- `DISTINCT` removes duplicate rows from the selected result.
- `GROUP BY` forms groups, commonly so aggregate functions can calculate one result per group.
- Uniqueness applies to the combination of **all selected columns**, not just one column.

```sql
-- Unique department IDs
SELECT DISTINCT department_id
FROM employees;

-- Employee count per department
SELECT department_id, COUNT(*) AS employee_count
FROM employees
GROUP BY department_id;
```

A `GROUP BY` without aggregates can often produce the same unique values as `DISTINCT`, but the intent is different.

## 4.4 Aggregation and `GROUP BY`

`GROUP BY` puts rows with the same grouping value(s) into groups so aggregate functions can calculate one result per group.

```sql
SELECT department_id,
       COUNT(*) AS employee_count,
       AVG(salary) AS average_salary
FROM employees
WHERE status = 'ACTIVE'
GROUP BY department_id
HAVING AVG(salary) > 50000
ORDER BY average_salary DESC;
```

| Function | Meaning |
|---|---|
| `COUNT(*)` | Counts rows. |
| `COUNT(column)` | Counts non-`NULL` values in that column. |
| `COUNT(DISTINCT column)` | Counts distinct non-`NULL` values. |
| `SUM(column)` | Adds non-`NULL` values. |
| `AVG(column)` | Averages non-`NULL` values. |
| `MIN(column)` / `MAX(column)` | Finds the minimum / maximum non-`NULL` value. |

In portable SQL, every selected expression that is not aggregated should normally appear in the `GROUP BY` list. Some engines permit additional behavior, but it can be non-portable or depend on SQL mode.

## 4.5 Joins

A **join** combines rows from tables based on a related column or join condition.

| Join | Result |
|---|---|
| **`INNER JOIN`** | Only rows with a match on both sides. |
| **`LEFT JOIN`** | Every row from the left table, plus matching right-side values; unmatched right-side columns are `NULL`. |
| **`RIGHT JOIN`** | Every row from the right table, plus matching left-side values; unmatched left-side columns are `NULL`. |
| **`FULL OUTER JOIN`** | All matched rows and all unmatched rows from both sides, with `NULL` for the missing side. Not directly supported by MySQL. |
| **`CROSS JOIN`** | Cartesian product: every left row paired with every right row. |
| **Self join** | A table joined to itself, usually with aliases; it is a pattern, not a separate SQL join keyword. |

**Inner join — employees with a matching department:**

```sql
SELECT e.employee_name, d.department_name
FROM employees AS e
INNER JOIN departments AS d
    ON d.department_id = e.department_id;
```

**Left join — all employees, including those without a department:**

```sql
SELECT e.employee_name, d.department_name
FROM employees AS e
LEFT JOIN departments AS d
    ON d.department_id = e.department_id;
```

**Right join — all departments, including those without employees:**

```sql
SELECT d.department_name, e.employee_name
FROM employees AS e
RIGHT JOIN departments AS d
    ON d.department_id = e.department_id;
```

This can also be written as a `LEFT JOIN` by swapping table order. Many teams prefer `LEFT JOIN` for readability and consistency.

**Self join — employee and manager:**

```sql
SELECT e.employee_name AS employee,
       m.employee_name AS manager
FROM employees AS e
LEFT JOIN employees AS m
    ON m.employee_id = e.manager_id;
```

The `LEFT JOIN` keeps employees without a manager (for example, the CEO).

### Common `LEFT JOIN` filter pitfall

A condition on the right-side table in `WHERE` can remove `NULL`-extended rows and make the result behave like an inner join for that condition.

```sql
-- Keeps all employees; only matches departments named 'Engineering'
SELECT e.employee_name, d.department_name
FROM employees AS e
LEFT JOIN departments AS d
    ON d.department_id = e.department_id
   AND d.department_name = 'Engineering';
```

Put the condition in `ON` when unmatched left rows must remain. Put it in `WHERE` when those rows should be excluded.

**DBMS note:** PostgreSQL, SQL Server, and Oracle support `FULL OUTER JOIN`. MySQL does not support it directly; it can be emulated with outer joins and `UNION`/`UNION ALL` carefully.

## 4.6 `UNION` vs. `UNION ALL`

- `UNION` combines result sets and removes duplicate rows.
- `UNION ALL` combines result sets without removing duplicates and is usually less expensive.
- Each query must return the same number of columns, in compatible data types and corresponding positions.

```sql
SELECT city FROM customers
UNION
SELECT city FROM suppliers;
```

Use `UNION ALL` when duplicates are meaningful or do not need to be removed.

## 4.7 Subqueries

A **subquery** is a query nested inside another SQL statement. Depending on where it is used, it may return a scalar value, a list of values, or a table-like result.

Example — employees earning more than the company average:

```sql
SELECT employee_name, salary
FROM employees
WHERE salary > (
    SELECT AVG(salary)
    FROM employees
);
```

The inner query calculates the average salary; the outer query filters employees against that value.

### Subquery vs. join

| Subquery | Join |
|---|---|
| Embeds one query inside another. | Combines rows from two or more table sources. |
| Often useful for scalar calculations, existence checks, or filtering. | Often useful when columns from multiple tables are required. |
| May be correlated or non-correlated. | Uses a join condition, except for `CROSS JOIN`. |

Do not claim that a subquery always runs first or that a join is always faster. Modern optimizers can transform many equivalent query forms. Choose the clearest correct expression, then inspect the execution plan if performance matters.

## 4.8 Common Table Expressions (CTEs)

A **CTE** is a named result set defined with `WITH` and available to the statement that follows. It can make complex SQL easier to read and can support recursive queries.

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

**CTE vs. subquery:** Use a CTE to name and organize a query component, especially for multiple logical steps or recursion. Use a subquery when the nested logic is short and clear in place. Neither form is inherently faster in every database.

## 4.9 Window functions and ranking

Window functions calculate a value across a set of related rows while preserving individual rows in the result. Unlike `GROUP BY`, they do not collapse each group into one output row.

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

### `ROW_NUMBER`, `RANK`, and `DENSE_RANK`

| Function | Tie behavior | Ranks for scores `100, 100, 90` |
|---|---|---|
| `ROW_NUMBER()` | Always assigns a distinct sequential number. | `1, 2, 3` (tie order can be nondeterministic without another sort key). |
| `RANK()` | Ties share rank; gaps follow. | `1, 1, 3`. |
| `DENSE_RANK()` | Ties share rank; no gaps. | `1, 1, 2`. |

```sql
SELECT employee_name,
       salary,
       ROW_NUMBER() OVER (
           ORDER BY salary DESC, employee_id
       ) AS row_num
FROM employees;
```

The extra `employee_id` sort key makes ordering deterministic when salaries are equal.

## 4.10 Views and triggers

### Views

A **view** is a named query presented like a virtual table. It usually stores the query definition, not a separate copy of the result data.

```sql
CREATE VIEW active_employees AS
SELECT employee_id, employee_name, department_id
FROM employees
WHERE status = 'ACTIVE';
```

Uses:

- Simplify complex queries and provide a reusable abstraction.
- Restrict the columns or rows exposed to a user or application.
- Separate application-facing structure from underlying tables.

A view is not automatically a performance optimization. Some views are updatable; others are not, depending on their definition and DBMS. **Materialized views** store query results and need refresh/maintenance; support and syntax vary by DBMS.

### Triggers

A **trigger** is database logic that runs automatically in response to a defined event, commonly `INSERT`, `UPDATE`, or `DELETE` on a table.

- **`BEFORE` trigger:** Runs before the triggering row operation.
- **`AFTER` trigger:** Runs after the triggering operation.

Possible uses include audit records, enforcing rules that cannot be expressed as constraints, or maintaining derived data. Triggers can hide side effects, complicate debugging, and add work to writes. Prefer declarative constraints for simple integrity rules. Trigger capabilities and row/statement-level behavior vary by database; MySQL triggers are row-level.

---

# 5. SQL patterns for interviews

These examples assume conventional table and column names. State assumptions before writing a query, especially how to handle ties, `NULL`, duplicate join keys, and unmatched rows.

## 5.1 Employees who joined after a date, with department names

```sql
SELECT e.employee_name,
       d.department_name
FROM employees AS e
INNER JOIN departments AS d
    ON d.department_id = e.department_id
WHERE e.joining_date > DATE '2022-01-01';
```

This returns employees who joined after the date **and** have a matching department. Date-literal syntax may vary; some DBMSs use a string literal or typed parameter.

## 5.2 Customers who placed more than five orders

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

The inner join excludes customers with no orders. Use a `LEFT JOIN` if the report must include customers with zero orders, and retain `COUNT(o.order_id)` (not `COUNT(*)`) to count matched orders.

## 5.3 Revenue and order count by product category

Assume one row per order/category contribution:

```sql
SELECT product_category,
       SUM(revenue) AS total_revenue,
       AVG(revenue) AS average_revenue,
       COUNT(order_id) AS order_count
FROM sales
GROUP BY product_category;
```

If an order can appear on multiple line items, clarify whether “order count” means line-item count or distinct orders; use `COUNT(DISTINCT order_id)` when appropriate.

## 5.4 Employees earning more than the company average

```sql
SELECT employee_name, salary
FROM employees
WHERE salary > (
    SELECT AVG(salary)
    FROM employees
);
```

`AVG` ignores `NULL` salary values. Employees with `NULL` salaries do not satisfy the comparison.

## 5.5 Employees with their managers

```sql
SELECT e.employee_name AS employee,
       m.employee_name AS manager
FROM employees AS e
LEFT JOIN employees AS m
    ON m.employee_id = e.manager_id;
```

This is a self join. The `LEFT JOIN` keeps employees whose `manager_id` is `NULL` or has no matching row.

## 5.6 Combine employee names and customers who have placed orders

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

`UNION` removes duplicate names across the combined result. Use `UNION ALL` if repeated names should remain distinct. In a real system, consider selecting an entity type and ID as well as the display name.

## 5.7 Categorize employees with `CASE`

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

## 5.8 Find the Nth highest salary

First clarify the requirement:

- **Nth row:** use `ROW_NUMBER()`; ties occupy separate positions.
- **Nth distinct salary:** use `DENSE_RANK()`; equal salaries share a rank.

Example — third-highest **distinct** salary:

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

## 5.9 Find employees who have worked in multiple departments

Assume `employee_department(employee_id, department_id)` stores department assignments.

```sql
SELECT employee_id,
       COUNT(DISTINCT department_id) AS department_count
FROM employee_department
GROUP BY employee_id
HAVING COUNT(DISTINCT department_id) > 1;
```

`COUNT(DISTINCT ...)` avoids counting the same department more than once for an employee.

## 5.10 Find duplicate values

Question: Find email addresses used by more than one row.

```sql
SELECT email,
       COUNT(*) AS occurrences
FROM employees
GROUP BY email
HAVING COUNT(*) > 1;
```

If `email` can be `NULL`, remember that `GROUP BY` groups `NULL` values together. Decide whether `NULL` should count as a duplicate for the business rule.

## 5.11 Delete duplicates while keeping one row

A safe workflow:

1. Define what makes a row a duplicate (here, same `email`).
2. Decide which row to keep (here, the smallest `id`).
3. Preview the rows that would be deleted.
4. Delete inside a transaction where supported, verify the result, and commit.
5. Add a `UNIQUE` constraint or unique index if duplicates must not return.

**Preview — mark all but the first row in each email group:**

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

**PostgreSQL delete form:**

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

**MySQL 8+ delete form:**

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

These examples keep the row with the smallest `id` in each email group. Ensure `id` is a stable, non-`NULL` key. If `NULL` emails should not be grouped as duplicates, filter them out in the ranking query. Run the preview first and use a transaction where supported so the change can be checked before committing.

**Prevention — only if email uniqueness is a real business rule:**

```sql
ALTER TABLE employees
ADD CONSTRAINT uq_employees_email UNIQUE (email);
```

`NULL` handling in unique constraints differs by DBMS.

---

# 6. Transactions and concurrency control

## 6.1 What is a transaction?

A **transaction** is a sequence of database operations treated as one logical unit of work. Either the transaction commits, or its effects are rolled back according to the database's transaction and recovery rules.

Example: transferring ₹100 from account A to account B requires a debit and a credit. Committing only one side would corrupt the business operation.

```sql
START TRANSACTION;

UPDATE accounts
SET balance = balance - 100
WHERE account_id = 1;

UPDATE accounts
SET balance = balance + 100
WHERE account_id = 2;

COMMIT;
-- Use ROLLBACK instead of COMMIT if validation or an operation fails.
```

A real implementation should also validate that the source account exists and has sufficient funds, check affected rows, and handle concurrent updates safely. Transaction-start syntax varies by DBMS (`BEGIN`, `START TRANSACTION`, etc.).

## 6.2 ACID properties

| Property | Guarantee | Bank-transfer intuition |
|---|---|---|
| **Atomicity** | All operations happen, or none of the transaction's effects are committed. | If the credit fails, the debit is rolled back. |
| **Consistency** | A committed transaction preserves defined database constraints and invariants. | The transfer does not violate account or balance constraints. |
| **Isolation** | Concurrent transactions are controlled so their outcome meets the selected isolation guarantees. | Concurrent transfers do not produce a disallowed lost-update result. |
| **Durability** | Once commit is acknowledged, committed changes survive failures covered by the DBMS's durability guarantees. | A crash after commit does not erase the committed transfer. |

**Precision points:** Consistency does not mean the DBMS automatically knows every business rule; constraints and application logic must encode them. Isolation depends on the selected isolation level; it does not mean every transaction always runs completely alone.

## 6.3 Transaction states

A common textbook state model is:

- **Active:** The transaction is executing.
- **Partially committed:** Its final statement has executed, but commit processing is not yet fully complete.
- **Committed:** The transaction has successfully committed.
- **Failed:** It can no longer proceed normally because of an error or failure.
- **Aborted:** Its effects have been rolled back; it may be restarted or ended.

Not every DBMS exposes these states directly to application code; this is a conceptual model.

## 6.4 Write-ahead logging (WAL) and checkpoints

**Write-ahead logging (WAL)** records changes in a log before the corresponding data pages need to be written to their final database locations. The log supports recovery after a crash.

A **checkpoint** records a recovery position or state so the DBMS does not need to process the entire log from the beginning. Exact recovery procedures vary by engine.

WAL is a key implementation technique behind transaction recovery and durability, but the full durability guarantee also depends on commit configuration, storage behavior, and the database's documented guarantees.

## 6.5 Why concurrency control is needed

Many transactions may execute at the same time. Without coordination, their operations can interfere and produce results that cannot be explained by a correct serial order.

A **schedule** is the order in which operations from concurrent transactions execute.

- **Serial schedule:** One transaction completes before the next starts.
- **Concurrent schedule:** Operations from transactions are interleaved.
- **Serializable schedule:** Its effect is equivalent to some serial order.

Serializability is a correctness target; it does not require the database to run every transaction one at a time.

## 6.6 Common concurrency anomalies

| Anomaly | Meaning | Example |
|---|---|---|
| **Dirty read** | A transaction reads another transaction's uncommitted change. | T2 reads a new balance written by T1; T1 later rolls back. |
| **Non-repeatable read** | The same row is read twice and a committed update by another transaction changes its value between reads. | T1 reads a salary; T2 updates and commits it; T1 reads the new salary. |
| **Phantom read** | Repeating a predicate/range query returns a different set of rows because another transaction inserted or deleted matching rows. | T1 queries employees above a salary threshold; T2 inserts a matching employee; T1 repeats the query. |
| **Lost update** | Concurrent writes overwrite each other's changes. | Two requests read the same balance and each writes a value derived from the stale read. |

**Memory cue:** Dirty = uncommitted value; non-repeatable = same row, different value; phantom = same predicate, different set; lost update = one write overwrites another.

## 6.7 Isolation levels

The following is the classic textbook / ANSI summary:

| Isolation level | Dirty read | Non-repeatable read | Phantom read |
|---|---:|---:|---:|
| **Read Uncommitted** | Possible | Possible | Possible |
| **Read Committed** | Prevented | Possible | Possible |
| **Repeatable Read** | Prevented | Prevented | Possible under the classic ANSI model |
| **Serializable** | Prevented | Prevented | Prevented |

**Do not overgeneralize this table.** Real behavior depends on the DBMS and its implementation (locks, MVCC, predicate/range locking, and snapshot semantics). For example, PostgreSQL's Repeatable Read uses snapshot isolation and prevents the classic phantom-read behavior. MySQL InnoDB's Repeatable Read uses MVCC and locking behavior that also affects observed results. Check the engine's documentation when an interviewer asks about a specific DBMS.

A safe summary: higher isolation generally provides stronger guarantees but can reduce concurrency or increase retries/locking. Choose the weakest level that still preserves application correctness.

## 6.8 Shared and exclusive locks

- **Shared lock (S):** Used for reading. Multiple transactions can usually hold shared locks on the same item simultaneously.
- **Exclusive lock (X):** Used for writing. It conflicts with both shared and exclusive locks on the same item.

| Existing lock | Request S | Request X |
|---|---:|---:|
| S | Compatible | Not compatible |
| X | Not compatible | Not compatible |

A transaction may upgrade a shared lock to an exclusive lock if the DBMS permits it and no conflicting lock prevents the upgrade.

## 6.9 Two-phase locking (2PL)

**Two-phase locking** has two phases:

1. **Growing phase:** The transaction acquires locks and does not release any.
2. **Shrinking phase:** The transaction releases locks and does not acquire new ones.

2PL guarantees conflict serializability, but **does not prevent deadlocks**. Two transactions can each hold a lock the other needs.

Variants:

- **Strict 2PL:** Holds exclusive locks until commit or abort; helps prevent cascading aborts and supports recoverable execution.
- **Rigorous 2PL:** Holds both shared and exclusive locks until commit or abort.

## 6.10 Conflict serializability and precedence graphs

To test **conflict serializability**:

1. Create one node for each transaction.
2. Add an edge `Ti → Tj` when an operation of `Ti` conflicts with and occurs before an operation of `Tj` on the same data item.
3. A conflict exists for read-write, write-read, and write-write pairs from different transactions; read-read is not a conflict.
4. If the graph is **acyclic**, the schedule is conflict-serializable. A topological ordering gives an equivalent serial order.
5. If the graph has a cycle, it is not conflict-serializable.

**Conflict vs. view serializability:** View serializability is more general and includes some schedules that are not conflict-serializable. Testing view serializability is computationally difficult (NP-complete in the general case), so precedence graphs are the common interview test.

## 6.11 Deadlocks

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

# 11. Rapid-fire flashcards

Try to answer each question in one or two sentences **before** reading the recall answer. Cover the third column during practice.

| # | Topic | Question | Recall answer |
|---:|---|---|---|
| 1 | Foundations | What is a DBMS? | Software for storing, querying, securing, and managing data, including integrity, concurrency, and recovery. |
| 2 | Foundations | DBMS vs. RDBMS? | An RDBMS is a DBMS based on relations/tables, keys, and the relational model. |
| 3 | Foundations | Schema vs. instance? | Schema is the design; instance is the data at a particular time. |
| 4 | Foundations | Three-schema architecture? | External/view, conceptual/logical, and internal/physical levels. |
| 5 | Foundations | Data independence? | Change one schema level while minimizing changes to the level above it. |
| 6 | Keys | Super key vs. candidate key? | A candidate key is a minimal super key. |
| 7 | Keys | Primary vs. alternate key? | Primary is the selected candidate key; alternate is another candidate key. |
| 8 | Keys | Can a foreign key be `NULL`? | Yes, unless declared `NOT NULL`. |
| 9 | Keys | What is a composite key? | A key made from multiple columns. |
| 10 | Modeling | What is an ER model? | A conceptual model of entities, attributes, and relationships. |
| 11 | Modeling | How do you map M:N to tables? | Create a junction table with foreign keys to both entities. |
| 12 | Dependencies | What is a functional dependency? | `X → Y` means X determines Y. |
| 13 | Dependencies | Armstrong's axioms? | Reflexivity, augmentation, and transitivity. |
| 14 | Dependencies | Attribute closure? | All attributes derivable from a set under the given FDs. |
| 15 | Normalization | Why normalize? | Reduce redundancy and insert, update, and delete anomalies. |
| 16 | Normalization | Define 1NF. | Each cell contains a single atomic value; no repeating groups. |
| 17 | Normalization | Define 2NF. | 1NF plus every non-prime attribute fully depends on every candidate key; no partial dependency. |
| 18 | Normalization | Define 3NF. | For every non-trivial `X → A`, X is a super key or A is prime. |
| 19 | Normalization | Define BCNF. | Every determinant of a non-trivial FD is a super key. |
| 20 | Normalization | Define 4NF. | Every non-trivial multivalued dependency has a super-key determinant. |
| 21 | Normalization | Partial vs. transitive dependency? | Partial depends on part of a composite candidate key; transitive is an indirect dependency through another attribute set. |
| 22 | Normalization | What is denormalization? | Deliberately add controlled redundancy to improve reads, at the cost of write complexity. |
| 23 | SQL | DDL vs. DML? | DDL defines objects; DML changes table data. |
| 24 | SQL | `WHERE` vs. `HAVING`? | `WHERE` filters rows; `HAVING` filters groups. |
| 25 | SQL | `GROUP BY` vs. `DISTINCT`? | `GROUP BY` forms groups, commonly for aggregates; `DISTINCT` removes duplicate selected rows. |
| 26 | SQL | `INNER` vs. `LEFT JOIN`? | `INNER` returns matches; `LEFT` preserves every left-side row. |
| 27 | SQL | What is a self join? | A table joined to itself, often to represent relationships such as employee and manager. |
| 28 | SQL | Why can a `LEFT JOIN` behave like an inner join? | A right-table predicate in `WHERE` can filter out the `NULL`-extended rows. |
| 29 | SQL | `UNION` vs. `UNION ALL`? | `UNION` removes duplicate result rows; `UNION ALL` preserves them. |
| 30 | SQL | What is a subquery? | A query nested inside another SQL statement. |
| 31 | SQL | What is a CTE? | A named query component defined with `WITH`; it can also be recursive. |
| 32 | SQL | What is a window function? | A function over related rows that preserves individual result rows. |
| 33 | SQL | `ROW_NUMBER` vs. `RANK` vs. `DENSE_RANK`? | Unique sequence vs. ties with gaps vs. ties without gaps. |
| 34 | SQL | How do you find the Nth highest distinct salary? | Use `DENSE_RANK()` ordered by salary descending, then filter to rank N. |
| 35 | SQL | What is a view? | A named query exposed like a virtual table. |
| 36 | SQL | What is a trigger? | Database code automatically run in response to a defined event. |
| 37 | SQL | `DELETE` vs. `TRUNCATE` vs. `DROP`? | Delete rows; empty the table; remove the table object. Rollback and other details vary by DBMS. |
| 38 | SQL | How do you find duplicate values? | `GROUP BY` the value and use `HAVING COUNT(*) > 1`. |
| 39 | Transactions | What is a transaction? | A logical unit of database work that commits or is rolled back. |
| 40 | Transactions | Expand ACID. | Atomicity, Consistency, Isolation, Durability. |
| 41 | Transactions | Transaction states? | Active, partially committed, committed, failed, and aborted (textbook model). |
| 42 | Concurrency | What is a schedule? | The order of operations from concurrent transactions. |
| 43 | Concurrency | What is serializability? | A concurrent schedule has the same effect as some serial order. |
| 44 | Concurrency | How do you test conflict serializability? | Build a precedence graph; acyclic means conflict-serializable. |
| 45 | Concurrency | Conflict vs. view serializability? | View serializability is more general; conflict serializability is easier to test. |
| 46 | Concurrency | What is 2PL? | A growing lock-acquisition phase followed by a shrinking lock-release phase. |
| 47 | Concurrency | Does 2PL prevent deadlocks? | No. It ensures conflict serializability, not deadlock-freedom. |
| 48 | Concurrency | Strict vs. rigorous 2PL? | Strict holds exclusive locks until commit/abort; rigorous holds all locks. |
| 49 | Concurrency | Shared vs. exclusive lock? | Shared is compatible with other shared locks; exclusive conflicts with both modes. |
| 50 | Concurrency | What is a dirty read? | Reading another transaction's uncommitted data. |
| 51 | Concurrency | Non-repeatable vs. phantom read? | Changed value for the same row vs. changed set of rows matching a predicate. |
| 52 | Concurrency | What is MVCC? | Managing row versions so transactions can read snapshots while writes are coordinated. |
| 53 | Recovery | What is WAL? | Logging changes before corresponding data pages are written, supporting recovery. |
| 54 | Indexing | What is an index? | An auxiliary structure that helps locate rows without a full table scan. |
| 55 | Indexing | Why not index every column? | Indexes consume space and add work to inserts, updates, and deletes. |
| 56 | Indexing | B-tree vs. B+ tree? | B+ tree stores data entries at leaves and links leaves for ordered traversal; details vary by implementation. |
| 57 | Indexing | Clustered vs. non-clustered? | Clustered defines row organization in supporting engines; secondary indexes are separate structures. |
| 58 | Performance | What does `EXPLAIN` do? | Shows the optimizer's planned query execution strategy. |
| 59 | Distributed | Sharding vs. replication? | Sharding partitions data; replication copies data. |
| 60 | Distributed | What does CAP describe? | Consistency/availability trade-offs during network partitions in distributed systems. |
| 61 | Distributed | What is BASE? | Basically Available, Soft state, Eventually consistent. |
| 62 | Database choice | MySQL vs. NoSQL? | MySQL is relational; NoSQL is a category of non-relational data stores. |

---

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
