# my_malloc: My Own Memory Allocator in C

A simple memory allocator built from scratch to understand how `malloc` and `free` work inside.
Phase 1 project of my systems programming journey.

## Features
- `my_malloc(size)`: allocate memory from a 4096-byte heap (returns `NULL` when full)
- `my_free(ptr)`: give memory back
- 16-byte aligned rooms with a 16-byte header (size + is_free)
- **First fit**: reuses the first free room that is big enough
- **Split**: cuts a big free room so the leftover stays usable
- **Merge**: joins neighboring free rooms to fight fragmentation

## Project structure
```
include/my_malloc.h   public API (what users can call)
src/my_malloc.c       implementation (private details are static)
tests/                one test file per feature
Makefile              build and run everything
```

## Build and test
```bash
make test     # build and run all tests
make clean    # remove binaries
```

## Memory layout
```
[ header 16 | room ][ header 16 | room ][ header 16 | room ] ...
  size, is_free       ↑
                      pointer returned to the user (header + 1)
```

## Limitations (future work)
- Fixed 4096-byte heap (next: get memory from the OS with `sbrk`/`mmap` in Phase 2)
- First fit only (could try best fit and compare)
- Linear search through all rooms (real malloc uses size bins)
- No `realloc` / `calloc`
- Not thread-safe
