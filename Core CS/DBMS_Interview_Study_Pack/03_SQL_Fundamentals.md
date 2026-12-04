# SQL foundations and query building

> **Priority:** P0 — essential  
> **Target outcome:** Build correct queries using filtering, joins, grouping, subqueries, CTEs and window functions.

## How to study this module

Read once for understanding. Then close the file and answer the retrieval checks below. Return only to the paragraphs you could not reconstruct. For SQL-heavy sections, write the query from a blank editor before revealing or reviewing the example.

## Retrieval checks

- [ ] Write INNER, LEFT and self joins from a schema.
- [ ] Explain WHERE vs. HAVING and COUNT(*) vs. COUNT(column).
- [ ] Use a window function without collapsing rows.
- [ ] Explain the LEFT JOIN ON-vs-WHERE pitfall.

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
