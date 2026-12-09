# Phase 2, Lesson 01: System Calls

A program can't touch hardware directly; it asks the **kernel** with a **system call**.
(Hotel: you don't go into the kitchen, you phone reception ☎️.)
`printf` is a libc function that ends with the system call `write`.

```c
#include <unistd.h>
write(1, "Assalmo Alykum\n", 15);     // fd 1 = stdout (screen)
```
`ssize_t write(int fd, const void *buf, size_t n);` returns bytes written, or -1 on error.

## Mistakes that taught me
- No `#include <unistd.h>` → implicit declaration. With it, the compiler warned:
  `reading 30 bytes from a region of size 15`.
- Length 30 for a 14-char string → printed garbage: `write` trusts my length (buffer over-read).
- Let the compiler count: `const char msg[] = "...\n"; write(1, msg, sizeof(msg) - 1);`

## strace
`strace ./prog` lists every system call + the kernel's answer (`= 15`).
- `execve` start · `openat(...libc.so.6)` dynamic linking · `mmap` memory · `brk` heap ·
  `prlimit64(... 8192*1024)` 8 MB stack · `write` my call · `exit_group(0)` = return 0
- `strace -e trace=write ./prog` only write calls · `strace -o trace.txt ./prog` output to a file
