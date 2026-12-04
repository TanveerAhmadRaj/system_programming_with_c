# Lesson 02: How C Becomes a Running Program

`gcc hello.c -o hello` actually runs 4 stages:

```
hello.c → [Preprocessor] → hello.i → [Compiler] → hello.s → [Assembler] → hello.o → [Linker] → hello
```

| Stage | Command | Output | What it does |
|---|---|---|---|
| Preprocessor | `gcc -E hello.c -o hello.i` | `.i` (pure C) | Pastes `#include` files, replaces `#define` macros, removes comments. Text work only. |
| Compiler | `gcc -S hello.c -o hello.s` | `.s` (assembly) | Translates C into CPU instructions (human-readable). |
| Assembler | `gcc -c hello.s -o hello.o` | `.o` (object file) | Turns assembly into machine code bytes. |
| Linker | `gcc hello.o -o hello` | executable | Joins my `.o` with libc so calls like `printf` can be found. |

Shortcut: `gcc -save-temps hello.c -o hello` keeps all intermediate files.

## Preprocessor
- My 15-line file became ~800 lines after `-E`: all of `stdio.h` got pasted in.
- `GREETING` → `"Assalam o Alaikum"`, `SQUARE(result)` → `((result) * (result))`.

## Reading Assembly (x86-64, Intel syntax)
Readable assembly: `gcc -S -masm=intel -fno-asynchronous-unwind-tables hello.c -o hello.s`

Calling convention:
- Arguments go in registers: `edi`, `esi`, `edx`, `ecx`, `r8d`, `r9d` (1st → 6th)
- Return value goes in `eax`
- `push rbp` / `pop rbp` = saving the caller's frame pointer (the "saved rbp" from Lesson 1)
- `ret` = jump back to the return address (also from Lesson 1)

Experiment: I changed `add eax, edx` to `sub eax, edx` in `hello.s` and rebuilt with `gcc hello.s -o hello`.
The result was **1**, not -1, because `eax` held `b` (4) and `edx` held `a` (3),
so `sub eax, edx` = 4 - 3. **The CPU does exactly what the instructions say, not what I meant.**

## Object Files and Symbols
`nm hello.o`:
- `T add`, `T main` → defined in this file (text section)
- `U printf` → **Undefined**: used here, but its code is somewhere else (libc). The linker resolves it.

`objdump -d -M intel hello.o` shows machine code bytes next to the assembly.

## Optimization: -O0 vs -O2
| -O0 | -O2 |
|---|---|
| `call add` | no call: `add` was **inlined** |
| `imul eax, eax` at runtime | no math at all |
| full stack frame (`push rbp`) | no frame |

With `-O2`, the compiler put `mov ecx, 7` and `mov r8d, 49` directly:
it computed `3 + 4` and `7 * 7` at compile time (**constant folding**).

Other things I saw in -O2:
- `__printf_chk` instead of `printf` → safer printf from `_FORTIFY_SOURCE` (Ubuntu default)
- `xor eax, eax` → fast way to set `eax = 0`
- `@PLT` → stub used to call functions in shared libraries

**Lesson:** use `-O0 -g` for debugging, `-O2` for speed.

## Compiler Errors vs Linker Errors
| | Compiler | Linker (`ld`) |
|---|---|---|
| Checks | Is it **declared**? Types correct? | Is it **defined** anywhere? |
| My test | Removed `#include <stdio.h>` → only a **warning** (implicit declaration); program still built | Called `prnitf` (typo) with a declaration → **error**: `undefined reference to 'prnitf'` |
| Looks like | `file.c:14:5: warning/error: ...` | `/usr/bin/ld: ... undefined reference` |

Implicit declarations are dangerous (the compiler guesses the type). Use `-Wall -Wextra -Werror`.

## Static vs Dynamic Linking
| | `hello` (dynamic) | `hello_static` (`-static`) |
|---|---|---|
| Size | 15,992 bytes | 900,312 bytes (~56× bigger) |
| `printf` code | in `libc.so.6`, loaded at runtime | copied into the file |
| `ldd` | shows `libc.so.6` | "not a dynamic executable" |

- **Dynamic:** small, libc shared in RAM, libc security fixes apply to all programs; needs a compatible libc installed.
- **Static:** runs anywhere, self-contained; big, and must be rebuilt to get library fixes.

## The `file` Command
`hello: ELF 64-bit LSB pie executable, x86-64, dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, not stripped`

- **ELF** = Linux executable format
- **LSB** = little-endian (`0x12345678` stored as `78 56 34 12`)
- **pie** = Position Independent Executable → can load at any address → **this is why ASLR moved my code in Lesson 1**
- `hello_static` is NOT pie → loads at a fixed address (`nm` shows `main` at `0x401...`)
- **interpreter** = the dynamic loader that loads libc before `main` runs
- **not stripped** = symbol names still inside

## Stripping
`strip hello_stripped` → 15,992 → 14,472 bytes, and `nm` says "no symbols". It still runs.
But `nm -D` still shows `printf`: **dynamic symbols** can't be removed because the loader
needs them at runtime to find functions in libc.
