# Functional dependencies and normalization

> **Priority:** P0 core; P1 depth  
> **Target outcome:** Reason from functional dependencies to candidate keys and normal forms, then justify normalization trade-offs.

## How to study this module

Read once for understanding. Then close the file and answer the retrieval checks below. Return only to the paragraphs you could not reconstruct. For SQL-heavy sections, write the query from a blank editor before revealing or reviewing the example.

## Retrieval checks

- [ ] Compute an attribute closure and identify a candidate key.
- [ ] Spot insert, update and delete anomalies.
- [ ] Explain 1NF, 2NF, 3NF and BCNF with an example.
- [ ] State the BCNF vs. 3NF dependency-preservation trade-off.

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
