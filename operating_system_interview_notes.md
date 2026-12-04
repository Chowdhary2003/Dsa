# Operating Systems — Interview Notes for Software Engineers

> **Purpose:** A compact, technically reliable reference for understanding, answering, and revising common operating-system interview questions.
>
> **How to study:** Read the **Interview answer** first. Then explain the **Key points** without looking. Use the **Quick revision** tables for spaced revision, and practise writing the code examples from memory.

## Contents

1. [OS fundamentals](#1-os-fundamentals)
   - [1.1 What is an operating system?](#11-what-is-an-operating-system)
   - [1.2 Kernel vs shell](#12-kernel-vs-shell)
   - [1.3 User mode vs kernel mode](#13-user-mode-vs-kernel-mode)
   - [1.4 System calls](#14-system-calls)
2. [Processes, threads, and scheduling](#2-processes-threads-and-scheduling)
   - [2.1 Program vs process](#21-program-vs-process)
   - [2.2 Process vs thread](#22-process-vs-thread)
   - [2.3 Process states](#23-process-states)
   - [2.4 Process Control Block (PCB)](#24-process-control-block-pcb)
   - [2.5 Context switch](#25-context-switch)
   - [2.6 CPU scheduling algorithms](#26-cpu-scheduling-algorithms)
   - [2.7 Preemptive vs non-preemptive scheduling](#27-preemptive-vs-non-preemptive-scheduling)
   - [2.8 What happens during `fork()`?](#28-what-happens-during-fork)
   - [2.9 `fork()` vs `exec()`](#29-fork-vs-exec)
3. [Memory management](#3-memory-management)
   - [3.1 Virtual memory](#31-virtual-memory)
   - [3.2 Memory Management Unit (MMU) and TLB](#32-memory-management-unit-mmu-and-tlb)
   - [3.3 Page fault](#33-page-fault)
   - [3.4 Paging vs segmentation](#34-paging-vs-segmentation)
   - [3.5 Thrashing](#35-thrashing)
   - [3.6 Belady's anomaly](#36-beladys-anomaly)
4. [Concurrency and deadlocks](#4-concurrency-and-deadlocks)
   - [4.1 Semaphore](#41-semaphore)
   - [4.2 Deadlock and the four necessary conditions](#42-deadlock-and-the-four-necessary-conditions)
   - [4.3 Deadlock prevention, avoidance, detection, and recovery](#43-deadlock-prevention-avoidance-detection-and-recovery)
   - [4.4 Banker's algorithm](#44-bankers-algorithm)
5. [Caching and cache design](#5-caching-and-cache-design)
   - [5.1 Cache memory: CPU cache vs OS page cache](#51-cache-memory-cpu-cache-vs-os-page-cache)
   - [5.2 LRU cache — C++ implementation](#52-lru-cache--c-implementation)
   - [5.3 LFU cache — C++ implementation](#53-lfu-cache--c-implementation)
6. [Rapid revision](#6-rapid-revision)
   - [6.1 High-value distinctions](#61-high-value-distinctions)
   - [6.2 Common interview traps](#62-common-interview-traps)
   - [6.3 One-minute self-test](#63-one-minute-self-test)

---

# 1. OS fundamentals

## 1.1 What is an operating system?

**Interview answer**

An **operating system (OS)** is system software that manages computer hardware and provides common services and abstractions to application programs. It allocates resources such as CPU time, memory, storage, and I/O devices while enforcing protection and isolation between programs.

**Key points**

- **Resource manager:** allocates CPU time, memory, storage, and devices.
- **Abstraction provider:** exposes processes, files, sockets, and virtual memory instead of requiring applications to manage hardware directly.
- **Protection and isolation:** controls which programs can access particular memory, files, and devices.
- **Coordination:** handles concurrency, interrupts, errors, and communication between programs.

**Mental model:** The OS is both a *resource manager* and an *abstraction layer* between applications and hardware.

**Example:** An application asks the OS to read a file using a system call. The OS checks access permissions, coordinates with the file system and storage driver, and returns the data.

## 1.2 Kernel vs shell

**Interview answer**

The **kernel** is the privileged core of the OS. It manages CPU scheduling, memory, devices, and other system resources. The **shell** is a user-facing command interpreter or interface that accepts user requests and starts programs or invokes OS services.

| Aspect | Kernel | Shell |
|---|---|---|
| Role | Core resource and protection manager | User interface / command interpreter |
| Runs with | Kernel privileges | Usually user-space privileges |
| Main job | Manage hardware and system resources | Interpret commands and launch programs |
| Examples | Linux kernel, Windows NT kernel | Bash, Zsh, PowerShell |

**Remember:** The kernel manages the system; the shell helps the user interact with it. A shell is not required for an OS to run, and a computer can have multiple shells.

## 1.3 User mode vs kernel mode

**Interview answer**

**User mode** is a restricted CPU execution mode for ordinary applications. **Kernel mode** is a privileged mode in which the OS can execute protected instructions and manage hardware and memory mappings. A system call, exception, or interrupt can transfer control from user mode to kernel mode through a controlled entry point.

| Aspect | User mode | Kernel mode |
|---|---|---|
| Privilege | Restricted | Privileged |
| Typical code | Applications and many libraries | Kernel and device-driver code |
| Hardware control | No direct execution of privileged operations | Can perform privileged operations |
| Fault impact | Usually contained to a process | Can affect the whole system |

**Example:** A text editor cannot directly command a disk controller. It requests a file write; the kernel validates the request and performs the protected operation.

**Important distinction:** A mode switch is a change in CPU privilege level. It does **not necessarily** mean a process context switch. A system call can enter the kernel and return to the same process.

## 1.4 System calls

**Interview answer**

A **system call** is the controlled interface through which a user-space program requests a service from the kernel, such as reading a file, creating a process, or allocating certain resources.

**Typical sequence**

1. The program calls an API or library wrapper, such as `read()`.
2. The wrapper places the system-call number and arguments in the required locations and executes a trap instruction.
3. The CPU transfers control to a predefined kernel entry point and changes privilege level.
4. The kernel validates the request and performs the operation, or returns an error.
5. The kernel returns a result and execution resumes in user mode.

**Why it matters:** A system call crosses a protection boundary and requires validation. It is therefore more expensive than an ordinary function call, which stays within the same execution context and privilege level.

**Do not confuse:** A library/API call is not automatically a system call. A library function may do its work entirely in user space or may invoke one or more system calls.

---

# 2. Processes, threads, and scheduling

## 2.1 Program vs process

**Interview answer**

A **program** is a passive set of instructions, usually stored as an executable file. A **process** is a running instance of a program, with its own execution state, virtual address space, resources, and operating-system identity.

| Aspect | Program | Process |
|---|---|---|
| Nature | Passive instructions | Active execution instance |
| State | No live CPU execution state | Has registers, program counter, stack, etc. |
| Identity | File / executable | Process ID (PID) |
| Multiplicity | One executable can exist on disk | Multiple processes can run the same program |

**Example:** A browser executable is a program. Each running browser instance or process is managed separately by the OS.

## 2.2 Process vs thread

**Interview answer**

A **process** is an isolated resource and protection container with its own virtual address space. A **thread** is an execution path within a process. Threads in the same process share resources such as code, heap, and open files, but each thread has its own stack, registers, and program counter.

| Aspect | Process | Thread |
|---|---|---|
| Address space | Normally separate from other processes | Shared with threads in the same process |
| Execution state | Has process-level resources and state | Has its own registers, PC, and stack |
| Communication | Commonly uses IPC | Can communicate through shared memory |
| Isolation | Stronger | Weaker; threads can corrupt shared process data |
| Creation / switching | Generally heavier | Generally lighter, though not free |

**Trade-off**

- Use processes when stronger fault and security isolation is important.
- Use threads when tasks need low-overhead concurrency and shared data.
- Shared memory makes thread communication convenient, but requires synchronization to avoid data races.

**Interview nuance:** Threads are sometimes called *lightweight processes*, but a thread is not simply a smaller process. The exact process/thread model depends on the OS.

## 2.3 Process states

**Interview answer**

The common process lifecycle has five states: **New**, **Ready**, **Running**, **Waiting/Blocked**, and **Terminated**. The OS moves a process between these states as it is admitted, scheduled, preempted, blocked for an event, awakened, or finished.

### Core states

| State | Meaning |
|---|---|
| New | Process is being created. |
| Ready | Can run, but is waiting for CPU time. |
| Running | Currently executing on a CPU core. |
| Waiting / Blocked | Cannot proceed until an event occurs, such as I/O completion or a synchronization event. |
| Terminated | Has finished or has been stopped; cleanup is performed. |

### Common transitions

```text
             dispatch
       Ready ---------> Running ---------> Terminated
         ^                 |                    exit
         |                 |
 preemption /              | waits for I/O or event
 time slice expires        v
         +------------- Waiting
                            |
                            | event / I/O completes
                            +--------------------> Ready
```

- **Admit:** New → Ready.
- **Dispatch:** Ready → Running.
- **Preemption / time slice expiry:** Running → Ready.
- **Wait:** Running → Waiting.
- **Wake-up:** Waiting → Ready.
- **Exit:** Running → Terminated.

### Special terms

- **Zombie (Unix-like systems):** a process that has terminated but still has a process-table entry containing its exit status because the parent has not yet collected it with `wait()` or an equivalent operation.
- **Orphan:** a child process whose parent has exited. It is typically adopted by a system process that can later collect its exit status.
- **Suspended:** a process that has been temporarily stopped; some systems distinguish ready-suspended and blocked-suspended states.

**Nuance:** Zombie and orphan describe process-lifecycle conditions, not universally defined core scheduler states. Exact state names vary by OS.

## 2.4 Process Control Block (PCB)

**Interview answer**

A **Process Control Block (PCB)** is a kernel-maintained data structure that stores the information the OS needs to manage a process, including its identity, state, scheduling information, memory-management references, resource information, and execution context.

**Typical information**

- **Identity:** PID, parent/relationship information, credentials.
- **State:** ready, running, blocked, terminated, and related status.
- **Scheduling:** priority, scheduling class, and accounting data.
- **Memory:** references to the address space, page tables, or memory maps.
- **Resources:** open-file references, I/O state, and other kernel-managed resources.
- **Execution context:** saved registers and instruction pointer, directly or through associated thread structures.

**PCB and context switching**

The OS saves the outgoing execution context and restores the selected task's saved context. The scheduler uses process- and thread-related metadata to choose what runs next.

**Nuance:** In systems that schedule threads independently, much of the CPU execution context and scheduling state lives in a **Thread Control Block (TCB)** or equivalent thread structure. The PCB and TCB are related; the exact division is OS-specific.

## 2.5 Context switch

**Interview answer**

A **context switch** occurs when the CPU stops running one process or thread and starts or resumes another. The OS saves the outgoing task's execution state and restores the incoming task's saved state.

**What may be saved/restored**

- CPU registers and instruction pointer / program counter.
- Stack pointer and other architecture-specific execution state.
- Scheduling and task-state information.
- Address-space information when switching between processes.

**Why it is overhead**

The switch itself does not perform useful application work. It consumes CPU time, and the incoming task may also experience cache, branch-predictor, or TLB disruption. An address-space switch can add further work.

**Important nuance:** A thread switch between threads in the same process may be cheaper because the address space can remain unchanged. A system call or user/kernel mode transition is not necessarily a context switch.

## 2.6 CPU scheduling algorithms

**Interview answer**

A **CPU scheduling algorithm** selects which ready process or thread should run next and, in preemptive systems, how long it may continue. Scheduling policies aim to balance CPU utilization, throughput, response time, waiting time, turnaround time, fairness, and priority.

### Common algorithms

| Algorithm | How it works | Strength | Weakness / concern |
|---|---|---|---|
| **FCFS** (First-Come, First-Served) | Runs in arrival order | Simple | Convoy effect; poor response for short jobs behind long jobs |
| **SJF** (Shortest Job First) | Chooses the job with the shortest CPU burst | Minimizes average waiting time when burst lengths are known | Burst length is difficult to know; long jobs may starve |
| **SRTF** (Shortest Remaining Time First) | Preemptive SJF; runs the job with the least remaining time | Good average waiting time under ideal assumptions | More preemption; long jobs may starve |
| **Round Robin (RR)** | Gives each ready task a fixed time quantum in rotation | Responsive and fair for time-sharing | Very small quantum causes high switching overhead; very large quantum approaches FCFS |
| **Priority** | Selects the highest-priority task | Supports importance/urgency | Low-priority starvation; aging can help |
| **Multilevel Queue** | Uses separate queues for task classes | Different policies per class | Tasks are usually fixed to a queue; lower queues can starve |
| **Multilevel Feedback Queue (MLFQ)** | Allows tasks to move between queues based on behavior | Adapts to interactive and CPU-bound workloads | More complex to tune |

### Useful scheduling metrics

- **Turnaround time:** completion time − arrival time.
- **Waiting time:** total time spent waiting in the ready queue.
- **Response time:** first time scheduled − arrival time.
- **Throughput:** number of completed jobs per unit time.
- **CPU utilization:** fraction of time the CPU is busy.

**Interview tip:** State the workload and optimization goal before claiming one algorithm is “best.” Scheduling is a trade-off, not a one-size-fits-all choice.

## 2.7 Preemptive vs non-preemptive scheduling

**Interview answer**

In **preemptive scheduling**, the OS can interrupt a running task and assign the CPU to another task. In **non-preemptive scheduling**, a task keeps the CPU until it terminates or voluntarily blocks/yields.

| Aspect | Preemptive | Non-preemptive |
|---|---|---|
| CPU control | OS can take the CPU away | Task keeps it until it blocks or finishes |
| Responsiveness | Usually better for interactive and urgent work | A long task can delay other tasks |
| Switching | Can cause more context switches | Usually fewer forced switches |
| Complexity | Requires safe handling of concurrent access and preemption | Simpler scheduling behavior |
| Examples | Round Robin, SRTF, preemptive priority | FCFS, non-preemptive SJF |

**Remember:** Preemption improves responsiveness, but can increase switching and synchronization complexity.

## 2.8 What happens during `fork()`?

**Interview answer**

On Unix-like systems, `fork()` creates a child process from the calling process. Parent and child continue from the instruction after `fork()`, but receive different return values. Modern systems commonly use **copy-on-write (COW)** so memory pages are initially shared and copied only when one process modifies them.

**What happens**

1. The kernel creates a child process with a new PID.
2. The child receives a logical copy of the parent's address space, commonly implemented using copy-on-write.
3. The child inherits the parent's open file descriptors. Corresponding descriptors typically refer to the same underlying open-file descriptions, so file offsets and some status are shared.
4. The parent and child both resume after the `fork()` call.
5. The return value distinguishes the execution paths:
   - Parent: child PID (positive value).
   - Child: `0`.
   - Failure: `-1` in the parent; no child is created.

**Minimal example**

```c
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        printf("Child process: PID=%d\n", getpid());
    } else {
        printf("Parent process: child PID=%d\n", pid);
    }

    return 0;
}
```

**Important:** The parent and child run independently; their output order is not guaranteed. `fork()` is a Unix/POSIX interface, not a universal API on every operating system.

## 2.9 `fork()` vs `exec()`

**Interview answer**

`fork()` creates a new child process. An `exec()`-family call replaces the calling process's program image with a new program. A common shell pattern is to `fork()` and then have the child call `exec()` to run a command.

| Aspect | `fork()` | `exec()` family |
|---|---|---|
| Purpose | Create a child process | Replace the current process image |
| Process count | Creates another process | Does not create a new process by itself |
| PID | Child has a new PID | PID normally remains the same |
| Program image | Child starts as a logical copy of caller | Caller is replaced by the new program |
| Return behavior | Returns in both parent and child | Returns only on failure; success starts the new image |

**Shell example:** The shell forks. The child calls `exec()` to run the requested command. The parent shell can wait for the child and then accept another command.

---

# 3. Memory management

## 3.1 Virtual memory

**Interview answer**

**Virtual memory** gives each process its own virtual address space and allows the OS and hardware to map virtual addresses to physical memory. It provides isolation, protection, and a convenient address-space abstraction; it can also let programs use more memory than can fit in RAM at once by keeping some pages in secondary storage.

**How it works**

1. A process generates a **virtual address**.
2. The CPU's Memory Management Unit (MMU) translates it using page tables, usually with help from a TLB.
3. If the page is resident, the address is translated to a physical frame in RAM.
4. If the mapping is valid but the page is not resident, a page fault lets the OS load or otherwise make the page available.
5. The OS updates the mapping and the instruction can be retried.

**Why virtual memory is useful**

- Processes get separate, protected address spaces.
- Programs do not need to know where their data physically resides.
- Pages can be loaded on demand rather than all at startup.
- Memory can be shared deliberately, for example through shared libraries or shared-memory regions.

**Important correction:** Virtual memory is **not simply RAM plus swap**. It is primarily an address-space and mapping abstraction. A page may be backed by a file, a swap area, shared memory, or zero-fill-on-demand; some virtual memory does not need a disk copy. Swap is one possible backing mechanism, not the definition of virtual memory.

## 3.2 Memory Management Unit (MMU) and TLB

**Interview answer**

The **Memory Management Unit (MMU)** is hardware that translates virtual addresses to physical addresses and enforces memory-access permissions. It consults page-table mappings, while a **Translation Lookaside Buffer (TLB)** caches recent address translations to make this process faster.

**Address translation, simplified**

1. The CPU generates a virtual address.
2. The MMU checks the TLB for a cached translation.
3. On a TLB hit, it uses the cached mapping and permissions.
4. On a TLB miss, the hardware (or OS, depending on the architecture) walks the page tables.
5. If the mapping is valid and permitted, translation proceeds. If not, the CPU raises an exception such as a page fault.

**Responsibilities**

- Virtual-to-physical address translation.
- Access-permission checks, such as read/write and user/supervisor permissions.
- Support for process isolation and virtual memory.

**Do not say:** The MMU itself swaps pages between RAM and disk. The MMU detects translation/protection conditions; the OS handles the resulting page fault and any required I/O.

## 3.3 Page fault

**Interview answer**

A **page fault** is an exception raised when a process accesses a virtual address that cannot be completed using the current page-table state. The access may be valid but require the page to be brought into memory, or it may be invalid or violate permissions.

**Typical handling path for a valid, non-resident page**

1. The CPU detects the missing or non-present mapping and raises a page-fault exception.
2. The kernel examines the faulting address and access type.
3. It checks whether the access is valid for the process.
4. If valid, the OS obtains a physical frame. It may read data from a file or swap, or create a zero-filled page; it may evict another page if needed.
5. The OS updates the page table and relevant TLB state.
6. The faulting instruction is retried, and execution continues if the access is now valid.

**If the access is invalid:** the OS reports an error to the process (for example, a segmentation fault on Unix-like systems) rather than loading a page.

**Useful distinction:** A page fault is not automatically an error. Demand paging and copy-on-write can cause legitimate page faults as part of normal operation.

## 3.4 Paging vs segmentation

**Interview answer**

**Paging** divides virtual memory into fixed-size pages and physical memory into same-size frames. **Segmentation** divides an address space into variable-size logical regions, such as code, data, and stack. Paging avoids external fragmentation but can cause internal fragmentation; segmentation can suffer external fragmentation.

| Aspect | Paging | Segmentation |
|---|---|---|
| Unit | Fixed-size pages / frames | Variable-size logical segments |
| Address form | Page number + offset | Segment number + offset |
| Mapping structure | Page table | Segment table |
| Fragmentation | Possible internal fragmentation | Possible external fragmentation |
| Main benefit | Simple allocation and non-contiguous physical placement | Matches logical program regions and supports segment-level protection/sharing |

**Remember:** Paging is based on fixed-size blocks; segmentation is based on variable-size logical units. Some architectures or OS designs combine ideas from both.

## 3.5 Thrashing

**Interview answer**

**Thrashing** occurs when the system spends so much time handling page faults and moving pages between RAM and backing storage that it performs very little useful application work.

**Symptoms**

- Very high page-fault and paging activity.
- Heavy storage I/O.
- Poor application response time and low useful CPU throughput.
- Processes repeatedly need pages that have recently been evicted.

**Common causes**

- Too many active processes competing for limited RAM.
- Working sets larger than the memory available to them.
- Poor memory-allocation or page-replacement behavior for the workload.

**Mitigations**

- Reduce the degree of multiprogramming or workload pressure.
- Add physical memory when appropriate.
- Improve locality or reduce memory demand.
- Use working-set or page-fault-frequency ideas to allocate memory more effectively.

**Remember:** Thrashing is not merely “high RAM usage.” It is excessive paging that prevents useful progress.

## 3.6 Belady's anomaly

**Interview answer**

**Belady's anomaly** is the counterintuitive situation in which increasing the number of available page frames causes **more** page faults for a particular page-reference string. It can occur with FIFO page replacement.

**Why it matters**

FIFO evicts the page that has been in memory the longest, regardless of how recently or frequently it has been used. Adding a frame can therefore change the replacement sequence in an unfavorable way.

**Key distinction:** Stack algorithms such as LRU and the optimal (OPT) replacement algorithm do not exhibit Belady's anomaly. Do not claim that every page-replacement algorithm behaves this way.

---

# 4. Concurrency and deadlocks

## 4.1 Semaphore

**Interview answer**

A **semaphore** is a synchronization primitive with an integer count and atomic operations that coordinate access to shared resources. A wait operation decrements the count when possible or blocks; a post/signal operation increments it and may wake a waiting task.

### Types

- **Binary semaphore:** count is commonly used as 0 or 1, often to signal availability or coordinate one-at-a-time access.
- **Counting semaphore:** count represents the number of available instances of a resource, allowing up to that many concurrent acquisitions.

### Conceptual operations

```text
wait(S):
    atomically wait until S > 0, then decrement S

post(S):
    atomically increment S and wake a waiter if one exists
```

### Example: limiting access to a resource pool

If a service has five identical connections, initialize a counting semaphore to `5`. Each worker calls `wait()` before acquiring a connection and `post()` after releasing it. At most five workers can hold connections simultaneously.

**Semaphore vs mutex**

| Semaphore | Mutex |
|---|---|
| Count-based coordination | Ownership-based mutual exclusion |
| Can represent multiple resource instances | Usually protects one critical section/resource at a time |
| A task may signal/post without being the task that waited, depending on API | Normally only the owning thread unlocks it |
| Useful for signaling and resource counting | Useful for protecting shared state |

**Important:** A binary semaphore can be used for mutual exclusion, but it is not identical to a mutex because ownership semantics differ. Always release a semaphore on every successful acquisition path, including error paths.

### C++ note

For modern C++, prefer the standard synchronization facilities appropriate to the problem, such as `std::mutex`, `std::condition_variable`, and (since C++20) `std::counting_semaphore` / `std::binary_semaphore`. The POSIX `sem_t` API is platform-specific and requires the appropriate POSIX headers and linking environment.

## 4.2 Deadlock and the four necessary conditions

**Interview answer**

A **deadlock** is a state in which a set of processes or threads are permanently blocked because each is waiting for a resource or event that another member of the set can provide only after it makes progress.

A deadlock can occur only when all four **Coffman conditions** hold simultaneously:

1. **Mutual exclusion:** at least one resource is non-shareable.
2. **Hold and wait:** a task holds one resource while waiting for another.
3. **No preemption:** resources cannot be forcibly taken away; they are released voluntarily.
4. **Circular wait:** there is a cycle of tasks, each waiting for a resource held by the next.

**Simple example:** Thread A holds lock 1 and waits for lock 2, while Thread B holds lock 2 and waits for lock 1. Neither can proceed.

**Key idea:** To prevent deadlock, design the system so that at least one of the four conditions cannot hold. The four conditions are necessary, not a guarantee that deadlock will occur in every case where they are present.

## 4.3 Deadlock prevention, avoidance, detection, and recovery

These terms are related but **not interchangeable**.

| Strategy | Core idea | Example / trade-off |
|---|---|---|
| **Prevention** | Structurally break at least one Coffman condition | Enforce a global lock order to eliminate circular wait |
| **Avoidance** | Grant a request only if the resulting state remains safe | Banker's algorithm; requires information about maximum resource needs |
| **Detection** | Allow allocations, then periodically check for deadlock | Wait-for graph or resource-allocation analysis |
| **Recovery** | Break a detected deadlock | Terminate a task, roll back, or preempt a safely preemptible resource |

### Practical techniques

- **Global resource ordering:** assign every lock/resource a rank and acquire them only in increasing order. This prevents circular wait when applied consistently.
- **Avoid hold-and-wait:** request all required resources together where practical, or release held resources before requesting more. This may reduce resource utilization.
- **Preemption:** reclaim resources only when the resource and task state can safely support it. Many resources, such as a mutex protecting an in-progress update, cannot be arbitrarily preempted.
- **Timeouts:** useful operational safeguards, but not a formal proof of deadlock prevention. A timeout may cause retries or failures even when no deadlock exists.
- **Termination / rollback:** recovery options when the system has detected a deadlock; these are not prevention techniques.

**Resource-allocation graph note:** With one instance of each resource type, a cycle in the resource-allocation graph indicates deadlock. With multiple instances per resource type, a cycle alone is generally not sufficient to prove deadlock.

## 4.4 Banker's algorithm

**Interview answer**

The **Banker's algorithm** is a deadlock-avoidance algorithm for systems with multiple instances of resource types. Before granting a request, it checks whether the resulting allocation leaves the system in a **safe state**—a state in which there is some order (a safe sequence) in which every process can obtain its remaining resources, finish, and release its resources.

### Data maintained

For `n` processes and `m` resource types, the classic algorithm maintains:

- **Available[m]:** currently available instances of each resource type.
- **Max[n][m]:** maximum demand declared by each process.
- **Allocation[n][m]:** resources currently allocated to each process.
- **Need[n][m]:** remaining declared need, calculated as `Max - Allocation`.

### Safety check, conceptually

1. Set `Work = Available` and mark all processes unfinished.
2. Find an unfinished process whose `Need` is less than or equal to `Work` for every resource type.
3. Pretend that process finishes and releases its allocation: add its `Allocation` to `Work` and mark it finished.
4. Repeat. If every process can finish, the state is safe; otherwise, it is unsafe.

A request is granted only if it is within the process's declared need, resources are available, and the resulting state passes the safety check.

**Important distinctions**

- **Safe** means at least one completion order exists; it does not mean every possible execution order is deadlock-free.
- **Unsafe** does not mean the system is already deadlocked. It means deadlock cannot be ruled out under the model.
- Banker's algorithm assumes resource requirements (maximum claims) are known in advance, which limits its use in many general-purpose systems.

---

# 5. Caching and cache design

## 5.1 Cache memory: CPU cache vs OS page cache

The phrase **cache memory** can refer to different layers. In an OS interview, clarify which one is being discussed.

### CPU cache

**Interview answer**

A **CPU cache** is a small, fast hardware-managed memory that stores recently or frequently used instructions and data close to the CPU cores, reducing average memory-access latency.

- **L1:** smallest and typically fastest; commonly private to a core.
- **L2:** larger and usually slower than L1; often private to a core.
- **L3 / last-level cache:** larger and often shared across cores, depending on the CPU.
- **Cache coherence:** hardware protocols coordinate cached copies so cores maintain a coherent view of shared memory.

**OS distinction:** CPU cache lookup and replacement are primarily hardware responsibilities. The OS influences performance indirectly through scheduling, memory placement, and workload behavior; it does not normally manage every L1/L2 cache line.

### OS page cache / file cache

An operating system may also use otherwise available RAM to cache file contents and filesystem data. This is commonly called the **page cache** or **filesystem cache**. It reduces repeated storage I/O. The OS manages this cache and may reclaim its pages when memory is needed elsewhere.

**Do not confuse:** The CPU cache, TLB, and OS page cache are different structures with different contents and management responsibilities.

## 5.2 LRU cache — C++ implementation

**Interview answer**

An **LRU (Least Recently Used) cache** evicts the item that has gone unused for the longest time. A standard average **O(1)** implementation combines:

- A doubly linked list storing keys and values, ordered from most recently used (front) to least recently used (back).
- An `unordered_map` mapping each key to its list iterator.

A hash-map lookup finds an item, and `std::list::splice` moves it to the front without invalidating its iterator.

### C++17 implementation

```cpp
#include <cassert>
#include <iostream>
#include <list>
#include <unordered_map>
#include <utility>

class LRUCache {
private:
    // Front = most recently used; back = least recently used.
    using Item = std::pair<int, int>; // {key, value}
    using Iterator = std::list<Item>::iterator;

    int capacity_;
    std::list<Item> items_;
    std::unordered_map<int, Iterator> index_;

    void makeMostRecent(Iterator it) {
        items_.splice(items_.begin(), items_, it);
    }

public:
    explicit LRUCache(int capacity) : capacity_(capacity) {}

    int get(int key) {
        auto mapIt = index_.find(key);
        if (mapIt == index_.end()) {
            return -1; // Assumes -1 represents a cache miss.
        }

        makeMostRecent(mapIt->second);
        return mapIt->second->second;
    }

    void put(int key, int value) {
        // Updating an existing key must not evict another item.
        auto mapIt = index_.find(key);
        if (mapIt != index_.end()) {
            mapIt->second->second = value;
            makeMostRecent(mapIt->second);
            return;
        }

        if (capacity_ <= 0) {
            return;
        }

        if (static_cast<int>(items_.size()) == capacity_) {
            const int leastRecentKey = items_.back().first;
            index_.erase(leastRecentKey);
            items_.pop_back();
        }

        items_.emplace_front(key, value);
        index_[key] = items_.begin();
    }
};

int main() {
    LRUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);
    assert(cache.get(1) == 10); // 1 becomes most recently used.

    cache.put(3, 30);           // Evicts key 2.
    assert(cache.get(2) == -1);
    assert(cache.get(3) == 30);

    cache.put(1, 11);           // Update existing key; no extra eviction.
    assert(cache.get(1) == 11);

    LRUCache zeroCapacity(0);
    zeroCapacity.put(1, 10);    // Safely does nothing.
    assert(zeroCapacity.get(1) == -1);

    std::cout << "LRU tests passed\n";
}
```

**Complexity**

- `get`: average **O(1)**.
- `put`: average **O(1)**.
- Space: **O(capacity)**.

**Common bugs to avoid**

- Evicting before checking whether `put()` is updating an existing key.
- Forgetting to handle zero or negative capacity.
- Updating the list but not the map iterator (or vice versa).
- Keeping duplicate list entries for the same key.

## 5.3 LFU cache — C++ implementation

**Interview answer**

An **LFU (Least Frequently Used) cache** evicts the key with the lowest access frequency. When multiple keys have the same frequency, a common tie-break rule is **LRU among those keys**.

An average **O(1)** design uses:

- A hash map from key to its value, frequency, and iterator in a frequency list.
- A hash map from frequency to a doubly linked list of keys.
- `minFrequency`, which tracks the smallest frequency currently present.

Within each frequency list, the front is most recently used and the back is least recently used.

### C++17 implementation

```cpp
#include <cassert>
#include <iostream>
#include <list>
#include <unordered_map>

class LFUCache {
private:
    struct Entry {
        int value;
        int frequency;
        std::list<int>::iterator position;
    };

    int capacity_;
    int minFrequency_ = 0;

    std::unordered_map<int, Entry> entries_;
    // For each frequency: front = most recently used, back = least recently used.
    std::unordered_map<int, std::list<int>> frequencyLists_;

    void increaseFrequency(int key) {
        auto entryIt = entries_.find(key);
        Entry& entry = entryIt->second;
        const int oldFrequency = entry.frequency;

        auto oldListIt = frequencyLists_.find(oldFrequency);
        oldListIt->second.erase(entry.position);

        if (oldListIt->second.empty()) {
            frequencyLists_.erase(oldListIt);
            if (minFrequency_ == oldFrequency) {
                ++minFrequency_;
            }
        }

        const int newFrequency = oldFrequency + 1;
        auto& newList = frequencyLists_[newFrequency];
        newList.push_front(key);

        entry.frequency = newFrequency;
        entry.position = newList.begin();
    }

public:
    explicit LFUCache(int capacity) : capacity_(capacity) {}

    int get(int key) {
        auto it = entries_.find(key);
        if (it == entries_.end()) {
            return -1; // Assumes -1 represents a cache miss.
        }

        const int value = it->second.value;
        increaseFrequency(key);
        return value;
    }

    void put(int key, int value) {
        if (capacity_ <= 0) {
            return;
        }

        // Updating an existing key also counts as use in this implementation.
        auto existing = entries_.find(key);
        if (existing != entries_.end()) {
            existing->second.value = value;
            increaseFrequency(key);
            return;
        }

        if (static_cast<int>(entries_.size()) == capacity_) {
            auto listIt = frequencyLists_.find(minFrequency_);
            const int victim = listIt->second.back(); // LRU within min frequency.
            listIt->second.pop_back();

            if (listIt->second.empty()) {
                frequencyLists_.erase(listIt);
            }
            entries_.erase(victim);
        }

        auto& frequencyOneList = frequencyLists_[1];
        frequencyOneList.push_front(key);
        entries_.emplace(
            key,
            Entry{value, 1, frequencyOneList.begin()}
        );
        minFrequency_ = 1;
    }
};

int main() {
    LFUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);
    assert(cache.get(1) == 10); // Frequencies: key 1 -> 2, key 2 -> 1.

    cache.put(3, 30);            // Evicts key 2 (lowest frequency).
    assert(cache.get(2) == -1);
    assert(cache.get(3) == 30);
    assert(cache.get(1) == 10);

    cache.put(4, 40);            // Evicts the least-frequent key; ties use LRU.
    assert(cache.get(4) == 40);

    std::cout << "LFU tests passed\n";
}
```

**Complexity**

- `get`: average **O(1)**.
- `put`: average **O(1)**.
- Space: **O(capacity)**.

**Implementation note:** The LFU example above uses `-1` as the miss value, so it assumes `-1` cannot be a legitimate cached value. A production API should return an optional/result type instead. Frequency counters can also grow over a long lifetime; practical systems may use frequency aging or decay so old popularity does not dominate forever.

---

# 6. Rapid revision

## 6.1 High-value distinctions

| Pair / concept | One-line distinction |
|---|---|
| Kernel vs shell | Kernel manages resources; shell provides a user interface / command interpreter. |
| User mode vs kernel mode | Restricted application execution vs privileged OS execution. |
| System call vs function call | A system call crosses into the kernel; an ordinary function call need not. |
| Program vs process | Static executable instructions vs a running instance. |
| Process vs thread | Isolated resource container vs execution path sharing a process's resources. |
| Ready vs waiting | Ready needs CPU; waiting needs an event/resource before it can run. |
| Mode switch vs context switch | Privilege-level change vs switching the scheduled execution context. |
| `fork()` vs `exec()` | Create a child process vs replace the caller's program image. |
| Virtual memory vs swap | Address-space/mapping abstraction vs one possible backing store for pages. |
| Page fault vs segmentation fault | Page fault is a hardware exception; it may be valid demand paging or an invalid access. Segmentation fault is a common OS-level report of an invalid/protected access. |
| Paging vs segmentation | Fixed-size pages vs variable-size logical segments. |
| Prevention vs avoidance | Break a deadlock condition vs grant requests only when the state remains safe. |
| Semaphore vs mutex | Count/signaling primitive vs ownership-based mutual exclusion. |
| CPU cache vs page cache | Hardware cache for CPU data/instructions vs OS-managed cache of file data. |
| LRU vs LFU | Evict least recently used vs least frequently used (often LRU tie-break). |

## 6.2 Common interview traps

1. **“Virtual memory is RAM plus disk.”** Incomplete. Virtual memory is a per-process address-space abstraction; disk backing is optional and page-specific.
2. **“Every page fault is an error.”** False. Demand paging and copy-on-write routinely cause legitimate page faults.
3. **“A system call always causes a context switch.”** False. It enters the kernel but may return to the same task without scheduling another task.
4. **“Threads have their own memory.”** Each thread has its own stack and execution state, but threads in one process share the process address space and many resources.
5. **“Timeouts prevent deadlocks.”** Not as a formal guarantee. They are a practical recovery/robustness technique and can cause false retries.
6. **“A cycle always proves deadlock.”** Only under the appropriate resource-instance assumptions; with multiple instances, a cycle may not be sufficient.
7. **“Banker's algorithm detects an existing deadlock.”** Its classic role is avoidance: it checks whether granting a request preserves a safe state.
8. **“The OS manages CPU L1/L2 cache lines.”** Mostly false. CPU caches and coherence are primarily hardware-managed; the OS page cache is a separate mechanism.
9. **“LFU means keep the most popular item forever.”** A basic LFU implementation can retain stale popularity; real systems may use aging or decay.
10. **“LRU/LFU code is O(1) because it uses a list.”** Only if the map, list, and iterators are coordinated so no linear search/removal is required.

## 6.3 One-minute self-test

Try answering each prompt aloud in 30–60 seconds. A good answer should define the concept, explain its mechanism, and give one trade-off or example.

- [ ] What two roles does an operating system perform?
- [ ] Why can an application not directly access hardware in user mode?
- [ ] What happens between calling `read()` and returning to user space?
- [ ] What resources do threads share, and what state is private to each thread?
- [ ] Draw the five core process states and label the transitions.
- [ ] What information is stored in a PCB, and what may belong in a TCB?
- [ ] Why does a context switch reduce useful CPU time?
- [ ] Compare FCFS, SJF/SRTF, Round Robin, and priority scheduling.
- [ ] Explain copy-on-write in `fork()` and why `exec()` is different.
- [ ] Explain virtual-address translation using the MMU, page tables, and TLB.
- [ ] When is a page fault valid, and when should the OS reject the access?
- [ ] State the four Coffman conditions and one way to break each.
- [ ] Explain safe state and the purpose of Banker's algorithm.
- [ ] Describe the data structures that make LRU and LFU average O(1).

---

## Suggested revision cadence

- **First pass:** Read all interview answers and make sure you can explain every term.
- **Same day:** Hide the notes and answer the self-test prompts aloud.
- **Next day:** Revise the comparison tables and redraw the process-state and page-fault flows.
- **After 3–7 days:** Reimplement LRU and LFU from memory, then test updates, misses, eviction, and zero capacity.
- **Before the interview:** Review [High-value distinctions](#61-high-value-distinctions) and [Common interview traps](#62-common-interview-traps).

