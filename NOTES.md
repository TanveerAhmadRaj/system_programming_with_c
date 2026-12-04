# Lesson 01: Memory Layout

## Exercise 1: ASLR

**Observation:** Every time I ran `./layout`, the addresses of all regions
(text, data, bss, heap, stack) were different. But the last 3 hex digits stayed
the same everywhere except the stack.

- **Why ASLR:** ASLR (Address Space Layout Randomization) randomizes where each
  memory region is placed every time a program runs. This makes attacks harder
  because a hacker can't predict addresses. The stack gets extra randomness.
- **Last 3 digits fixed:** The OS manages memory in pages of 4096 bytes (0x1000).
  ASLR only randomizes the page number; the last 3 hex digits are the offset
  inside the page, which stays fixed.
- **Fixed distances:** The whole program is loaded as one block. The layout inside
  it is set by the compiler and linker, so the distance between `func` and
  `global_init` (0x2e67) is always the same.


  ## Exercise 2: .bss vs .data

- `int big_array[1000000];` → goes to .bss → file size ~18 KB.
  .bss is zero-filled, so the file only records its size; the OS creates
  the zeroed memory when the program starts.
- `int big_array[1000000] = {1};` → goes to .data → file size ~4 MB.
  .data values must be stored in the file, even the zeros.
- Lesson: big empty buffers should stay uninitialized to keep the binary small.