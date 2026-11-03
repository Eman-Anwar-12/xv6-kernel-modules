# xv6 Kernel Modules

## Project Overview
This project extends the MIT xv6-RISC-V operating system by implementing 10 additional kernel modules. These modules provide enhanced process management, system monitoring, memory tracking, and resource management features.

## Implemented Kernel Modules

1. **System Call Tracing** – Tracks system calls made by processes.
2. **Priority-Based Scheduler** – Supports process scheduling based on priority.
3. **Process Monitoring** – Displays process information such as PID, name, state, and priority.
4. **Memory Usage Monitoring** – Reports available physical memory.
5. **CPU Usage Monitoring** – Tracks CPU timer ticks for processes.
6. **Disk I/O Monitoring** – Counts disk read and write requests.
7. **Filesystem Usage Monitoring** – Reports used, free, and total filesystem blocks.
8. **IPC Monitoring** – Tracks bytes written to and read from pipes.
9. **Kernel Event Logger** – Records process creation and termination events.
10. **Process Resource Manager** – Reports open file descriptors for the current process.

## Technologies Used

- C Programming Language
- RISC-V Architecture
- xv6-RISC-V Operating System
- Ubuntu / WSL
- QEMU Emulator
- Git and GitHub

## Requirements

- Ubuntu or WSL
- RISC-V GNU Toolchain
- QEMU
- Make
- Git

## Build and Run

Clone the repository:

```bash
git clone -b eman-xv6-modules https://github.com/Eman-Anwar-12/xv6-kernel-modules.git
```

Navigate to the project:

```bash
cd xv6-riscv
```

Build xv6:

```bash
make clean
make
```

Run xv6:

```bash
make qemu
```

## Testing Modules

Run these commands inside the xv6 shell:

| Module | Test Command |
|---|---|
| System Call Tracing | `trace 32 cat README` |
| Priority Scheduler | `setpriority 5` |
| Process Monitoring | `getprocs` |
| Memory Monitoring | `meminfo` |
| CPU Monitoring | `getcpu` |
| Disk I/O Monitoring | `diskinfo` |
| Filesystem Monitoring | `fsinfo` |
| IPC Monitoring | `ipcinfo` |
| Kernel Event Logger | `klog` |
| Resource Manager | `fdinfo` |

## Project Objectives

- Understand xv6 kernel architecture.
- Learn how system calls work.
- Explore process and memory management.
- Monitor system resources.
- Gain practical experience with operating system development.

## Author

**Eman Anwar**

Computer Science Student

GitHub: [Eman-Anwar-12](https://github.com/Eman-Anwar-12)

## Acknowledgment

Based on the MIT xv6-RISC-V educational operating system.
