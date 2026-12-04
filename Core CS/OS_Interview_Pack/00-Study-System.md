---
title: OS Interview Study System
version: 1.0
audience: Software engineers and developers
purpose: Understand, explain, apply, and revise operating-system concepts
format: Markdown knowledge base
source: OS_Interview_Guide.md
tags:
  - computer-science
  - operating-systems
  - interview-preparation
  - active-recall
  - spaced-repetition
---

# Operating Systems Interview Study System

> **Use this file as the learning dashboard.** Use the original *Operating Systems Interview Guide* for full explanations, caveats, diagrams, and C++17 LRU/LFU implementations. Use `OS_Interview_Flashcards.csv` for retrieval practice.

## 1. The system: three layers, three jobs

| Layer | Job | Use it when | What belongs here |
|---|---|---|---|
| **Study map** | Know what matters and in what order | Planning a session | Priority tiers, topic dependencies, progress tracker |
| **Concept reference** | Understand a topic deeply | Learning or answering follow-ups | Definitions, mechanisms, comparisons, examples, trade-offs |
| **Recall deck** | Retrieve information without rereading | Daily revision | One question per card, short answer, tags |

**Storage rule:** Keep one canonical explanation per concept. Do not copy the same explanation into multiple notebooks. Put a short recall cue in the deck and keep the detailed explanation in the reference.

## 2. Priorities for software-engineering interviews

### P0 — Must explain clearly and apply

These topics form the core systems foundation. Aim to give a clear 30–60 second answer, explain the mechanism, compare related concepts, and reason through a simple scenario.

1. OS purpose, kernel vs OS vs shell, user mode vs kernel mode, system calls.
2. Process vs thread, process states, PCB/TCB, context switching.
3. Concurrency vs parallelism, race conditions, critical sections, mutexes, semaphores.
4. IPC mechanisms and when to choose shared memory, pipes, queues, or sockets.
5. CPU scheduling goals, metrics, FCFS, SJF/SRTF, priority, Round Robin.
6. Virtual memory, paging, page faults, TLB, demand paging, copy-on-write.
7. Deadlock, the four Coffman conditions, prevention vs avoidance vs detection.
8. File descriptors, open-file descriptions, `open()`/`read()` flow, inode basics.
9. CPU cache vs TLB vs OS page cache.
10. LRU and LFU cache design, data structures, complexity, and edge cases.

### P1 — Important follow-ups

Know the definitions, core mechanism, and one caveat or trade-off.

- Kernel architectures: monolithic, microkernel, hybrid, exokernel; modular is not synonymous with microkernel.
- Interrupt vs trap vs exception; bootstrap flow.
- `fork()` vs `exec()`, copy-on-write, zombie vs orphan, process crash cleanup.
- Mutex vs semaphore, monitors, producer-consumer, priority inversion.
- Scheduling schedulers, MLFQ, starvation and aging.
- Segmentation, page replacement, Belady's anomaly, working set, thrashing, fragmentation, memory protection.
- Banker's algorithm and safe states.
- Hard links vs symbolic links; RAID levels and backup caveat.
- SMP vs NUMA; hard/firm/soft real-time.

### P2 — Breadth and lower-frequency details

Recognise these and explain them briefly; spend less study time here unless a role specifically emphasizes them.

- OS categories, GUI/CLI, latency vs throughput.
- Reentrancy, spooling, overlays.
- Asymmetric and symmetric clustering.

### Adjacent software-engineering topics

Keep these separate from the OS core so they do not distort your revision priorities.

- Networking: TCP vs UDP.
- Java collections: `HashMap` vs `TreeMap`.
- Sorting algorithms and selection trade-offs.

## 3. Recommended learning order

Follow the dependency order rather than reading the original guide from top to bottom every time.

