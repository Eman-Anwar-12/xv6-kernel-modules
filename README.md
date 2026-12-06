# xv6 Kernel Modules

<p align="center">
  <b>Extending the MIT xv6-RISC-V Operating System</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/OS-xv6--RISC--V-blue">
  <img src="https://img.shields.io/badge/Language-C-orange">
  <img src="https://img.shields.io/badge/Architecture-RISC--V-green">
  <img src="https://img.shields.io/badge/Modules-15-purple">
</p>

## Project Overview

This project extends the educational MIT xv6-RISC-V operating system with 15 kernel modules and enhancements.

The project covers practical operating system concepts, including process management, CPU scheduling, memory management, inter-process communication, synchronization, resource monitoring, and application recovery.

It is developed in C and runs on the RISC-V architecture using the QEMU emulator.

## Implemented Modules

### Process Management and Scheduling

1. **System Call Tracing** – Tracks system calls made by processes and displays tracing information for debugging.
2. **Priority-Based Scheduling** – Allows processes to use assigned priorities for priority-based scheduling.
3. **Process Information** – Retrieves process details such as PID, name, state, and priority.

### Memory Management

4. **Memory Information** – Reports physical memory information, including available memory.
5. **Copy-on-Write Fork** – Allows parent and child processes to initially share memory pages. A separate copy is created when a process attempts to modify a shared page. Reference counting helps manage shared physical pages.

### System Resource Management

6. **CPU Usage Tracking** – Tracks CPU timer ticks to provide information about processor usage.
7. **Disk I/O Statistics** – Tracks disk read and write operations.
8. **Filesystem Information** – Reports filesystem usage, including used and free blocks.
9. **File Descriptor Information** – Reports open file descriptors for processes.

### Inter-Process Communication and Kernel Events

10. **IPC Statistics** – Tracks bytes written to and read from pipes.
11. **Kernel Event Logger** – Records process events such as process creation and termination.

### Synchronization

12. **Kernel Semaphore** – Provides semaphore initialization, wait, and signal operations to coordinate access to shared resources.
13. **Reader-Writer Lock** – Supports shared access for readers and exclusive access for writers.
14. **Priority Inheritance Mutex** – Implements mutex synchronization with priority inheritance to help prevent priority inversion.

### Application Recovery

15. **Application Checkpoint Recovery** – Demonstrates saving application state in checkpoints and recovering from a saved state.

## Technologies Used

- C Programming Language
- MIT xv6-RISC-V
- RISC-V Architecture
- Ubuntu / WSL
- QEMU Emulator
- RISC-V GNU Toolchain
- Make
- Git and GitHub

## Project Requirements

- Ubuntu or Windows Subsystem for Linux (WSL)
- RISC-V GNU Compiler Toolchain
- QEMU for RISC-V
- Make
- Git

## Installation and Setup

Clone the repository:

```bash
git clone -b eman-xv6-modules https://github.com/Eman-Anwar-12/xv6-kernel-modules.git
cd xv6-kernel-modules
```

Build the operating system:

```bash
make clean
make
```

Run xv6 using QEMU:

```bash
make qemu
```

## Testing

Run the following commands inside the xv6 shell:

| Module | Test Command / Verification |
|---|---|
| System Call Tracing | `trace 1 ls` |
| Priority Scheduling | `setpriority 5` |
| Process Information | `getprocs` |
| Memory Information | `meminfo` |
| Copy-on-Write Fork | `usertests` |
| CPU Usage | `getcpu` |
| Disk I/O Statistics | `diskinfo` |
| Filesystem Information | `fsinfo` |
| File Descriptor Information | `fdinfo` |
| IPC Statistics | `ipcinfo` |
| Kernel Event Logger | `klog` |
| Kernel Semaphore | Boot-time output |
| Reader-Writer Lock | Boot-time output |
| Priority Inheritance Mutex | `pimutextest` |
| Application Checkpoint Recovery | `recoverytest` |

**Note:** Semaphore and Reader-Writer Lock operations are demonstrated during kernel startup. Copy-on-Write is integrated into fork and virtual-memory implementation; `usertests` provides broader functional verification.

## Learning Objectives

- Understand xv6 kernel architecture and system calls.
- Explore process scheduling and process management.
- Implement memory-management techniques.
- Understand inter-process communication.
- Practice synchronization using semaphores, locks, and mutexes.
- Monitor operating system resources.
- Build and test kernel-level features using QEMU.

## Repository

**GitHub:** https://github.com/Eman-Anwar-12/xv6-kernel-modules

## Author

**Eman Anwar**

Computer Science Student
