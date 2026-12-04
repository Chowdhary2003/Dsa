# SQL patterns for interviews

> **Priority:** P0 — essential  
> **Target outcome:** Solve common SQL interview patterns and state assumptions before writing the query.

## How to study this module

Read once for understanding. Then close the file and answer the retrieval checks below. Return only to the paragraphs you could not reconstruct. For SQL-heavy sections, write the query from a blank editor before revealing or reviewing the example.

## Retrieval checks

- [ ] Solve the Nth-highest salary problem after clarifying row vs. distinct-value semantics.
- [ ] Write a grouped aggregate and an existence check.
- [ ] Find duplicate values and preview duplicate rows before deletion.
- [ ] Check NULLs, ties, duplicates and unmatched rows.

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