| Stage | Learn | Why this order works | Exit test |
|---|---|---|---|
| 1 | OS boundary, kernel, modes, system calls | Establish what the OS controls and how applications request services | Explain a user-to-kernel transition |
| 2 | Processes, threads, states, context switches | Establish what executes and what state is saved | Draw process states; compare process and thread |
| 3 | Concurrency, synchronization, IPC | Understand why concurrent execution needs coordination | Explain a lost-update race and choose a primitive |
| 4 | CPU scheduling | Understand how runnable work gets CPU time | Compare four schedulers and their trade-offs |
| 5 | Virtual memory and paging | Understand address translation and memory faults | Explain a page fault and distinguish it from a TLB miss |
| 6 | Deadlocks | Apply synchronization/resource reasoning | State the four conditions and break one |
| 7 | Filesystems, storage, caches | Connect OS abstractions to application I/O and performance | Explain `open()`/`read()` and LRU design |
| 8 | Multiprocessors, RTOS, adjacent topics | Add architecture and specialist breadth | Explain NUMA locality and real-time deadlines |

## 4. The interview-answer template

Use this repeatable shape for conceptual questions. Lead with the answer; do not start with a long history lesson.

1. **Definition — one sentence:** What is it?
2. **Mechanism — two or three steps:** What actually happens?
3. **Trade-off — one sentence:** What does it improve, and what does it cost?
4. **Developer connection — one example:** Where does application code encounter it?
5. **Boundary/caveat — only when useful:** What common oversimplification should be avoided?

**30-second version:** definition + mechanism + example.

**60-second version:** add trade-off and one caveat.

**Follow-up version:** draw the flow, compare alternatives, or reason through a scenario.

## 5. Core concept notes

The notes below are the high-yield layer, not a replacement for the full reference. Use them to orient yourself, then expand only where you need more depth.

### 5.1 OS fundamentals

**Operating system:** System software that manages hardware resources and provides abstractions/services to applications. Its central jobs are resource management, abstraction, protection, and efficient/responsive execution.

**Kernel vs OS vs shell**

| Term | Meaning | Key distinction |
|---|---|---|
| Kernel | Privileged core managing scheduling, memory, devices, interrupts, and system calls | Runs with elevated privilege |
| Operating system | Kernel plus supporting system software, such as libraries, services, utilities, shells, and often a GUI | Broader than the kernel |
| Shell | Command interpreter/user interface that launches programs and invokes OS services | Usually user-space software; not required for an OS to run |

**User mode vs kernel mode:** Applications execute with restricted privileges. A system call provides a controlled transition to request a kernel service; the kernel validates the request and returns a result or error.

**System call vs library call:** A system call requests a kernel service. A library call invokes library code and may remain in user space or call one or more system calls. `printf()` is a library function; it is not itself a system call.

**Kernel architecture:** Monolithic kernels place most core services in kernel space; microkernels keep a smaller core and move many services to user-space servers; hybrid is a broad mixed-design label; exokernels expose lower-level resource control to higher layers. A modular monolithic kernel is still monolithic—loadable modules may execute with kernel privileges.

**Interrupt / trap / exception:** Explain by cause and timing. Hardware interrupts are typically asynchronous; traps and instruction-generated exceptions are synchronous. Exact naming varies by architecture.

### 5.2 Processes, threads, and execution

**Process:** A program in execution plus its state and OS-managed resources. A process normally has its own virtual address space and one or more threads.

**Thread:** An execution path within a process. Threads in one process commonly share code, heap, global data, and process resources; each has its own program counter, registers, stack, and thread-local state where supported.

| Process | Thread |
|---|---|
| Own virtual address space; stronger isolation boundary | Shares the process address space |
| Communication commonly uses IPC | Can communicate through shared memory, requiring synchronization |
| More resource-management overhead is common | Creation/switching is often cheaper, but not universally |
| A process contains at least one thread | A thread exists within a process |

**PCB / TCB:** A PCB or equivalent stores process-level identity, state, scheduling, memory, and resource information. A TCB or equivalent stores per-thread execution/scheduling state. The exact split is OS-specific.

