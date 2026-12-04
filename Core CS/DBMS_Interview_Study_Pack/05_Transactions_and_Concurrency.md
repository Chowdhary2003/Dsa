# Transactions and concurrency control

> **Priority:** P0 core; P1 depth  
> **Target outcome:** Explain transaction guarantees and reason about concurrent schedules, anomalies, locks and recovery.

## How to study this module

Read once for understanding. Then close the file and answer the retrieval checks below. Return only to the paragraphs you could not reconstruct. For SQL-heavy sections, write the query from a blank editor before revealing or reviewing the example.

## Retrieval checks

- [ ] Explain ACID with a money-transfer example.
- [ ] Distinguish dirty, non-repeatable and phantom reads, plus lost updates.
- [ ] Explain isolation levels with an engine-specific caveat.
- [ ] Explain 2PL, conflict serializability and why 2PL does not prevent deadlocks.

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
