# Lab 1: File Handling Using System Calls in Linux

**Student:** Lokendra Singh Rajawat — 23bcs10075  
**Subject:** Advanced Database Management Systems  

---

## Aim

To perform file input and output operations using Linux system calls in C, bypassing the standard C library (`stdio.h`) functions.

---

## Theory

Linux system calls are the interface between a user-space program and the operating system kernel. Unlike standard library functions such as `fopen()`, `fread()`, and `fwrite()` (which are wrappers around system calls), low-level system calls interact directly with the kernel.

Every process that opens a file receives a **file descriptor** — a non-negative integer that the kernel uses to track open files. Standard file descriptors are:

| Descriptor | Name   | Purpose         |
|-----------|--------|-----------------|
| 0         | stdin  | Standard Input  |
| 1         | stdout | Standard Output |
| 2         | stderr | Standard Error  |

User-opened files receive descriptors starting from 3.

---

## System Calls Used

| System Call | Header     | Signature                                          | Purpose                        |
|------------|------------|----------------------------------------------------|--------------------------------|
| `open()`   | `fcntl.h`  | `int open(const char *path, int flags, ...)`       | Open a file, return descriptor |
| `read()`   | `unistd.h` | `ssize_t read(int fd, void *buf, size_t count)`    | Read bytes from a file         |
| `write()`  | `unistd.h` | `ssize_t write(int fd, const void *buf, size_t n)` | Write bytes to a file          |
| `close()`  | `unistd.h` | `int close(int fd)`                                | Release a file descriptor      |

### Key Flags for `open()`

| Flag       | Meaning                              |
|-----------|--------------------------------------|
| `O_RDONLY` | Open for reading only               |
| `O_WRONLY` | Open for writing only               |
| `O_APPEND` | All writes go to the end of the file |
| `O_CREAT`  | Create the file if it doesn't exist  |

---

## Program Steps

1. **Open** `file.txt` in read-only mode → get file descriptor
2. **Read** up to 512 bytes into a buffer → display on terminal
3. **Close** the file descriptor
4. **Re-open** `file.txt` in write + append mode
5. **Write** a new string to the end of the file
6. **Close** the file descriptor again
7. **Verify** by re-reading the entire file

---

## How to Compile and Run

```bash
cd lab1
make          # compiles file_io.c → ./file_io
make run      # compiles + runs
make clean    # removes binary
```

---

## Sample Output

```
=== Step 1: Opening file for reading ===
File 'file.txt' opened successfully.
File descriptor assigned by OS: 3

=== Step 2: Reading up to 512 bytes ===
--- File Contents ---
Hello, this is the initial content of file.txt.
This file is used to demonstrate Linux system calls for file I/O.
Line 3: Reading this file with open() and read() system calls.
Line 4: After reading, data will be appended using O_APPEND mode.
Line 5: System calls bypass standard library and interact with the OS kernel directly.
--- End of Contents ---
Total bytes read: 296

=== Step 3: Closing file (read mode) ===
File descriptor 3 closed successfully.

=== Step 4: Opening file in append mode ===
File 'file.txt' reopened in append mode.
New file descriptor: 3

=== Step 5: Appending data to the file ===
Data appended successfully.
Total bytes written: 117

=== Step 6: Closing file (append mode) ===
File descriptor 3 closed. All resources released.

=== Step 7: Verification — reading full file after append ===
--- Updated File Contents ---
Hello, this is the initial content of file.txt.
...
[APPENDED] This line was added using the write() system call with O_APPEND flag — no existing data was overwritten.
--- End ---
Total bytes in file: 413

=== All operations completed successfully. ===
```

---

## Observations

1. **File Descriptor**: The OS assigned file descriptor `3` (since 0, 1, 2 are reserved for stdin, stdout, stderr).
2. **Read Behavior**: `read()` returned the exact number of bytes present in the file (up to the 512-byte buffer limit).
3. **Append Mode**: Using `O_APPEND` guaranteed the cursor was always positioned at the end before each write, so existing data was never overwritten.
4. **Same Descriptor Number Reused**: After `close(3)`, opening the file again recycled descriptor `3` — the OS reuses the lowest available number.
5. **Error Handling**: Every system call was checked for a `-1` return value, with `perror()` used to display the OS error message.

---

## Difference: System Calls vs Standard Library

| Feature           | System Call (`open/read/write`) | Standard Library (`fopen/fread/fwrite`) |
|------------------|---------------------------------|-----------------------------------------|
| Level            | Kernel-level (direct)           | User-space wrapper                      |
| Buffering        | Unbuffered                      | Buffered (stdio buffer)                 |
| Portability      | POSIX (Linux/macOS/Unix)        | Standard C (all platforms)              |
| Error reporting  | `errno` + return -1             | `NULL` / `EOF` + `ferror()`             |
| Control          | Full low-level control          | Higher-level abstraction                |
| Performance      | Better for large sequential I/O | Better for small/random I/O (buffering) |

---

## Learning Outcomes

After completing this lab, I was able to:
- Understand how Linux system calls differ from standard library functions.
- Use file descriptors to identify and manage open files.
- Read and write files using `open()`, `read()`, `write()`, and `close()`.
- Implement error handling using `errno` and `perror()`.
- Understand append mode and how the OS prevents data overwrite with `O_APPEND`.
- Appreciate the role of the kernel in managing file system resources.