**Common process states:** `new → ready → running → waiting/blocked → ready`; a running process may also be preempted back to ready or exit to terminated. Ready means waiting for CPU; blocked means waiting for an event such as I/O or a lock.

**Context switch:** Save the outgoing thread's CPU state and restore another thread's state. This enables multitasking but consumes CPU time and can reduce cache/TLB effectiveness. A same-process thread switch usually avoids an address-space change; a process switch often changes address-space context. Costs vary by system.

**Zombie vs orphan:** A zombie has terminated but has not yet had its exit status collected. An orphan is still running after its parent exits. A zombie consumes no CPU; a small process record remains until reaped.

**`fork()` vs `exec()`**

- `fork()` creates a child process; parent and child resume after the call with different return values.
- Copy-on-write commonly allows parent and child to share pages until one writes.
- An `exec()`-family call replaces the calling process's program image; it does not create another process and normally preserves the PID.
- A common shell sequence is `fork()` in the shell, `exec()` in the child, and `wait()` in the parent.

### 5.3 Concurrency, synchronization, and IPC

**Concurrency vs parallelism:** Concurrency is overlapping progress; parallelism is simultaneous execution on separate execution units. A single core can interleave concurrent tasks. Concurrent code must remain correct under different interleavings.

**Race condition:** A result depends on operation timing/interleaving. A read-modify-write increment can lose an update when two threads read the same old value before either writes.

**Critical section:** Code that accesses shared mutable state and needs controlled access. Keep the protected region only as large as needed.

**Mutex vs semaphore**

| Mutex | Semaphore |
|---|---|
| Primarily an ownership-based lock for mutual exclusion | Counter-based permits or event signaling |
| Acquiring thread is expected to release it | Usually no ownership requirement; a different task may signal |
| Protects shared mutable state | Useful for resource pools and producer-consumer coordination |

A binary semaphore and a mutex are not interchangeable in every design; ownership and priority-inheritance semantics can matter.

**Monitor:** Encapsulates shared state and operations, commonly providing mutual exclusion and condition variables. After waking, a thread should re-check the condition; notification does not guarantee it is still true.

**IPC choices:**

| Mechanism | Mental model | Useful distinction |
|---|---|---|
| Pipe | Byte stream | Anonymous pipes commonly connect related processes |
| FIFO/named pipe | Named byte stream | Can connect unrelated local processes with permissions |
| Message queue | Discrete messages | Preserves message boundaries; OS-managed queue |
| Shared memory | Shared mapped region | Efficient for large local transfers; requires synchronization |
| Semaphore | Coordination/counting primitive | Signals or limits concurrent access |
| Signal | Event notification | Lightweight, limited payload |
| Socket | Communication endpoint | Local IPC or network communication |

**Priority inversion:** A high-priority thread waits for a lock held by a lower-priority thread, while medium-priority work prevents the lock holder from running. Priority inheritance and priority-ceiling protocols are common mitigations.

### 5.4 CPU scheduling

**Goal:** Choose a runnable thread to execute. Objectives include utilization and throughput, low waiting/turnaround/response time, fairness, and deadline satisfaction; these can conflict.

| Metric | Meaning |
|---|---|
| Turnaround time | Completion time − arrival time |
| Waiting time | Total time spent in the ready queue |
| Response time | First service/response time − arrival time |
| Throughput | Completed jobs per unit time |
| CPU utilization | Fraction of time CPU performs useful work |

**Preemptive** scheduling can interrupt a running task; **non-preemptive** scheduling lets it continue until it exits, blocks, or yields.

| Algorithm | Selection rule | Main advantage | Main risk/trade-off |
|---|---|---|---|
| FCFS | Arrival order | Simple | Convoy effect; poor response behind a long job |
| SJF | Shortest predicted next CPU burst | Minimizes average waiting under ideal assumptions | Burst length is estimated; long jobs may starve |
| SRTF | Shortest remaining predicted burst | Preemptive SJF | More preemption; long jobs may starve |
| Priority | Highest-priority ready task | Supports importance/urgency | Low priorities may starve; aging helps |
| Round Robin | Fixed time quantum per ready task | Responsive time-sharing | Small quantum adds switch overhead; large quantum approaches FCFS |
| MLFQ | Multiple queues; moves tasks based on observed behavior | Often favors short/interactive work | Needs promotion/aging rules to avoid starvation |

