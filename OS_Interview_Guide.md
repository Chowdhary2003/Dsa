---
title: Operating Systems Interview Guide
subtitle: A structured learning, interview-answer, and revision reference
version: 2.0
audience: Software engineers and developers
scope: Operating systems, systems programming, and adjacent interview topics
tags:
  - computer-science
  - operating-systems
  - systems-design
  - interview-preparation
  - spaced-repetition
---

# Operating Systems Interview Guide

> **Purpose:** One dependable reference for understanding OS concepts, answering interview questions clearly, and revising efficiently. Related but non-OS topics are kept in appendices.

## How to use this guide

Use the same four-step loop for each topic:

1. **Understand:** Read the short answer, then the mechanism or example.
2. **Retrieve:** Hide the notes and explain the idea aloud in 30–60 seconds.
3. **Compare:** Recreate the relevant comparison table from memory.
4. **Apply:** Draw the flow, reason through a scenario, or implement the data structure.

### A strong interview answer

Use this structure for most conceptual questions:

1. **Definition:** What is it?
2. **Mechanism:** How does it work?
3. **Trade-off:** What does it improve, and what does it cost?
4. **Example:** Where would a developer encounter it?

Start with the **Interview answer** under each question. Read the remaining notes only when you need more depth or a follow-up detail.

### Contents

