# Lesson 07: How malloc Really Works

**Important:** run these experiments WITHOUT `-fsanitize=address`.
ASan replaces malloc with its own version; here I want the real glibc malloc.

## Experiment: rooms side by side
```c
char *a = malloc(12);
char *b = malloc(12);
char *c = malloc(100);
char *d = malloc(12);
```
`char *` is used because a char is 1 byte, so `b - a` gives the distance in bytes.

My output:
```
a = 0x...2a0
b = 0x...2c0
c = 0x...2e0
d = 0x...350
b - a = 32     c - b = 32     d - c = 112
```
malloc places rooms one after another like houses on a street 🏠🏠🏠.
**`c - b` = distance from b's start to c's start = the size of b's room** (not c's!).
To measure c's room, I need the next one: `d - c`.
Hex: `0x2e0 - 0x2c0 = 0x20 = 2 × 16 = 32`. Check in the terminal: `echo $((0x2e0 - 0x2c0))`

## Why does malloc(12) take 32 bytes?
### 1. The hidden 8-byte note 📝
`free(a)` only receives an address, not a size. So how does it know how much to free?
malloc writes the **room size in 8 bytes just BEFORE** the address it gives me:
```
   malloc's note        my memory
┌────────────────┬──────────────────────┐
│  "size = 32"   │  12 bytes + extra    │
└────────────────┴──────────────────────┘
     8 bytes     ↑
                 a  ← malloc returns this address
```
`free(a)` goes 8 bytes back, reads the note, and knows the room size.
📦 Like a shop sticker on a parcel: "Weight: 2 kg".
8 bytes because a size is a big number, and on 64-bit that needs 8 bytes.

### 2. Alignment: round up to a multiple of 16
The CPU likes addresses divisible by 16, so every room size is a multiple of 16.
All my addresses end in `0` (`2a0`, `2c0`, `2e0`).

### Formula
**room size = (8 + requested) rounded up to the next multiple of 16**
| Requested | 8 + requested | Room size |
|---|---|---|
| `malloc(12)` | 20 | 32 |
| `malloc(30)` | 38 | 48 |
| `malloc(100)` | 108 | 112 ✅ (I predicted it, then confirmed with `d - c`) |

## Seeing the note with my own eyes 🔬
```c
long *note_a = (long *)a - 1;      // go back one long (8 bytes)
printf("%ld\n", *note_a);
```
Output: `a ka note = 33`, `c ka note = 113`, i.e. size + 1!

### Why +1? Flags 🚩
Room sizes are multiples of 16, so their last 4 bits are always 0:
```
32 = 0010 0000
33 = 0010 0001   ← last bit = 1
```
malloc doesn't waste those bits; it stores **flags** in them.
The last bit means: **"the room before me is in use"**.
So the note holds two things: size (32) + flag (1).
Why it matters: when rooms are freed, malloc merges neighboring free rooms into one
bigger room. It needs to know whether the previous room is free or busy.

## The `...2a0` mystery (from Lesson 1) solved 🔓
```
...000  malloc's own register 📒 (tcache), 0x290 bytes
...290  first room's header, 0x10 bytes
...2a0  my first malloc address 🎯
```
`0x290 + 0x10 = 0x2a0`. That's why my first heap address always ended in `2a0`.

## malloc reuses freed rooms 🔁
```c
char *a = malloc(12);   // a = 0x...2a0
free(a);
char *b = malloc(12);   // b = 0x...2a0  ← SAME address!
```
When a room is freed, malloc writes it into its register (tcache):
"a free 32-byte room is ready". The next malloc of that size gets it immediately (fast ⚡).
The register works like a pile: the **last freed** room is the **first reused**.

## Why use after free is so dangerous 😱
```c
int *old = malloc(sizeof(int));
*old = 100;
free(old);                            // checked out, but the key (old) is still in my pocket 🔑

int *balance = malloc(sizeof(int));   // new guest gets the SAME room
*balance = 500;

*old = 0;                             // ❌ old key → writes into the NEW guest's room
printf("%d\n", *balance);             // prints 0, not 500!
```
Output: `balance = 500`, then `balance after = 0`, and both pointers are `0x...2a0`.
No crash, no warning. Someone's bank balance silently became 0. 💀
I predicted this before running it, because free'd rooms get reused.
This is how attackers exploit use-after-free bugs.

## Mistake I made
I removed the `#include` lines by accident → `implicit declaration of function 'malloc'`.
Same lesson as Lesson 2: always include the headers (`<stdio.h>`, `<stdlib.h>`).

## Summary
| Thing | Meaning |
|---|---|
| 8-byte note | room size stored just before my pointer, so `free` knows the size |
| Alignment | every room is a multiple of 16 |
| Room size | (8 + requested) rounded up to 16 |
| Note = size + 1 | last bit = flag: "previous room in use" |
| `...2a0` | 0x290 malloc register + 0x10 header |
| Reuse | freed rooms are handed out again (last freed = first reused) |

## My summary (in my own words)
- 
