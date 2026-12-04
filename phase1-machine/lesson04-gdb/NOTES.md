
# Lesson 04: Debugging with gdb

gdb (GNU Debugger) lets me **pause** my program, **look** at variables,
and **walk** through the code one line at a time. Like slow motion. 🎥

## Compile for debugging
```bash
gcc -g -O0 tea.c -o tea
gdb ./tea
```
- `-g` = put debug info (line numbers, variable names) in the program. Without it, gdb can't show my code.
- `-O0` = no optimization, so the program runs exactly as I wrote it.
- Always give gdb the program name: `gdb ./tea`. Plain `gdb` gives "No executable file specified"
  (fix inside gdb with `file ./tea`).

## Commands (think of gdb as a remote control 🎮)
| Command | Short | Purpose | When to use |
|---|---|---|---|
| `break X` | `b` | pause when reaching function/line X | before `run`, to choose where to look |
| `run` | `r` | start the program | once, after setting breakpoints |
| `next` | `n` | run one line, **skip over** function calls | when I trust the called function |
| `step` | `s` | run one line, **go into** function calls | when I suspect the bug is inside it |
| `finish` | `fin` | finish the current function, go back, show the return value | when I've seen enough inside a function |
| `continue` | `c` | run until the next breakpoint or the end | to jump ahead instead of pressing next many times |
| `print X` | `p` | show the value of X | at any pause, to check values |
| `backtrace` | `bt` | show the chain of function calls | to see how I got here, especially after a crash |
| `quit` | `q` | exit gdb | |

- `next` = walk past the door 🚶, `step` = open the door and go in 🚪
- Pressing **Enter** on an empty line repeats the last command.
- The line gdb shows has **NOT run yet**. It's the next line about to run.
- Results are numbered `$1`, `$2`... and can be reused: `print $2 + 5`.

## The stack, live (connects to Lesson 1)
Every function call puts a new **frame** on the stack, like a plate on a pile 🍽️.
When the function returns, its plate is removed.

```
main → make_tea → boil_water

┌────────────┐
│ boil_water │  temp = 20     ← #0 (where I am now)
├────────────┤
│  make_tea  │  cups = 3      ← #1 (called boil_water)
├────────────┤
│    main    │                ← #2 (called make_tea)
└────────────┘
```
`backtrace` printed exactly this:
```
#0  boil_water (temp=20) at tea.c:5
#1  0x0000555555555176 in make_tea (cups=3) at tea.c:11
#2  0x00005555555551b5 in main () at tea.c:19
```
- `0x0000555555555176` = the **return address** (where to go back after the call)
- Addresses start with `0x5555...` because gdb turns ASLR off for repeatable debugging.

## Local variables die with their function
After `finish` took me back to `main`, `print water` said:
`No symbol "water" in current context`.
`water` belonged to `make_tea`'s frame, and that frame was gone.
**Local variables only exist while their function is running.**
(So never return a pointer to a local variable!)

## Uninitialized local variables = garbage ⚠️
Before `int cups = 0;` ran, `print cups` showed **21845** (= `0x5555`).
Stack memory is reused and never cleaned, so a local variable holds leftovers until I set it.
(21845 = `0x5555`, a piece of an old address left on the stack.)

| Variable | Starts as |
|---|---|
| global / static | 0 (lives in .bss, which the OS zero-fills) |
| local (stack) | garbage |

**Always initialize local variables.** Compile with `-Wall` to catch some of these.

Same reason `print spoons` showed 0 before line 12 ran: it was garbage that happened to be 0.

## Bug hunt: off-by-one 🐛
3 cups × 2 spoons should be 6, but the program printed 4.
```c
for (int i = 1; i < cups; i++)     // ❌ runs for i = 1, 2 → only 2 rounds
```
Found it with: `break total_sugar` → `run` → `next`/`step` through the loop → `print sugar`.

Fix:
```c
for (int i = 0; i < cups; i++)     // ✅ 0, 1, 2 → 3 rounds (standard C habit)
for (int i = 1; i <= cups; i++)    // ✅ 1, 2, 3 → also correct
```
This is called an **off-by-one error**, one of the most common bugs.

## How to debug (the recipe)
1. `break` where the suspicious code is
2. `run`
3. `next` / `step` line by line
4. `print` variables → are they what I **expected**?
5. The first place a value is wrong = the bug 🎯

## My summary (in my own words)