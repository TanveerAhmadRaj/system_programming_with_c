# Project: my_malloc (Phase 1)

## Step 1: Bump allocator
My own "hotel": a big array is the heap, and `used` = bytes handed out so far.
```c
_Alignas(16) static char heap[HEAP_SIZE];
static size_t used = 0;
```
Each call: round up to 16 → check space → give `&heap[used]` → move `used` forward.
- If there's no space, return `NULL` **before** moving `used`, so a failed request wastes nothing.
  (Order of lines matters!)

## align16: rounding sizes up to a multiple of 16
```c
((n + 15) / 16) * 16       // 12 → 16, 16 → 16, 17 → 32, 100 → 112
```
🥚📦 Like eggs sold only in boxes of 16. Integer division drops the decimal.
`+15` makes any leftover need one more box.

## _Alignas(16): the heap's START must be 16-aligned
`align16` fixes every step; `_Alignas(16)` fixes the starting point.
Both are needed: correct start + steps of 16 = every room aligned.

## Step 2: The header (note) 📝
```c
typedef struct header {
    size_t size;      // room size (WITHOUT the header)
    int    is_free;   // 0 = busy, 1 = free
} header_t;           // 8 + 4 + 4 padding = 16 bytes
```
- Real glibc malloc uses an 8-byte note (hides flags in bits); mine is 16 bytes and simple.
- Room footprint = **16 (note) + align16(size)** → round the room first, THEN add 16 (never mix them).
- `my_malloc(20)` → room 32, total 48. `my_malloc(100)` → room 112, total 128.
- `my_malloc_size()` returns `h->size` = room only (the note isn't included).
```
[ note 16 ][ room ]
↑          ↑
h          h + 1  ← returned to the user (one whole header ahead: pointer arithmetic!)
```
- `my_malloc`: `h + 1` (note → user, forward)
- `my_malloc_size` / `my_free`: `(header_t *)ptr - 1` (user → note, backward)

## Step 3: my_free + first fit 🔁
```c
void my_free(void *ptr) {
    if (ptr == NULL) return;
    header_t *h = (header_t *)ptr - 1;
    h->is_free = 1;
}
```
`my_malloc` now walks all rooms first:
```c
offset = offset + sizeof(header_t) + h->size;   // jump to the next note
```
If a room is free **and** big enough → mark it busy (`is_free = 0`) and `return h + 1`
(`return` ends the function, so no new room is made). Otherwise make a new room.
- Test: `a = my_malloc(12); my_free(a); b = my_malloc(12);` → `a == b` ✅

### Design choices (system design thinking!)
| Strategy | Idea | Trade-off |
|---|---|---|
| First fit | first room that fits | fast, but may waste big rooms |
| Best fit | smallest room that fits | less waste, slower (checks all) |
| Always new room | skip free rooms | heap fills up while free rooms sit unused |
| Split | cut the big room | works together with any of the above |
Real malloc uses size **bins** (tcache): best-fit-like results, fast.

## Step 4A: Split ✂️
If the free room is much bigger, cut it:
```c
if (h->size >= real_size + sizeof(header_t) + 16) {
    header_t *rest = (header_t *)((char *)(h + 1) + real_size);
    rest->size = h->size - real_size - sizeof(header_t);
    rest->is_free = 1;
    h->size = real_size;
}
```
- Only split if the leftover can hold a new note (16) + a minimal room (16)
- `(char *)` cast so `+ real_size` counts **bytes** (a `header_t *` would move 16× too far)
- Test: free a 112 room, then `my_malloc(1)` → 16, `my_malloc(20)` → 32, and 32 is still free

## Step 4B: Merge 🧩
**Fragmentation:** many small free pieces, but none big enough.
Two free 16 rooms side by side = 16 + 16 + 16 (the middle note) = **48** after merging.
```c
static void merge_free_rooms(void) {
    ... if (h->is_free && next->is_free)
            h->size = h->size + sizeof(header_t) + next->size;   // swallow next
        else
            offset = next_offset;
}
```
- After a merge, **don't move forward**: the next room might be free too (A+B, then +C)
- Called at the end of `my_free`
- Test: `x, y = my_malloc(16)`, free both, `z = my_malloc(40)` → z size 48, `z == x` ✅

## Professional structure
```
include/my_malloc.h   menu: declarations only (my_malloc, my_free, my_malloc_size)
src/my_malloc.c       kitchen: heap, used, header_t, align16, merge_free_rooms are all static (private)
tests/test_*.c        one test per feature
Makefile              pattern rule: test_%: tests/test_%.c → just add a name to TESTS
```
- `-Iinclude` → the compiler looks for headers in `include/`
- `$<` = first dependency, `$@` = target name

## Mistakes I made (and fixed)
- Saved `my_malloc.c` in the root instead of `src/` → `No rule to make target 'src/my_malloc.c'`
- Forgot `my_free` in the header → `implicit declaration of function 'my_free'` (`-Werror` caught it)
- Typed `h - size` instead of `h->size` (pointer arithmetic instead of reading the field!)
- `merge_free_rooms` defined but never called → `defined but not used` (unused static function)
- `merge_free_rooms` defined below `my_free` → declaration order matters (C reads top to bottom)
- Wrote `test_split` twice in TESTS instead of `test_merge`

## My summary (in my own words)
- 
