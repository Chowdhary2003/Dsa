# Operating Systems Interview Notes

**Audience:** Software engineers and developers  
**Purpose:** Interview preparation, concept learning, and fast revision

> These notes consolidate repeated questions, correct common misconceptions, and group related concepts. The main guide focuses on operating systems. Networking and Java/data-structure topics are kept in separate sections because they often appear alongside OS questions in software engineering interviews.

## How to use these notes

1. **Learn by topic:** Read the concept, then explain it aloud without looking.
2. **Revise with comparisons:** Pay special attention to the tables; interviewers often ask for differences.
3. **Practice trade-offs:** For algorithms and mechanisms, explain when they are useful and what they cost.
4. **Use the quick revision sheet:** Review it before an interview, then revisit any topic you cannot explain clearly.

## Contents

- [1. OS fundamentals](#1-os-fundamentals)
- [2. Processes, threads, and IPC](#2-processes-threads-and-ipc)
- [3. CPU scheduling](#3-cpu-scheduling)
- [4. Memory management](#4-memory-management)
- [5. Deadlocks](#5-deadlocks)
- [6. File systems and storage](#6-file-systems-and-storage)
- [7. Multiprocessor and clustered systems](#7-multiprocessor-and-clustered-systems)
- [8. Real-time operating systems](#8-real-time-operating-systems)
- [9. Networking: TCP vs UDP](#9-networking-tcp-vs-udp)
- [10. Java collections: HashMap vs TreeMap](#10-java-collections-hashmap-vs-treemap)
- [11. Sorting algorithms: complexity reference](#11-sorting-algorithms-complexity-reference)
- [12. Quick revision sheet](#12-quick-revision-sheet)
- [13. Common interview traps](#13-common-interview-traps)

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

# 9. Networking: TCP vs UDP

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

# 10. Java collections: HashMap vs TreeMap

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

# 11. Sorting algorithms: complexity reference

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

# 12. Quick revision sheet

Use this section for a fast pass just before an interview.

| Topic | One-line recall |
|---|---|
| OS | Manages hardware/resources and provides abstractions and services to applications. |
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

# 13. Common interview traps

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

## A simple structure for answering interview questions

For most OS questions, use this four-part response:

1. **Definition:** State what the concept is in one sentence.
2. **Mechanism:** Explain how it works in two or three steps.
3. **Trade-off:** Mention the main benefit and cost or limitation.
4. **Example:** Give a practical example from an application, server, or operating system.

This structure keeps answers clear, technically accurate, and easy to extend when the interviewer asks follow-up questions.
