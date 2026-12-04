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


