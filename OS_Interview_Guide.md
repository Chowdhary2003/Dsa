# Operating Systems Interview Guide for Software Engineers

**Audience:** Software engineers and developers preparing for technical interviews.  
**Purpose:** A single, structured reference for concept learning, interview answers, coding practice, and rapid revision.

> **Organization:** Core operating-system topics come first. Networking, Java collections, and sorting are kept in appendices because they commonly appear alongside OS questions but are not OS concepts themselves.
>
> **Study loop:** Learn one topic, explain it aloud without looking, solve or redraw its mechanism where relevant, then revisit it using the rapid-revision sheet and self-test.

## How to use this guide

1. **Learn:** Read a topic and identify its definition, mechanism, and purpose.
2. **Retrieve:** Close the notes and explain the idea in your own words. Draw state transitions and memory flows from memory.
3. **Compare:** Use the tables for frequently confused pairs such as process vs thread, mutex vs semaphore, and paging vs segmentation.
4. **Apply:** Work through the `fork()` example and implement LRU/LFU from memory.
5. **Revise:** Use the rapid-revision sheet before interviews, then revisit any question you cannot answer clearly.

## Contents

- [1. OS fundamentals](#1-os-fundamentals)
- [2. Processes, threads, and IPC](#2-processes-threads-and-ipc)
- [3. CPU scheduling](#3-cpu-scheduling)
- [4. Memory management](#4-memory-management)
- [5. Deadlocks](#5-deadlocks)
- [6. File systems and storage](#6-file-systems-and-storage)
- [7. Multiprocessor and clustered systems](#7-multiprocessor-and-clustered-systems)
- [8. Real-time operating systems](#8-real-time-operating-systems)
- [9. Caching and cache design](#9-caching-and-cache-design)
- [Appendix A — Networking: TCP vs UDP](#appendix-a--networking-tcp-vs-udp)
- [Appendix B — Java collections: HashMap vs TreeMap](#appendix-b--java-collections-hashmap-vs-treemap)
- [Appendix C — Sorting algorithms](#appendix-c--sorting-algorithms-complexity-reference)
- [10. Rapid revision sheet](#10-rapid-revision-sheet)
- [11. Common interview traps](#11-common-interview-traps)
- [12. Self-test and revision cadence](#12-self-test-and-revision-cadence)

---

# 1. OS fundamentals

## 1.1 What is an operating system? What are its main goals?

An **operating system (OS)** is system software that manages computer hardware and provides common services to application programs. It acts as an intermediary between applications/users and the hardware.

Its main goals are to:

- **Manage resources:** Allocate CPU time, memory, storage, and I/O devices.
- **Provide abstractions:** Offer processes, files, sockets, virtual memory, and other simpler interfaces over hardware.
- **Provide protection and security:** Isolate processes and control access to resources.
- **Improve efficiency:** Share hardware effectively and keep the system responsive.
- **Provide a user interface:** Support graphical interfaces, command-line shells, or other interfaces.
- **Detect and handle errors:** Respond to hardware faults, invalid operations, and software failures.

**Interview summary:** The OS manages resources, abstracts hardware, and provides a protected environment in which applications execute.

## 1.2 What are the main functions of an operating system?

| Function | Responsibility |
|---|---|
| Process management | Create, schedule, synchronize, and terminate processes and threads. |
| Memory management | Allocate and reclaim memory; manage virtual address spaces and protection. |
| File-system management | Organize files/directories and manage metadata, permissions, and storage. |
| I/O and device management | Coordinate device access through drivers, buffering, caching, and interrupts. |
| CPU scheduling | Decide which runnable thread gets CPU time. |
| Security and protection | Authenticate users and enforce access controls and isolation. |
| Networking and communication | Provide networking services and IPC mechanisms. |
| Error handling and accounting | Detect failures, record events, and monitor resource usage. |

## 1.3 What are the different types of operating systems?

These categories describe different design goals and are not always mutually exclusive.

| Type | Meaning | Typical use or example |
|---|---|---|
| Batch OS | Collects jobs and runs them with little or no interactive input. | Offline payroll or batch data processing. |
| Multiprogramming OS | Keeps several jobs in memory so the CPU can switch to another when one waits for I/O. | General-purpose systems. |
| Time-sharing OS | Shares CPU time among interactive users/processes using time slices. | Multi-user UNIX-like systems. |
| Multiprocessing OS | Supports execution across multiple CPUs/cores. | Modern Windows, Linux, and macOS systems. |
| Distributed OS | Coordinates multiple networked computers and may present them as one system. | Distributed-computing environments. |
| Network OS | Provides services such as file, print, and user management over a network. | Network servers. |
| Real-time OS (RTOS) | Provides predictable responses within specified timing constraints. | Industrial controllers and embedded systems. |
| Embedded/mobile OS | Designed for dedicated devices or mobile hardware. | Embedded Linux, Android, and iOS. |

**Note:** Windows, Linux, and macOS support several capabilities—multiprocessing, multitasking, virtual memory, and time-sharing—so assigning each to only one OS category is an oversimplification.

## 1.4 Multiprogramming vs multitasking vs multiprocessing vs multithreading

| Concept | Meaning | Parallel execution? |
|---|---|---|
| Multiprogramming | Several programs are kept ready; the CPU switches when a job blocks, often for I/O. | Not on a single CPU; execution is interleaved. |
| Multitasking / time-sharing | The CPU rapidly switches among tasks, commonly using time slices, to provide responsiveness. | Requires multiple CPU cores for true simultaneous execution. |
| Multiprocessing | Two or more CPUs/cores execute work concurrently. | Yes, when multiple processors/cores are available. |
| Multithreading | Multiple threads execute within one process and share its address space. | Possible on multiple cores; otherwise threads are interleaved. |

**Key distinction:** Concurrency means tasks make progress over overlapping periods; parallelism means tasks execute at the same instant on different processing units.

## 1.5 What is a multiprocessor system? What are its benefits?

A multiprocessor system has two or more processing units that can execute work concurrently. Processors may share memory and other resources.

Benefits include:

- Higher throughput and potentially shorter execution time through parallel work.
- Better responsiveness when multiple tasks run at once.
- Improved resource utilization.
- Potentially better reliability, depending on the architecture and failure model.
- Economies of scale when processors share memory, storage, and peripherals.

Adding CPUs does not guarantee a linear speedup. Performance can be limited by serial work, synchronization, memory bandwidth, and contention.

## 1.6 What is the kernel?

The **kernel** is the privileged core of an operating system. It manages essential resources and provides controlled services to user programs.

Main responsibilities include:

- Process and thread scheduling.
- Virtual memory and memory protection.
- Device and interrupt management.
- System-call handling.
- File-system and networking support (depending on kernel design).
- Access control and other security mechanisms.

The kernel is loaded during boot and normally remains resident in memory while the system runs.

## 1.7 What is the difference between a kernel and an operating system?

| Kernel | Operating system |
|---|---|
| The privileged core that manages hardware and essential system resources. | The complete system software environment, including the kernel and supporting system components. |
| Handles low-level tasks such as scheduling, memory management, and system calls. | Also includes system libraries, services/daemons, utilities, shells, and often a graphical environment. |
| Runs with privileged access. | Includes both privileged and unprivileged components. |

**Remember:** The kernel is a central component of an OS, not a synonym for the entire OS.

## 1.8 What are the common kernel architectures?

| Architecture | Description | Advantages | Trade-offs / examples |
|---|---|---|---|
| Monolithic kernel | Most core OS services run in kernel space. | Fast communication between services; often efficient. | A faulty kernel component can compromise the whole kernel. Linux is commonly described as a modular monolithic kernel. |
| Microkernel | Keeps the kernel small; many services run as user-space servers and communicate through message passing. | Stronger isolation and modularity. | IPC and context-switch overhead can affect performance. QNX and MINIX 3 are examples. |
| Hybrid kernel | Combines ideas from monolithic and microkernel designs. | Balances performance and modularity. | The category is broad and implementation-specific. XNU (used by Apple platforms) is commonly described as hybrid. |
| Exokernel | Provides a very small layer that securely exposes hardware resources to applications or library OSes. | Flexibility and application-specific abstractions. | More complexity for application developers; mostly a research-oriented design. |

“Nanokernel” is also used in some contexts, but it is not a universally standardized top-level kernel category.

## 1.9 What is user mode vs kernel mode?

Modern processors provide privilege levels. Two commonly discussed execution modes are:

- **User mode:** Applications run with restricted privileges. They cannot directly execute privileged instructions or freely access protected kernel memory and devices.
- **Kernel mode:** The kernel runs with elevated privileges and can manage hardware and protected system resources.

A user program requests privileged services through a system call. Hardware and the OS enforce the transition and validate access.

## 1.10 What is a system call? Why is it needed?

A **system call** is a controlled interface through which a user-mode program requests a service from the kernel—for example, reading a file, creating a process, or communicating over a socket.

System calls are needed because applications must not be allowed to access privileged resources directly. The kernel validates the request, performs the operation, and returns a result or error.

## 1.11 System call vs library call

| System call | Library call |
|---|---|
| Enters the kernel to request an OS service. | Calls a function exposed by a library. |
| Involves a controlled user-to-kernel transition. | Usually executes in user space. |
| Example: `read()` at the OS interface level. | Example: `printf()` in the C standard library. |
| Provides access to kernel-managed functionality. | May do user-space work, call other library functions, or invoke one or more system calls. |

A library function is not necessarily a system call. For example, formatted output may be prepared in user space before data is written through a system call.

## 1.12 Interrupt vs trap vs exception

These terms describe events that transfer control to a handler. Exact terminology can vary by processor architecture.

| Event | Typical cause | Synchronous? |
|---|---|---|
| Interrupt | External hardware event, such as a timer or I/O completion. | Usually asynchronous relative to the current instruction stream. |
| Trap | Intentional synchronous transfer, often used for a system call or debugging breakpoint. | Synchronous. |
| Exception | Condition raised while executing an instruction, such as divide-by-zero or a page fault. | Synchronous. |

**Interview tip:** Explain the cause and timing; note that some architectures use “trap” and “exception” differently.

## 1.13 What is a bootstrap program?

A **bootstrap program** is the initial code that runs when a computer starts. Firmware (such as BIOS or UEFI) performs early hardware initialization and selects a boot device. A bootloader then locates and loads the OS kernel, which initializes its subsystems and starts the first user-space process or service manager.

The exact boot sequence depends on the hardware, firmware, bootloader, and OS.

## 1.14 What is a GUI?

A **Graphical User Interface (GUI)** lets users interact with a system through visual elements such as windows, icons, menus, and buttons. It can make common operations easier to discover than a command-line interface (CLI), where users enter text commands.

Examples include the Windows desktop, macOS desktop, and mobile interfaces on Android and iOS.

## 1.15 What is latency, and why does it matter?

**Latency** is the time between an event/request and the corresponding response. OS latency can refer to interrupt latency, scheduling latency, I/O latency, or application response time.

Low latency matters for interactive applications and real-time systems. Throughput and latency are different: a system can process many requests per second while still having high response time for an individual request.

## 1.16 What is reentrancy?

A **reentrant function** can be safely entered again before an earlier invocation has completed. This is useful when code may be called concurrently or interrupted and called again.

A reentrant function generally avoids unsafe shared mutable state, uses invocation-local state or properly synchronized shared state, and does not modify its own executable code. Reentrancy is related to, but not identical to, thread safety: a function can be thread-safe without being reentrant.

## 1.17 What is spooling?

**Spooling** (Simultaneous Peripheral Operations On-Line) queues data for a device that processes work more slowly or independently than the CPU. A common example is print spooling: applications submit print jobs to a queue, and the printer processes them in order.

Spooling allows an application to continue while the device handles queued work. The queue is often stored on disk rather than only in RAM.

## 1.18 What are overlays?

**Overlays** are a historical memory-management/program-design technique in which a program is divided into parts, and only the parts needed at a particular time are loaded into memory. Different parts reuse the same memory region.

Overlays helped run programs larger than the available physical memory, but required careful program design and are largely superseded by virtual memory in general-purpose systems.

---

## 1.19 Kernel vs shell

The **kernel** is the privileged core of the OS. It manages CPU scheduling, memory, devices, and other system resources. The **shell** is a user-facing command interpreter or interface that accepts user requests and starts programs or invokes OS services.

| Aspect | Kernel | Shell |
|---|---|---|
| Role | Core resource and protection manager | User interface / command interpreter |
| Runs with | Kernel privileges | Usually user-space privileges |
| Main job | Manage hardware and system resources | Interpret commands and launch programs |
| Examples | Linux kernel, Windows NT kernel | Bash, Zsh, PowerShell |

**Remember:** The kernel manages the system; the shell helps the user interact with it. A shell is not required for an OS to run, and a computer can have multiple shells.


---

# 2. Processes, threads, and IPC

## 2.1 What is a process?

A **process** is a program in execution, together with its execution state and the resources managed for it. A process normally has its own virtual address space and one or more threads.

A process typically includes:

- One or more threads of execution.
- A virtual address space.
- Open files or other OS-managed handles.
- Security credentials and resource limits.
- Scheduling and accounting information.

The OS stores process-management information in a **Process Control Block (PCB)** or an equivalent kernel data structure. It typically includes the process ID, state, saved CPU context, scheduling information, memory-management information, and resource/handle references.

**Implementation nuance:** In systems that schedule threads independently, some execution and scheduling state is stored in a **Thread Control Block (TCB)** or equivalent per-thread structure. The exact split between process-level and thread-level metadata is OS-specific.

## 2.2 What are the memory sections of a process?

A simplified process address space is commonly described using these sections:

| Section | Typical contents |
|---|---|
| Text / code | Executable instructions; commonly mapped read-only. |
| Data | Initialized global and static variables. |
| BSS | Zero-initialized or uninitialized global and static variables. |
| Heap | Dynamically allocated memory. |
| Stack | Function call frames, local variables, and return information for each thread. |

This is a conceptual layout. Real process address spaces also contain shared libraries, memory-mapped files, thread stacks, runtime areas, and kernel mappings where applicable.

## 2.3 What are the states in a process life cycle?

A common five-state model is:

1. **New:** The process is being created.
2. **Ready:** It is able to run but is waiting for CPU time.
3. **Running:** Its instructions are currently executing on a CPU.
4. **Waiting / Blocked:** It is waiting for an event, such as I/O completion or a lock becoming available.
5. **Terminated:** It has finished or has been stopped.

Typical transitions:

- New → Ready: admitted by the OS.
- Ready → Running: selected by the CPU scheduler.
- Running → Ready: preempted or its time slice expires.
- Running → Waiting: blocks for I/O, an event, or a resource.
- Waiting → Ready: the awaited event completes.
- Running → Terminated: exits or is terminated.


```text
                 dispatch
        Ready --------------> Running ---------> Terminated
          ^                      |                    exit
          |                      |
   preemption /                  | waits for I/O or event
   time-slice expiry             v
          +------------------ Waiting / Blocked
                                    |
                                    | event completes
                                    +---------------> Ready
```

Some OS models also include suspended states. A blocked process is not simply waiting for CPU time; it is waiting for an event.

## 2.4 What is a thread?

A **thread** is the smallest unit of execution scheduled by the OS (in common kernel-thread models). A process can contain multiple threads that execute independently while sharing the process's resources.

Each thread has its own:

- Thread ID and execution state.
- Program counter and CPU registers.
- Stack.
- Thread-local storage (where supported).

Threads in the same process commonly share:

- Virtual address space, including code, heap, and global data.
- Process-level resources such as open-file tables/handles.
- Other process attributes, subject to OS-specific rules.

Sharing makes communication efficient but introduces synchronization challenges. Some state, such as signal masks or thread-local data, is per-thread on many systems.

## 2.5 Process vs thread

| Process | Thread |
|---|---|
| Has its own virtual address space. | Shares its process's address space. |
| Provides a stronger isolation boundary. | A faulty thread can corrupt shared process memory. |
| Creation and switching often involve more resource-management overhead. | Creation and switching within a process are often cheaper. |
| Communicates with other processes using IPC. | Threads can communicate through shared memory, with synchronization. |
| Contains at least one thread. | Exists within a process. |

Do not claim that every thread context switch is always cheaper than every process switch. The actual cost depends on hardware, OS implementation, caches, address-space changes, and scheduler behavior.

## 2.6 What is multithreading? What are its benefits?

**Multithreading** means using multiple threads within one process. It is useful for separating independent activities, keeping interfaces responsive, overlapping I/O with computation, and using multiple CPU cores.

Benefits:

- Responsiveness: a UI thread can remain responsive while background work runs.
- Resource sharing: threads share process memory and handles.
- Lower overhead: thread creation and communication can be cheaper than separate processes.
- Parallelism: CPU-bound threads can run on separate cores.

Challenges include race conditions, deadlocks, contention, synchronization overhead, and nondeterministic execution order.

## 2.7 What is context switching?

A **context switch** occurs when the CPU stops executing one thread and starts or resumes another. The OS saves the outgoing thread's execution state (such as registers and program counter) and restores the incoming thread's state.

Context switching enables multitasking, but it has overhead: the CPU performs management work rather than application work, and caches or the TLB may become less effective after a switch.

### Process switch vs thread switch

- Switching between threads in the same process usually does not require changing the address space.
- Switching between processes often requires changing address-space context and may involve page-table-related work.
- The actual cost varies by architecture and OS; do not describe it as a fixed cost.

## 2.8 What is a zombie process? What is an orphan process?

- **Zombie process:** A process that has terminated but still has a process-table entry because its parent has not yet collected its exit status (for example, using `wait()` on Unix-like systems). It has finished execution and generally does not retain its normal memory or open resources, but its process ID/status entry remains.
- **Orphan process:** A running process whose parent has exited. On Unix-like systems, it is typically re-parented to a designated system process or subreaper.

A zombie is terminated; an orphan is still running. They are not the same thing.

## 2.9 What is cascading termination?

**Cascading termination** is a policy in which terminating a parent process also causes its child processes to be terminated. Whether this happens depends on the operating system and process-management policy. It is not universal; on Unix-like systems, child processes can generally continue after the parent exits and become orphans.

## 2.10 What happens when a process crashes?

When a process faults or terminates unexpectedly, the OS typically:

1. Detects the fault or termination event.
2. Stops the process or affected thread.
3. Releases process-owned resources such as memory mappings and file handles, subject to reference counting and shared-resource rules.
4. Records an exit status and makes it available to the parent or process supervisor.
5. May write diagnostic information, such as a core dump or crash log, depending on configuration.

The OS can reclaim resources, but it cannot guarantee that an application's external work is rolled back. For example, a file update or remote request may have been only partially completed.

## 2.11 What is process synchronization?

**Process synchronization** coordinates concurrent processes or threads that access shared data or resources. Its goal is to prevent race conditions and maintain correct state.

Key ideas:

- **Race condition:** The result depends on timing or interleaving of concurrent operations.
- **Critical section:** Code that accesses shared mutable state and must obey a synchronization policy.
- **Mutual exclusion:** At most one participant enters a protected critical section at a time.
- **Progress and bounded waiting:** Desirable properties that prevent unnecessary delay and indefinite postponement.

Processes may be independent (do not affect one another) or cooperating (share data or coordinate work). Synchronization is especially important for cooperating processes and threads.

## 2.12 What is IPC? What are the main IPC mechanisms?

**Inter-Process Communication (IPC)** allows processes to exchange data and coordinate their actions.

| Mechanism | How it works | Typical use |
|---|---|---|
| Pipes | Byte stream connecting processes. | Parent-child communication or shell pipelines. |
| Named pipes (FIFOs) | Pipe with a filesystem name, usable by unrelated processes with appropriate permissions. | Local process communication. |
| Message queues | OS-managed messages with boundaries and often priorities. | Structured asynchronous communication. |
| Shared memory | Processes map the same memory region. | High-throughput local data exchange; requires synchronization. |
| Semaphores | Synchronization primitive used to coordinate access or signal events. | Controlling access to shared resources. |
| Signals | Asynchronous notifications of events. | Notify a process of an event or request termination. |
| Sockets | Communication endpoints, locally or over a network. | Client-server communication. |

IPC is not limited to shared memory. It includes both shared-memory and message-passing approaches.

## 2.13 What is a pipe?

A **pipe** is an IPC mechanism that transfers a byte stream from one process to another. In a common shell pipeline, the output of one command becomes the input of the next.

An anonymous pipe is commonly used between related processes and is often unidirectional. Named pipes (FIFOs) have a name in the filesystem and can be used by unrelated processes. Exact read/write behavior depends on the OS and pipe type.

## 2.14 What is a socket?

A **socket** is a communication endpoint. Network sockets are commonly identified by an address, port, and transport protocol. Sockets can also support local communication, such as Unix domain sockets, which do not use IP addresses and TCP/UDP ports.

Common socket types include:

- **Stream sockets:** Usually used with TCP; provide a reliable, ordered byte stream.
- **Datagram sockets:** Usually used with UDP; preserve message boundaries but do not guarantee delivery or ordering.
- **Sequenced-packet sockets:** Preserve message boundaries and ordering, with semantics depending on the protocol.
- **Raw sockets:** Provide lower-level access to network protocols and are commonly restricted to privileged users.

## 2.15 What is a semaphore? Why is it used?

A **semaphore** is a synchronization primitive with an integer-like count, accessed through atomic operations. It is used to signal events or limit concurrent access to a finite number of resources.

The two fundamental operations are:

- **wait()** (also called P/down): Atomically decrements the count when allowed; otherwise blocks or waits.
- **signal()** (also called V/up): Atomically increments the count and may wake a waiting thread/process.

The exact initial value and blocking behavior depend on the semaphore implementation.

### Types of semaphores

- **Binary semaphore:** Has a value of 0 or 1; often used for signaling or single-resource coordination.
- **Counting semaphore:** Tracks multiple available instances of a resource, such as a pool of connections.

## 2.16 Mutex vs semaphore

| Mutex | Semaphore |
|---|---|
| Primarily protects a critical section through mutual exclusion. | Controls resource counts or signals events. |
| Commonly has ownership: the thread that locks it is expected to unlock it. | Typically has no ownership requirement; one thread may signal another. |
| Usually represents locked/unlocked state. | Has a counter, which may be binary or greater than one. |
| Best for protecting shared mutable data. | Useful for resource pools and producer-consumer coordination. |

A binary semaphore and a mutex are not interchangeable in every design. Mutex ownership and priority-inheritance behavior may be important in real-time systems.

## 2.17 What is a monitor?

A **monitor** is a high-level synchronization construct that encapsulates shared state and operations on that state.

It commonly provides:

- Mutual exclusion: only one thread executes monitor code at a time.
- Condition variables: threads can wait for a condition and be notified when it may have changed.

Monitors make synchronization easier to structure than manually coordinating low-level locks and condition variables. A waiting thread should normally re-check its condition after waking because notifications do not necessarily mean the condition is still true.

## 2.18 Explain the producer-consumer problem

The producer-consumer problem is a classic synchronization problem:

- Producers add items to a shared buffer.
- Consumers remove items from the buffer.
- Producers must wait when the buffer is full.
- Consumers must wait when the buffer is empty.
- Access to the buffer must be synchronized to prevent races.

A bounded-buffer solution commonly uses a mutex plus two counting semaphores: one for available slots and one for available items.

## 2.19 What is priority inversion?

**Priority inversion** occurs when a high-priority thread waits for a resource held by a lower-priority thread, while medium-priority work prevents the lower-priority thread from running and releasing the resource.

Common mitigations:

- **Priority inheritance:** Temporarily raises the lock-holder's priority to the priority of the blocked higher-priority thread.
- **Priority ceiling:** Assigns a resource a ceiling priority to control which tasks may enter its critical section.

Priority inversion is especially important in real-time systems.

---

## 2.20 What happens during `fork()`?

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

## 2.21 `fork()` vs `exec()`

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

# 3. CPU scheduling

## 3.1 What is CPU scheduling?

**CPU scheduling** is the OS activity of choosing a runnable thread/process to execute on a CPU. The short-term scheduler makes these decisions frequently.

Common scheduling objectives include:

- High CPU utilization and throughput.
- Low waiting time, turnaround time, and response time.
- Fairness and avoidance of starvation.
- Meeting deadlines in real-time systems.

These goals can conflict. The best policy depends on whether the system prioritizes throughput, interactivity, fairness, or deadlines.

## 3.2 Important scheduling measurements

| Metric | Meaning |
|---|---|
| CPU utilization | Percentage of time the CPU is doing useful work. |
| Throughput | Number of processes/jobs completed per unit time. |
| Turnaround time | Completion time − arrival time. |
| Waiting time | Total time spent waiting in the ready queue. |
| Response time | First time scheduled − arrival time. |
| Deadline miss | A real-time task completes after its required deadline. |

**Do not confuse response time with turnaround time:** response time measures time until the first response/CPU service, while turnaround measures time until completion.

## 3.3 Preemptive vs non-preemptive scheduling

- **Preemptive:** The OS can interrupt a running task and give the CPU to another task, for example when a time slice expires or a higher-priority task becomes ready.
- **Non-preemptive:** Once a task gets the CPU, it continues until it exits, blocks, or voluntarily yields it.

Preemption can improve responsiveness but adds context-switching and synchronization complexity.

## 3.4 What are the types of OS schedulers?

- **Long-term scheduler:** Controls which jobs are admitted into the system; affects the degree of multiprogramming.
- **Short-term scheduler (CPU scheduler):** Selects the next ready thread/process to run.
- **Medium-term scheduler:** May suspend and later resume processes, often to manage memory pressure or system load.

Not every modern OS exposes these as separate components in the same textbook form.

## 3.5 Common CPU scheduling algorithms

### First Come, First Served (FCFS)

- Runs tasks in arrival order.
- Normally non-preemptive.
- Simple to implement with a FIFO queue.
- Can cause the **convoy effect**: short tasks wait behind a long CPU-bound task.
- It does not inherently cause starvation in a normal finite queue, but it can produce poor response times.

### Shortest Job First (SJF)

- Selects the ready process with the shortest predicted next CPU burst.
- Usually described as non-preemptive.
- Minimizes average waiting time under ideal assumptions when burst lengths are known.
- Exact future CPU bursts are not generally known, so systems estimate them.
- Long jobs may starve if short jobs keep arriving.

### Shortest Remaining Time First (SRTF)

- Preemptive form of SJF.
- Runs the task with the least remaining predicted CPU time.
- Can improve average waiting time but may cause frequent preemption and starvation of long jobs.

### Priority scheduling

- Chooses the ready task with the highest priority.
- Can be preemptive or non-preemptive.
- Low-priority tasks may starve.
- **Aging** gradually increases the priority of tasks that have waited for a long time.

### Round Robin (RR)

- Preemptive algorithm designed for time-sharing.
- Each ready task receives a fixed time slice called a **time quantum**.
- When its quantum expires, the task is moved to the back of the ready queue if it is still runnable.

**Effect of time quantum:**

- Too small: excessive context-switch overhead.
- Too large: behavior approaches FCFS and interactive response can worsen.
- A useful quantum balances responsiveness and overhead; there is no universally optimal value.

### Multi-Level Feedback Queue (MLFQ)

- Maintains multiple ready queues with different priorities and often different time quanta.
- Moves tasks between queues based on their observed behavior and CPU usage.
- Often favors short or interactive tasks while allowing CPU-bound work to progress at lower priorities.
- Requires careful rules for promotion, demotion, and aging to avoid starvation.

## 3.6 What are starvation and aging?

- **Starvation:** A task waits indefinitely or for an unreasonably long time because other tasks continually receive the resource first.
- **Aging:** A scheduling technique that gradually increases the priority of waiting tasks so they eventually receive CPU time.

Starvation can occur in priority scheduling and SJF/SRTF under sustained arrivals of preferred work.

---

# 4. Memory management

## 4.1 What is virtual memory?

**Virtual memory** gives each process a virtual address space that is translated by hardware and the OS into physical memory addresses. It provides isolation, protection, and a convenient address-space abstraction.

Benefits include:

- Processes are isolated from one another.
- Programs do not need to know where their data resides in physical RAM.
- Only required pages need to be resident in RAM at a given time.
- The OS can map files and shared memory into address spaces.

Some virtual pages may be backed by files or swap/pagefile storage, but virtual memory is not simply “RAM plus disk.” Disk is much slower than RAM, and heavy paging can severely degrade performance.

## 4.2 Main memory vs secondary memory

| Main memory (typically RAM) | Secondary storage |
|---|---|
| Holds instructions and data currently needed by running programs. | Stores data persistently, including files and program binaries. |
| Directly addressable by the CPU through the memory hierarchy. | Data must generally be read into memory or memory-mapped before CPU use. |
| Much faster and more expensive per byte. | Slower and less expensive per byte. |
| DRAM is volatile: its contents are lost when power is removed. | SSDs and hard disks are non-volatile. |
| Usually smaller in capacity. | Usually larger in capacity. |

“Primary memory” can refer more broadly to memory such as RAM and ROM; in everyday OS discussions, main memory usually means RAM.

## 4.3 What is paging?

**Paging** divides a virtual address space into fixed-size **pages** and physical memory into equal-size **frames**. A page table maps virtual page numbers to physical frame numbers and stores protection/status information.

Advantages:

- Allows non-contiguous physical allocation.
- Simplifies allocation and supports virtual memory.
- Avoids external fragmentation in ordinary fixed-size page allocation.

Disadvantage: paging can cause internal fragmentation, especially in the final partially used page.

## 4.4 What is segmentation?

**Segmentation** divides an address space into variable-sized logical regions, such as code, data, and stack. A segment table stores information such as each segment's base and limit.

Segmentation reflects logical program structure, but variable-sized allocation can cause external fragmentation. Modern general-purpose systems commonly rely primarily on paging, sometimes with limited or specialized segmentation support.

### Paging vs segmentation

| Paging | Segmentation |
|---|---|
| Divides memory into fixed-size pages. | Divides a program into variable-size logical segments. |
| Usually transparent to the programmer. | Represents logical units such as code, data, or stack. |
| Uses page tables. | Uses segment tables. |
| Can cause internal fragmentation. | Can cause external fragmentation. |
| Physical frames are fixed size and equal to page size. | Segment sizes vary. |

## 4.5 Page size vs frame size

- A **page** is a fixed-size block of virtual memory.
- A **frame** is a fixed-size block of physical memory.
- In a conventional paging system, page size and frame size are equal so that one page fits into one frame.

Systems may support multiple page sizes, such as base pages and huge pages.

## 4.6 What is demand paging?

**Demand paging** loads a page into physical memory only when it is first needed, rather than loading every page in advance.

Typical page-fault flow:

1. A process references a virtual page that is not currently resident.
2. The CPU raises a page-fault exception and transfers control to the OS.
3. The OS checks whether the address is valid and whether the access is permitted.
4. If the access is invalid, the OS reports an error (often terminating the process or delivering a signal).
5. If valid, the OS obtains a free frame or selects a victim page for replacement.
6. The required page is read from its backing store, if necessary.
7. The OS updates the page table/TLB state and resumes the faulting instruction.

A page fault is not necessarily an error. It is a normal part of demand-paged virtual memory.

## 4.7 What is a page replacement algorithm?

When a page fault occurs and no free frame is available, the OS may need to choose a resident page to evict.

| Algorithm | Replacement rule | Strengths / limitations |
|---|---|---|
| FIFO | Evict the page that has been in memory the longest. | Simple; can suffer from Belady's anomaly. |
| LRU | Evict the page that has not been used for the longest time in the past. | Uses recency as a predictor; exact implementation can be costly. |
| Optimal (MIN) | Evict the page whose next use is farthest in the future. | Produces the minimum possible page faults for a known reference string; not implementable in general because future references are unknown. |

LRU and Optimal are stack algorithms and do not suffer from Belady's anomaly. Practical systems often use approximations to LRU rather than perfect LRU tracking.

## 4.8 What is Belady's anomaly?

**Belady's anomaly** is the counterintuitive situation in which increasing the number of page frames increases the number of page faults.

It can occur with FIFO page replacement because FIFO does not maintain the stack property. It does not occur with stack algorithms such as LRU and Optimal.

## 4.9 What is a Translation Lookaside Buffer (TLB)?

A **TLB** is a small, fast cache in or near the memory-management hardware that stores recent virtual-to-physical address translations.

- **TLB hit:** The translation is found quickly in the TLB.
- **TLB miss:** The hardware or OS must consult the page table (and may then cache the translation).

The TLB reduces the cost of address translation. A TLB miss is not the same as a page fault: the page may be resident in RAM even when its translation is not cached.

## 4.10 What is thrashing?

**Thrashing** occurs when the system spends an excessive amount of time handling page faults and moving pages between RAM and backing storage instead of executing useful application work.

Common cause: the active working sets of processes exceed available physical memory. Symptoms include high paging activity, poor throughput, and low useful CPU utilization.

Possible responses include reducing the number of active processes, allocating more memory, improving locality, or using working-set/page-fault-frequency control policies.

## 4.11 What is copy-on-write (COW)?

**Copy-on-write** allows multiple processes or mappings to share the same physical page while it remains unchanged. When one participant attempts to modify the page, the OS creates a private copy for that participant.

Common uses include:

- Process creation after `fork()` on Unix-like systems.
- Memory-mapped files and shared mappings.
- File-system snapshots and storage implementations.

COW saves memory and avoids unnecessary copying, but a write to a shared read-only COW page causes additional work and may trigger a page fault.

## 4.12 Internal vs external fragmentation

- **Internal fragmentation:** Allocated memory contains unused space inside the allocated block. Example: a process needs 6 KB but receives an 8 KB allocation unit.
- **External fragmentation:** Free memory exists but is split into separate non-contiguous holes, so a large contiguous request cannot be satisfied.

Paging avoids external fragmentation in physical frame allocation but may still have internal fragmentation. Variable-sized contiguous allocation and segmentation can suffer from external fragmentation.

## 4.13 How does the OS protect memory between processes?

The OS and hardware work together:

- Each process receives a protected virtual address space.
- Page tables map virtual addresses and record permissions such as read, write, and execute.
- The Memory Management Unit (MMU) checks translations and access permissions.
- User/kernel privilege levels restrict access to kernel memory and privileged operations.
- Shared memory is mapped deliberately with explicit access permissions.

An invalid or unauthorized access typically causes a fault that the OS handles.

---

# 5. Deadlocks

## 5.1 What is a deadlock?

A **deadlock** is a situation in which a group of processes or threads are permanently blocked because each is waiting for a resource or event that can only be provided by another member of the group.

Example: Thread A holds Lock 1 and waits for Lock 2, while Thread B holds Lock 2 and waits for Lock 1.

## 5.2 What are the four necessary conditions for deadlock?

All four Coffman conditions must hold simultaneously for a deadlock to be possible:

1. **Mutual exclusion:** At least one resource is non-shareable.
2. **Hold and wait:** A process holds one resource while waiting for another.
3. **No preemption:** Resources cannot be forcibly taken away; they must be released voluntarily.
4. **Circular wait:** A cycle exists in which each process waits for a resource held by the next process.

## 5.3 Deadlock prevention

Prevention ensures that at least one of the four necessary conditions cannot hold.

Examples:

- Reduce mutual exclusion where safe by making resources shareable.
- Require processes to request all needed resources together, or require them to release held resources before requesting more, to break hold-and-wait.
- Allow preemption for suitable resource types.
- Impose a global ordering on locks/resources and require requests to follow that order, preventing circular wait.

Each approach has trade-offs, such as lower utilization, reduced concurrency, or implementation complexity.

## 5.4 Deadlock avoidance

Avoidance examines resource-allocation requests and grants them only when the resulting system state remains **safe**—that is, there is some order in which all processes can finish.

The **Banker's algorithm** is a classic example. It requires advance information about maximum resource demands, which can be difficult to obtain in general-purpose systems.

## 5.5 Deadlock detection and recovery

- **Detection:** Allow resource requests and periodically or selectively check whether a deadlock has occurred. Resource-allocation graphs or detection algorithms can be used, depending on the resource model.
- **Recovery:** Break the deadlock by terminating one or more processes, rolling back work, or preempting resources where safe.

Detection differs from prevention: prevention blocks a necessary condition; detection permits the possibility and then identifies deadlocks.

---

## 5.6 Banker's algorithm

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

# 6. File systems and storage

## 6.1 What is an inode?

In Unix-like file systems, an **inode** is a data structure containing metadata about a file. It commonly stores:

- File type and permissions.
- Owner and group IDs.
- File size.
- Timestamps.
- Link count.
- References to the file's data blocks or extents.

The filename is generally stored in a directory entry, which maps a name to an inode number. The inode does not normally store the filename itself.

## 6.2 Hard link vs symbolic (soft) link

| Hard link | Symbolic link (soft link) |
|---|---|
| Another directory entry referencing the same inode. | A separate filesystem object containing a path to another object. |
| Both names refer to the same underlying file data. | Resolving the link follows the stored path. |
| Usually cannot cross file-system boundaries. | Can point across file-system boundaries. |
| Usually cannot be created for directories by ordinary users. | Can point to files or directories. |
| Data remains accessible while at least one hard link exists and no other reference rules prevent reclamation. | Can become dangling if the target path is removed or renamed. |

These details describe common Unix-like file systems; behavior differs across file systems and operating systems.

## 6.3 What is RAID? What are common RAID levels?

**RAID (Redundant Array of Independent Disks)** combines multiple drives to improve performance, availability, or both. The exact benefit depends on the RAID level and implementation.

| Level | Technique | Fault tolerance | Main trade-off |
|---|---|---|---|
| RAID 0 | Striping across drives. | None. | High performance/capacity efficiency, but any drive failure can lose the array. |
| RAID 1 | Mirroring. | Can survive a drive failure in a mirror, depending on layout. | Good redundancy; usable capacity is reduced. |
| RAID 5 | Block-level striping with distributed single parity. | Can tolerate one drive failure. | Write penalty; rebuilds can be stressful and risky. |
| RAID 6 | Striping with distributed double parity. | Can tolerate two drive failures. | More parity overhead and write cost than RAID 5. |
| RAID 10 (1+0) | Striping across mirrored pairs. | Depends on which drives fail; can survive multiple failures if they are in different mirror pairs. | Strong performance and redundancy, but higher drive-capacity cost. |

RAID 2, 3, and 4 are historical or uncommon in modern general-purpose deployments. RAID is not a substitute for backups: accidental deletion, corruption, ransomware, and site-level failures can still affect a RAID array.

---

# 7. Multiprocessor and clustered systems

## 7.1 What is Symmetric Multiprocessing (SMP)?

**SMP** is a multiprocessor architecture in which multiple comparable processors share the same main memory and OS, and each processor can run OS or application work. The OS schedules work across the available CPUs.

SMP improves concurrency and throughput, but performance is limited by shared-memory bandwidth, synchronization, and contention. Traditional SMP descriptions often assume uniform memory access; modern systems may have more complex memory topologies.

## 7.2 What is NUMA? How is it different from SMP?

**NUMA (Non-Uniform Memory Access)** is an architecture in which memory is physically distributed among processor sockets or nodes. A CPU can access local memory faster than remote memory attached to another node.

| NUMA | Traditional UMA-style SMP |
|---|---|
| Memory access time depends on whether memory is local or remote. | Memory access latency is approximately uniform from each CPU. |
| Designed to scale to larger multiprocessor systems. | Simpler shared-memory model for smaller systems. |
| Performance depends on data locality and placement. | Data placement is less sensitive to CPU locality. |

SMP and NUMA are not strict opposites: NUMA machines can still be symmetric multiprocessor systems in other respects. The key distinction is memory-access topology.

## 7.3 What is asymmetric clustering?

In **asymmetric (active-passive) clustering**, one node actively runs the workload while another node remains available as a standby, ready to take over if the active node fails. This can improve availability, but the standby may not contribute much application throughput while idle.

In a symmetric (active-active) cluster, multiple nodes actively run workloads and may provide failover capacity for one another.

---

# 8. Real-time operating systems

## 8.1 What is an RTOS?

A **Real-Time Operating System (RTOS)** is designed to provide predictable timing behavior and respond to events within defined deadlines. Correctness depends not only on the result but also on when the result is produced.

Common categories:

- **Hard real-time:** Missing a deadline is considered a system failure.
- **Firm real-time:** A result delivered after its deadline has no value, but occasional misses may be tolerated.
- **Soft real-time:** Missing a deadline degrades quality, but the result may still be useful.

Examples of real-time applications include industrial control, automotive braking/control systems, avionics, and some medical devices. The application requirements determine whether hard, firm, or soft real-time guarantees are needed.

---

# 9. Caching and cache design

## 9.1 Cache memory: CPU cache vs OS page cache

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

## 9.2 LRU cache — C++ implementation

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

## 9.3 LFU cache — C++ implementation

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

# Appendix A — Networking: TCP vs UDP

This is a networking topic rather than an OS concept, but it is commonly asked alongside OS and systems questions.

| TCP | UDP |
|---|---|
| Connection-oriented. | Connectionless. |
| Reliable, ordered byte stream. | Best-effort datagrams; delivery and ordering are not guaranteed. |
| Uses acknowledgements and retransmission to provide reliability. | Does not provide built-in retransmission or ordering. |
| Provides flow control and congestion control. | Provides no built-in transport-level flow or congestion control equivalent to TCP. |
| No application-visible message boundaries. | Preserves datagram boundaries. |
| Common for web traffic, SSH, and many database connections. | Common for DNS, real-time media, gaming, and other latency-sensitive or message-oriented traffic. |

**Key point:** UDP is not inherently “faster” in every application. It has less built-in protocol machinery, but the application must handle any reliability, ordering, congestion, or rate-control needs it requires.

---

# Appendix B — Java collections: HashMap vs TreeMap

This is a Java collections topic, not an OS topic. It is included because it commonly appears in software engineer interviews.

| Feature | `HashMap` | `TreeMap` |
|---|---|---|
| Internal structure | Hash table (buckets; collision handling implementation-dependent). | Red-black tree. |
| Ordering | No guaranteed iteration order. | Keys are sorted by natural ordering or a supplied `Comparator`. |
| Basic get/put/remove | Average O(1); worst case can be worse due to collisions/resizing behavior. | O(log n). |
| Range queries | Not directly supported as an ordered-map operation. | Supports operations such as `subMap`, `headMap`, and `tailMap`. |
| Null keys | Allows one null key. | Natural ordering generally does not allow null keys; a custom comparator may define null handling. |
| Thread safety | Not thread-safe by default. | Not thread-safe by default. |

### How does a HashMap work?

1. The key's `hashCode()` is used to compute a hash value.
2. The hash determines a bucket index in the internal table.
3. If the bucket is empty, the entry is stored there.
4. If a collision occurs, the map checks keys using `equals()` and stores/locates the entry within that bucket.
5. When the table becomes sufficiently full, it resizes and redistributes entries.

In modern Java implementations, heavily-collided buckets may be treeified under certain conditions. Do not assume a HashMap always has strict O(1) worst-case operations. Correct `equals()` and `hashCode()` implementations are essential.

### How does a TreeMap work?

A `TreeMap` stores entries in a self-balancing red-black tree. Each insertion, lookup, or deletion follows the ordering relation and takes O(log n) time. Its keys remain sorted, enabling efficient ordered and range-based operations.

---

# Appendix C — Sorting algorithms: complexity reference

Complexities below describe common implementations. “Space” means auxiliary space and may exclude the input array. Stability and exact complexity can depend on the implementation.

| Algorithm | Best time | Average time | Worst time | Typical auxiliary space | Stable? | In-place? |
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

Where:

- `n` = number of elements.
- `k` = value range or radix/base-related parameter, depending on the algorithm.
- `d` = number of digit passes in radix sort.

### Fast selection guide

- Nearly sorted, small input: insertion sort can be effective.
- General-purpose stable sorting: merge sort or TimSort-style algorithms.
- In-place comparison sorting with good average performance: quicksort variants.
- Guaranteed O(n log n) time and O(1) auxiliary array space: heapsort.
- Bounded integer keys: counting or radix sort may beat comparison-sorting lower bounds.

**Important:** Comparison-based sorting has a lower bound of Ω(n log n) comparisons in the general case. Non-comparison sorts can do better when their input assumptions (such as bounded integer keys) apply.

---

# 10. Rapid revision sheet

Use this section for a fast pass just before an interview.

| Topic | One-line recall |
|---|---|
| OS | Manages hardware/resources and provides abstractions and services to applications. |
| Kernel vs shell | Kernel manages resources; shell provides a user interface / command interpreter. |
| `fork()` vs `exec()` | Create a child process vs replace the current process image. |
| Banker's algorithm | Deadlock avoidance by granting requests only when the resulting state is safe. |
| CPU cache vs page cache | Hardware cache for CPU data/instructions vs OS-managed cache of file data. |
| LRU vs LFU | Evict least recently used vs least frequently used (often LRU tie-break). |
| Kernel | Privileged core of the OS. |
| System call | Controlled user-to-kernel request for an OS service. |
| User mode | Restricted execution for applications. |
| Kernel mode | Privileged execution for OS code. |
| Process | Program in execution with its own resources/address space. |
| Thread | Execution path within a process; shares process resources. |
| Context switch | Save one thread's CPU state and restore another's. |
| IPC | Mechanisms for processes to exchange data or coordinate. |
| Mutex | Ownership-based mutual-exclusion lock. |
| Semaphore | Counter-based synchronization/signaling primitive. |
| Monitor | Encapsulates shared state, mutual exclusion, and condition waiting. |
| FCFS | Arrival order; simple, but can cause convoy effect. |
| SJF | Shortest predicted CPU burst first; can starve long jobs. |
| SRTF | Preemptive SJF. |
| Round Robin | Each runnable task gets a time quantum. |
| Aging | Raises priority of tasks that have waited too long. |
| Virtual memory | Per-process virtual address space translated to physical memory. |
| Page fault | Fault/exception when a page needs OS handling; not always an error. |
| TLB | Cache of recent virtual-to-physical translations. |
| Thrashing | Excessive paging leaves little time for useful execution. |
| COW | Share pages until a write requires a private copy. |
| Internal fragmentation | Wasted space inside an allocated block. |
| External fragmentation | Free space split into non-contiguous holes. |
| Deadlock | Tasks wait forever on resources held by one another. |
| RAID 0 | Striping, no redundancy. |
| RAID 1 | Mirroring. |
| RAID 5 | Distributed single parity; tolerates one drive failure. |
| RAID 6 | Distributed double parity; tolerates two drive failures. |
| Inode | File metadata and data-block references; name is in directory entry. |
| Hard link | Another name for the same inode. |
| Symbolic link | Separate object storing a path to a target. |
| TCP | Reliable, ordered byte stream. |
| UDP | Best-effort datagrams with message boundaries. |
| HashMap | Hash table; average O(1) basic operations. |
| TreeMap | Red-black tree; ordered keys and O(log n) basic operations. |

## High-value facts to memorize

- The four deadlock conditions: **mutual exclusion, hold and wait, no preemption, circular wait**.
- The five common process states: **new, ready, running, waiting/blocked, terminated**.
- Semaphore operations: **wait and signal**.
- Page/frame sizes are equal in conventional paging.
- FIFO can show Belady's anomaly; LRU and Optimal do not.
- A TLB miss is not necessarily a page fault.
- A zombie has terminated; an orphan is still running.
- Round Robin's time quantum trades off responsiveness against context-switch overhead.
- RAID improves availability/performance depending on level; it does not replace backups.

---

# 11. Common interview traps

1. **“A process is a program.”** More precisely, a process is a program in execution plus its state and managed resources.
2. **“Threads have separate memory.”** Threads in the same process share the process address space, but each has its own stack and CPU execution state.
3. **“A page fault means invalid memory.”** Not necessarily. A valid page may simply not be resident.
4. **“A TLB miss is a page fault.”** No. A TLB miss means the translation was not cached; the page may still be in RAM.
5. **“More frames always means fewer page faults.”** Not for every replacement policy; FIFO can exhibit Belady's anomaly.
6. **“FCFS causes starvation when the first job is long.”** The usual issue is the convoy effect and poor response time, not inherent starvation in a finite FIFO queue.
7. **“A zombie still holds all its resources.”** It has terminated; typically only a small process-table entry and exit status remain until reaped.
8. **“A parent always kills its children when it exits.”** This is OS-policy dependent and is not generally true on Unix-like systems.
9. **“A binary semaphore is the same as a mutex.”** Both can coordinate access, but ownership and intended semantics differ.
10. **“UDP is always faster than TCP.”** UDP has less built-in machinery, but application-level reliability and congestion handling may be required.
11. **“RAID is a backup.”** RAID does not protect against all forms of data loss, deletion, corruption, or site failure.
12. **“Multiprogramming means parallel execution.”** On a single CPU, it is typically interleaved execution; parallelism requires multiple execution units.


# 12. Self-test and revision cadence

## 12.1 One-minute self-test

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

## 12.2 Suggested revision cadence

- **First pass:** Read the interview answers and make sure you can explain every term.
- **Same day:** Hide the notes and answer the self-test prompts aloud.
- **Next day:** Revise comparison tables and redraw the process-state and page-fault flows.
- **After 3–7 days:** Reimplement LRU and LFU from memory, then test updates, misses, eviction, and zero capacity.
- **Before the interview:** Review the rapid-revision sheet and common interview traps.

## 12.3 How to structure an interview answer

For most OS questions, use this four-part response:

1. **Definition:** State what the concept is in one sentence.
2. **Mechanism:** Explain how it works in two or three steps.
3. **Trade-off:** Mention the main benefit and cost or limitation.
4. **Example:** Give a practical example from an application, server, or operating system.

This structure keeps answers clear, technically accurate, and easy to extend when the interviewer asks follow-up questions.

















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



