# Phase 2, Lesson 02: File Descriptors, read, open, close

## File descriptors
A small number from the kernel meaning "this file/line" (a key 🔑). Every program starts with:
| fd | name | default |
|---|---|---|
| 0 | stdin | keyboard |
| 1 | stdout | screen |
| 2 | stderr | screen (errors) |
"Everything is a file": keyboard, screen, files, network all use fds + read/write.
`open` always gives the **smallest free number** → first file = 3 (then 4...).
After `close(3)`, 3 is free again and gets reused (like malloc reusing rooms).

## read
`ssize_t read(int fd, void *buf, size_t count);`
| returns | meaning |
|---|---|
| > 0 | bytes read (`"Tanveer Ahmad\n"` = 14, Enter counts!) |
| 0 | end of file (`Ctrl+D` on the keyboard) |
| -1 | error |
- `ssize_t` = signed size_t, so it can hold -1. size_t can't be negative.
- read returns **bytes**, not strings: no `\0`, so always use `n` for the length.
- read doesn't care about words/lines: my 78-byte file came as 64 + 14 and split "z|abardast".

## open / close
```c
int fd = open("notes.txt", O_RDONLY);                         // read
int out = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);     // write (like >)
                                                              // O_APPEND instead of O_TRUNC = like >>
close(fd);                                                    // give the key back
```
`0644` = `rw-r--r--` (r=4, w=2, x=1; owner / group / others).

## Errors: -1, errno, perror
On failure a system call returns -1 and stores the reason in `errno`.
`perror("gayab.txt")` → `gayab.txt: No such file or directory` (ENOENT).
Others: EACCES (no permission), EBADF (bad fd). Exit code: `return 1` on error; check with `echo $?`.

## argc / argv
`./mycat notes.txt` → argc = 2, argv[0] = "./mycat", argv[1] = "notes.txt", argv[2] = NULL.
- argc counts the program name too. Spaces split arguments; quotes keep them together:
  `./args "chai or anda"` → argc = 2.
- Always check argc before touching argv[1]; print usage to stderr.
- `fprintf(stderr, ...)` = printf to fd 2.

## Redirection (the shell changes fds; my program doesn't know!)
| | meaning |
|---|---|
| `> f` | fd 1 → f (empty it first) |
| `>> f` | fd 1 → f (append) |
| `2> f` / `2>> f` | fd 2 → f |
- Errors go to fd 2 so they don't mix into data files.
- `2 > f` (with a space) is wrong: "2" becomes an argument.

## My tools
- **mycat**: open argv[1] → loop `read` 64 bytes → `write(1, buf, n)` until read = 0 → close
- **mycp**: same, but `write(out, ...)` into a second file; `diff` says they're identical
- Rules: check every system call · write `n`, not `sizeof(buf)` · every open needs a close
  (if the second open fails, close the first)

## My summary (in my own words)
- 