**Schedulers:** Long-term controls admission; short-term picks the next runnable task; medium-term may suspend and resume processes.

### 5.5 Memory management

**Virtual memory:** Gives each process a virtual address space translated to physical memory. It provides isolation/protection and lets programs use a convenient address abstraction. It is not simply “RAM plus disk.”

**Paging:** Virtual memory is divided into fixed-size pages; physical memory into same-size frames. Page tables map pages to frames. Paging avoids external fragmentation in physical-frame allocation but can cause internal fragmentation.

**Segmentation:** Divides memory into variable-size logical regions such as code, data, and stack. It reflects program structure but traditional contiguous allocation can cause external fragmentation.

**Demand paging / page fault:** A valid non-resident page can trigger a normal page fault. The OS validates the address and permissions, gets a frame (or selects a victim), loads/resolves the page, updates page-table/TLB state, and retries the instruction. Invalid or unauthorized access is reported instead.

**TLB:** A small, fast cache of virtual-to-physical translations. A TLB miss means the translation was not cached; it does not necessarily mean the page is absent from RAM or that a page fault occurred.

**Page replacement:** OPT evicts the page used farthest in the future (theoretical); FIFO evicts the oldest resident page; LRU evicts the least recently used page; Clock/Second-Chance approximates recency with reference bits. FIFO can exhibit Belady's anomaly; OPT and LRU are stack algorithms and do not.

**Working set and thrashing:** A working set approximates pages used in a recent window. Thrashing occurs when active working sets do not fit in RAM, so the system spends excessive time paging rather than doing useful work.

**Copy-on-write:** Share a physical page while unchanged; on a write to a valid COW mapping, create a private copy and update the writer's mapping. Commonly used by `fork()`.

**Fragmentation:** Internal = wasted space inside an allocated unit; external = free space split into separate holes. Paging avoids external fragmentation in physical-frame allocation but can still create internal fragmentation.

### 5.6 Deadlocks

**Deadlock:** A group of threads/processes is permanently blocked because each waits for a resource/event that can only be provided by another member of the group.

**Four Coffman conditions:**

1. Mutual exclusion.
2. Hold and wait.
3. No preemption.
4. Circular wait.

All four are necessary for this form of resource deadlock to be possible, but together they do not prove deadlock has occurred. A cycle proves deadlock in a resource-allocation graph when every resource type in the cycle has a single instance; with multiple instances, a cycle alone is not enough.

| Strategy | What it does |
|---|---|
| Prevention | Break at least one necessary condition, e.g. impose a global lock order |
| Avoidance | Grant a request only if the resulting state remains safe; Banker's algorithm is the classic example |
| Detection/recovery | Allow allocation, detect deadlock, then terminate, roll back, or safely preempt |
| Ignore | Accept the risk when handling cost exceeds expected impact |

**Safe vs unsafe:** Safe means at least one completion sequence exists. Unsafe does not mean the system is already deadlocked.

**Deadlock / starvation / livelock:** Deadlock = blocked in a cyclic dependency; starvation = continually denied service; livelock = active reactions without useful progress.

### 5.7 Filesystems, storage, and I/O

**Inode:** In Unix-like filesystems, stores file metadata and references to data blocks/extents. A directory entry generally maps a filename to an inode number; the inode itself does not normally store the filename.

**Hard link vs symbolic link:** A hard link is another directory entry referring to the same inode. A symbolic link is a separate object containing a path to a target and can become dangling.

**`open()` / `read()` flow:**

