# Lesson 03: Multi-file Programs, extern, static, Makefile

## Compiler vs Linker

**Story:** two friends write a book. Ali's chapter says "see the tea recipe",
and Sara's chapter has the actual recipe.

- **Compiler = translator.** Translates ONE `.c` file at a time into a `.o` file.
  It can't see other files, so for `tea()` it just leaves a note: "find this later"
  (shown as `U tea` in `nm`). It only checks that each file is correct on its own.
- **Linker = book binder.** Joins all `.o` files into one program and fills in every note.
  If something is missing anywhere → `undefined reference to 'tea'` (a linker error, from `ld`).

| Command | Compiler | Linker |
|---|---|---|
| `gcc -c chapter1.c` | ✅ | ❌ (`-c` = stop after compiling) |
| `gcc chapter1.o chapter2.o -o tea` | ❌ | ✅ |
| `gcc chapter1.c chapter2.c -o tea` | ✅ | ✅ (both, automatically) |

- `-c` = **compile only**, make a `.o` file
- `-o name` = **output name** (without it, the output is `a.out`)
- The linker runs when you BUILD, not when you run the program.

My experiments:
1. `gcc -c chapter1.c` → no error (the compiler trusted the declaration `void tea(void);`)
2. `gcc chapter1.o -o tea` → `undefined reference to 'tea'` (the binder couldn't find the recipe)
3. `gcc chapter1.o chapter2.o -o tea` → works ☕

## extern

- **Declaration** = a promise: "this exists somewhere". No memory created.
- **Definition** = the real thing: memory is created here.

For functions it's easy:
```c
void tea(void);             // declaration (no body)
void tea(void) { ... }      // definition (has a body)
```

For variables, `int cups;` is a **definition**: it creates a new variable!
```c
// chapter2.c
int cups = 0;               // the ONE real variable

// chapter1.c
int cups;                   // ❌ creates a second one → linker: "multiple definition of 'cups'"
extern int cups;            // ✅ promise: "use the one from another file"
```

**Rule: many promises (`extern`) are fine. Only ONE definition.**
That's why headers (`.h`) contain only declarations (`extern`, function prototypes),
and the real definition goes in exactly one `.c` file.

## static (private to the file)

`static` on a function (or global variable) makes it **private to its file**.
Other files can't use it, even if they declare it.

```c
// chapter2.c
static void boil_water(void) { ... }   // private helper
void tea(void) { boil_water(); ... }   // public
```
When `chapter1.c` called `boil_water()` → linker: `undefined reference to 'boil_water'` 🔒
In `nm`, a static function shows a lowercase `t` (local) instead of `T` (global).

**When to use it?** Ask: "Does any OTHER file need to call this?"
- No → `static`
- Yes → normal, and put its declaration in the `.h` file

Why: no name clashes between files, nobody can misuse internal helpers,
and I can change private code without breaking other files.
Good habit: make everything `static` by default.

(Note: `static` inside a function has a different meaning, covered later.)

## Makefile

A Makefile is a **saved recipe for building a program**. Instead of typing long gcc
commands, I just type `make`.

```make
tea: chapter1.c chapter2.c
	gcc chapter1.c chapter2.c -o tea
```
- `tea` = **target** (what we want to make)
- `chapter1.c chapter2.c` = **dependencies** (the ingredients)
- the line below = **command** (must start with a **Tab**!)

**How make decides:** it compares file timestamps.
- An ingredient is newer than the target → rebuild
- The target is newer than all ingredients → "up to date", do nothing

### Separate .o rules: rebuild only what changed
```make
CC     = gcc
CFLAGS = -Wall -Wextra -Werror -g -O0

calc: main.o mathutils.o
	$(CC) $(CFLAGS) main.o mathutils.o -o calc      # link

main.o: main.c mathutils.h
	$(CC) $(CFLAGS) -c main.c                       # compile

mathutils.o: mathutils.c mathutils.h
	$(CC) $(CFLAGS) -c mathutils.c                  # compile
```
- `CC` and `CFLAGS` are variables (nicknames), used as `$(CC)` and `$(CFLAGS)`
- Plain `make` runs the **first** target (`calc`)

```
                calc
              /      \
         main.o      mathutils.o
         /    \       /       \
    main.c   mathutils.h   mathutils.c
```
Changes bubble UP the tree:
- edit `main.c` → rebuild `main.o` → relink `calc` (2 commands)
- edit `mathutils.c` → rebuild `mathutils.o` → relink (2 commands)
- edit `mathutils.h` → rebuild BOTH `.o` → relink (3 commands)
- nothing changed → "up to date" (0 commands)

### Helper targets (my own commands)
```make
run: calc
	./calc

clean:
	rm -f calc *.o

hello:
	@echo "Assalam o Alykum"

.PHONY: run clean hello
```
- `make run`, `make clean`, `make hello`
- `@` hides the command itself and shows only its output
- `.PHONY` = "these are command names, not files"
- Makefiles are for building projects. For general shortcuts, use a shell alias instead.

### Mistakes I made (and fixed)
- Spaces instead of a Tab → `missing separator`. Check with `cat -A Makefile` (tabs show as `^I`)
- Running `make` in the wrong folder → `No rule to make target`. make only reads the Makefile in the current folder
- Naming the file `MakeHello` → make only reads `Makefile` automatically (or use `make -f MakeHello hello`)
- Forgot `-o` → `gcc main.o mathutils.o calc` treats `calc` as an input file
- Missing `add` in mathutils.c → found it with `nm` (no `T add`)