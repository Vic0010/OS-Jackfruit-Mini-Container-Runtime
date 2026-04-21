# OS Jackfruit Mini Container Runtime

## Team Information

### Team Members

* Name: Kundan V
  SRN: PES1UG24CS243
* Name: Vikas R
  SRN: PES1UG24915

---

## Project Overview

This project implements a lightweight Linux container runtime in C with a long-running parent supervisor and a Linux kernel module for memory monitoring.

The system is divided into two major parts:

### 1. User-Space Runtime (`engine.c`)

This handles:

* Starting and managing multiple containers
* Maintaining metadata for each container
* CLI commands such as `start`, `run`, `ps`, `logs`, and `stop`
* Logging container output using a bounded-buffer producer-consumer model
* UNIX domain socket IPC between CLI and supervisor
* Signal handling and zombie process cleanup

### 2. Kernel-Space Monitor (`monitor.c`)

This handles:

* Linux kernel module creation
* Character device `/dev/container_monitor`
* `ioctl()` communication from supervisor to kernel
* Memory monitoring using RSS (Resident Set Size)
* Soft memory limit warnings
* Hard memory limit enforcement using `SIGKILL`
* Linked list tracking of monitored processes
* Timer-based periodic memory checks

This project demonstrates operating system concepts such as process isolation, filesystem isolation, IPC, synchronization, kernel-user communication, memory enforcement, and Linux scheduling.

---

## What is a Container

A container is an isolated environment used to run a process or application while sharing the same host Linux kernel.

Each container in this project gets:

* Its own PID namespace (separate process tree)
* Its own UTS namespace (separate hostname)
* Its own mount namespace
* Its own root filesystem using `chroot()`
* Its own memory monitoring and limits

This provides lightweight isolation similar to basic Docker functionality.

---

## Build, Load, and Run Instructions

## Step 1: Build the Project

```bash
make
```

### What this does

* Compiles `engine.c` into the runtime executable
* Compiles `monitor.c` into the kernel module (`monitor.ko`)
* Ensures the project is ready for execution

This confirms the project builds successfully.

---

## Step 2: Load the Kernel Module

```bash
sudo insmod monitor.ko
sudo dmesg | tail
```

### What this does

* Loads the kernel module into Linux kernel space
* Starts the memory monitoring system
* Creates the control device for communication

This proves the kernel-space monitor is active.

---

## Step 3: Verify Character Device

```bash
ls -l /dev/container_monitor
```

### What this does

* Verifies that the device file exists

This confirms successful kernel module initialization and user-space to kernel-space communication support using `ioctl()`.

---

## Step 4: Start the Supervisor

```bash
sudo ./engine supervisor rootfs-alpha
```

### What this does

* Starts the long-running parent supervisor process
* The supervisor becomes the parent of all containers
* It manages lifecycle, logging, metadata, and cleanup

This is the central controller of the runtime.

---

## Step 5: Create Writable Root Filesystems

```bash
cp -a ./rootfs-base ./rootfs-alpha
cp -a ./rootfs-base ./rootfs-beta
```

### What this does

* Creates separate writable filesystem copies for containers
* Prevents multiple containers from sharing the same writable rootfs

This provides filesystem isolation.

---

## Step 6: Start Containers

(Open a new terminal)

```bash
./engine start c1 rootfs-alpha /bin/sh
./engine start c2 rootfs-beta /bin/sh
```

### What this does

* Creates isolated containers using `clone()`
* Applies PID, UTS, and mount namespaces
* Uses `chroot()` for separate root filesystem views

This demonstrates process and filesystem isolation.

---

## Step 7: View Running Containers

```bash
./engine ps
```

### What this does

Displays metadata such as:

* Container ID
* Host PID
* State
* Memory limits
* Log file path
* Exit status

This proves metadata tracking by the supervisor.

---

## Step 8: View Container Logs

```bash
./engine logs c1
```

### What this does

* Reads the container log file
* Shows captured stdout and stderr

This proves:

* Pipe-based IPC
* Bounded-buffer logging
* Producer-consumer synchronization

---

## Step 9: Stop a Container

```bash
./engine stop c1
```

### What this does

* Sends stop request from CLI to supervisor
* Supervisor signals the container process
* Performs clean shutdown and updates metadata

This demonstrates signal handling and graceful termination.

---

## Step 10: Check Memory Monitoring Events

```bash
sudo dmesg | tail
```

### What this does

Shows:

* Soft-limit warning messages
* Hard-limit kill events
* Memory usage monitoring logs

This proves kernel-side memory enforcement.

---

## Step 11: Unload the Kernel Module

```bash
sudo rmmod monitor
```

### What this does

* Frees linked list entries
* Stops timer callbacks
* Removes character device
* Cleans up kernel resources

This demonstrates proper resource cleanup.

---

## CLI Commands Supported

```bash
engine supervisor <base-rootfs>
engine start <id> <container-rootfs> <command>
engine run <id> <container-rootfs> <command>
engine ps
engine logs <id>
engine stop <id>
```

### Command Summary

### `start`

Launches a container in background mode.

### `run`

Launches a container and waits until it exits.

### `ps`

Shows tracked containers and metadata.

### `logs`

Displays log file contents for a container.

### `stop`

Terminates a running container cleanly.

---

## Engineering Concepts Demonstrated

### Isolation Mechanisms

* PID namespace
* UTS namespace
* Mount namespace
* `chroot()` filesystem isolation

### Supervisor and Process Lifecycle

* Long-running parent process
* Child process management
* Metadata tracking
* Zombie process prevention using `SIGCHLD`

### IPC and Synchronization

* UNIX domain socket for CLI to supervisor communication
* Pipes for container stdout/stderr logging
* Mutex + condition variables for bounded-buffer synchronization

### Memory Management

* RSS monitoring in kernel space
* Soft warning policy
* Hard limit termination policy
* `ioctl()` communication between user and kernel space

### Scheduling Behavior

* Comparison using different `nice` values
* Observation of fairness and CPU share differences

---

## Final Status

Completed:

* Multi-container runtime
* Supervisor CLI
* Namespace isolation
* Filesystem isolation
* Logging pipeline
* UNIX socket IPC
* Kernel memory monitor
* Soft and hard memory limits
* Scheduler experiment support
* Resource cleanup
* GitHub repository setup
* README documentation

The project is fully completed and submission-ready.

---

## Conclusion

This project successfully implements a mini container runtime with both user-space and kernel-space components. It demonstrates core operating system concepts through practical implementation and testing. The design is lightweight, modular, and suitable for understanding how real container runtimes like Docker work internally.