1. `open()` resolves the pathname through the VFS/filesystem, checks access, creates/references an open-file description, and returns a per-process file descriptor.
2. The file descriptor indexes the process's descriptor table; the open-file description tracks shared state such as file offset and status flags.
3. `read()` uses the descriptor/open-file description, checks the page cache, and may request storage I/O on a miss.
4. The kernel makes bytes available, copies them to the user buffer, updates the offset, and returns a byte count or error.

**RAID:** Combines drives for performance, availability, or both. RAID 0 = striping/no redundancy; RAID 1 = mirroring; RAID 5 = single distributed parity; RAID 6 = double distributed parity; RAID 10 = striped mirrored pairs. RAID is not a backup.

### 5.8 Multiprocessors, RTOS, and caches

**SMP:** Multiple comparable processors share main memory and an OS. Throughput and concurrency improve, but synchronization, shared-memory bandwidth, and contention limit scaling.

**NUMA:** Memory is distributed across nodes; local memory access is faster than remote access. Data placement and CPU locality therefore affect performance. NUMA can still be symmetric in other respects.

**RTOS:** Designed for predictable timing. Hard real-time treats a missed deadline as failure; firm real-time considers a late result worthless but may tolerate occasional misses; soft real-time degrades quality when late.

**Three different caches:**

| Structure | What it caches | Primary manager |
|---|---|---|
| CPU cache | Instructions/data close to CPU cores | Hardware |
| TLB | Virtual-to-physical translations | Hardware, with OS coordination as needed |
| OS page cache | File contents/filesystem data in RAM | Operating system |

**LRU cache design:** Hash map from key to list iterator + doubly linked list ordered most-recently-used at the front and least-recently-used at the back. Average `get` and `put`: O(1); space: O(capacity).

**LFU cache design:** Map key to value/frequency/list iterator; map frequency to recency-ordered key list; track `minFrequency`. Evict the least-frequent key, often breaking ties by LRU. Average `get` and `put`: O(1); space: O(capacity).

**Implementation edge cases:** Miss sentinel must not collide with a valid value; capacity zero/negative; update existing key without accidental eviction; keep map/list state consistent; LFU frequency aging may be needed in long-running systems. The source contains C++17 implementations and example tests—use those as implementation references, then re-create them from memory.

## 6. High-value comparisons to rebuild from memory

These are more valuable than memorising isolated definitions because interviewers often ask “what is the difference?”

| Comparison | One-line distinction | Common trap |
|---|---|---|
| Process vs thread | Separate address space vs shared process address space | Threads have private stacks/registers, not private process heaps |
| Concurrency vs parallelism | Overlapping progress vs simultaneous execution | Concurrency does not require multiple cores |
| Mutex vs semaphore | Ownership lock vs counter/permit or signal | Binary semaphore is not always a mutex substitute |
| System call vs library call | Kernel service request vs library function | A library call may invoke a system call, but is not necessarily one |
| Interrupt vs trap/exception | Usually asynchronous hardware event vs synchronous event | Terminology varies by architecture |
| Paging vs segmentation | Fixed-size blocks vs variable-size logical regions | Paging may internally fragment; segmentation may externally fragment |
| Page fault vs TLB miss | OS must handle access/mapping vs translation cache miss | A TLB miss may resolve without storage I/O |
| Zombie vs orphan | Dead but unreaped vs alive after parent exits | Zombie does not continue executing |
| `fork()` vs `exec()` | Create child vs replace current process image | `exec()` does not create a new PID by itself |
| Deadlock vs starvation vs livelock | Blocked cycle vs unfair denial vs active non-progress | They are different failure modes |
| CPU cache vs TLB vs page cache | Data/instructions vs translations vs file data | Do not call all of them the same cache |
| Hard vs symbolic link | Same inode reference vs stored path | A symbolic link can dangle |
| TCP vs UDP | Reliable ordered byte stream vs best-effort datagrams | UDP is not automatically faster for every workload |
| HashMap vs TreeMap | Hash table vs ordered red-black tree | HashMap does not guarantee iteration order |