- [1. OS fundamentals](#1-os-fundamentals)
- [2. Processes, threads, and concurrency](#2-processes-threads-and-concurrency)
- [3. Synchronization and IPC](#3-synchronization-and-ipc)
- [4. CPU scheduling](#4-cpu-scheduling)
- [5. Memory management](#5-memory-management)
- [6. Deadlocks](#6-deadlocks)
- [7. Filesystems and storage](#7-filesystems-and-storage)
- [8. Multiprocessor systems and clustering](#8-multiprocessor-systems-and-clustering)
- [9. Real-time operating systems](#9-real-time-operating-systems)
- [10. Caching and cache-design problems](#10-caching-and-cache-design-problems)
- [Appendix A. Networking: TCP vs UDP](#appendix-a-networking-tcp-vs-udp)
- [Appendix B. Java collections: HashMap vs TreeMap](#appendix-b-java-collections-hashmap-vs-treemap)
- [Appendix C. Sorting algorithms](#appendix-c-sorting-algorithms)
- [11. Rapid-revision sheet](#11-rapid-revision-sheet)
- [12. Common interview traps](#12-common-interview-traps)
- [13. Active-recall checklist and revision plan](#13-active-recall-checklist-and-revision-plan)

---

# 1. OS fundamentals

## 1.1 What is an operating system?

**Interview answer:** An **operating system (OS)** is system software that manages computer hardware and provides common services and abstractions to applications. It acts as the controlled interface between programs/users and the hardware.

**Main goals**

- **Resource management:** Allocate CPU time, memory, storage, and I/O devices.
- **Abstraction:** Provide processes, files, sockets, and virtual memory instead of exposing raw hardware details.
- **Protection and security:** Isolate processes and control access to resources.
- **Efficiency and responsiveness:** Share hardware effectively and keep applications responsive.
- **Error handling:** Detect and respond to hardware faults and invalid operations.
- **User interaction:** Support shells, command-line tools, graphical interfaces, and services.

**Recall:** The OS manages resources, abstracts hardware, and provides a protected execution environment.

## 1.2 What are the main functions of an OS?

| Function | Responsibility |
|---|---|
| Process management | Create, schedule, synchronize, and terminate processes and threads. |
| Memory management | Allocate/reclaim memory; manage virtual address spaces and protection. |
| File-system management | Organize files/directories and manage metadata, permissions, and storage. |
| I/O and device management | Coordinate devices through drivers, buffering, caching, and interrupts. |
| CPU scheduling | Choose which runnable thread receives CPU time. |
| Security and protection | Authenticate users and enforce access controls and isolation. |
| Networking and communication | Provide networking and IPC facilities. |
| Error handling/accounting | Detect failures and monitor resource use. |

## 1.3 What are the types of operating systems?

These categories describe different design goals; they are not mutually exclusive.

| Type | Meaning | Typical use |
|---|---|---|
| Batch OS | Runs collected jobs with little or no interactive input. | Offline payroll or batch processing. |
| Multiprogramming OS | Keeps multiple jobs in memory and runs another when one waits, often for I/O. | General-purpose systems. |
| Time-sharing OS | Shares CPU time among interactive tasks, commonly using time slices. | Multi-user systems. |
| Multiprocessing OS | Supports execution on multiple CPUs/cores. | Modern desktop/server OSs. |
| Distributed OS | Coordinates networked computers and may present them as one system. | Distributed-computing environments. |
| Network OS | Provides network services such as file, print, and user management. | Network servers. |
| Real-time OS (RTOS) | Provides predictable responses within timing constraints. | Industrial and embedded control. |
| Embedded/mobile OS | Targets dedicated or mobile devices. | Embedded Linux, Android, iOS. |

**Nuance:** Windows, Linux, and macOS support several of these capabilities. Classifying each under only one category is an oversimplification.

## 1.4 Multiprogramming vs multitasking vs multiprocessing vs multithreading

| Concept | Main idea | Main goal | Parallel execution? |
|---|---|---|---|
| Multiprogramming | Keep several programs ready; switch when one blocks. | CPU utilization | Not on a single core; work is interleaved. |
| Multitasking / time-sharing | Switch CPU time among tasks, often using time slices. | Responsiveness and sharing | True simultaneous execution needs multiple cores. |
| Multiprocessing | Use two or more CPUs/cores. | Parallel execution and throughput | Yes, when multiple execution units are available. |
| Multithreading | Run multiple threads within one process. | Structure work, overlap I/O, or use cores | Possible on multiple cores; otherwise interleaved. |

**Related distinction:** **Concurrency** means tasks make progress over overlapping periods. **Parallelism** means tasks execute at the same instant on different execution units. A single core can support concurrency through interleaving.

## 1.5 What is a multiprocessor system? What are its benefits?

A **multiprocessor system** has two or more processing units that can execute work concurrently and may share memory and other resources.

Benefits include higher throughput, improved responsiveness, better resource utilization, and potentially improved reliability depending on the architecture and failure model. Multiple CPUs do not guarantee linear speedup: serial work, synchronization, memory bandwidth, and contention limit scaling.

## 1.6 What are the kernel, OS, and shell?

- **Kernel:** The privileged core of the OS. It manages scheduling, memory, devices, interrupts, and system-call handling.
- **Operating system:** The complete system-software environment, including the kernel and supporting libraries, services/daemons, utilities, shells, and often a GUI.
- **Shell:** A user-facing command interpreter/interface that accepts commands, launches programs, and invokes OS services. It usually runs in user space.

| Aspect | Kernel | Shell |
|---|---|---|
| Role | Resource and protection manager | User interface / command interpreter |
| Privilege | Kernel privileges | Usually user-space privileges |
| Main job | Manage hardware and system resources | Interpret commands and start programs |
| Examples | Linux kernel, Windows NT kernel | Bash, Zsh, PowerShell |

**Remember:** The kernel manages the system; the shell helps a user interact with it. A running OS does not require a shell, and multiple shells can be installed.

## 1.7 What are common kernel architectures?

| Architecture | Design | Advantages | Trade-offs / examples |
|---|---|---|---|
| Monolithic | Most core OS services run in kernel space. | Efficient in-kernel communication. | Large privileged code base can weaken fault isolation. Linux is a modular monolithic kernel. |
| Microkernel | Keeps only essential mechanisms in the kernel; many services run as user-space servers. | Modularity and stronger service isolation. | IPC and context transitions can add overhead. QNX and MINIX 3 are examples. |
| Hybrid | Combines microkernel-inspired ideas with substantial services in kernel space. | Attempts to balance performance and modularity. | Broad, implementation-dependent label. XNU is commonly described as hybrid. |
| Exokernel | Securely multiplexes hardware resources and leaves abstractions to libraries/applications. | Flexibility and application-specific abstractions. | More responsibility for higher layers; largely research-oriented. |

**Important distinction:** **Modular** describes support for loadable components, such as drivers or filesystems. It is not the same as microkernel architecture; modules may still run with kernel privileges.

## 1.8 User mode vs kernel mode

Modern processors provide privilege levels. Two commonly discussed modes are:

- **User mode:** Applications run with restricted privileges. They cannot freely access kernel memory, devices, or privileged instructions.
- **Kernel mode:** The kernel runs with elevated privileges and can manage protected system resources.

A user program requests privileged services through a system call. The processor and OS enforce the transition and validate the request.

## 1.9 What is a system call?

A **system call** is the controlled interface through which a user-mode program requests a kernel service, such as reading a file, creating a process, or using a socket.

System calls are necessary because applications must not directly control privileged resources. The kernel validates the request, performs the operation, and returns a result or error.

## 1.10 System call vs library call

| System call | Library call |
|---|---|
| Requests a kernel service and enters the kernel. | Calls a function provided by a library. |
| Uses a controlled user-to-kernel transition. | Usually executes in user space. |
| Example: OS-level `read()`. | Example: C library `printf()`. |
| Accesses kernel-managed functionality. | May do user-space work, call other library functions, or invoke system calls. |

A library function is not necessarily a system call. For example, `printf()` formats output in user space before data is written through an OS interface.

## 1.11 Interrupt vs trap vs exception

These terms transfer control to a handler. Exact terminology varies by processor architecture.

| Event | Typical cause | Timing |
|---|---|---|
| Interrupt | External hardware event, such as timer or I/O completion. | Usually asynchronous relative to the current instruction stream. |
| Trap | Intentional synchronous transfer, often for a system call or breakpoint. | Synchronous. |
| Exception | Condition raised while executing an instruction, such as divide-by-zero or page fault. | Synchronous. |

**Interview tip:** Explain the cause and timing, then mention that architecture-specific terminology can differ. Some architectures classify software traps differently.

## 1.12 What is a bootstrap program?

A **bootstrap program** is the initial code that runs when a computer starts. Firmware (BIOS/UEFI) performs early hardware initialization and selects a boot device. A bootloader locates and loads the OS kernel; the kernel initializes its subsystems and starts the first user-space process or service manager. The exact sequence depends on the hardware, firmware, bootloader, and OS.

## 1.13 What is a GUI?

A **Graphical User Interface (GUI)** lets users interact through visual elements such as windows, icons, menus, and buttons. A **Command-Line Interface (CLI)** accepts text commands. Examples of GUIs include Windows/macOS desktops and Android/iOS interfaces.

## 1.14 What is latency, and why does it matter?

**Latency** is the time between a request/event and its response. OS discussions may refer to interrupt latency, scheduling latency, I/O latency, or application response time.

Low latency matters for interactive and real-time systems. **Throughput** and **latency** are different: a system may process many requests per second while an individual request still has a high response time.

## 1.15 What is reentrancy?

A **reentrant function** can be safely entered again before an earlier invocation has completed. It generally avoids unsafe shared mutable state, uses invocation-local state or properly synchronized shared state, and does not modify its own executable code.

Reentrancy is related to, but not identical to, thread safety: a function can be thread-safe without being reentrant.

## 1.16 What is spooling?

**Spooling** (Simultaneous Peripheral Operations On-Line) queues data for a device that processes work more slowly or independently than the CPU. Print spooling is a common example: applications submit jobs to a queue while the printer processes them. The queue is often stored on disk, allowing the application to continue without waiting for the device to finish.

## 1.17 What are overlays?

**Overlays** are a historical memory-management/program-design technique in which a program is divided into parts and only the currently needed parts are loaded. Different parts reuse the same memory region. Overlays helped run programs larger than available physical memory but required careful program design; virtual memory largely superseded them in general-purpose systems.

---

# 2. Processes, threads, and concurrency

## 2.1 What is a process?

**Interview answer:** A **process** is a program in execution, together with its execution state and OS-managed resources. A process normally has its own virtual address space and one or more threads.

A process typically has:

- One or more threads.
- A virtual address space.
- Open files/handles and other OS-managed resources.
- Security credentials and resource limits.
- Scheduling and accounting information.

The OS stores process-management information in a **Process Control Block (PCB)** or equivalent structure. It commonly includes the process ID, state, saved CPU context, scheduling information, memory-management information, and resource references.

In systems that schedule threads independently, execution/scheduling state is also stored in a **Thread Control Block (TCB)** or equivalent per-thread structure. The exact split is OS-specific.

## 2.2 What are the memory sections of a process?

| Section | Typical contents |
|---|---|
| Text / code | Executable instructions; commonly mapped read-only. |
| Data | Initialized global and static variables. |
| BSS | Zero-initialized or uninitialized global and static variables. |
| Heap | Dynamically allocated memory. |
| Stack | Function call frames, local variables, and return information for each thread. |

This is a simplified view. Real address spaces also contain shared libraries, memory-mapped files, thread stacks, runtime regions, and kernel mappings where applicable.

## 2.3 What are the states in a process life cycle?

The common five-state model is:

1. **New:** Being created.
2. **Ready:** Able to run, waiting for CPU time.
3. **Running:** Currently executing on a CPU.
4. **Waiting / blocked:** Waiting for an event, such as I/O completion or a lock.
5. **Terminated:** Finished or stopped.

```text
                   dispatch
       Ready ----------------------> Running ---------> Terminated
         ^                              |                    exit
         |                              |
   preemption /                         | waits for I/O/event
   time-slice expiry                    v
         +------------------------- Waiting / Blocked
                                         |
                                         | event completes
                                         +-------------> Ready
```

Typical transitions: new → ready (admitted), ready → running (dispatched), running → ready (preempted), running → waiting (blocks), waiting → ready (event completes), and running → terminated (exit).

Some models add suspended states. A blocked process is waiting for an event, not merely waiting for CPU time.

## 2.4 What is a thread?

A **thread** is an execution path within a process and, in common kernel-thread models, the unit scheduled by the OS.

Each thread has its own:

- Thread ID and execution state.
- Program counter and CPU registers.
- Stack.
- Thread-local storage, where supported.

Threads in one process commonly share its virtual address space (code, heap, and global data) and process-level resources such as open-file handles. Some state, including signal masks and thread-local data, is per-thread on many systems.

## 2.5 Process vs thread

| Process | Thread |
|---|---|
| Has its own virtual address space. | Shares the process address space. |
| Provides a stronger isolation boundary. | A faulty thread can corrupt shared process memory. |
| Creation/switching often involves more resource-management overhead. | Creation/switching within a process is often cheaper. |
| Uses IPC to communicate with other processes. | Can communicate through shared memory, with synchronization. |
| Contains at least one thread. | Exists within a process. |

Do not claim every thread switch is always cheaper than every process switch. Actual cost depends on hardware, OS design, caches, address-space changes, and scheduler behavior.

## 2.6 What is multithreading? What are its benefits?

**Multithreading** uses multiple threads within one process. It can separate independent activities, keep an interface responsive, overlap I/O with computation, and use multiple CPU cores.

Benefits: responsiveness, shared access to process resources, often lower communication/creation overhead than separate processes, and parallelism on multicore systems.

Challenges: race conditions, deadlocks, contention, synchronization overhead, and nondeterministic execution order.

## 2.7 Concurrency vs parallelism

**Interview answer:** **Concurrency** means multiple tasks make progress during overlapping periods. **Parallelism** means multiple tasks execute at the same instant on separate execution units.

| | Concurrency | Parallelism |
|---|---|---|
| Meaning | Overlapping progress | Simultaneous execution |
| Hardware | Possible on one core | Requires multiple execution units |
| Main benefit | Responsiveness and coordination | Higher throughput or shorter completion time |
| Example | One core interleaves several requests | Several cores process image tiles at once |

Concurrent code may run in parallel on multicore hardware, but it must also remain correct when operations are merely interleaved. Parallelism adds coordination, communication, and load-balancing costs.

## 2.8 What is a context switch?

A **context switch** occurs when the CPU stops executing one thread and starts or resumes another. The OS saves the outgoing thread's execution state (such as registers and program counter) and restores the incoming thread's state.

Context switching enables multitasking but has overhead: the CPU performs management work instead of application work, and caches or the TLB may become less effective after a switch.

### Process switch vs thread switch

- Switching between threads in the same process usually does not require changing the address space.
- Switching between processes often requires changing address-space context and may involve page-table-related work.
- The cost is not fixed; it depends on the architecture and OS.

## 2.9 Zombie vs orphan process

**Interview answer:** A **zombie** has terminated but still has a process-table entry because its parent has not collected its exit status. An **orphan** is still running after its parent has exited; on Unix-like systems it is typically re-parented to a designated system process or subreaper.

| | Zombie | Orphan |
|---|---|---|
| Has it terminated? | Yes | No |
| Why does the state exist? | Exit status has not been collected. | Original parent exited first. |
| What remains/continues? | Small kernel process record, usually including PID and exit status. | Normal execution and resources continue. |
| What happens next? | Parent/reaper calls `wait()` or equivalent. | Adopted by a reaper that can collect its status when it exits. |

A zombie executes no instructions and consumes no CPU. Most resources have been released, but the process-table entry/PID remains until it is reaped. A large number can exhaust process-table/PID capacity.

**Recall:** Zombie = dead, not reaped. Orphan = alive, parent gone.

## 2.10 What is cascading termination?

**Cascading termination** is a policy in which terminating a parent also terminates its child processes. This is OS- and policy-dependent, not universal. On Unix-like systems, child processes can generally continue after the parent exits and become orphans.

## 2.11 What happens when a process crashes?

The OS typically detects the fault/termination, stops the affected process or thread, reclaims process-owned resources (subject to shared-resource rules), records an exit status, and makes it available to the parent or supervisor. Depending on configuration, it may also write a core dump or crash log.

The OS can reclaim resources, but it cannot guarantee that external work is rolled back. A file update or remote request may have been partially completed.

## 2.12 What happens during `fork()`?

On Unix-like systems, `fork()` creates a child process from the calling process. Parent and child resume after the call but receive different return values. Modern systems commonly use **copy-on-write (COW)** so that memory pages are initially shared and copied only when modified.

1. The kernel creates a child with a new PID.
2. The child receives a logical copy of the parent's address space, commonly implemented with COW.
3. The child inherits open file descriptors. Corresponding descriptors typically refer to the same underlying open-file descriptions, so file offsets and some status are shared.
4. Parent and child both resume after `fork()`.
5. Return values: parent receives the child PID; child receives `0`; failure returns `-1` in the parent and creates no child.

**Minimal C example**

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

The parent and child run independently; output order is not guaranteed. `fork()` is a Unix/POSIX interface, not a universal API on every OS.

## 2.13 `fork()` vs `exec()`

`fork()` creates a child process. An `exec()`-family call replaces the calling process's program image with a new program. A common shell pattern is to `fork()`, then call `exec()` in the child.

| Aspect | `fork()` | `exec()` family |
|---|---|---|
| Purpose | Create a child process. | Replace the current process image. |
| Process count | Creates another process. | Does not create a process by itself. |
| PID | Child has a new PID. | PID normally remains the same. |
| Program image | Child begins as a logical copy of caller. | Caller is replaced by the new program. |
| Return | Returns in parent and child. | Returns only on failure; success starts the new image. |

**Shell flow:** The shell forks; the child calls `exec()`; the parent shell can wait for the child and then accept another command.

---

# 3. Synchronization and IPC

## 3.1 What is process synchronization?

**Process synchronization** coordinates concurrent processes/threads that access shared data or resources. The goal is to prevent race conditions and preserve correct state.

Key terms:

- **Race condition:** The result depends on the timing or interleaving of concurrent operations.
- **Critical section:** Code that accesses shared mutable state and needs controlled access.
- **Mutual exclusion:** At most one participant enters a protected critical section at a time.
- **Progress and bounded waiting:** Desirable properties that prevent unnecessary delay and indefinite postponement.

Processes may be independent or cooperating. Synchronization is especially important for cooperating processes and threads.

## 3.2 What is a race condition? What is a critical section?

**Interview answer:** A **race condition** occurs when the result depends on the timing/interleaving of concurrent operations. A **critical section** is code that accesses shared mutable state and must be protected against unsafe concurrent access.

Example: two threads increment a shared counter. An increment may involve reading, adding one, and writing. If both read the same old value before either writes, one increment can be lost.

Protect critical sections using a mutex, semaphore, atomic operation, or correctly designed lock-free algorithm. Keep the protected region only as large as necessary; oversized critical sections reduce concurrency and increase contention.

**Common trap:** A one-line source expression is not necessarily an atomic operation. Atomicity depends on language, runtime, and hardware guarantees.

## 3.3 What is a mutex?

A **mutex** is primarily an ownership-based lock used to protect a critical section. The thread that acquires it is expected to release it. Mutexes are typically locked/unlocked and may support features such as priority inheritance.

Use a mutex to protect shared mutable state, such as a shared map or counter.

## 3.4 What is a semaphore?

A **semaphore** is a synchronization primitive with an integer-like count, accessed through atomic operations. It is used to signal events or limit concurrent access to a finite number of resources.

- **`wait()`** (P/down): atomically decrements the count when allowed; otherwise blocks/waits.
- **`signal()`** (V/up): atomically increments the count and may wake a waiter.
- **Binary semaphore:** commonly limited to 0 or 1; often used for signaling or coordination.
- **Counting semaphore:** tracks multiple available permits/resources.

The initial count and blocking semantics depend on the implementation.

## 3.5 Mutex vs semaphore

| Mutex | Semaphore |
|---|---|
| Primarily protects a critical section. | Controls resource counts or signals events. |
| Commonly has ownership. | Typically has no ownership requirement. |
| Usually locked/unlocked. | Has a count; may be binary or counting. |
| Owning thread is expected to unlock it. | A different task may signal after another task waits. |
| Best for shared mutable data. | Useful for resource pools and producer-consumer coordination. |

A binary semaphore and a mutex are not interchangeable in every design. Ownership and priority-inheritance semantics may matter, especially in real-time systems.

**Example:** A mutex protects a shared map. A counting semaphore initialized to five can limit a resource pool to five concurrent users.

## 3.6 What is a monitor?

A **monitor** is a high-level synchronization construct that encapsulates shared state and operations on that state. It commonly provides:

- **Mutual exclusion:** Only one thread executes monitor code at a time.
- **Condition variables:** Threads can wait for a condition and be notified when it may have changed.

A waiting thread should normally re-check its condition after waking; notification does not guarantee the condition is still true.

## 3.7 Explain the producer-consumer problem

Producers add items to a shared buffer; consumers remove them. Producers must wait when the buffer is full, consumers must wait when it is empty, and access must be synchronized.

A bounded-buffer solution commonly uses a mutex plus two counting semaphores: one for available slots and one for available items.

## 3.8 What is priority inversion?

**Priority inversion** occurs when a high-priority thread waits for a resource held by a lower-priority thread, while medium-priority work prevents the lower-priority thread from running and releasing it.

Mitigations:

- **Priority inheritance:** Temporarily raises the lock-holder's priority to the priority of the blocked higher-priority thread.
- **Priority ceiling:** Uses a resource ceiling priority to control which tasks may enter its critical section.

This is especially important in real-time systems.

## 3.9 What is IPC? What are the main mechanisms?

**Inter-Process Communication (IPC)** allows processes to exchange data and coordinate actions.

| Mechanism | How it works | Typical use / trade-off |
|---|---|---|
| Pipe | Byte stream between processes. | Simple data flow; anonymous pipes are commonly used by related processes. |
| Named pipe (FIFO) | Pipe exposed through a filesystem name. | Local communication between processes that need not be related. |
| Message queue | OS-managed discrete messages, sometimes with priorities. | Structured asynchronous communication; preserves message boundaries. |
| Shared memory | Multiple processes map the same memory region. | High-throughput local exchange; requires explicit synchronization. |
| Semaphore | Coordinates access or signals events. | Resource counting and process/thread coordination. |
| Signal | Asynchronous event notification. | Lightweight notification; carries limited data. |
| Socket | Communication endpoint, local or networked. | Client-server and local IPC. |

Message passing offers structured interfaces but can involve system-call and copying overhead. Shared memory can be efficient for large local transfers, but processes must coordinate using mutexes, semaphores, or atomics.

Choose based on locality, message boundaries, data volume, latency, process relationship, and synchronization requirements.

## 3.10 What is a pipe?

A **pipe** transfers a byte stream from one process to another. In a shell pipeline, one command's output becomes the next command's input. An anonymous pipe is commonly used between related processes and is often unidirectional. A named pipe (FIFO) has a filesystem name and can be used by unrelated processes with suitable permissions.

## 3.11 What is a socket?

A **socket** is a communication endpoint. Network sockets are commonly identified by an address, port, and transport protocol. Local sockets, such as Unix domain sockets, support communication without IP addresses or TCP/UDP ports.

Common types:

- **Stream sockets:** Usually TCP; reliable, ordered byte stream.
- **Datagram sockets:** Usually UDP; preserve message boundaries but do not guarantee delivery or ordering.
- **Sequenced-packet sockets:** Preserve message boundaries and ordering, with protocol-dependent semantics.
- **Raw sockets:** Provide lower-level protocol access and are commonly restricted to privileged users.

---

# 4. CPU scheduling

## 4.1 What is CPU scheduling?

**CPU scheduling** is the OS activity of choosing a runnable thread/process to execute on a CPU. The short-term scheduler makes these decisions frequently.

Common objectives: high CPU utilization and throughput; low waiting, turnaround, and response time; fairness and avoidance of starvation; and meeting real-time deadlines. These goals can conflict.

## 4.2 Important scheduling metrics

| Metric | Meaning |
|---|---|
| CPU utilization | Percentage of time the CPU performs useful work. |
| Throughput | Jobs completed per unit time. |
| Turnaround time | Completion time − arrival time. |
| Waiting time | Total time spent waiting in the ready queue. |
| Response time | First time scheduled/first response − arrival time. |
| Deadline miss | A real-time task completes after its required deadline. |

**Do not confuse:** Response time measures time until first service/response; turnaround time measures time until completion.

## 4.3 Preemptive vs non-preemptive scheduling

- **Preemptive:** The OS can interrupt a running task and give the CPU to another, for example when a time slice expires or a higher-priority task becomes ready.
- **Non-preemptive:** Once scheduled, a task continues until it exits, blocks, or voluntarily yields.

Preemption improves responsiveness but adds context-switching and synchronization complexity.

## 4.4 What are the types of OS schedulers?

- **Long-term scheduler:** Controls which jobs are admitted; affects degree of multiprogramming.
- **Short-term scheduler (CPU scheduler):** Selects the next ready thread/process to run.
- **Medium-term scheduler:** May suspend and later resume processes, often to manage memory pressure or system load.

Not every modern OS exposes these as separate components in the same textbook form.

## 4.5 Common CPU scheduling algorithms

### First Come, First Served (FCFS)

- Runs tasks in arrival order; normally non-preemptive.
- Simple FIFO implementation.
- Can cause the **convoy effect**: short tasks wait behind a long CPU-bound task.
- Does not inherently cause starvation in a normal finite queue, but response time can be poor.

### Shortest Job First (SJF)

- Selects the ready process with the shortest predicted next CPU burst; usually described as non-preemptive.
- Minimizes average waiting time under ideal assumptions when burst lengths are known.
- Future burst lengths are generally estimated, not known exactly.
- Long jobs may starve if short jobs keep arriving.

### Shortest Remaining Time First (SRTF)

- Preemptive form of SJF.
- Runs the task with the least remaining predicted CPU time.
- Can improve average waiting time but may frequently preempt and starve long jobs.

### Priority scheduling

- Chooses the ready task with the highest priority; can be preemptive or non-preemptive.
- Low-priority tasks may starve.
- **Aging** gradually increases the priority of tasks that have waited a long time.

### Round Robin (RR)

- Preemptive time-sharing algorithm.
- Each ready task receives a fixed **time quantum**.
- When the quantum expires, a still-runnable task moves to the back of the ready queue.

Quantum trade-off:

- Too small → excessive context-switch overhead.
- Too large → approaches FCFS and can worsen interactive response.
- There is no universally optimal quantum.

### Multi-Level Feedback Queue (MLFQ)

- Maintains multiple ready queues with different priorities and often different time quanta.
- Moves tasks between queues based on observed behavior and CPU use.
- Often favors short/interactive tasks while allowing CPU-bound work to progress at lower priorities.
- Needs promotion, demotion, and aging rules to avoid starvation.

## 4.6 What are starvation and aging?

- **Starvation:** A task waits indefinitely or excessively because other tasks continually receive the resource first.
- **Aging:** Gradually increases the priority of waiting tasks so they eventually receive service.

Starvation can occur in priority scheduling and SJF/SRTF under sustained arrivals of preferred work.

---

# 5. Memory management

## 5.1 What is virtual memory?

**Interview answer:** **Virtual memory** gives each process a virtual address space that hardware and the OS translate into physical memory addresses. It provides isolation, protection, and a convenient address-space abstraction.

Benefits:

- Processes are isolated from one another.
- Programs do not need to know where data resides in physical RAM.
- Only required pages need to be resident at a given time.
- The OS can map files and shared memory into address spaces.

Some virtual pages are backed by files or swap/pagefile storage, but virtual memory is not simply “RAM plus disk.” Disk is much slower than RAM; heavy paging can severely degrade performance.

## 5.2 Main memory vs secondary storage

| Main memory (typically RAM) | Secondary storage |
|---|---|
| Holds instructions/data currently needed by running programs. | Stores persistent data, including files and binaries. |
| CPU accesses it through the memory hierarchy. | Data is generally read into memory or memory-mapped before CPU use. |
| Faster and more expensive per byte. | Slower and less expensive per byte. |
| DRAM is volatile. | SSDs and hard disks are non-volatile. |
| Usually smaller. | Usually larger. |

In everyday OS discussions, “main memory” usually means RAM. “Primary memory” can be used more broadly to include RAM and ROM.

## 5.3 What is paging?

**Paging** divides a virtual address space into fixed-size **pages** and physical memory into equal-size **frames**. A page table maps virtual page numbers to physical frame numbers and stores protection/status information.

Advantages: non-contiguous physical allocation, simpler allocation, and support for virtual memory. Fixed-size page allocation avoids external fragmentation in physical-frame allocation, but may cause internal fragmentation, especially in the final partially used page.

## 5.4 What is segmentation?

**Segmentation** divides an address space into variable-size logical regions, such as code, data, and stack. A segment table stores information such as base and limit.

It reflects logical program structure and can support region-level protection/sharing. Variable-size contiguous allocation can cause external fragmentation. Modern general-purpose systems rely primarily on paging, sometimes with limited/specialized segmentation support.

### Paging vs segmentation

| Paging | Segmentation |
|---|---|
| Fixed-size pages. | Variable-size logical segments. |
| Usually transparent to the programmer. | Represents regions such as code, data, and stack. |
| Uses page tables. | Uses segment tables. |
| Physical frames are equal in size to pages. | Traditional model requires suitable contiguous space per segment. |
| Can cause internal fragmentation. | Can cause external fragmentation. |

## 5.5 Page size vs frame size

A **page** is a fixed-size block of virtual memory; a **frame** is a fixed-size block of physical memory. In conventional paging, page size and frame size are equal so one page fits in one frame. Systems may support multiple page sizes, such as base pages and huge pages.

## 5.6 What is demand paging?

**Demand paging** loads a page into physical memory only when it is first needed, rather than loading every page in advance.

A simplified page-fault flow for a valid non-resident page:

1. The process references a virtual page that is not resident.
2. The CPU raises a page-fault exception and transfers control to the OS.
3. The OS checks whether the address is valid and access is permitted.
4. If invalid, the OS reports an error (often by terminating the process or delivering a signal).
5. If valid, the OS obtains a free frame or selects a victim page.
6. It reads the required page from its backing source, if needed.
7. It updates the page table/TLB state and restarts the faulting instruction.

A page fault is not necessarily an error; it is a normal part of demand-paged virtual memory.

## 5.7 What is a page fault?

**Interview answer:** A **page fault** is an exception raised when a memory access cannot be completed using the current page-table mapping. The OS checks the address and access type. If valid, it makes the page available or fixes the mapping, updates relevant state, and retries the instruction; otherwise it reports a protection/address error.

Common causes:

- **Valid non-resident page:** Bring the page into RAM from its backing source.
- **Copy-on-write write:** Create a private copy of a shared COW page.
- **Permission violation:** For example, write to a read-only mapping.
- **Invalid address:** Address is outside valid mappings for the process.

**Fault handling sequence:** fault → validate address/permissions → load or resolve page → update page table/TLB → retry instruction, or report an error.

## 5.8 What is a Translation Lookaside Buffer (TLB)?

A **TLB** is a small, fast hardware cache that stores recent virtual-to-physical address translations.

- **TLB hit:** Translation is found quickly.
- **TLB miss:** Translation is not cached; hardware or an OS-specific mechanism consults/walks the page table and may cache it.

A TLB miss is **not** the same as a page fault. The page can already be resident in RAM even when its translation is not in the TLB.

## 5.9 Page-replacement algorithms

When a page fault occurs and no free frame is available, the OS may select a resident page to evict.

| Algorithm | Eviction rule | Strengths / limitations |
|---|---|---|
| OPT / MIN | Page whose next use is farthest in the future. | Minimum possible faults for a known reference string; not practical as an online policy because future references are unknown. |
| FIFO | Page that has been resident the longest. | Simple; can show Belady's anomaly. |
| LRU | Page not used for the longest time in the past. | Uses temporal locality; exact tracking can be costly. |
| Clock / Second-Chance | Circular scan using reference bits to give recently referenced pages another chance. | Practical lower-overhead approximation to recency; not identical to exact LRU. |
| NRU | Classifies pages using reference/modified bits and prefers a low-priority class. | Inexpensive approximation; details vary. |
| Aging | Updates counters using reference information over time. | Approximates recency without exact LRU bookkeeping. |
| LFU / MFU | Uses access frequency to choose a victim. | Frequency history can become stale; policies must account for changing workloads. |
| Random | Chooses a victim randomly. | Simple baseline without tracking recency/frequency. |

**Stack algorithms and inclusion:** A stack algorithm has the inclusion property: for the same reference string, the resident-page set with *m* frames is a subset of the resident-page set with *m + 1* frames. Therefore, adding frames cannot increase page faults.

- OPT and LRU are stack algorithms and do not suffer from Belady's anomaly.
- FIFO is not a stack algorithm and can exhibit the anomaly.
- A non-stack algorithm is not guaranteed to show the anomaly on every reference string.

### Belady's anomaly

**Belady's anomaly** is the counterintuitive case where increasing the number of page frames increases the number of page faults. FIFO is the classic example.

For reference string `1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5`:

| FIFO frames | Page faults |
|---:|---:|
| 3 | 9 |
| 4 | 10 |

The extra frame changes FIFO's eviction order unfavorably and produces one additional fault.

**Practical perspective:** Real systems use practical approximations rather than OPT or exact LRU. Replacement depends on locality, available reference information, and tracking overhead. A process's **working set** is the set of pages it has used within a recent time window; it helps estimate the frames needed for its active locality.

## 5.10 What is thrashing?

**Thrashing** occurs when active working sets do not fit in available physical memory. The system spends excessive time handling page faults and moving pages instead of executing useful work.

Symptoms/causes: a process repeatedly evicts pages it soon needs again, page-fault and storage activity rise, and useful CPU utilization can fall. Admitting more processes can make the problem worse.

Possible responses: reduce degree of multiprogramming, allocate more frames, use local replacement, suspend processes, or use working-set/page-fault-frequency control.

## 5.11 What is copy-on-write (COW)?

**Copy-on-write** allows multiple processes or mappings to share a physical page while it remains unchanged. When one participant attempts to modify a shared COW page, the OS creates a private copy for that participant.

A common `fork()` flow:

1. Parent and child initially refer to the same physical pages through their page tables.
2. Shared mappings are marked so that a write triggers a protection fault rather than modifying the shared page directly.
3. The kernel allocates a new frame, copies the page, updates the writer's mapping, and restarts the instruction.
4. Pages neither process modifies remain shared.

COW saves time and memory, especially when a child soon calls `exec()`. It is also useful for memory-mapped files and snapshots. It does not make every read-only page writable: the OS must recognize a valid COW mapping; a genuine protection violation remains an error.

## 5.12 Internal vs external fragmentation

- **Internal fragmentation:** Wasted space inside an allocated block. Example: a 6 KB request receives an 8 KB allocation unit.
- **External fragmentation:** Free space is split into non-contiguous holes, so a large contiguous request cannot be satisfied even if total free space is sufficient.

| | Internal | External |
|---|---|---|
| Where is space wasted? | Inside an allocated unit. | Between allocations, in separate holes. |
| Typical cause | Allocation unit larger than request. | Free space becomes scattered. |
| Common setting | Fixed-size blocks/pages. | Variable-size contiguous allocation. |
| Possible mitigation | Smaller/better-sized allocation units. | Coalescing, compaction, relocation, or paging. |

Paging avoids external fragmentation in physical-frame allocation but may still have internal fragmentation.

## 5.13 How does the OS protect memory between processes?

The OS and hardware work together:

- Each process receives a protected virtual address space.
- Page tables map virtual addresses and record permissions such as read, write, and execute.
- The Memory Management Unit (MMU) checks translations and permissions.
- User/kernel privilege levels restrict access to kernel memory and privileged operations.
- Shared memory is mapped deliberately with explicit permissions.

Invalid or unauthorized accesses typically cause a fault handled by the OS.

---

# 6. Deadlocks

## 6.1 What is a deadlock?

A **deadlock** occurs when a group of processes/threads is permanently blocked because each waits for a resource or event that can only be provided by another member of the group.

Example: Thread A holds Lock 1 and waits for Lock 2; Thread B holds Lock 2 and waits for Lock 1.

## 6.2 What are the four Coffman conditions?

All four necessary conditions must hold simultaneously for this form of resource deadlock to be possible:

1. **Mutual exclusion:** At least one resource is non-shareable.
2. **Hold and wait:** A process holds a resource while waiting for another.
3. **No preemption:** Resources cannot be forcibly taken; they must be released voluntarily.
4. **Circular wait:** A cycle exists in which each process waits for a resource held by the next.

**Important qualification:** These conditions are necessary, not sufficient. Their presence makes deadlock possible but does not prove one has occurred. In a resource-allocation graph, a cycle proves deadlock when every resource type in the cycle has a single instance. With multiple instances, a cycle alone does not prove deadlock.

## 6.3 Deadlock vs starvation vs livelock

| | Deadlock | Starvation | Livelock |
|---|---|---|---|
| State | Participants are blocked. | A task is continually denied service. | Tasks remain active but make no useful progress. |
| Progress | Deadlocked group makes none. | Other work may progress. | Involved tasks keep reacting without completing. |
| Typical cause | Cyclic dependency. | Unfair scheduling/allocation. | Repeated conflicting reactions. |
| Possible remedy | Lock ordering, detection/recovery. | Fair queues, aging, bounded waiting. | Randomized backoff or a clear priority rule. |

**Recall:** Deadlock = stuck waiting; starvation = unfairly skipped; livelock = active but stuck.

## 6.4 How can deadlocks be handled?

| Strategy | Core idea | Example / trade-off |
|---|---|---|
| Prevention | Make at least one Coffman condition impossible. | Enforce global lock order to prevent circular wait; can constrain design. |
| Avoidance | Grant a request only if the resulting state remains safe. | Banker's algorithm; requires advance maximum-demand information. |
| Detection and recovery | Allow allocation, detect deadlock, then break it. | Detect cycles; terminate, roll back, or safely preempt selected work. |
| Ignore | Do not handle every possible deadlock in the OS. | May be reasonable when deadlocks are rare and handling costs exceed expected impact. |

A **safe state** is one in which there is some order for processes to finish given available resources and their remaining possible demands. An unsafe state is not necessarily deadlocked; deadlock simply cannot be ruled out.

Practical systems may combine strategies: consistent lock ordering, timeouts for selected operations, and explicit recovery behavior.

## 6.5 Deadlock prevention

Prevention ensures at least one of the four necessary conditions cannot hold. Examples:

- Reduce mutual exclusion when resources can safely be shared.
- Break hold-and-wait by requesting all needed resources together or releasing held resources before requesting more.
- Allow preemption for resource types where safe.
- Impose a global lock/resource order to prevent circular wait.

Trade-offs include lower utilization, reduced concurrency, and added complexity.

## 6.6 Deadlock avoidance and Banker's algorithm

**Deadlock avoidance** checks resource-allocation requests and grants them only if the resulting state is safe. The classic **Banker's algorithm** assumes advance knowledge of maximum resource demands, which can be difficult in general-purpose systems.

For `n` processes and `m` resource types, it maintains:

- `Available[m]`: currently available instances of each type.
- `Max[n][m]`: maximum declared demand.
- `Allocation[n][m]`: current allocation.
- `Need[n][m] = Max - Allocation`: remaining declared need.

**Safety check (conceptually):**

1. Set `Work = Available`; mark every process unfinished.
2. Find an unfinished process with `Need <= Work` for every resource type.
3. Pretend it finishes, add its `Allocation` to `Work`, and mark it finished.
4. Repeat. If all processes can finish, the state is safe; otherwise it is unsafe.

Grant a request only if it is within the process's declared need, resources are available, and the resulting state passes the safety check.

**Do not confuse:** Safe means at least one completion order exists, not that every execution order is safe. Unsafe does not mean the system is already deadlocked.

## 6.7 Deadlock detection and recovery

- **Detection:** Permit resource requests and periodically/selectively check whether deadlock has occurred. Resource-allocation graphs or detection algorithms may be used, depending on the resource model.
- **Recovery:** Break the deadlock by terminating one or more processes, rolling back work, or preempting resources where safe.

Detection allows deadlock to occur and identifies it later; prevention blocks a necessary condition in advance.

---

# 7. Filesystems and storage

## 7.1 What is an inode?

In Unix-like filesystems, an **inode** stores file metadata and references to the file's data blocks/extents. It commonly contains:

- File type and permissions.
- Owner/group IDs.
- File size and timestamps.
- Link count.
- References to data blocks or extents.

The filename is generally stored in a directory entry that maps a name to an inode number. The inode itself does not normally store the filename.

## 7.2 Hard link vs symbolic link

| Hard link | Symbolic (soft) link |
|---|---|
| Another directory entry referencing the same inode. | Separate filesystem object containing a path to a target. |
| Both names refer to the same underlying file data. | Resolving the link follows its stored path. |
| Usually cannot cross filesystem boundaries. | Can point across filesystem boundaries. |
| Ordinary users usually cannot create hard links to directories. | Can point to files or directories. |
| Data remains accessible while a hard link remains, subject to other reference rules. | Can become dangling if target path is removed or renamed. |

These describe common Unix-like filesystems; exact behavior varies.

## 7.3 What happens during `open()` and `read()`?

**Interview answer:** `open()` resolves a pathname, checks permissions, creates/references an open-file description, and returns a **file descriptor**. `read()` obtains bytes—usually from the page cache or through storage I/O on a cache miss—and copies them into the user buffer.

### `open(path, ...)`

1. The Virtual File System (VFS) resolves the path component by component, including mount points and symbolic links as applicable.
2. The kernel consults filesystem metadata and checks permissions/access mode.
3. It creates or references an **open-file description**, which tracks state such as file status flags and current file offset.
4. The process receives a small integer **file descriptor** that indexes its descriptor table and refers to the open-file description.

### `read(fd, buffer, count)`

1. The kernel uses the descriptor to find the open-file description and current offset.
2. It checks the page cache for the requested file data.
3. On a cache hit, data can be copied to the validated user-space buffer. On a miss, the filesystem maps the file offset to storage blocks and requests I/O through the storage stack/device driver.
4. When data is available, the kernel completes the read, copies data to the user buffer, updates the file offset, and returns the byte count or an error.

**Important distinction:** A file descriptor is a per-process integer handle. The open-file description is a kernel object holding shared open-file state. Duplicated descriptors can refer to the same open-file description and therefore share a file offset.

**Recall:** `open()` = resolve + permissions + descriptor. `read()` = descriptor + cache/I/O + copy to user buffer.

## 7.4 What is RAID? What are common RAID levels?

**RAID (Redundant Array of Independent Disks)** combines multiple drives to improve performance, availability, or both. Benefits depend on level and implementation.

| Level | Technique | Fault tolerance | Main trade-off |
|---|---|---|---|
| RAID 0 | Striping. | None. | High performance/capacity efficiency; any drive failure can lose the array. |
| RAID 1 | Mirroring. | Can survive a drive failure in a mirror, depending on layout. | Redundancy; usable capacity is reduced. |
| RAID 5 | Striping with distributed single parity. | One drive failure. | Write penalty; rebuilds can be stressful/risky. |
| RAID 6 | Striping with distributed double parity. | Two drive failures. | More parity overhead and write cost than RAID 5. |
| RAID 10 (1+0) | Striping across mirrored pairs. | Depends on which drives fail; multiple failures can be survived if they are in different mirror pairs. | Strong performance/redundancy, higher drive-capacity cost. |

RAID 2, 3, and 4 are historical or uncommon in modern general-purpose deployments. **RAID is not a backup:** accidental deletion, corruption, ransomware, and site-level failures can still affect an array.

---

# 8. Multiprocessor systems and clustering

## 8.1 What is Symmetric Multiprocessing (SMP)?

**SMP** is a multiprocessor architecture in which multiple comparable processors share main memory and an OS, and each can run OS or application work. The OS schedules work across CPUs.

SMP improves concurrency and throughput, but shared-memory bandwidth, synchronization, and contention limit performance. Traditional SMP descriptions often assume uniform memory access; modern systems may have more complex topologies.

## 8.2 What is NUMA? How does it differ from SMP?

**NUMA (Non-Uniform Memory Access)** has physically distributed memory across processor sockets/nodes. A CPU can access local memory faster than remote memory attached to another node.

| NUMA | Traditional UMA-style SMP |
|---|---|
| Memory latency depends on local vs remote placement. | Access latency is approximately uniform from each CPU. |
| Designed to scale to larger multiprocessor systems. | Simpler shared-memory model for smaller systems. |
| Data locality and placement affect performance. | Data placement is less sensitive to CPU locality. |

SMP and NUMA are not strict opposites: a NUMA machine can still be symmetric in other respects. The key distinction is memory-access topology.

## 8.3 What is asymmetric clustering?

In **asymmetric (active-passive) clustering**, one node actively runs the workload while another remains on standby and can take over if the active node fails. This improves availability, but the standby may contribute little application throughput while idle.

In a **symmetric (active-active) cluster**, multiple nodes actively run workloads and may provide failover capacity for one another.

---

# 9. Real-time operating systems

## 9.1 What is an RTOS?

A **Real-Time Operating System (RTOS)** is designed for predictable timing and responses within defined deadlines. Correctness depends not only on the result but also on when it is produced.

- **Hard real-time:** Missing a deadline is considered a system failure.
- **Firm real-time:** A result after its deadline has no value, but occasional misses may be tolerated.
- **Soft real-time:** Missing a deadline degrades quality, but the result may still be useful.

Examples include industrial control, automotive control, avionics, and some medical devices. Requirements determine which guarantee is needed.

---

# 10. Caching and cache-design problems

## 10.1 CPU cache vs OS page cache vs TLB

The phrase **cache memory** can refer to different structures. Clarify which one is being discussed.

### CPU cache

A **CPU cache** is a small, fast hardware-managed memory storing recently/frequently used instructions and data close to CPU cores.

- **L1:** Smallest and typically fastest; commonly private to a core.
- **L2:** Larger and usually slower than L1; often private to a core.
- **L3 / last-level cache:** Larger and often shared across cores, depending on CPU design.
- **Cache coherence:** Hardware protocols coordinate cached copies so cores maintain a coherent view of shared memory.

CPU cache lookup/replacement is primarily a hardware responsibility. The OS influences it indirectly through scheduling, memory placement, and workload behavior; it does not normally manage every L1/L2 cache line.

### OS page cache / filesystem cache

The OS may use available RAM to cache file contents and filesystem data. This **page cache** reduces repeated storage I/O. The OS manages it and can reclaim pages when memory is needed elsewhere.

### TLB

The **TLB** caches virtual-to-physical address translations; it is not a data cache like the CPU cache or page cache.

**Do not confuse:** CPU cache = data/instructions; TLB = address translations; page cache = file data.

## 10.2 LRU cache — design and C++17 implementation

**Interview answer:** An **LRU (Least Recently Used) cache** evicts the item that has gone unused for the longest time. An average **O(1)** design combines:

- A doubly linked list ordered from most recently used (front) to least recently used (back).
- A hash map from key to its list iterator.

The hash map finds an entry; `std::list::splice` moves it to the front without invalidating its iterator.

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

**Complexity:** `get` average O(1); `put` average O(1); space O(capacity).

**Common bugs:** Evicting before checking whether `put()` updates an existing key; not handling zero/negative capacity; failing to keep list/map state synchronized; duplicate list entries for one key.

## 10.3 LFU cache — design and C++17 implementation

**Interview answer:** An **LFU (Least Frequently Used) cache** evicts the key with the lowest access frequency. A common tie-break is **LRU among keys with the same frequency**.

An average **O(1)** design uses:

- A hash map from key to value, frequency, and iterator in a frequency list.
- A hash map from frequency to a doubly linked list of keys.
- `minFrequency`, tracking the smallest frequency currently present.

Within each frequency list, front = most recently used; back = least recently used.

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

**Complexity:** `get` average O(1); `put` average O(1); space O(capacity).

**Implementation notes:** This example uses `-1` as the miss value, so it assumes `-1` cannot be a valid cached value. A production API should use an optional/result type. Frequency counters can grow over time; practical systems may use frequency aging/decay so old popularity does not dominate forever.

---

# Appendix A. Networking: TCP vs UDP

Networking is not an OS concept, but it commonly appears alongside OS and systems questions.

| TCP | UDP |
|---|---|
| Connection-oriented. | Connectionless. |
| Reliable, ordered byte stream. | Best-effort datagrams; delivery/order are not guaranteed. |
| Uses acknowledgements/retransmission for reliability. | No built-in retransmission or ordering. |
| Provides flow control and congestion control. | No built-in transport-level flow/congestion control equivalent to TCP. |
| No application-visible message boundaries. | Preserves datagram boundaries. |
| Common for web traffic, SSH, and many database connections. | Common for DNS, real-time media, games, and message-oriented/latency-sensitive traffic. |

**Key point:** UDP is not inherently faster in every application. It has less built-in machinery, but the application must implement any reliability, ordering, congestion, or rate-control behavior it needs.

---

# Appendix B. Java collections: HashMap vs TreeMap

Java collections are not an OS topic, but they commonly appear in software-engineering interviews.

| Feature | `HashMap` | `TreeMap` |
|---|---|---|
| Internal structure | Hash table (buckets; collision handling implementation-dependent). | Red-black tree. |
| Ordering | No guaranteed iteration order. | Keys sorted by natural order or a supplied `Comparator`. |
| Basic get/put/remove | Average O(1); worst case can be worse due to collisions/resizing behavior. | O(log n). |
| Range queries | Not directly supported as an ordered-map operation. | Supports `subMap`, `headMap`, and `tailMap`. |
| Null keys | Allows one null key. | Natural ordering generally disallows null; a custom comparator may define null handling. |
| Thread safety | Not thread-safe by default. | Not thread-safe by default. |

### How does a HashMap work?

1. The key's `hashCode()` is used to compute a hash value.
2. The hash determines a bucket index.
3. If the bucket is empty, the entry is stored there.
4. On collision, the map checks keys using `equals()` and locates/stores the entry within the bucket.
5. When sufficiently full, the table resizes and redistributes entries.

Modern Java implementations may treeify heavily collided buckets under certain conditions. Do not assume strict O(1) worst-case operations. Correct `equals()` and `hashCode()` implementations are essential.

### How does a TreeMap work?

A `TreeMap` stores entries in a self-balancing red-black tree. Insert, lookup, and delete take O(log n); keys remain sorted, enabling ordered and range-based operations.

---

# Appendix C. Sorting algorithms

Complexities below describe common implementations. “Space” means auxiliary space and may exclude the input array. Stability and exact complexity can depend on implementation.

| Algorithm | Best | Average | Worst | Typical auxiliary space | Stable? | In-place? |
|---|---:|---:|---:|---:|---|---|
| Bubble sort (optimized) | O(n) | O(n²) | O(n²) | O(1) | Yes | Yes |
| Selection sort | O(n²) | O(n²) | O(n²) | O(1) | Usually no | Yes |
| Insertion sort | O(n) | O(n²) | O(n²) | O(1) | Yes | Yes |
| Merge sort | O(n log n) | O(n log n) | O(n log n) | O(n) for arrays | Yes | Usually no for arrays |
| Quicksort | O(n log n) | O(n log n) | O(n²) | O(log n) average recursion; O(n) worst | Usually no | Usually yes, apart from stack |
| Heapsort | O(n log n) | O(n log n) | O(n log n) | O(1) | No | Yes |
| Counting sort | O(n + k) | O(n + k) | O(n + k) | O(n + k) | Can be | No |
| Radix sort | O(d(n + k)) | O(d(n + k)) | O(d(n + k)) | Typically O(n + k) | Usually yes with stable passes | No |
| TimSort | O(n) on favorable/nearly sorted input | O(n log n) | O(n log n) | O(n) | Yes | No |

Where `n` = number of elements, `k` = value range or radix/base-related parameter, and `d` = number of digit passes in radix sort.

### Fast selection guide

- Nearly sorted, small input: insertion sort can be effective.
- General-purpose stable sorting: merge sort or TimSort-style algorithms.
- In-place comparison sorting with good average performance: quicksort variants.
- Guaranteed O(n log n) time and O(1) auxiliary array space: heapsort.
- Bounded integer keys: counting/radix sort may outperform comparison sorting.

Comparison-based sorting has a lower bound of Ω(n log n) comparisons in the general case. Non-comparison sorts can do better when assumptions such as bounded integer keys apply.

---

# 11. Rapid-revision sheet

Use this section for a fast pass before an interview. Try to explain each item without opening the corresponding section.

| Topic | One-line recall |
|---|---|
| OS | Manages hardware/resources and provides abstractions/services to applications. |
| Kernel vs OS | Kernel is the privileged core; OS includes supporting system software. |
| Kernel vs shell | Kernel manages resources; shell provides a user interface/command interpreter. |
| System call | Controlled user-to-kernel request for an OS service. |
| User vs kernel mode | Restricted application execution vs privileged OS execution. |
| Process | Program in execution plus state and managed resources. |
| Thread | Execution path within a process; shares process resources. |
| PCB / TCB | Process-level metadata / per-thread execution metadata. |
| Concurrency / parallelism | Overlapping progress / simultaneous execution. |
| Context switch | Save one thread's CPU state and restore another's. |
| Zombie / orphan | Terminated, not reaped / still running after parent exits. |
| `fork()` / `exec()` | Create a child / replace the current process image. |
| IPC | Pipes, queues, shared memory, signals, semaphores, and sockets. |
| Race condition | Result depends on timing/interleaving. |
| Mutex / semaphore | Ownership-based lock / counter-based permits or signaling. |
| Monitor | Encapsulates shared state, mutual exclusion, and condition waiting. |
| Priority inversion | High-priority work waits for a lock held by lower-priority work. |
| FCFS | Arrival order; simple, but can cause convoy effect. |
| SJF / SRTF | Shortest predicted burst / preemptive shortest remaining time. |
| Round Robin | Each runnable task gets a time quantum. |
| Aging | Raises priority of tasks that waited too long. |
| Virtual memory | Per-process virtual address space mapped to physical memory. |
| Paging / segmentation | Fixed-size pages / variable-size logical regions. |
| Page fault | Access requires OS handling; not necessarily an error. |
| TLB | Cache of address translations; miss is not automatically a page fault. |
| COW | Share pages until a write requires a private copy. |
| FIFO / LRU / OPT | Oldest resident / least recently used / farthest future use. |
| Belady's anomaly | More frames can mean more faults under policies such as FIFO. |
| Thrashing | Excessive paging leaves little time for useful execution. |
| Internal / external fragmentation | Waste inside an allocation / free space split into holes. |
| Deadlock | Tasks wait in a cyclic resource dependency. |
| Coffman conditions | Mutual exclusion, hold and wait, no preemption, circular wait. |
| Deadlock strategies | Prevention, avoidance, detection/recovery, or ignore. |
| Inode | File metadata and data-block references; name is in directory entry. |
| Hard / symbolic link | Another name for same inode / separate object storing a path. |
| `open()` / `read()` | Resolve path and obtain descriptor / retrieve bytes and copy to user buffer. |
| RAID 0 / 1 | Striping without redundancy / mirroring. |
| RAID 5 / 6 | Single distributed parity / double distributed parity. |
| SMP / NUMA | Shared-memory multiprocessor / non-uniform local-vs-remote memory access. |
| RTOS | Predictable response within timing constraints. |
| CPU cache / TLB / page cache | Data/instructions / address translations / file data. |
| LRU / LFU | Evict least recently used / least frequently used (often LRU tie-break). |
| TCP / UDP | Reliable ordered byte stream / best-effort datagrams. |
| HashMap / TreeMap | Hash table, average O(1) / ordered red-black tree, O(log n). |

## High-value facts to memorize

- Five common process states: **new, ready, running, waiting/blocked, terminated**.
- Semaphore operations: **wait** and **signal**.
- Page size and frame size are equal in conventional paging.
- FIFO can show Belady's anomaly; LRU and OPT cannot.
- A TLB miss is not necessarily a page fault.
- A zombie has terminated; an orphan is still running.
- Round Robin's quantum trades responsiveness against context-switch overhead.
- A cycle in a resource-allocation graph proves deadlock only under the single-instance condition for resource types in the cycle.
- RAID can improve availability/performance depending on level; it does not replace backups.

---

# 12. Common interview traps

1. **“A process is a program.”** A process is a program in execution plus its state and managed resources.
2. **“Threads have separate memory.”** Threads in one process share its address space, but each has its own stack and CPU execution state.
3. **“Concurrency requires multiple cores.”** It can happen on one core through interleaving; parallelism requires multiple execution units.
4. **“A page fault means invalid memory.”** A valid page may simply be non-resident, or the fault may resolve COW.
5. **“A TLB miss is a page fault.”** No. The page may be in RAM; only the translation cache missed.
6. **“More frames always mean fewer page faults.”** Not for every policy; FIFO can exhibit Belady's anomaly.
7. **“FCFS starves tasks when the first job is long.”** The common issue is convoy effect and poor response time, not inherent starvation in a finite FIFO queue.
8. **“A zombie still holds all its resources.”** It has terminated; typically only a small process-table entry and exit status remain until reaped.
9. **“A parent always kills its children when it exits.”** This is policy-dependent; Unix-like child processes can become orphans.
10. **“A binary semaphore is the same as a mutex.”** Ownership and intended semantics differ.
11. **“The four Coffman conditions prove deadlock.”** They are necessary, not sufficient.
12. **“A cycle always proves deadlock.”** Only when every resource type in the cycle has a single instance.
13. **“UDP is always faster than TCP.”** UDP has less built-in protocol machinery, but application-level reliability and congestion handling may be needed.
14. **“RAID is a backup.”** RAID does not protect against all deletion, corruption, ransomware, or site failures.
15. **“Modular kernel means microkernel.”** A modular kernel can still be monolithic, with modules running in kernel space.
16. **“A file descriptor stores the file offset.”** Usually the open-file description tracks the offset; a descriptor refers to it.
17. **“`fork()` immediately copies all memory.”** COW commonly shares pages until a write requires a private copy.

---

# 13. Active-recall checklist and revision plan

## 13.1 One-minute self-test

Answer each prompt aloud in 30–60 seconds. A good answer defines the concept, explains its mechanism, and gives an example or trade-off.

- [ ] What two main roles does an operating system perform?
- [ ] Why can an application not directly access hardware in user mode?
- [ ] What happens between calling `read()` and returning to user space?
- [ ] What do threads share, and what state is private to each thread?
- [ ] Draw the five core process states and label the transitions.
- [ ] What information belongs in a PCB, and what may belong in a TCB?
- [ ] Why does a context switch reduce useful CPU time?
- [ ] Compare FCFS, SJF/SRTF, Round Robin, and priority scheduling.
- [ ] Explain COW in `fork()` and why `exec()` is different.
- [ ] Explain address translation using the MMU, page tables, and TLB.
- [ ] When is a page fault valid, and when should the OS reject the access?
- [ ] State the four Coffman conditions and one way to break each.
- [ ] Explain safe state and the purpose of Banker's algorithm.
- [ ] Describe the data structures behind average-O(1) LRU and LFU caches.
- [ ] Compare CPU cache, TLB, and OS page cache.

## 13.2 Practical exercises

- [ ] Draw the process-state diagram from memory.
- [ ] Draw the page-fault handling flow from memory.
- [ ] Explain how `fork()` and `exec()` work together in a shell.
- [ ] Work through a deadlock example and identify the Coffman conditions.
- [ ] Trace FIFO and LRU on a short page-reference string.
- [ ] Implement LRU from memory; test miss, hit, update, eviction, and zero capacity.
- [ ] Implement LFU from memory; test frequency changes, tie-breaking, update, eviction, and zero capacity.
- [ ] Explain `open()` and `read()` from pathname lookup through the user-space buffer.

## 13.3 Suggested revision cadence

| When | What to do |
|---|---|
| First pass | Read the interview answers and understand every term. |
| Same day | Hide notes; answer the self-test aloud. |
| Next day | Rebuild comparison tables and redraw process/page-fault flows. |
| After 3–7 days | Reimplement LRU and LFU from memory; run edge-case tests. |
| Before interview | Review the rapid-revision sheet, common traps, and weak areas only. |

**Revision rule:** Spend more time retrieving and explaining than rereading. Mark a question as learned only when you can answer it without looking and handle one follow-up question.
