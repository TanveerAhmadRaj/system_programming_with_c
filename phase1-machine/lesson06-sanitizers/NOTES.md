# Lesson 06: Silent Bugs, the Heap and AddressSanitizer

## Bugs that don't crash 🕵️
A crash is "lucky": it tells me something is wrong.
The dangerous bugs write into memory they shouldn't and **keep running**,
giving wrong results later, somewhere else. Many security holes are this kind of bug.

## My buggy program
```c
int *cups = malloc(3 * sizeof(int));    // room for 3 ints = 12 bytes
for (int i = 0; i <= 3; i++)            // ❌ off-by-one: 4 rounds (0,1,2,3)
    cups[i] = i * 10;                   // cups[3] is OUTSIDE my block
printf("Last cup: %d\n", cups[3]);      // ❌ reading outside too
```
Without ASan: printed `30`, no crash. It looked fine, but it was wrong.

```
┌─────────┬─────────┬─────────┬─────────┐
│    0    │   10    │   20    │   30    │
└─────────┴─────────┴─────────┴─────────┘
  cups[0]   cups[1]   cups[2]   cups[3]
   mine      mine      mine     ❌ NOT MINE
```
🏨 Like renting rooms 101–103 and putting my bags in room 104. The door was open,
so nobody stopped me, but later another guest gets room 104.

### Why no segfault?
The OS protects memory in **pages** (4096 bytes). A segfault happens only when I leave
my program's pages completely. `cups[3]` is 4 bytes past my block, still inside my
program's heap page, so the OS doesn't notice. It doesn't know I only asked for 12 bytes.
- **segfault** = left my program's memory → OS stops me 💥
- **this bug** = stayed in my program's memory, but used a part I didn't ask for → nobody stops me 😶

## AddressSanitizer (ASan)
Remembers exactly how many bytes each block has, and puts **red zones** (fences)
around every block. Touch one byte too many → it stops the program and reports.
```bash
gcc -g -O0 -fsanitize=address sneaky.c -o sneaky
./sneaky
./sneaky 2>&1 | head -n 20     # to see just the top of a long report
```

### Reading the report
```
ERROR: AddressSanitizer: heap-buffer-overflow ...     ← WHAT
WRITE of size 4                                       ← wrote 4 bytes (one int)
    #0 ... in main sneaky.c:14                         ← WHERE (my line)
0x...1c is located 0 bytes to the right of 12-byte region [0x...10, 0x...1c)
                                                      ← right AFTER my 12-byte block
allocated by thread T0 here:
    #1 ... in main sneaky.c:7                          ← the malloc that created it
SUMMARY: AddressSanitizer: heap-buffer-overflow sneaky.c:14 in main
```
How to read any ASan report:
1. Read the **SUMMARY** line → what and where
2. Find **my file name** in the backtrace → exact line (ignore `_start`, `__libc_...`)
3. "**X bytes to the right of N-byte region**" → how far past the end I went
4. "**allocated ... here**" → where the memory was created
- The bottom part (shadow bytes, `00` / `fa`) is ASan's notebook: `00` = allowed, `fa` = red zone
- Reading outside is caught too: `READ of size 4`

Fix: `for (int i = 0; i < 3; i++)` and print `cups[2]` → ASan silent, output `Last cup: 20` ✅

**Habit:** while developing, always compile with `-fsanitize=address`.
(It slows the program down, so leave it out of the final release build.)

## The heap: 3 places to keep data
| | Global (.data/.bss) | Stack | Heap |
|---|---|---|---|
| Created by | program at startup | automatic, each function call | **me**, `malloc` |
| Removed by | program at exit | automatic, when the function returns | **me**, `free` |
| Lives | whole program | only during the function | **until I free it** |
| Size | fixed at compile time | small (8 MB) | **large**, decided while running |
| Story | 🏠 my house | 🍽️ pile of plates | 🏨 hotel rooms |

```c
int *cups = malloc(3 * sizeof(int));   // book rooms (check for NULL!)
free(cups);                            // check out
```

### When to use the heap
1. Size unknown until the program runs (e.g. the user types how many cups)
2. Data must **outlive** the function that created it (a local variable dies with its frame, heap memory doesn't)
3. Big data (`int big[3000000]` crashes on the stack, but is fine on the heap)

### The price: I'm responsible
| Mistake | Hotel story |
|---|---|
| **Buffer overflow**: past the end of a block | bags in room 104 |
| **Memory leak**: forgot `free` | never checked out |
| **Use after free**: using memory after `free` | going back into the room after checkout |
ASan catches all three.

## My summary (in my own words)

cd ~/personal/system_programming_with_c/phase1-machine/lesson06-sanitizers

cat >> NOTES.md << 'EOF'

---

## Memory leak 💧
**Leak** = `malloc` without `free`. The memory stays taken, but nobody can use it.
🏨 Like booking hotel rooms and never checking out, until the hotel is full.

- Short programs: the OS takes all memory back at exit, so the damage is small
- Long-running programs (servers, browsers, games): leaks keep growing → slow → crash

### My leak
```c
for (int order = 1; order <= 3; order++) {
    int *cups = make_cups(5);      // malloc 5 ints = 20 bytes
    printf(...);
    // ❌ forgot free(cups);
}                                   // cups (the key 🔑) dies here, room still booked
```
ASan (its **LeakSanitizer** part) reports at program exit:
```
ERROR: LeakSanitizer: detected memory leaks
Direct leak of 60 byte(s) in 3 object(s) allocated from:
    #1 in make_cups leak.c:6        ← where the room was BOOKED (malloc)
    #2 in main      leak.c:20       ← who asked for it
```
- 60 bytes = 3 orders × 5 ints × 4 bytes ✅
- A leak report shows where the memory was **allocated**, not where `free` is missing
  (the missing line doesn't exist, so ASan can't point at it). I decide where `free` goes.
- **Direct leak** = no pointer to that memory is left anywhere (the key is lost)

Fix: `free(cups);` inside the loop, after `printf`, before the key is lost.

### Scope
`free(cups);` after the loop → compiler error `'cups' undeclared`.
A variable only lives inside the `{ }` where it was created.

### Pointer overwrite (the "clever" version)
```c
int *cups;                          // one pocket for keys 👖
for (...) {
    cups = make_cups(5);            // new key replaces the old one → old key is LOST
}
free(cups);                         // frees only the LAST room
```
Round 1: key A. Round 2: key B replaces A (room A leaked). Round 3: key C replaces B (room B leaked).
ASan: `40 byte(s) in 2 object(s)` — exactly what I calculated before running. 🧮

**Rule:** every `malloc` needs one `free`, before the pointer (key) is lost or overwritten.
Pattern: **book → use → check out**.

---

## Use after free 😱
Using memory **after** `free`. The pointer still holds the old address (I kept the key after checkout).
🏨 Going back into a room after checking out: it may be empty... or someone else's.

| Bug | Hotel |
|---|---|
| Memory leak | forgot to check out → room wasted |
| Use after free | checked out, but went back in → someone else's room! |

The most dangerous of these bugs: it can corrupt other data, and attackers use it to take over programs. 💀

### My program
```c
cups[0] = 10;
free(cups);
printf("After free:
- 
