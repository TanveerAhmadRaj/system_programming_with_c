# Lesson 05: Crashes and Segmentation Faults

## What is a segmentation fault?
My program may only use certain memory regions (code, data, heap, stack; see Lesson 1).
If it reads or writes memory that **doesn't belong to it**, the OS kills it immediately:
```
Segmentation fault (core dumped)
```
- "Segment" = a region of memory → segfault = "you touched memory that isn't yours" 🚫
- The OS kills the program by sending it a **signal**: `SIGSEGV` (segmentation violation)
- Most common cause: using a **NULL pointer**. `NULL` = address 0, and Linux keeps address 0
  unmapped on purpose, so the bug crashes loudly instead of silently corrupting data.

## My crash program
```c
void add_milk(int *cup) {
    *cup += 1;              // goes to the address in cup and adds 1
}

int *empty_cup = NULL;
add_milk(empty_cup);        // 💥 tries to write to address 0
```
Output: `Tea level: 6` then `Segmentation fault (core dumped)`.
The normal crash message does **NOT** say which line crashed. 😩

## Catching a crash with gdb
```bash
gcc -g -O0 crash.c -o crash
gdb ./crash
(gdb) run          # no breakpoint needed: gdb stops automatically at the crash
(gdb) backtrace    # who called whom?
(gdb) print cup    # what was the bad value?
```
My output:
```
Program received signal SIGSEGV, Segmentation fault.
add_milk (cup=0x0) at crash.c:5
5           *cup += 1;

#0  add_milk (cup=0x0) at crash.c:5     ← where it crashed
#1  main () at crash.c:17               ← who passed the bad pointer

$1 = (int *) 0x0                        ← NULL
```

## The big lesson 🔑
**Where it crashes is not always where the bug is.**
- `add_milk` crashed, but it was the **victim**: it was given a bad pointer.
- The real mistake was in `main` (line 17), which passed `NULL`.
- `backtrace` shows the trail, so I walk up the frames to find the real cause. 🪜

Crash recipe: `run` → crash → `backtrace` → `print` the suspicious values → follow the trail up.

## Defensive programming 🛡️
A function should **check its inputs** before using them:
```c
void add_milk(int *cup) {
    if (cup == NULL) {
        printf("There is no CUP\n");
        return;
    }
    *cup += 1;
}
```
Now the program prints the error and keeps running to the end. ✅

## C has no exceptions → use error codes
No `try`/`catch` in C. Functions report errors through their **return value**:
```c
int add_milk(int *cup) {
    if (cup == NULL)
        return -1;      // error
    *cup += 1;
    return 0;           // success
}

if (add_milk(empty_cup) != 0) {
    printf("Failed to add milk!\n");
}
```
- The **function** checks its inputs and **reports** the problem.
- The **caller** decides what to do (print a message, retry, exit...).
- Linux system functions (`open`, `read`, `malloc`...) all work this way, so I'll use this a lot in Phase 2.

## My summary (in my own words)
- 
