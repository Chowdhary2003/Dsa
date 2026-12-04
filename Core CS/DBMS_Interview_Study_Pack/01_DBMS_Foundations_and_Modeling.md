# DBMS foundations and relational modeling

> **Priority:** P0 — essential  
> **Target outcome:** Explain what the DBMS provides, model relationships, and choose keys and constraints.

## How to study this module

Read once for understanding. Then close the file and answer the retrieval checks below. Return only to the paragraphs you could not reconstruct. For SQL-heavy sections, write the query from a blank editor before revealing or reviewing the example.

## Retrieval checks

- [ ] Explain DBMS vs. RDBMS and schema vs. instance without notes.
- [ ] Map 1:1, 1:N and M:N relationships to tables.
- [ ] Choose primary, candidate, alternate and foreign keys for a small schema.
- [ ] Explain when a foreign key can be NULL and how cascades behave.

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
