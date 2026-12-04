---
title: Operating Systems — Interview Notes
scope: Questions 11–30
tags:
  - computer-science
  - operating-systems
  - interview-prep
  - revision
---

# Operating Systems — Interview Notes

**Scope:** Questions 11–30  
**Audience:** Software engineers and developers  
**Format:** Interview answer → mental model → distinctions and pitfalls

> **How to use these notes**
> 1. Read only the **Interview answer** and explain it aloud in your own words.
> 2. Use **Understand it** to fill gaps and connect the concept to how an OS works.
> 3. Hide the notes and answer the question again. Use the tables and **Quick recall** lines for spaced revision.
> 4. For comparison questions, learn the difference—not just the definitions.

## Contents

- [11. Zombie and orphan processes](#11-zombie-and-orphan-processes)
- [12. Concurrency and parallelism](#12-concurrency-and-parallelism)
- [13. Race conditions and critical sections](#13-race-conditions-and-critical-sections)
- [14. Mutexes and semaphores](#14-mutexes-and-semaphores)
- [15. Deadlock and the four Coffman conditions](#15-deadlock-and-the-four-coffman-conditions)
- [16. Deadlock handling strategies](#16-deadlock-handling-strategies)
- [17. Deadlock, starvation and livelock](#17-deadlock-starvation-and-livelock)
- [18. Inter-process communication (IPC)](#18-inter-process-communication-ipc)
- [19. Paging and segmentation](#19-paging-and-segmentation)
- [20. Virtual memory and demand paging](#20-virtual-memory-and-demand-paging)
- [21. Translation Lookaside Buffer (TLB)](#21-translation-lookaside-buffer-tlb)
- [22. Page faults](#22-page-faults)
- [23. Page-replacement algorithms and Beladys anomaly](#23-page-replacement-algorithms-and-beladys-anomaly)
- [24. Thrashing](#24-thrashing)
- [25. What happens during `open()` and `read()`](#25-what-happens-during-open-and-read)
- [26. Internal and external fragmentation](#26-internal-and-external-fragmentation)
- [27. Kernel architectures](#27-kernel-architectures)
- [28. Multiprogramming, multitasking and multiprocessing](#28-multiprogramming-multitasking-and-multiprocessing)
- [29. Interrupts and exceptions](#29-interrupts-and-exceptions)
- [30. Copy-on-write (COW)](#30-copy-on-write-cow)
- [Last-minute revision sheet](#last-minute-revision-sheet)

---

## 11. Zombie and orphan processes

### Interview answer
A **zombie** is a process that has terminated but still has a process-table entry because its parent has not collected its exit status. An **orphan** is a process that is still running after its parent terminates. The OS reparents an orphan to a designated system process, which can later collect its exit status.

### Understand it
- When a child exits, the kernel retains a small record—typically including its PID and exit status—until the parent calls `wait()` or a related function. The child is then a zombie.
- A zombie executes no instructions and consumes no CPU. Most of its resources have been released, but its process-table entry and PID remain allocated until it is reaped. A large number of zombies can exhaust process-table/PID capacity.
- An orphan is not necessarily in trouble: it continues executing normally. Its new parent (often an init-like process or a configured subreaper) is responsible for reaping it when it exits.

| | Zombie | Orphan |
|---|---|---|
| Has it terminated? | Yes | No |
| Why? | Exit status has not been collected | Original parent terminated first |
| What remains/continues? | Small kernel process record | Normal process execution and resources |
| What happens next? | Parent or adopting reaper calls `wait()` | Reparented; new parent can reap it later |

**Quick recall:** Zombie = *dead, not yet reaped*. Orphan = *alive, parent gone*.

## 12. Concurrency and parallelism

### Interview answer
**Concurrency** means multiple tasks make progress during overlapping periods. **Parallelism** means multiple tasks execute at the same instant on separate execution units, such as CPU cores.

### Understand it
- A single core can provide concurrency by interleaving tasks: it runs one task, switches to another, and later resumes the first.
- Multiple cores can execute tasks in parallel. Parallel execution can improve throughput or reduce completion time when work can be divided effectively.
- Concurrency is primarily about structuring and coordinating overlapping work; parallelism is about simultaneous execution. Concurrent code may run in parallel on multicore hardware, but it must also remain correct when operations are merely interleaved.
- Parallel work introduces coordination costs such as synchronization, communication and load balancing.

| | Concurrency | Parallelism |
|---|---|---|
| Meaning | Overlapping progress | Simultaneous execution |
| Hardware | Possible on one core | Requires multiple execution units |
| Main benefit | Responsiveness and coordination | Throughput or lower execution time |
| Example | One core interleaves several requests | Several cores process image tiles simultaneously |

**Quick recall:** Concurrency = *dealing with many tasks at once*; parallelism = *doing many tasks at once*.

## 13. Race conditions and critical sections

### Interview answer
A **race condition** occurs when a program's result depends on the timing or interleaving of concurrent operations. A **critical section** is a region of code that accesses shared mutable state and must be protected against unsafe concurrent access.

### Understand it
Suppose two threads increment the same counter. An increment may involve three steps: read the value, add one, and write the result. If both threads read the same old value before either writes, one increment can be lost.

A critical section can be protected using a mutex, semaphore, atomic operation or a correctly designed lock-free algorithm. Protect only the region that needs protection: an unnecessarily large critical section reduces concurrency and can increase contention.

**Common trap:** The increment is not necessarily atomic just because it appears to be one line of source code. Atomicity depends on the operation and the language/runtime/hardware guarantees.

**Quick recall:** Race condition = *outcome depends on timing*; critical section = *shared-state code that needs coordination*.

## 14. Mutexes and semaphores

### Interview answer
A **mutex** is an ownership-based lock used to protect a critical section: the thread that acquires it is expected to release it. A **semaphore** is a counter used to manage a number of available permits or to signal events between tasks.

### Understand it
- A mutex is typically either locked or unlocked. Its ownership rule makes it suitable for protecting shared data. Some mutex implementations also support features such as priority inheritance.
- A counting semaphore starts with a configured number of permits. Acquiring a permit decrements the count; releasing one increments it. This can limit access to a pool of resources.
- A binary semaphore has a count commonly limited to zero or one. Unlike a mutex, it does not generally enforce ownership: one task may signal a semaphore that another task waited on.
- Both mechanisms can be misused and contribute to deadlock or starvation if coordination is poorly designed.

| | Mutex | Semaphore |
|---|---|---|
| Model | Ownership-based lock | Counter / permit / signal |
| Typical state | Locked or unlocked | 0 to a configured maximum |
| Who releases it? | Normally the owning thread | A task can signal; ownership is not required |
| Common use | Protect shared mutable state | Limit resource usage or coordinate tasks |

**Example:** Use a mutex to protect a shared map. Use a counting semaphore initialized to 5 to allow at most five tasks to use a five-connection resource pool at once.

**Quick recall:** Mutex = *who owns the lock?* Semaphore = *how many permits/signals are available?*

## 15. Deadlock and the four Coffman conditions

### Interview answer
A **deadlock** occurs when a set of processes or threads is permanently blocked because each is waiting for a resource or event that another member of the set must provide. The four necessary Coffman conditions are **mutual exclusion, hold and wait, no preemption, and circular wait**. All four must hold for this form of resource deadlock to occur; breaking any one prevents it.

### Understand it
The four conditions must hold simultaneously:

1. **Mutual exclusion:** At least one resource is non-shareable; only one process can use it at a time.
2. **Hold and wait:** A process holds one or more resources while waiting for additional resources held by others.
3. **No preemption:** A resource cannot be forcibly taken from its holder; it is released voluntarily.
4. **Circular wait:** There is a cycle of processes, each waiting for a resource held by the next process in the cycle.

A simple example is: Thread A holds Lock 1 and waits for Lock 2, while Thread B holds Lock 2 and waits for Lock 1. Neither can proceed or release its lock.

### Important qualification
The four conditions are **necessary, not sufficient**: their presence makes deadlock possible but does not prove that one has occurred. In a resource-allocation graph, a cycle proves deadlock when every resource type in the cycle has a single instance. With multiple instances of a resource type, a cycle alone does not prove deadlock.

**Quick recall:** Mutual exclusion + hold and wait + no preemption + circular wait. Break at least one to prevent deadlock.

## 16. Deadlock handling strategies

### Interview answer
An OS or application can handle deadlocks through **prevention**, **avoidance**, **detection and recovery**, or **ignoring the problem** when the cost of handling it is greater than the expected impact.

### Understand it

| Strategy | Core idea | Typical technique / trade-off |
|---|---|---|
| Prevention | Make at least one Coffman condition impossible | Enforce a global lock order to prevent circular wait; can constrain design |
| Avoidance | Grant a request only if the resulting state is safe | Banker's algorithm; requires information about maximum resource demands |
| Detection and recovery | Allow allocations, detect deadlock, then break it | Detect cycles; terminate, roll back or safely preempt selected work |
| Ignore | Do not handle every possible deadlock in the OS | Reasonable when deadlocks are rare and recovery costs more than the risk |

A **safe state** is one in which there is some order for processes to finish, given the available resources and their remaining possible demands. An unsafe state is not necessarily deadlocked; it means deadlock cannot be ruled out.

Practical systems often combine approaches. For example, applications can impose a consistent lock order, use timeouts for selected operations, and define recovery behavior for operations that cannot be ordered safely.

**Quick recall:** Prevention = *break a condition*; avoidance = *stay safe before granting*; detection = *find it afterwards*; recovery = *break the cycle*.

## 17. Deadlock, starvation and livelock

### Interview answer
**Deadlock** means a group of tasks is blocked in a dependency cycle. **Starvation** means a task is repeatedly denied the resource or CPU time it needs. **Livelock** means tasks remain active and react to one another, but make no useful progress.

### Understand it
- **Deadlock:** Each participant waits for another participant in the cycle. None can make progress without an external intervention.
- **Starvation:** The system may continue making progress, but one task is continually bypassed—for example, because higher-priority tasks keep arriving.
- **Livelock:** Tasks are not blocked; they keep changing state in ways that prevent completion. Imagine two people repeatedly stepping aside in the same direction to avoid each other, so neither passes.

| | Deadlock | Starvation | Livelock |
|---|---|---|---|
| Activity | Blocked | A task waits too long | Tasks remain active |
| Progress | Deadlocked group makes none | Other work may progress | No useful progress by involved tasks |
| Typical cause | Cyclic dependency | Unfair scheduling or allocation | Repeated conflicting reactions |
| Possible remedy | Lock ordering, detection and recovery | Fair queues, aging, bounded waiting | Randomized backoff or a clear priority rule |

**Quick recall:** Deadlock = *stuck waiting*; starvation = *unfairly skipped*; livelock = *active but stuck*.

## 18. Inter-process communication (IPC)

### Interview answer
**Inter-process communication (IPC)** is the set of mechanisms that allow separate processes to exchange data and coordinate their work. Common mechanisms include **pipes, message queues, shared memory, signals and sockets**.

### Understand it

| Mechanism | What it does | Typical use / trade-off |
|---|---|---|
| Pipe | Sends a byte stream between processes | Simple data flow; anonymous pipes are commonly used by related processes |
| Named pipe (FIFO) | Pipe exposed through a filesystem name | Communication between processes that need not have a parent-child relationship, on the same machine |
| Message queue | Exchanges discrete messages | Preserves message boundaries; useful for asynchronous communication |
| Shared memory | Maps the same memory region into multiple processes | High-throughput local exchange; requires explicit synchronization |
| Signal | Notifies a process that an event occurred | Lightweight event notification; carries limited data |
| Socket | Exchanges data through an endpoint | Local IPC or network communication between machines |

Message-passing mechanisms generally provide a more structured kernel-mediated interface, though data transfer can involve system-call and copying overhead. Shared memory can be very efficient for large local data transfers, but the processes must coordinate access with mutexes, semaphores or atomic operations.

**Choosing an IPC mechanism:** Consider whether communication is local or across a network, whether message boundaries matter, the volume of data, latency requirements, process relationships and the amount of synchronization required.

**Quick recall:** Pipes/queues = *messages or streams*; shared memory = *shared data region*; signals = *notification*; sockets = *local or network endpoints*.

## 19. Paging and segmentation

### Interview answer
**Paging** divides virtual memory into fixed-size pages and physical memory into equal-size frames. **Segmentation** divides an address space into variable-size logical regions, such as code, data and stack.

### Understand it
- With paging, any virtual page can be placed in any available physical frame. Fixed-size allocation avoids external fragmentation, but the final page of an allocation may contain unused space, causing internal fragmentation.
- Segmentation reflects logical program regions and can support region-specific protection and sharing. In a system that requires each segment to occupy a contiguous physical region, allocation can leave scattered free holes and cause external fragmentation.
- Modern general-purpose systems rely primarily on paging. Some architectures also retain segmentation-related mechanisms or use segmentation concepts in limited ways.

| | Paging | Segmentation |
|---|---|---|
| Unit | Fixed-size page | Variable-size logical segment |
| View | Usually transparent to the programmer | Reflects logical program regions |
| Placement | Pages fit into any suitable frame | Traditional model requires a suitable contiguous region per segment |
| Main fragmentation | Internal | External |
| Main benefit | Predictable allocation and mapping | Logical organization and region-level protection |

**Quick recall:** Paging = *fixed size, frames, internal fragmentation*; segmentation = *logical variable size, external fragmentation*.

## 20. Virtual memory and demand paging

### Interview answer
**Virtual memory** gives each process a logical address space that the OS and hardware map to physical memory. **Demand paging** loads a page into RAM only when it is first needed, rather than loading every page in advance.

### Understand it
- A process uses virtual addresses. Page tables record how virtual pages map to physical frames and the permissions for those mappings; the memory-management unit (MMU) uses this information during address translation.
- Virtual memory supports process isolation, controlled sharing and flexible placement. A process does not need to know where its data resides in physical RAM.
- Under demand paging, a valid page may initially be non-resident. Accessing it raises a page fault; the OS obtains the page from its backing source, updates the mapping and restarts the faulting instruction.
- Demand paging can reduce initial loading and physical-memory use. Too many page faults, however, can make performance collapse.

**Quick recall:** Virtual memory = *private logical address space and mapping*; demand paging = *bring a page into RAM when accessed*.

## 21. Translation Lookaside Buffer (TLB)

### Interview answer
A **Translation Lookaside Buffer (TLB)** is a small, fast hardware cache that stores recently used virtual-to-physical address translations. A TLB hit avoids the need to walk the page tables for that translation.

### Understand it
- A memory access starts with a virtual address. If its translation is in the TLB, the processor can quickly obtain the physical frame information and permission bits.
- On a TLB miss, the processor (or architecture-specific OS mechanism) obtains the translation by walking the page tables, then may cache it in the TLB.
- A **TLB miss is not the same as a page fault**. A miss only means the translation was not cached. A page fault occurs when the mapping or access requires OS handling—for example, because a valid page is not resident or the access violates permissions.
- Without a TLB, page-table lookup can require additional memory accesses before the processor reaches the requested data. A high TLB hit rate therefore matters to performance.

**Quick recall:** TLB miss = *translation not cached*. Page fault = *mapping/access needs fault handling*. They are not synonyms.

## 22. Page faults

### Interview answer
A **page fault** is an exception raised when a memory access cannot be completed using the current page-table mapping. The OS checks whether the access is valid; if it is, the OS makes the page available or fixes the mapping, updates the relevant state and restarts the instruction. Otherwise, it reports a protection or address error.

### Understand it
A page fault can have several causes:
- **Valid non-resident page:** The page must be brought into RAM from its backing source.
- **Copy-on-write write:** A process tries to modify a shared copy-on-write page, so the OS creates a private copy.
- **Permission violation:** The process attempts an operation that the mapping does not allow, such as writing to a read-only page.
- **Invalid address:** The address is not part of a valid mapping for the process.

For a valid non-resident page, a simplified handling sequence is:

1. The CPU raises a page-fault exception and records information about the fault.
2. The kernel checks the address and access type against the process's valid mappings and permissions.
3. If valid, the OS finds a free frame or selects a victim page, then obtains the required data (possibly through storage I/O).
4. The OS updates the page table and handles any necessary TLB invalidation or update.
5. The faulting instruction is restarted when the page is ready.

**Common trap:** Not every page fault indicates a bug. Demand paging and copy-on-write use page faults as normal mechanisms. An invalid address or forbidden access is an error.

**Quick recall:** Fault → validate → load or resolve → update mapping → retry instruction (or report an error).

## 23. Page-replacement algorithms and Belady's anomaly

### Interview answer
Know **OPT (MIN), FIFO, LRU, Clock/Second-Chance, NRU, aging, LFU and Random**. The key trade-off is between page-fault behavior and implementation cost. **Belady's anomaly** occurs when increasing the number of page frames increases the number of page faults; FIFO is the classic example. Stack algorithms such as OPT and LRU cannot exhibit this anomaly.

### Core algorithms

| Algorithm | Eviction rule | Key point |
|---|---|---|
| OPT / MIN | Evict the page whose next use is farthest in the future | Theoretical minimum faults; requires future knowledge, so it is a benchmark rather than a practical online policy |
| FIFO | Evict the page that has been resident the longest | Simple, but arrival order may not reflect future use; can show Belady's anomaly |
| LRU | Evict the page that has not been used for the longest time | Uses temporal locality; exact tracking can be expensive; stack algorithm |
| Clock / Second-Chance | Circularly scan pages and use reference bits to give recently referenced pages another chance | Practical, lower-overhead approximation to recency; not identical to exact LRU |
| NRU | Classify pages using reference and modified bits, then prefer a low-priority class | Approximate and inexpensive; exact details depend on the implementation |
| Aging | Maintain counters updated from reference information over time | Approximates recency without exact LRU bookkeeping |
| LFU / MFU | Use access frequency to choose a victim | Counts can become stale; policies need to account for history and workload changes |
| Random | Choose a victim randomly | Simple baseline; does not track recency or frequency |

### Stack algorithms and the inclusion property
A **stack algorithm** has the inclusion property: for the same reference string, the set of pages resident with *m* frames is always a subset of the set resident with *m + 1* frames. Therefore, increasing the frame count cannot increase the number of page faults.

- **OPT and LRU** are stack algorithms.
- **FIFO** is not a stack algorithm and can exhibit Belady's anomaly.
- A non-stack algorithm does not necessarily show the anomaly on every reference string; it simply does not have the guarantee that adding a frame cannot increase faults.

### Belady's anomaly: example
For the reference string:

`1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5`

FIFO produces:

| Number of frames | Page faults |
|---:|---:|
| 3 | 9 |
| 4 | 10 |

The extra frame changes FIFO's eviction order unfavorably, producing one additional fault.

### Practical perspective
Real systems generally use practical approximations rather than OPT or exact LRU. Replacement decisions depend on workload locality, available reference information and the overhead of tracking page usage. The **working set** is the set of pages a process has used within a recent time window; it helps reason about how many frames the process needs to maintain its active locality.

**Quick recall:** OPT = *future*; LRU = *past recency*; FIFO = *arrival age*; Clock = *reference-bit approximation*. Belady's anomaly = *more frames, more faults* (possible with FIFO).

## 24. Thrashing

### Interview answer
**Thrashing** occurs when processes do not have enough physical frames for their active working sets. The system spends more time handling page faults and moving pages than executing useful work.

### Understand it
- A process repeatedly evicts pages that it needs again soon, causing a high page-fault rate and heavy storage activity.
- CPU utilization can fall because processes spend much of their time waiting for page I/O. A scheduler that responds by admitting even more processes can make the problem worse.
- The OS can reduce the degree of multiprogramming, allocate more frames, use local replacement, or suspend some processes.
- Working-set models estimate a process's active pages. Page-fault-frequency control can adjust its allocation when its fault rate crosses configured thresholds.

**Quick recall:** Thrashing = *working sets do not fit → repeated faults → little useful CPU work*.

## 25. What happens during `open()` and `read()`?

### Interview answer
When a process calls `open()`, the kernel resolves the pathname, checks access permissions and creates or references an open-file description, returning a **file descriptor**. When it calls `read()`, the kernel obtains the requested bytes—usually from the page cache, or through storage I/O on a cache miss—and copies them to the user buffer.

### Understand it

#### `open(path, ...)`
1. The Virtual File System (VFS) resolves the path component by component, including relevant mount points and symbolic links.
2. The kernel consults filesystem metadata and checks the caller's permissions and requested access mode.
3. It creates or references a kernel **open-file description**, which tracks state such as file status flags and the current file offset.
4. The process receives a small integer **file descriptor** that indexes its descriptor table and refers to that open-file description.

#### `read(fd, buffer, count)`
1. The kernel uses the descriptor to find the open-file description and current offset.
2. It checks the page cache for the requested file data.
3. On a cache hit, the data can be copied to the validated user-space buffer. On a miss, the filesystem maps the file offset to storage blocks and requests I/O through the storage stack and device driver.
4. When the data is available, the kernel completes the read, copies data to the user buffer, updates the file offset and returns the number of bytes read (or an error).

**Important distinction:** A file descriptor is a per-process integer handle. The open-file description is a kernel object that holds shared open-file state. For example, duplicated descriptors can refer to the same open-file description and therefore share a file offset.

**Quick recall:** `open()` = *resolve + permission check + descriptor*; `read()` = *descriptor + page cache or I/O + copy to user buffer*.

## 26. Internal and external fragmentation

### Interview answer
**Internal fragmentation** is wasted space inside an allocated block. **External fragmentation** is free space split into separate holes, so a sufficiently large contiguous allocation cannot be satisfied even when the total free space is large enough.

### Understand it
- Internal fragmentation commonly occurs with fixed-size allocation: a request is rounded up to a block or page, and the unused portion inside that allocated unit is wasted.
- External fragmentation commonly occurs with variable-size contiguous allocation: allocating and freeing regions leaves scattered holes. Coalescing adjacent holes or compacting movable allocations can help.
- Paging avoids external fragmentation in physical-frame allocation because any page can occupy any free frame. It can still have internal fragmentation, especially in the final page of an allocation.

| | Internal fragmentation | External fragmentation |
|---|---|---|
| Where is space wasted? | Inside an allocated unit | Between allocated units, in separate holes |
| Typical cause | Allocation unit is larger than request | Free space becomes split into non-contiguous regions |
| Common setting | Fixed-size blocks/pages | Variable-size contiguous allocation |
| Possible mitigation | Smaller or better-sized allocation units | Coalescing, compaction, relocation or paging |

**Quick recall:** Internal = *inside the block*; external = *outside the blocks, between allocations*.

## 27. Kernel architectures

### Interview answer
Common kernel designs include **monolithic**, **microkernel** and **hybrid** architectures. A **modular kernel** is a kernel that supports loadable components; modularity is a design property and can coexist with a monolithic architecture. **Exokernels** are a more specialized alternative that expose protected hardware resources to higher-level abstractions.

### Understand it

| Design | Where services run | Main trade-off |
|---|---|---|
| Monolithic | Most core OS services and many drivers run in kernel space | Efficient in-kernel communication, but a large privileged code base can reduce fault isolation |
| Microkernel | Only essential mechanisms remain in kernel space; many services run as user-space processes | Better isolation and service separation, but IPC and context transitions can add overhead |
| Hybrid | Combines microkernel-inspired ideas with substantial services kept in kernel space | Balances performance and modularity; the label is used differently across systems |
| Modular kernel | Kernel can load and unload components such as drivers or filesystems | Easier extensibility; modules may still run with kernel privileges |
| Exokernel | Kernel securely multiplexes hardware resources while libraries provide abstractions | Flexibility and application-specific abstractions, with more responsibility at higher layers |

**Key nuance:** “Modular” does not necessarily mean “microkernel.” A modular monolithic kernel can still run modules in privileged kernel space.

**Quick recall:** Monolithic = *many services in kernel*; microkernel = *small kernel, more user-space services*; hybrid = *mix*; modular = *loadable components*.

## 28. Multiprogramming, multitasking and multiprocessing

### Interview answer
**Multiprogramming** keeps multiple programs in memory so the CPU can run another when one waits, improving CPU utilization. **Multitasking** switches CPU time among tasks to provide responsiveness. **Multiprocessing** uses multiple processors or cores, allowing tasks to execute in parallel.

### Understand it
- **Multiprogramming:** The main goal is to keep the CPU busy. When one job waits for I/O, the OS can schedule another resident job.
- **Multitasking:** The OS switches among tasks, often using preemptive time slices, so multiple applications appear to make progress interactively.
- **Multiprocessing:** Multiple CPU execution units allow more than one task to execute at the same time.

| | Multiprogramming | Multitasking | Multiprocessing |
|---|---|---|---|
| Main idea | Keep several jobs ready in memory | Share CPU time among tasks | Use multiple CPUs/cores |
| Main goal | CPU utilization | Responsiveness and sharing | Parallel execution and throughput |
| Requires multiple cores? | No | No | Yes, by definition |

A modern OS commonly uses all three: it keeps many programs resident, time-slices tasks on each core, and schedules different tasks on multiple cores in parallel.

**Quick recall:** Multiprogramming = *utilization*; multitasking = *responsiveness*; multiprocessing = *multiple execution units*.

## 29. Interrupts and exceptions

### Interview answer
An **interrupt** is generally an asynchronous event, commonly raised by external hardware. An **exception** is a synchronous event caused by the current instruction or an explicit software operation, such as a page fault or system-call trap.

### Understand it
- **Interrupt examples:** Timer events, keyboard input, network-device notifications and storage-I/O completion. They can occur independently of the instruction currently executing.
- **Exception examples:** Page faults, divide-by-zero, invalid opcodes and traps used to enter the kernel for a system call. They are tied to the current instruction or an explicit instruction.
- Both cause a controlled transfer of execution to a handler, with processor state saved so execution can be handled and, where appropriate, resumed.
- Some terminology differs by processor architecture. In particular, software traps and software interrupts may be classified differently in architecture-specific documentation.

| | Interrupt | Exception |
|---|---|---|
| Timing | Usually asynchronous | Synchronous with instruction execution |
| Typical source | External hardware | Current instruction or explicit software operation |
| Examples | Timer, device completion | Page fault, divide-by-zero, system-call trap |

**Quick recall:** Interrupt = *external/asynchronous*; exception = *instruction-related/synchronous*.

## 30. Copy-on-write (COW)

### Interview answer
**Copy-on-write (COW)** allows processes to share the same physical memory pages initially. The OS creates a private copy of a page only when a process attempts to modify a page that is shared under the COW mechanism.

### Understand it
A common example is `fork()`:

1. The parent and child initially refer to the same physical pages through their page tables.
2. The OS marks the shared mappings so that a write triggers a protection fault rather than modifying the shared page directly.
3. When one process writes, the kernel allocates a new frame, copies the original page, updates that process's mapping and restarts the instruction.
4. Pages that neither process modifies remain shared, avoiding unnecessary copying.

COW is useful because a child process often calls `exec()` soon after `fork()`. Copying the entire address space immediately would waste time and memory if most pages are never modified. COW copies only the pages that actually need to become private.

The same general technique is useful for memory snapshots and other systems that need an initially shared view with independent changes later.

**Common trap:** COW does not mean every write to every read-only page is allowed. The OS must recognize a valid COW mapping; an ordinary write to a genuinely read-only or invalid mapping remains a protection error.

**Quick recall:** Share first; copy only on a write.

---

# Last-minute revision sheet

| Topic | One-line recall |
|---|---|
| Zombie vs orphan | Zombie: terminated, not reaped. Orphan: still running, parent terminated. |
| Concurrency vs parallelism | Overlapping progress vs simultaneous execution. |
| Race condition | Result depends on timing/interleaving. |
| Critical section | Shared-state code that requires controlled access. |
| Mutex vs semaphore | Ownership lock vs counter/permits/signalling. |
| Deadlock | Circular resource dependency blocks a set of tasks. |
| Coffman conditions | Mutual exclusion, hold and wait, no preemption, circular wait. |
| Deadlock strategies | Prevention, avoidance, detection/recovery, ignore. |
| Starvation vs livelock | Unfairly denied progress vs active behavior with no useful progress. |
| IPC | Pipes, queues, shared memory, signals and sockets. |
| Paging vs segmentation | Fixed-size pages vs variable-size logical regions. |
| Virtual memory | Per-process logical address space mapped to physical memory. |
| Demand paging | Load a page when it is first accessed. |
| TLB | Cache for address translations; a miss is not automatically a page fault. |
| Page fault | Validate access; load/resolve page or report an error. |
| OPT / FIFO / LRU | Future use / arrival age / past recency. |
| Belady's anomaly | More frames can mean more faults under some non-stack policies, notably FIFO. |
| Thrashing | Excessive paging caused by insufficient frames for active working sets. |
| `open()` / `read()` | Resolve path and obtain descriptor / retrieve bytes and copy to user buffer. |
| Fragmentation | Internal: waste inside allocation. External: free space split into holes. |
| Kernel designs | Monolithic, microkernel, hybrid; modularity is a separate property. |
| Multiprogramming / multitasking / multiprocessing | Utilization / responsiveness / multiple execution units. |
| Interrupt vs exception | Asynchronous event vs synchronous instruction-related event. |
| Copy-on-write | Share pages until a write requires a private copy. |

## High-value distinctions to test yourself on

1. Can a zombie consume CPU? **No.** It has terminated; only a small record remains until reaped.
2. Can concurrency happen on one CPU core? **Yes.** Tasks can be interleaved.
3. Does a TLB miss always cause a page fault? **No.** A valid page-table entry can fill the TLB.
4. Is every page fault an error? **No.** Demand paging and COW use faults normally.
5. Do the four Coffman conditions guarantee deadlock? **No.** They are necessary conditions, not sufficient proof.
6. Does a cycle in every resource-allocation graph prove deadlock? **Only when each resource type in the cycle has a single instance.**
7. Can adding frames increase page faults? **Yes, under policies such as FIFO; not under stack algorithms such as OPT and LRU.**
8. Does modular kernel mean microkernel? **No.** A modular kernel can still be monolithic.
9. Does a file descriptor itself store the current file offset? **Not usually.** It refers to an open-file description that tracks the offset.
10. Does COW copy all memory during `fork()`? **No.** Pages are copied as needed when writes occur.

