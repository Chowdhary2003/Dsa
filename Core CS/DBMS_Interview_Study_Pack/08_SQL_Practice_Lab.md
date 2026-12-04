# SQL Interview Practice Lab

> Use this as a closed-book workbook. For every problem: write the query first, state assumptions, then check the edge cases. Solutions are collapsible so you can practice without seeing them immediately.

## Before writing SQL: state the assumptions

For each problem, clarify the output grain and any ambiguity:

- Are ties included, or should exactly one row be returned?
- Does “Nth highest” mean the Nth row or the Nth distinct value?
- Should rows with `NULL` be included or excluded?
- Should unmatched parent rows remain in the output?
- Are duplicates defined by one column or by the full row?
- Does a count mean rows, non-`NULL` values, or distinct entities?

## Drill 1 — Employees and department names

**Task:** Return employee names and department names for employees who joined after 2022-01-01. Employees must have a matching department.

<details>
<summary>Show solution</summary>

```sql
SELECT e.employee_name,
       d.department_name
FROM employees AS e
INNER JOIN departments AS d
    ON d.department_id = e.department_id
WHERE e.joining_date > DATE '2022-01-01';
```

This uses an inner join, so employees without a matching department are excluded. Date literal syntax can vary by database.
</details>

## Drill 2 — Customers with more than five orders

**Task:** Return each qualifying customer's ID, name and order count.

<details>
<summary>Show solution</summary>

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

The inner join excludes customers with zero orders. For a zero-inclusive report, use `LEFT JOIN` and count `o.order_id`, not `COUNT(*)`.
</details>

## Drill 3 — Revenue by product category

**Task:** Return total revenue, average revenue and order count per category. Assume one row per order/category contribution; decide whether order count should count rows or distinct orders if the grain changes.

<details>
<summary>Show solution</summary>

```sql
SELECT product_category,
       SUM(revenue) AS total_revenue,
       AVG(revenue) AS average_revenue,
       COUNT(order_id) AS order_count
FROM sales
GROUP BY product_category;
```

If one order can have multiple line items, use `COUNT(DISTINCT order_id)` when the requirement is distinct orders.
</details>

## Drill 4 — Employees above company-average salary

**Task:** Return employees whose salary is greater than the company average.

<details>
<summary>Show solution</summary>

```sql
SELECT employee_name, salary
FROM employees
WHERE salary > (
    SELECT AVG(salary)
    FROM employees
);
```

`AVG` ignores `NULL` salaries. A `NULL` salary does not satisfy the comparison.
</details>

## Drill 5 — Employee and manager

**Task:** Return each employee and their manager, while retaining employees who have no manager.

<details>
<summary>Show solution</summary>

```sql
SELECT e.employee_name AS employee,
       m.employee_name AS manager
FROM employees AS e
LEFT JOIN employees AS m
    ON m.employee_id = e.manager_id;
```

This is a self join. The left join preserves employees whose `manager_id` is `NULL` or has no matching row.
</details>

## Drill 6 — Combine employee names and customers with orders

**Task:** Return one combined list of employee names and customers who have placed at least one order. Remove duplicate result names.

<details>
<summary>Show solution</summary>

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

`UNION` removes duplicate result rows. Use `UNION ALL` when duplicates should remain. In production, include an entity type and ID if names alone are not unique identifiers.
</details>

## Drill 7 — Categorize employees with CASE

**Task:** Label salary as Unknown, High, Medium or Low. Use the illustrative thresholds shown below.

<details>
<summary>Show solution</summary>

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

The first matching `WHEN` wins, so condition order matters.
</details>

## Drill 8 — Nth highest distinct salary

**Task:** Return the third-highest distinct non-NULL salary. Be prepared to change 3 to N.

<details>
<summary>Show solution</summary>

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

Use `DENSE_RANK` for the Nth distinct value. Use `ROW_NUMBER` if the requirement is the Nth row; use `RANK` if gaps after ties are intended.
</details>

## Drill 9 — Employees assigned to multiple departments

**Task:** Assume `employee_department(employee_id, department_id)` stores assignments. Return employees associated with more than one distinct department.

<details>
<summary>Show solution</summary>

```sql
SELECT employee_id,
       COUNT(DISTINCT department_id) AS department_count
FROM employee_department
GROUP BY employee_id
HAVING COUNT(DISTINCT department_id) > 1;
```

`COUNT(DISTINCT ...)` prevents repeated assignment rows from inflating the department count.
</details>

## Drill 10 — Find duplicate email values

**Task:** Return email values used by more than one row.

<details>
<summary>Show solution</summary>

```sql
SELECT email,
       COUNT(*) AS occurrences
FROM employees
GROUP BY email
HAVING COUNT(*) > 1;
```

`GROUP BY` groups `NULL` values together. Decide whether `NULL` should count as a duplicate for the business rule.
</details>

## Drill 11 — Preview and remove duplicate rows safely

**Task:** Keep the row with the smallest `id` for each email and identify the other rows. Do not run a destructive statement before previewing the target rows.

<details>
<summary>Show preview query</summary>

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

</details>

<details>
<summary>Show PostgreSQL delete form</summary>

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

</details>

<details>
<summary>Show MySQL 8+ delete form</summary>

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

</details>

**Safety checklist:** Define duplicate semantics → define which row survives → preview IDs → run in a transaction where supported → verify affected rows → commit → add a `UNIQUE` constraint only if uniqueness is a real business rule. If `NULL` emails should not be grouped as duplicates, filter them out in the ranking query. These delete forms are dialect-specific.

## Final SQL self-test

Before calling a query interview-ready, check:

- [ ] Output columns and output grain match the requirement.
- [ ] Join type preserves or excludes unmatched rows intentionally.
- [ ] `NULL` behavior is deliberate.
- [ ] Ties and duplicates are handled as intended.
- [ ] Aggregate counts use the correct expression.
- [ ] The query is deterministic where a single row must be selected.
- [ ] Dialect-specific syntax is identified.
- [ ] You can explain why the query is correct, not just recite it.