## 7. Diagrams and flows worth drawing without notes

Do not only reread these. Draw them on a blank page and narrate them.

### Process-state model

```text
New --admit--> Ready --dispatch--> Running --exit--> Terminated
                  ^                  |
                  |                  +--wait for I/O/event--> Waiting/Blocked
                  |                                           |
                  +--preempt/time slice expires---------------+--event completes--> Ready
```

### Page-fault handling

```text
Memory access
    -> page fault
    -> validate address and permissions
       -> invalid/protection violation: report error
       -> valid but non-resident/COW:
            obtain frame or resolve mapping
            load/copy page if needed
            update page table/TLB state
            retry instruction
```

### Shell process launch

```text
Shell -> fork()
          |-- parent: wait() / continue shell work
          `-- child: exec(new program)
```

### `open()` / `read()` path

```text
pathname -> VFS/filesystem lookup -> permissions -> open-file description
                                                  -> file descriptor
file descriptor -> page cache hit? -> user buffer
                       | miss
                       v
                 storage stack / device I/O -> user buffer
```

### Deadlock reasoning

```text
List held resources -> list requested resources -> draw wait-for dependencies
                     -> inspect Coffman conditions -> prevent / avoid / detect+recover
```

## 8. Common traps — final-pass checklist

- A process is more than a program: it includes execution state and managed resources.
- Threads share a process address space but have their own execution state and stacks.
- Concurrency can occur on one core; parallelism needs multiple execution units.
- A page fault is not automatically an invalid-memory error.
- A TLB miss is not automatically a page fault.
- More frames do not guarantee fewer page faults under every policy; FIFO can show Belady's anomaly.
- FCFS commonly causes the convoy effect, not inherent starvation in a finite queue.
- A zombie has terminated and no longer executes.
- Parent exit does not universally terminate children; Unix-like children can become orphans.
- Mutex ownership and semaphore signaling semantics differ.
- The Coffman conditions are necessary, not sufficient.
- A resource-allocation cycle proves deadlock only under the single-instance condition for each resource type in the cycle.
- UDP is not inherently faster than TCP in every application.
- RAID is not a backup.
- A modular kernel is not necessarily a microkernel.
- The open-file description usually tracks the file offset; a file descriptor refers to it.
- `fork()` commonly uses copy-on-write rather than eagerly copying all pages.

## 9. Spaced-revision operating procedure

### Every study session: 40–50 minutes

1. **5 minutes — closed-book warm-up:** Write yesterday's key ideas from memory.
2. **10 minutes — flashcards:** Answer before revealing; mark misses honestly.
3. **15 minutes — explain:** Choose two P0 questions and give 30–60 second answers aloud.
4. **10 minutes — apply:** Draw one flow, solve one scenario, or implement/test one data structure.
5. **5 minutes — error log:** Record only what you missed, confused, or could not explain.

### Suggested review intervals

Use this as a simple manual schedule. Move a topic forward only when you can retrieve it without looking.

| Review | Target | What to do |
|---|---|---|
| R0 | First learning session | Understand the idea; make/learn the recall card |
| R1 | Next day | Recall definitions and mechanisms from memory |
| R2 | 3 days later | Rebuild comparisons and diagrams |
| R3 | 7 days later | Solve scenario questions and coding exercises |
| R4 | 14 days later | Timed mock answers; revisit weak cards |
| R5 | 30 days later | Maintenance pass over P0 and known weak areas |

**Card rating rule:**

- **Again:** Could not answer or answer was materially wrong. Relearn soon.
- **Hard:** Correct only after hesitation or with a missing mechanism. Keep the interval short.
- **Good:** Correct, clear, and reasonably fluent. Use the planned interval.
- **Easy:** Immediate, complete, and includes a useful caveat/example. Widen the interval.

### Four-week learning plan

| Week | Focus | Deliverable |
|---|---|---|
| 1 | OS basics, process/thread, concurrency, synchronization, IPC | Explain core execution and synchronization without notes |
| 2 | CPU scheduling, virtual memory, paging, TLB, COW, replacement | Draw process/page-fault flows and solve comparison prompts |
| 3 | Deadlocks, filesystem/I/O, RAID, caches, LRU/LFU | Explain file I/O and reimplement LRU/LFU with edge-case tests |
| 4 | SMP/NUMA, RTOS, adjacent topics, interview simulation | Complete two timed mock rounds and review only weak areas |

## 10. Practical mastery checklist

Mark a topic complete only when you can do all relevant actions without reading the answer.

### Explain

- [ ] Define the concept in one sentence.
- [ ] Explain its mechanism in a few steps.
- [ ] Give one example or developer-facing use.
- [ ] State one trade-off or limitation.
- [ ] Handle one natural follow-up question.

### Compare

- [ ] Process vs thread.
- [ ] Concurrency vs parallelism.
- [ ] Mutex vs semaphore.
- [ ] FCFS vs SJF/SRTF vs RR vs priority.
- [ ] Paging vs segmentation.
- [ ] Page fault vs TLB miss.
- [ ] Deadlock vs starvation vs livelock.
- [ ] CPU cache vs TLB vs page cache.
- [ ] Hard link vs symbolic link.

### Draw or implement

- [ ] Draw the five-state process model.
- [ ] Draw a page-fault flow.
- [ ] Explain `fork()` followed by `exec()`.
- [ ] Trace FIFO and LRU page replacement.
- [ ] Work through a deadlock example and identify the conditions.
- [ ] Explain the `open()`/`read()` path.
- [ ] Implement LRU; test hit, miss, update, eviction, and zero capacity.
- [ ] Implement LFU; test frequency changes, tie-breaking, update, eviction, and zero capacity.

## 11. How to store and maintain this knowledge base

Recommended folder layout:

```text
OS-Interview/
├── 00-Study-System.md          # this file: dashboard and learning path
├── 01-Full-Reference.md        # detailed explanations and code examples
├── 02-Flashcards.csv           # import into Anki or another flashcard tool
└── 03-Weak-Areas.md            # personal error log; keep it short
```

For a Markdown vault (Obsidian, Logseq, or a Git repository):

- Keep stable topic names and tags such as `OS::Memory`, `OS::Processes`, `OS::Sync`.
- Split a topic into its own note only when it becomes large or needs independent examples; otherwise keep the master reference compact.
- Store personal mistakes and interview examples in `03-Weak-Areas.md`, not by duplicating the source explanation.
- Add a date and a one-line note when you revise a concept materially.
- Keep code implementations in a compilable source file or code note, with tests; do not rely on a code block as proof of mastery.

## 12. Scope map to the original guide

Use the original guide for the full material in these sections:

| Original section | Study-system destination |
|---|---|
| 1. OS fundamentals | 5.1 OS fundamentals |
| 2. Processes, threads, and concurrency | 5.2 Processes, threads, and execution |
| 3. Synchronization and IPC | 5.3 Concurrency, synchronization, and IPC |
| 4. CPU scheduling | 5.4 CPU scheduling |
| 5. Memory management | 5.5 Memory management |
| 6. Deadlocks | 5.6 Deadlocks |
| 7. Filesystems and storage | 5.7 Filesystems, storage, and I/O |
| 8. Multiprocessor systems and clustering | 5.8 Multiprocessors, RTOS, and caches |
| 9. Real-time operating systems | 5.8 Multiprocessors, RTOS, and caches |
| 10. Caching and cache-design problems | 5.8 Multiprocessors, RTOS, and caches |
| Appendices A–C | Adjacent software-engineering topics in section 2 |
| 11–13. Rapid revision, traps, active recall | Sections 6–10 here |

**Important:** This is a learning and organization transformation of your supplied material, not an external fact-check. Preserve architecture- or OS-specific caveats from the full reference when giving detailed answers.
